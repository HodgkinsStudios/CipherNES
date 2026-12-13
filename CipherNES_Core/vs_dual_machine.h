#pragma once
#include "bus.h"
#include "cpu6502.h"
#include "cartridge.h"
#include "vs_dual_profiles.h"
#include "vs_dual_image.h"
#include <fstream>
#include <array>
#include <memory>
#include <utility>
#include "state_io.h"
#include "image_identity.h"
#include <cmath>

// Paired machine for the dedicated desktop cabinet, not exposed through the
// public single-console API. Each side owns independent CPU/PPU/APU/cartridge state.
// Primary-first order within a master dot is deterministic, not a measured
// electrical arbitration model. Watchdog reset pulse width is approximate.
class VsDualMachine {
    struct Node {
        Bus bus;
        CPU6502 cpu;
        Node() { cpu.connect(&bus); bus.cpu=&cpu; bus.setTimingRegion(0); }
    };
    std::array<Node,2> nodes;
    std::shared_ptr<VsDualLink> link=std::make_shared<VsDualLink>();
    bool healthy=false;
    uint64_t watchdogResets=0;
    std::array<std::string,2> sourcePaths;
    bool verified=false;
    std::shared_ptr<const std::vector<uint8_t>> combinedSource;
    VsDualMachine()=default;
    static bool validCart(const std::shared_ptr<Cartridge>& c) {
        return c && c->imageValid() && c->isVsUniSystem() && c->mapperId()==99u && !c->usesVsZapper();
    }
    static std::unique_ptr<VsDualMachine> create(std::shared_ptr<Cartridge> a,std::shared_ptr<Cartridge> b) {
        if (!validCart(a)||!validCart(b)||a==b) return {};
        auto m=std::unique_ptr<VsDualMachine>(new VsDualMachine);
        m->nodes[0].bus.insertCartridge(a); m->nodes[1].bus.insertCartridge(b);
        if (!m->nodes[0].bus.attachVsDualLink(m->link,VsDualLink::Side::Primary)||
            !m->nodes[1].bus.attachVsDualLink(m->link,VsDualLink::Side::Secondary)) return {};
        m->reset(true); return m;
    }
public:
    VsDualMachine(const VsDualMachine&)=delete;
    VsDualMachine& operator=(const VsDualMachine&)=delete;
    // Accept exact verified pair identities in either file order; roles are
    // resolved automatically from the full original SHA-256. No filename guesses.
    static std::unique_ptr<VsDualMachine> openVerifiedPair(const std::string& a,const std::string& b) {
        auto ca=std::shared_ptr<Cartridge>(new Cartridge(a,a,true));
        auto cb=std::shared_ptr<Cartridge>(new Cartridge(b,b,true));
        if (!validCart(ca)||!validCart(cb)) return {};
        bool reversed=vs_dual_profiles::match(cb->vsImageSha256(),ca->vsImageSha256())!=nullptr;
        if (reversed) std::swap(ca,cb);
        if (!vs_dual_profiles::match(ca->vsImageSha256(),cb->vsImageSha256())) return {};
        auto m=create(std::move(ca),std::move(cb));
        if(m) { m->sourcePaths={reversed?b:a,reversed?a:b}; m->verified=true; }
        return m;
    }
    // Explicit NES 2.0 metadata supplies board type, layout and PPU. Legacy
    // split images still require the exact verified pair table above.
    static std::unique_ptr<VsDualMachine> openCombinedImage(const uint8_t* bytes,size_t size) {
        vs_dual_image::Split split;
        if(!vs_dual_image::split(bytes,size,split))return {};
        std::array<std::shared_ptr<Cartridge>,2> carts;
        std::vector<uint8_t> identity(bytes,bytes+size);
        identity.push_back(0);
        for(unsigned side=0;side<2;++side){
            auto& c=carts[side];c=std::shared_ptr<Cartridge>(new Cartridge("vs-combined", "vs-combined", false, &split.sides[side],split.absentPrgMask[side],split.raid&&side==1,split.raid&&side==0));
            if(!validCart(c))return {};
            // Identity binds the entire source image and ordered cabinet role,
            // not just the normalized slice (which could alias sparse padding).
            identity.back()=uint8_t(side);c->vsSha256=ciphernes_image::sha256(identity.data(),identity.size());
        }
        auto m=create(std::move(carts[0]),std::move(carts[1]));
        if(m)m->combinedSource=std::make_shared<const std::vector<uint8_t>>(bytes,bytes+size);
        return m;
    }
    static std::unique_ptr<VsDualMachine> openCombinedFile(const std::string& path) {
        std::ifstream in(path,std::ios::binary|std::ios::ate);if(!in)return {};
        auto n=in.tellg();if(n<16||n>static_cast<std::streamoff>(vs_dual_image::maxBytes))return {};
        std::vector<uint8_t> bytes(static_cast<size_t>(n));in.seekg(0);
        if(!in.read(reinterpret_cast<char*>(bytes.data()),n)||in.peek()!=std::char_traits<char>::eof())return {};
        return openCombinedImage(bytes.data(),bytes.size());
    }
    bool isCombined() const {return bool(combinedSource);}
    // Only for synthetic internal regression fixtures. No metadata override.
    static std::unique_ptr<VsDualMachine> openLaboratoryPair(const std::string& a,const std::string& b) {
        auto m=create(std::make_shared<Cartridge>(a),std::make_shared<Cartridge>(b));
        if(m) m->sourcePaths={a,b};
        return m;
    }
    void reset(bool hard) {
        link->resetLines();
        for (auto& n:nodes) {
            if(hard) for (std::size_t i=0;i<n.bus.ram.size();++i)
                n.bus.ram[i]=n.bus.cartridge->defaultsToZeroPowerOnRam()?0:(((i^(i>>3))&1u)?0xff:0);
            n.bus.reset(hard);
        }
        healthy=true;
    }
    bool clock() {
        if (!healthy) return false;
        nodes[0].bus.clock(); nodes[1].bus.clock();
        if(link->clockWatchdog()) { ++watchdogResets; reset(false); return true; }
        // Stop instead of allowing a single-side frame drift to masquerade
        // as a synchronized cabinet. Both recognized RGB PPUs have full frames.
        const auto& a=nodes[0].bus; const auto& b=nodes[1].bus;
        healthy=a.systemClockCounter==b.systemClockCounter &&
            a.ppu.currentScanline()==b.ppu.currentScanline() && a.ppu.currentCycle()==b.ppu.currentCycle() &&
            a.ppu.frame_complete==b.ppu.frame_complete;
        return healthy;
    }
    uint64_t runFrame() {
        if (!healthy) return 0;
        for(auto& n:nodes) n.bus.ppu.frame_complete=false;
        for(uint64_t i=1;i<=2*89342u;++i) {
            if(!clock()) return 0;
            if(nodes[0].bus.ppu.frame_complete) return i;
        }
        healthy=false; return 0;
    }
    // A separate paired format; never pass it to the public NES state API.
    // Capture only at host frame boundaries. Host DIP/counter files are not
    // rolled back by a state load; live cabinet inputs are reapplied by host.
    std::vector<uint8_t> savePairedState() const {
        using namespace ciphernes_state;
        if(!healthy || !nodes[0].bus.ppu.frame_complete || !nodes[1].bus.ppu.frame_complete) return {};
        std::vector<uint8_t> out;
        write_u32(out,0x31534456u); // VDS1
        write_u32(out,23u); // fixed nested single-bus payload version
        for(auto& n:nodes) write_string(out,n.bus.cartridge->vsImageSha256());
        auto ls=link->state();write_bytes(out,ls.ram.data(),ls.ram.size());
        for(bool x:ls.out1)write_bool(out,x);for(bool x:ls.coin)write_bool(out,x);
        write_u32(out,ls.age);write_u64(out,watchdogResets);
        for(auto& n:nodes){
            const auto& b=n.bus;std::vector<uint8_t> blob;b.saveState(blob);write_vec(out,blob);
            // Additional bus latches omitted by legacy single-console format.
            write_u8(out,b.cpuOpenBus);write_u8(out,b.cpuInternalBus);write_u16(out,b.cpuAddressBus);
            write_bool(out,b.controllerStrobed);write_bool(out,b.lastControllerRead);write_u8(out,b.lastControllerReadIndex);
            write_u8(out,b.ppuCtrlNmiDelay);write_u8(out,b.ppuCtrlNmiWritesThisCpuClock);
            write_bool(out,b.dmaAligned);write_bool(out,b.dmaFirstCycle);write_bool(out,b.dmcDmaTransfer);
            write_bool(out,b.dmcDmaHalt);write_bool(out,b.dmcDmaAbort);write_u8(out,b.dmcDmaCooldown);write_u16(out,b.dmaPreviousReadAddress);
            write_bytes(out,b.ppu.frame.data(),sizeof(b.ppu.frame));
        }
        auto digest=ciphernes_image::sha256(out.data(),out.size());write_bytes(out,digest.data(),digest.size());return out;
    }
    // Transactional restoration: stage both buses and motherboard in a new
    // instance. Caller replaces the old instance only if every check passes.
    std::unique_ptr<VsDualMachine> restorePairedState(const std::vector<uint8_t>& in) const {
        using namespace ciphernes_state;
        if(in.size()<72 || in.size()>2*1024*1024) return {};
        const auto* p=in.data();const auto* end=p+in.size()-64;
        if(ciphernes_image::sha256(p,size_t(end-p))!=std::string(reinterpret_cast<const char*>(end),64))return {};
        uint32_t magic=0,ver=0;if(!read_u32(p,end,magic)||magic!=0x31534456u||!read_u32(p,end,ver)||ver!=23u)return {};
        for(auto& n:nodes){std::string id;if(!read_string(p,end,id)||id.size()!=64||id!=n.bus.cartridge->vsImageSha256())return {};}
        VsDualLink::State ls{};uint64_t resets=0;
        if(!read_bytes(p,end,ls.ram.data(),ls.ram.size()))return {};
        for(auto& x:ls.out1)if(!read_bool(p,end,x))return {};
        for(auto& x:ls.coin)if(!read_bool(p,end,x))return {};
        if(!read_u32(p,end,ls.age)||!read_u64(p,end,resets))return {};
        auto m=combinedSource?openCombinedImage(combinedSource->data(),combinedSource->size()):
            (verified?openVerifiedPair(sourcePaths[0],sourcePaths[1]):openLaboratoryPair(sourcePaths[0],sourcePaths[1]));
        if(!m||!m->link->restoreState(ls))return {};
        m->watchdogResets=resets;
        for(unsigned i=0;i<2;++i){
            auto& b=m->nodes[i].bus;const auto& old=nodes[i].bus;
            if(b.cartridge->vsImageSha256()!=old.cartridge->vsImageSha256())return {};
            std::vector<uint8_t> blob;if(!read_vec(p,end,blob)||blob.empty()||blob.size()>512*1024)return {};
            // Single-bus loader deliberately rejects attached shared boards.
            b.detachVsDualLink();const uint8_t* q=blob.data();const uint8_t* e=q+blob.size();
            if(!b.loadState(q,e,ver)||q!=e||!b.cartridge->imageValid()||!b.patches.empty()||
                !b.attachVsDualLink(m->link,static_cast<VsDualLink::Side>(i)))return {};
            if(!read_u8(p,end,b.cpuOpenBus)||!read_u8(p,end,b.cpuInternalBus)||!read_u16(p,end,b.cpuAddressBus)||
               !read_bool(p,end,b.controllerStrobed)||!read_bool(p,end,b.lastControllerRead)||!read_u8(p,end,b.lastControllerReadIndex)||b.lastControllerReadIndex>1||
               !read_u8(p,end,b.ppuCtrlNmiDelay)||!read_u8(p,end,b.ppuCtrlNmiWritesThisCpuClock)||
               !read_bool(p,end,b.dmaAligned)||!read_bool(p,end,b.dmaFirstCycle)||!read_bool(p,end,b.dmcDmaTransfer)||
               !read_bool(p,end,b.dmcDmaHalt)||!read_bool(p,end,b.dmcDmaAbort)||!read_u8(p,end,b.dmcDmaCooldown)||!read_u16(p,end,b.dmaPreviousReadAddress)||
               !read_bytes(p,end,b.ppu.frame.data(),sizeof(b.ppu.frame)))return {};
            b.vsDipSwitches=old.vsDipSwitches;b.vsCoinContacts=0;b.vsServiceContact=false;
        }
        auto& a=m->nodes[0].bus;auto& b=m->nodes[1].bus;
        if(p!=end||!a.ppu.frame_complete||!b.ppu.frame_complete||a.systemClockCounter!=b.systemClockCounter||
            a.ppu.currentScanline()!=b.ppu.currentScanline()||a.ppu.currentCycle()!=b.ppu.currentCycle())return {};
        return m;
    }
    bool setController(unsigned side,unsigned port,uint8_t buttons) {
        if(side>=2||port>=2) return false;
        nodes[side].bus.controller[port]=buttons; return true;
    }
    bool setCabinet(unsigned side,uint8_t dips,unsigned coins,bool service) {
        if(side>=2||coins>3) return false;
        auto& b=nodes[side].bus; b.vsDipSwitches=dips; b.vsCoinContacts=uint8_t(coins); b.vsServiceContact=service; return true;
    }
    void setAudioRate(double rate) { for(auto& n:nodes) n.bus.apu.setSampleRate(rate); }
    uint64_t watchdogResetCount() const { return watchdogResets; }
    const VsDualLink& motherboard() const { return *link; }
    const VsDualLink::Ram& persistentRam() const { return link->persistentRam(); }
    void restorePersistentRam(const VsDualLink::Ram& ram) { link->restorePersistentRam(ram); }
    int takeAudio(unsigned side,int16_t* out,int cap) {
        return side<2 && out && cap>0 ? nodes[side].bus.apu.copyAndClearSamplesI16(out,cap):0;
    }
    const Bus& bus(unsigned side) const { return nodes.at(side).bus; }
    const CPU6502& cpu(unsigned side) const { return nodes.at(side).cpu; }
    const uint32_t* framebuffer(unsigned side) const { return side<2?nodes[side].bus.ppu.getFrame().data():nullptr; }
};
