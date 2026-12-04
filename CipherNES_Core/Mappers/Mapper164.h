#pragma once

#include "Mapper.h"
#include "../state_io.h"
#include <array>
#include <algorithm>

// Dongda PEC-9588 / Yancheng cy2000-3. Address decode and pin wiring:
// https://www.nesdev.org/wiki/INES_Mapper_164
// 93C66 x8 protocol: Microchip DS21795C, §§2.3–2.7.
class Mapper164 final : public Mapper {
public:
    Mapper164(uint16_t prg, uint16_t chr, uint32_t ramBytes)
        : Mapper(prg, chr), ramSize(ramBytes) { eeprom.fill(0xff); reset(true); }

    uint32_t capabilities() const override {
        return MAPPER_CAP_CPU_DIRECT | MAPPER_CAP_CPU_PARTIAL_BUS |
            MAPPER_CAP_MIRRORING | MAPPER_CAP_PPU_ADDRESS_BUS;
    }
    void reset() override { reset(false); }
    void reset(bool hard) override {
        low = high = mir = 0;
        prevA13 = false; chrLatch = 0;
        cs = clk = false; phase = Idle; shift = 0; bits = 0; output = true;
        if (hard) { writeEnabled = false; busy = 0; pending = None; }
    }
    uint8_t mirroringOverride() const override {
        return (low & 0x10u) ? uint8_t(mir >> 7) : 1u;
    }
    bool cpuMapRead(uint16_t addr, uint32_t& mapped) override {
        if (addr >= 0x6000u && addr < 0x8000u && ramSize) {
            mapped = PRG_RAM_FLAG | ((addr - 0x6000u) % ramSize); return true;
        }
        if (addr < 0x8000u) return false;
        uint32_t bank = uint32_t(high & 3u) << 5;
        if (low & 0x10u) bank |= ((low & 0x0fu) << 1) | ((addr >> 14) & 1u);
        else if (addr < 0xc000u) bank |= (low & 0x0fu) | ((low & 0x20u) >> 1);
        else bank |= (low & 0x40u) ? (0x1cu | ((low & 1u) << 1)) : 0x1fu;
        mapped = (bank % prgBanks) * 0x4000u + (addr & 0x3fffu); return true;
    }
    bool cpuMapWrite(uint16_t addr, uint32_t& mapped, uint8_t) override {
        if (addr < 0x6000u || addr >= 0x8000u || !ramSize) return false;
        mapped = PRG_RAM_FLAG | ((addr - 0x6000u) % ramSize); return true;
    }
    bool cpuReadDirect(uint16_t addr, uint8_t& data) override {
        return cpuPeekDirect(addr, data);
    }
    bool cpuPeekDirect(uint16_t addr, uint8_t& data) const override {
        if ((addr & 0xff00u) != 0x5500u) return false;
        // DO is inverted onto CPU D2; other data lines are not driven.
        // Undriven DO defaults high (pull-up model; PCB idle voltage unmeasured).
        const bool dout = cs ? (busy ? false : output) : true;
        data = uint8_t((data & 0xfbu) | (dout ? 0u : 4u)); return true;
    }
    bool cpuWriteDirect(uint16_t addr, uint8_t data) override {
        switch (addr & 0xff00u) {
            case 0x5000: low = data; return true;
            case 0x5100: high = data & 3u; return true;
            case 0x5200: serialWrite(data); return true;
            case 0x5300: mir = data & 0x80u; return true;
            default: return false;
        }
    }
    void ppuAddressBus(uint16_t addr) override {
        const bool a13 = (addr & 0x2000u) != 0;
        if (a13 && !prevA13) chrLatch = uint8_t((addr & 1u) | ((addr >> 8) & 2u));
        prevA13 = a13;
    }
    bool ppuMapRead(uint16_t addr, uint32_t& mapped) override {
        if (addr >= 0x2000u) return false;
        mapped = addr;
        if (low & 0x80u) mapped = (addr & ~0x1008u) |
            ((chrLatch & 1u) << 3) | ((chrLatch & 2u) << 11);
        return true;
    }
    bool ppuMapWrite(uint16_t addr, uint32_t& mapped, uint8_t) override {
        return ppuMapRead(addr, mapped);
    }
    bool usesCpuClock() const override { return true; }
    void cpuClock() override {
        if (busy && !--busy) {
            if (pending == WriteByte) eeprom[address] = value;
            else if (pending == EraseByte) eeprom[address] = 0xff;
            else if (pending == WriteAll) eeprom.fill(value);
            else if (pending == EraseAll) eeprom.fill(0xff);
            if (pending != None) dirty = true;
            pending = None; output = true;
        }
    }
    size_t persistentRamSize() const override { return eeprom.size(); }
    void copyPersistentRam(uint8_t* dst, size_t size) const override {
        std::copy_n(eeprom.data(), std::min(size, eeprom.size()), dst);
    }
    void restorePersistentRam(const uint8_t* src, size_t size) override {
        std::copy_n(src, std::min(size, eeprom.size()), eeprom.data()); dirty = false;
    }
    bool persistentRamDirty() const override { return dirty; }
    void clearPersistentRamDirty() override { dirty = false; }
    uint32_t saveStateVersion() const override { return 2u; }
    void saveState(std::vector<uint8_t>& out) const override {
        using namespace ciphernes_state;
        // Local signature: previous MapperAdditionalBoards payload is incompatible.
        write_u32(out, 0x3436314du);
        write_u8(out, low); write_u8(out, high); write_u8(out, mir);
        write_u8(out, chrLatch); write_bool(out, prevA13);
        write_bool(out, cs); write_bool(out, clk); write_bool(out, output);
        write_bool(out, writeEnabled); write_u8(out, phase); write_u8(out, bits);
        write_u16(out, shift); write_u16(out, address); write_u8(out, value);
        write_u8(out, pending); write_u32(out, busy);
        write_bytes(out, eeprom.data(), eeprom.size()); write_bool(out, dirty);
    }
    bool loadState(const uint8_t*& p, const uint8_t* end) override {
        using namespace ciphernes_state;
        uint32_t signature = 0;
        if (!read_u32(p,end,signature) || signature != 0x3436314du) return false;
        if (!(read_u8(p,end,low) && read_u8(p,end,high) && read_u8(p,end,mir) &&
            read_u8(p,end,chrLatch) && read_bool(p,end,prevA13) &&
            read_bool(p,end,cs) && read_bool(p,end,clk) && read_bool(p,end,output) &&
            read_bool(p,end,writeEnabled) && read_u8(p,end,phase) && read_u8(p,end,bits) &&
            read_u16(p,end,shift) && read_u16(p,end,address) && read_u8(p,end,value) &&
            read_u8(p,end,pending) && read_u32(p,end,busy) &&
            read_bytes(p,end,eeprom.data(),eeprom.size()) && read_bool(p,end,dirty))) return false;
        if (address >= eeprom.size() || phase > Done || pending > EraseAll ||
            bits > 11u || chrLatch > 3u || high > 3u) return false;
        // Restoring an older EEPROM image must be persisted, even if it was clean.
        dirty = true; return true;
    }
private:
    enum Phase : uint8_t { Idle, Command, Reading, DataByte, DataAll, Done };
    enum Operation : uint8_t { None, WriteByte, EraseByte, WriteAll, EraseAll };
    const uint32_t ramSize;
    uint8_t low = 0, high = 0, mir = 0, chrLatch = 0;
    bool prevA13 = false;
    std::array<uint8_t, 512> eeprom;
    bool cs = false, clk = false, output = true, writeEnabled = false, dirty = false;
    uint8_t phase = Idle, bits = 0, value = 0xff, pending = None;
    uint16_t shift = 0, address = 0;
    uint32_t busy = 0;

