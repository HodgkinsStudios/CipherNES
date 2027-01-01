#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include "rom_load_diagnostic.h"

class Mapper;
class VsDualMachine;

namespace ciphernes_demoboy { class CaptureBoard; }
class Cartridge {
public:
    enum class Mirror : uint8_t {
        HORIZONTAL = 0,
        VERTICAL = 1,
        FOUR_SCREEN = 2,
        ONE_SCREEN_LO = 3, // all nametables map to NT0
        ONE_SCREEN_HI = 4, // all nametables map to NT1
    };

    explicit Cartridge(const std::string& nesFilePath);
    Cartridge(const std::string& nesFilePath, const std::string& saveIdentityPath);
    enum class MetadataMode : uint8_t { Strict, Assisted };
    Cartridge(const std::string& path, const std::string& identity, MetadataMode mode);
    Cartridge(const std::vector<uint8_t>& original, const std::string& identity, MetadataMode mode);
    bool metadataAssisted() const { return metadataApplied; }
    const std::vector<uint8_t>& originalMetadataImage() const { return metadataOriginal; }
    const std::string& originalMetadataIdentity() const { return metadataIdentity; }
    // A session-only cartridge never opens a persistent save path.
    Cartridge(const std::vector<uint8_t>& image, const std::string& identity, bool isolated);
    size_t sessionBatterySize() const;
    bool sessionBattery(uint8_t* bytes, size_t size, bool restore);
    ~Cartridge();

    bool attachDemoBoyBoard(ciphernes_demoboy::CaptureBoard* board);
    uint8_t compatibilityImageId() const { return compatibilityId; }
    void selectLegacyDemoRendering(bool on);
    void selectLogicalLastBank(bool on);
    void selectHybridConversion(bool on);
    void selectShenLongConversion(bool on);
    void selectAssistedMapper15(bool on);
    void selectLegacyVrc4HostGate(bool on);
    void selectEmptyFammy(bool on);
    bool imageValid() const { return valid; }
    CIPHERNES_RomLoadDiagnostic loadDiagnostic() const {
        if (valid) return {};
        auto result = diagnostic;
        if (mapperDecoded) result.mapper = mapper;
        return result;
    }
    bool defaultsToZeroPowerOnRam() const { return zeroPowerOnRamDefault; }
    uint16_t mapperId() const { return mapper; }
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    bool ntscClockProfileEligible() const {
        return valid && clockProfileOriginalMapper==mapper && (mapper==0||mapper==3)
            && !metadataApplied && !vsUniSystem && !vsZapper && !vt03Enabled() && !isDiskSystem()
            && !familyKeyboardDefault && expansionDeviceId<=1u && mirror!=Mirror::FOUR_SCREEN
            && !trainerAddress && !bungInit && (prgMemory.size()==16384u||prgMemory.size()==32768u);
    }
#endif
    uint16_t prgBanks() const { return prgBankCount; }
    uint16_t chrBanks() const { return chrBankCount; }
    bool isVsUniSystem() const { return vsUniSystem; }
    bool usesVsZapper() const { return vsZapper; }
    bool vsControllerD3High() const { return vsD3High; }
    const std::string& vsImageSha256() const { return vsSha256; }
    uint8_t vsPpuModel() const { return vsPpu; }
    bool isFfeMagicCard4m() const { return ffeMagicCard4m; }
    bool defaultsToFamilyKeyboard() const { return familyKeyboardDefault; }
    uint8_t defaultInputDevice() const {return expansionDeviceId;}

    Mirror mirroring() const;

    // Mapper IRQ (used by MMC3 and others)
    bool irqState() const;
    void irqClear();

    // Optional: mapper scanline hook (MMC3 IRQ ticking)
    void scanline();