    void program(uint8_t operation) {
        phase = Done;
        if (!writeEnabled) return;
        pending = operation;
        // 93C66A maximum cycles 2 ms (word), 6 ms (ERAL), 15 ms (WRAL).
        // Deterministic NTSC CPU-cycle approximation; not an analog timing model.
        busy = operation == EraseAll ? 10739u : operation == WriteAll ? 26847u : 3580u;
        output = false;
    }
    void serialWrite(uint8_t data) {
        const bool newCs = (data & 0x10u) != 0;
        const bool newClk = (data & 4u) != 0;
        const bool din = (data & 1u) != 0;
        if (!newCs || !cs) { phase = Idle; shift = 0; bits = 0; output = !busy; }
        if (newCs && cs && newClk && !clk && !busy) {
            switch (phase) {
                case Idle:
                    if (din) { phase = Command; shift = 0; bits = 0; }
                    break;
                case Command:
                    shift = uint16_t((shift << 1) | din);
                    if (++bits == 11u) {
                        address = shift & 0x1ffu;
                        const uint8_t op = uint8_t(shift >> 9);
                        bits = 0; shift = 0;
                        if (op == 2u) { phase = Reading; output = false; }
                        else if (op == 1u) phase = DataByte;
                        else if (op == 3u) program(EraseByte);
                        else {
                            switch (address >> 7) {
                                case 0: writeEnabled = false; phase = Done; break;
                                case 1: phase = DataAll; break;
                                case 2: program(EraseAll); break;
                                case 3: writeEnabled = true; phase = Done; break;
                            }
                        }
                    }
                    break;
                case Reading:
                    output = ((eeprom[address] >> (7u - bits)) & 1u) != 0;
                    if (++bits == 8u) { bits = 0; address = uint16_t((address + 1u) & 0x1ffu); }
                    break;
                case DataByte: case DataAll:
                    shift = uint16_t((shift << 1) | din);
                    if (++bits == 8u) { value = uint8_t(shift); program(phase == DataByte ? WriteByte : WriteAll); }
                    break;
                default: break;
            }
        }
        cs = newCs; clk = newClk;
    }
};