    // Optional: mapper per-CPU-cycle hook (cycle IRQs)
    bool usesCpuClock() const;
    bool motherboardRamReadPassive() const;
    bool usesPpuFetchHooks() const { return mapperUsesPpuFetchHooks; }
    bool canAssertIrq() const { return mapperCanAssertIrq; }
    bool usesScanlineHook() const { return mapperUsesScanline; }
    bool usesPpuAddressBus() const { return mapperUsesPpuAddressBus; }
    bool hasDynamicMirroring() const { return mapperControlsMirroring; }
    bool handlesExternalNametables() const { return mapperHandlesExternalNametables; }
    void cpuClock();
    void cpuClockEx(uint64_t masterClock, uint16_t cpuAddressBus, bool cpuIsWriteCycle, bool dmaActive);
    bool usesPpuClock() const;
    void ppuClock(int16_t scanline, int16_t cycle, uint64_t masterClock);
    void beforePpuFetch(uint16_t addr, uint8_t kind, int16_t scanline, int16_t cycle, uint64_t masterClock);
    void afterPpuFetch(uint16_t addr, uint8_t kind, int16_t scanline, int16_t cycle, uint64_t masterClock, uint8_t data);
    void ppuAddressBus(uint16_t addr);
    bool setMmc3AlternateIrqRevision(bool alternate);

    // CPU bus access
    bool cpuRead(uint16_t addr, uint8_t& data, bool readOnly = false, uint8_t openBus = 0);
    void observeInternalCpuRead(uint16_t addr, uint8_t data);
    bool cpuWrite(uint16_t addr, uint8_t data);

    // PPU bus access (pattern tables / CHR)
    bool ppuRead(uint16_t addr, uint8_t& data);
    // Non-electrical CHR mapping query for optional RGB sprite presentation.
    bool supportsPassiveSpritePresentation() const;
    bool peekSpritePattern(uint16_t addr, uint8_t& data);
    bool vt03Enabled()const;
    uint8_t vt03Control()const;
    uint8_t vt03Pattern(uint16_t addr,uint8_t kind,uint8_t attr,unsigned plane)const;
    bool ppuWrite(uint16_t addr, uint8_t data);
    bool mapperNametableRead(uint16_t addr, uint8_t& data);
    bool mapperNametableWrite(uint16_t addr, uint8_t data);

    // Save-state support
    void saveState(std::vector<uint8_t>& out) const;
    bool loadState(const uint8_t*& p, const uint8_t* end, uint32_t stateVersion = 26u);

    // Reset/persistence hooks used by the core/frontend.
    // Mapper capability flags are cached for hot paths.
    void resetMapper(bool hardReset);
    void clearAudioTesterAssistedChrRam();
    uint16_t trainerBootAddress() const { return trainerAddress; }
    uint16_t bungTrainerInit() const { return bungInit; }
    void installBungCpuTrainer(uint8_t* cpuRam, size_t size) const;
    void flushSave();
    // Use the existing persistence path and refuse a virtual replacement if
    // a known dirty battery/shared backing could not be persisted.
    bool flushForVirtualSwap();
    // Returns true if the active board representation holds the motherboard
    // CIRAM instead of the ordinary PPU backing. Board-owned ExRAM/CHR-RAM
    // and external four-screen memories are not copied between cartridges.
    bool exportMotherboardCiram(uint8_t* out) const;
    bool importMotherboardCiram(const uint8_t* in);

    bool sharesSaveBacking(const Cartridge& other) const {
        return (!saveFilePath.empty() && saveFilePath==other.saveFilePath) ||
               (!sharedSaveFilePath.empty() && sharedSaveFilePath==other.sharedSaveFilePath);
    }
    bool queueDatachBarcode(const std::string& digits);
    bool setKaraokeInput(uint8_t pressed, bool level);

    // Famicom Disk System controls. Ordinary cartridge mappers report false/0.
    bool isDiskSystem() const;
    uint32_t diskSideCount() const;
    uint32_t currentDiskSide() const;
    bool insertDiskSide(uint32_t side);
    void ejectDisk();

    // Memory views (for UI tools)
    const std::vector<uint8_t>& prgRom() const { return prgMemory; }
    const std::vector<uint8_t>& chrMem() const { return chrMemory; }
    const std::vector<uint8_t>& chrRamMem() const { return chrRam; }
    const std::vector<uint8_t>& prgRamMem() const { return prgRam; }

    // Mapper expansion-audio path. No-op when the active mapper has no expansion audio.
    // normal mappers. Mapper 777 uses the stock NES DMC output route.
    void setExpansionAudioSampleRate(double sampleRateHz);
    // Called at the APU's actual PCM emission point, preserving per-sample
    // expansion-audio timing instead of repeatedly mixing the final frame value.
    float expansionAudioAtSample();
    // Potential expansion-audio hardware, regardless of register enable.
    bool hasExpansionAudioHardware() const;
    void processCartridgeAudioPath(float* samples, int count);
    void processCartridgeAudioPathI16(int16_t* samples, int count);
    std::string mapperDebugText() const;
    uint32_t copyAccessoryLcd(uint16_t* pixels,uint32_t capacity,uint16_t* width,uint16_t* height,uint8_t* litLedMask) const;

private:
    uint8_t compatibilityId = 0;
    bool metadataApplied = false;
    std::vector<uint8_t> metadataOriginal;
    std::string metadataIdentity;
    friend class VsDualMachine;
    Cartridge(const Cartridge&) = default;
    bool loadStateInternal(const uint8_t*& p, const uint8_t* end, uint32_t stateVersion);
    Cartridge(const std::string& nesFilePath, const std::string& saveIdentityPath, bool pairedMode,
              const std::vector<uint8_t>* suppliedImage = nullptr, uint8_t absentPrgMask = 0, bool absentChr = false, bool raidPrimary = false, MetadataMode mode = MetadataMode::Strict, bool isolated = false);
    bool valid = false;
#ifdef CIPHERNES_LAB_NTSC_CLOCK
    uint16_t clockProfileOriginalMapper = 0xffffu; // unsupported or unknown original format/region
#endif
    bool mapperDecoded = false;
    bool archivalChrLayout = false; // exact normalized archival CHR layout, not serialized
    CIPHERNES_RomLoadDiagnostic diagnostic{CIPHERNES_ROM_LOAD_IO};
    bool zeroPowerOnRamDefault = false;
    bool familyKeyboardDefault = false;
    uint8_t expansionDeviceId = 0;
    std::string vsSha256;
    bool vsUniSystem = false;
    bool vsZapper = false;
    bool vsD3High = false;
    uint8_t vsPpu = 0xff;

    uint16_t mapper = 0;
    uint16_t prgBankCount = 0;
    uint16_t chrBankCount = 0;

    Mirror mirror = Mirror::HORIZONTAL;

    std::vector<uint8_t> prgMemory;
    std::vector<uint8_t> chrMemory;
    std::vector<uint8_t> ffeInitialChr;
    bool ffeMagicCard4m = false;
    bool ffeAdvancedLatch = false;
    std::vector<uint8_t> ffe4mChrPayload;
    bool ffeLegacyPrgPreload = false;
    void restoreFfePrgDram();
    std::vector<uint8_t> chrRam;
    std::vector<uint8_t> prgRam;

    // Battery-backed PRG-RAM (SRAM) persistence
    bool batteryBacked = false;
    size_t batteryPrgRamBytes = 0; // MMC5 mixed PRG-RAM: only populated NVRAM chips persist.
    bool prgRamDirty = false;
    std::string saveFilePath;
    std::string sharedSaveFilePath;

    void initSaveFilePath(const std::string& nesFilePath);
    void loadOrCreateSave();
    void loadSharedSave();
    void flushSharedSave();

    std::shared_ptr<Mapper> mapperImpl;
    uint32_t mapperCapabilities = 0;
    bool mapperUsesCpuClock = false;
    bool mapperUsesPpuClock = false;
    bool mapperUsesPpuFetchHooks = false;
    bool mapperCanAssertIrq = false;
    bool mapperUsesScanline = false;
    bool mapperUsesPpuAddressBus = false;
    bool mapperControlsMirroring = false;
    bool mapperHandlesExternalNametables = false;
    std::vector<uint8_t> trainer;
    uint16_t trainerAddress = 0;
    uint16_t bungInit = 0;
    std::string bungStateIdentity; // canonical disk bytes, including the entire trainer
};
