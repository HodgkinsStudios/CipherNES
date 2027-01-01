#include "demoboy_board.h"
#include "diagnostic_trace.h"
#include "cartridge.h"
#include "compatibility_profiles.h"
#include "Mappers/Mapper005.h"
#include "vs_dual_profiles.h"
#include "Mappers/LegacyPayloadProfiles.h"
#include "Mappers/LegacyEmbeddedProfiles.h"
#include "Mappers/Bung561Archives.h"
#include "Mappers/LegacyBankRotation.h"
#include "Mappers/Mapper561.h"
#include "Mappers/MapperDxROM.h"
#include "Mappers/MapperExtraLatches.h"
#include "Mappers/Mapper029.h"
#include "Mappers/Mapper547.h"
#include "Mappers/Mapper400.h"
#include "Mappers/Mapper186.h"
#include "Mappers/MapperUnrom512.h"
#include "Mappers/MapperRainbow512.h"
#include "Mappers/MapperVt02.h"
#include "Mappers/Mapper8025.h"
#include "Mappers/MapperNewDiscrete.h"
#include "Mappers/MapperHP260.h"
#include "Mappers/MapperEducation178.h"
#include "Mappers/MapperArchivalMulticarts.h"
#include "Mappers/MapperSomari116.h"
#include "Mappers/MapperOuter134.h"
#include "Mappers/MapperA9461_219.h"
#include "Mappers/MapperLegacy27_175.h"
#include "Mappers/MapperPic355.h"
#include "Mappers/MapperEvent2_555.h"
#include "Mappers/MapperUnifDiscrete.h"
#include "Mappers/MapperUnifMmc3.h"
#include "Mappers/MapperNt639.h"
#include "Mappers/Mapper8237A.h"
#include "Mappers/MapperRugby528.h"
#include "Mappers/MapperTetris283.h"
#include "Mappers/MapperEdu329.h"
#include "Mappers/MapperGn366.h"
#include "Mappers/MapperPegasus104.h"
#include "Mappers/MapperParty369.h"
#include "Mappers/MapperCoolboy268.h"
#include "Mappers/MapperTec126.h"
#include "vs_ppu.h"

#include "state_io.h"

#include <fstream>
#include <sstream>
#include <array>
#include <iostream>
#include <string>
#include <memory>
#include <cstring>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include "platform_compat.h"

#include "Mappers/Mapper.h"
#include "Mappers/Mappers.h"
#include "Mappers/Mapper164.h"
#include "Mappers/Mapper163.h"
#include "Mappers/MapperWaixing162.h"
#include "Mappers/MapperKaiserFds.h"
#include "Mappers/MapperLegacy100.h"
#include "Mappers/LegacyMmc3ConversionProfiles.h"
#include "Mappers/LegacyMapper34ConversionProfiles.h"
#include "Mappers/Mmc5BoardDatabase.h"
#include "Mappers/Cnrom185BoardDatabase.h"
#include "Mappers/LegacyBandaiBoards.h"
#include "Mappers/LegacyNamcoBoards.h"
#include "Mappers/LegacyVrcBoards.h"
#include "Mappers/LegacyMmc1Boards.h"
#include "Mappers/LegacyFixedMirroring.h"
#include "Mappers/LegacyMapperIdentity.h"
#include "Mappers/LegacyHeaderRepair.h"
#include "Mappers/LegacyFfeProfiles.h"
#include "Mappers/LegacyMmc3IrqProfiles.h"
#include "Mappers/LegacyGxromProfiles.h"
#include "power_on_ram_profiles.h"
#include "Mappers/BnromBoardDatabase.h"

namespace {
#pragma pack(push, 1)
struct INesHeader {
    char name[4];       // 'NES<EOF>'
    uint8_t prgChunks;  // 16KB units
    uint8_t chrChunks;  // 8KB units
    uint8_t flags6;
    uint8_t flags7;
    uint8_t prgRamSize;
    uint8_t flags9;
    uint8_t flags10;
    uint8_t padding[5];
};
#pragma pack(pop)

static bool isINesMagic(const INesHeader& h) {
    return h.name[0] == 'N' && h.name[1] == 'E' && h.name[2] == 'S' && uint8_t(h.name[3]) == 0x1A;
}

static uint32_t crc32Bytes(const uint8_t* data, size_t size) {
    uint32_t crc = 0xFFFFFFFFu;
    for (size_t i = 0; i < size; ++i) {
        crc ^= data[i];
        for (int bit = 0; bit < 8; ++bit)
            crc = (crc >> 1) ^ (0xEDB88320u & uint32_t(0u - (crc & 1u)));
    }
    return crc ^ 0xFFFFFFFFu;
}

// Rebuild only the CHUNK METADATA view of an exact owner-provided archive,
// from independently verified whole-body/chip equivalence to a supplied UNIF.
// Each byte of PRG/CHR is copied once, in order, from the original. No ROM
// bytes are embedded, patched, omitted, or read from an external source.
static bool archivalUnifView(const std::vector<uint8_t>& original,
                             const ciphernes_compat::UnifRecipe& r,
                             std::vector<uint8_t>& out) {
    if (original.size()<16u || !r.board || !r.prg[0]) return false;
    uint64_t total=16u;
    for (unsigned i=0;i<16;++i) total+=uint64_t(r.prg[i])+r.chr[i];
    if(total!=original.size()) return false;
    // A chip-order view is valid only for a complete single logical CHR chunk.
    // Other archival recipes continue to copy the stored order unchanged.
    if (r.chrOrder.count) {
        if (!r.chr[0]) return false;
        for (unsigned i=1;i<16;++i) if (r.chr[i]) return false;
    }
    out.assign(32u,0);out[0]='U';out[1]='N';out[2]='I';out[3]='F';out[4]=7;
    auto chunk=[&](const char (&id)[5],const uint8_t* p,uint32_t n){
        out.insert(out.end(),id,id+4);
        for(unsigned j=0;j<4;++j)out.push_back(uint8_t(n>>(8u*j)));
        if(n)out.insert(out.end(),p,p+n);
    };
    const size_t boardLen=std::strlen(r.board)+1u;
    if(boardLen>64u)return false;
    chunk("MAPR",reinterpret_cast<const uint8_t*>(r.board),uint32_t(boardLen));
    if(r.mirroring!=0xffu)chunk("MIRR",&r.mirroring,1);
    if(r.tv!=0xffu)chunk("TVCI",&r.tv,1);
    if(r.battery)chunk("BATR",nullptr,0);
    size_t at=16;
    for(unsigned kind=0;kind<2;++kind){
        for(unsigned i=0;i<16;++i){
            const uint32_t n=kind?r.chr[i]:r.prg[i];
            if(!n)continue;
            char id[5]={kind?'C':'P',kind?'H':'R',kind?'R':'G',
                        "0123456789ABCDEF"[i],0};
            if (kind && r.chrOrder.count) {
                std::vector<uint8_t> reordered;
                if (!ciphernes_archive::copyChipOrder(original.data()+at,n,r.chrOrder,reordered)) return false;
                chunk(id,reordered.data(),n);
            } else chunk(id,original.data()+at,n);
            at+=n;
        }
    }
    return at==original.size();
}

// Parse the documented UNIF chunk stream and normalize supported PCB layouts
// to NES 2.0 in memory. The original file and save identity remain untouched.
// Unsupported wiring is rejected rather than guessed from filename or game.
static bool normalizeUnif(const std::vector<uint8_t>& in, std::vector<uint8_t>& out,
                          std::string& error,bool vtExplicit=false) {
    auto fail = [&](const char* text) { error = text; return false; };
    if (in.size() < 32u) return fail("truncated header");
    auto le32 = [](const uint8_t* p) { return uint32_t(p[0]) | (uint32_t(p[1]) << 8) |
        (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24); };
    std::array<std::vector<uint8_t>,16> prg, chr;
    std::array<uint32_t,16> prgCrc{}, chrCrc{};
    std::array<bool,16> hasPrgCrc{}, hasChrCrc{}, hasPrg{}, hasChr{};
    std::string board;
    int mirroring = -1;
    bool battery = false, hasBoard = false, repairDinf=false;
    for (size_t offset = 32; offset < in.size();) {
        if (in.size()-offset < 8) return fail("truncated chunk header");
        const uint8_t* id = in.data()+offset;
        uint32_t size = le32(id+4);
        offset += 8;
        // Some archived dumper files omitted the NAME trailing NUL from
        // its length and accidentally wrote a zero DINF length. The UNIF
        // spec fixes DINF at 204 bytes. Accept only the complete documented
        // HM5511 framing, not a search for tags inside executable bytes.
        if (board=="BMC-70IN1" && !std::memcmp(id,"NAME",4) && size==16u &&
            in.size()-offset==16u+1u+8u+204u+8u+131072u+8u+65536u+9u) {
            const auto* n=in.data()+offset+16u;
            const auto* a=n+1+8+204;const auto* c=a+8+131072;const auto* m=c+8+65536;
            if (!n[0] && !std::memcmp(n+1,"DINF",4) && !le32(n+5) &&
                !std::memcmp(a,"PRG0",4) && le32(a+4)==131072u &&
                !std::memcmp(c,"CHR0",4) && le32(c+4)==65536u &&
                !std::memcmp(m,"MIRR",4) && le32(m+4)==1u && m[8]==5u) {
                ++size;repairDinf=true;
            }
        } else if (repairDinf && !std::memcmp(id,"DINF",4) && !size) {
            size=204u;repairDinf=false;
        }
        if (size > in.size()-offset) return fail("truncated chunk data");
        const uint8_t* data = in.data()+offset;
        if (!std::memcmp(id,"MAPR",4)) {
            if (hasBoard || !size) return fail("duplicate or empty board name");
            hasBoard = true;
            const uint8_t* end = std::find(data,data+size,uint8_t(0));
            board.assign(reinterpret_cast<const char*>(data),reinterpret_cast<const char*>(end));
            for (char& c:board) c=char(std::toupper(static_cast<unsigned char>(c)));
        } else if (!std::memcmp(id,"MIRR",4)) {
            if (size != 1 || mirroring != -1 || data[0] > 5) return fail("invalid mirroring chunk");
            mirroring = data[0];
        } else if (!std::memcmp(id,"BATR",4)) {
            battery = true;
        } else {
            int n = id[3]>='0' && id[3]<='9' ? id[3]-'0' :
                    id[3]>='A' && id[3]<='F' ? id[3]-'A'+10 : -1;
            if (n >= 0) {
                bool p = !std::memcmp(id,"PRG",3), c = !std::memcmp(id,"CHR",3);
                bool pc = !std::memcmp(id,"PCK",3), cc = !std::memcmp(id,"CCK",3);
                if (p || c) {
                    auto& seen = p?hasPrg:hasChr; auto& parts = p?prg:chr;
                    if (seen[n] || !size) return fail("duplicate or empty ROM chunk");
                    seen[n] = true; parts[n].assign(data,data+size);
                } else if (pc || cc) {
                    auto& seen=pc?hasPrgCrc:hasChrCrc; auto& checks=pc?prgCrc:chrCrc;
                    if (seen[n] || size!=4) return fail("invalid checksum chunk");
                    seen[n]=true; checks[n]=le32(data);
                }
            }
        }
        offset += size;
    }
    if (!hasBoard || !hasPrg[0]) return fail("missing MAPR or PRG0");
    // Only board types with a corresponding implemented mapper are listed.
    // TLROM has no WRAM; the remaining boards are ROM-based discrete/ASIC carts.
    uint16_t mapper;
    const bool fk23c=board=="BMC-FK23C", fk23ca=board=="BMC-FK23CA";
    const bool enhanced8025=fk23c||fk23ca;
    const bool nrom128 = board=="NES-NROM-128" || board=="HVC-NROM-128" || board=="NROM-128";
    const bool nrom256 = board=="NES-NROM-256" || board=="HVC-NROM-256" || board=="NROM-256";
    if (vtExplicit && (board=="UNL-ONEBUS"||board=="BMC-ONEBUS"||board=="UNL-DANCE")) mapper=256;
    else if (nrom128 || nrom256) mapper=0;
    else if (board=="NES-TLROM" || board=="HVC-TLROM" || board=="TLROM") mapper=4;
    else if (board=="UNL-SA-72008" || board=="SA-72008") mapper=133;
    else if (board=="BMC-NOVELDIAMOND9999999IN1" || board=="NOVELDIAMOND9999999IN1") mapper=201;
    else if (board=="BTL-MARIO1-MALEE2" || board=="MARIO1-MALEE2") mapper=55;
    else if (board=="BMC-SUPERVISION16IN1" || board=="SUPERVISION16IN1") mapper=53;
    else if (board=="UNL-8237" || board=="8237") mapper=215;
    else if (board=="UNL-SACHEN-8259A" || board=="SACHEN-8259A") mapper=141;
    else if (board=="BMC-WS" || board=="WS") mapper=332;
    else if (board=="BMC-SUPER24IN1SC03" || board=="SUPER24IN1SC03") mapper=176;
    else if (board=="UNL-SACHEN-74LS374N" || board=="SACHEN-74LS374N") mapper=150;
    else if (board=="UNL-LH32" || board=="LH32") mapper=125;
    else if (board=="UNL-KS7057" || board=="KS7057") mapper=302;
    else if (board=="KS7031" || board=="UNL-KS7031") mapper=305;
    else if (board=="UNL-KS7016" || board=="KS7016") mapper=306;
    // Board names explicitly documented in the UNIF/NES2 mapping register.
    // Existing corresponding board implementations retain their original wiring.
    else if (enhanced8025) mapper=176;
    else if (board=="BMC-N625092") mapper=221;
    else if (board=="UNL-TEK90") mapper=90;
    else if (board=="BMC-HPXX" || board=="BMC-HP2018-A") mapper=260;
    else if (board=="BMC-810544-C-A1") mapper=261;
    else if (board=="BMC-T-262") mapper=265;
    else if (board=="BMC-A65AS" || board=="BMC-GF-401CD") mapper=285;
    else if (board=="BMC-BS-5") {mapper=286;mirroring=1;}
    else if (board=="BMC-70IN1" || board=="BMC-70IN1B") mapper=236;
    else if (board=="BMC-60311C") mapper=289;
    else if (board=="BMC-NTD-03") mapper=290;
    else if (board=="BMC-11160") mapper=299;
    else if (board=="BMC-190IN1") mapper=300;
    else if (board=="BMC-8157") mapper=242; // current hardware registry: former mapper 301 assignment redirects to 242
    else if (board=="BMC-F-15") mapper=259;
    else if (board=="BMC-411120-C") mapper=287;
    else if (board=="BMC-830118C") mapper=348;
    else if (board=="UNL-8237A") mapper=215;
    else if (board=="UNL-EDU2000") mapper=329;
    else if (board=="UNL-831128C") mapper=528;
    else if (board=="BMC-GS-2004"||board=="BMC-GS-2013") {mapper=283;mirroring=1;}
    else if (board=="BMC-64IN1NOREPEAT") mapper=314;
    else if (board=="BMC-HP898F") mapper=319;
    else if (board=="BMC-12-IN-1") mapper=331;
    else if (board=="BMC-D1038" || board=="BMC-T3H53") mapper=59;
    else if (board=="BMC-SUPERHIK8IN1") mapper=45;
    else if (board=="BMC-GHOSTBUSTERS63IN1") mapper=226;
    else if (board=="BMC-42IN1RESETSWITCH") mapper=233;
    else { error="unsupported board " + board; return false; }
    // Known KS7031 UNIF files can advertise a battery despite no retained RAM.
    if (battery && mapper!=305 && mapper!=528 && mapper!=329 && !enhanced8025) return fail("battery RAM unsupported for this board mapping");
    if (MapperKaiserFds::supported(mapper) && mapper!=302) mirroring=1;
    if (mirroring==2 || mirroring==3) return fail("fixed one-screen board unsupported");
    if (mirroring==5 && mapper!=256 && mapper!=329 && mapper!=528 && mapper!=236 && mapper!=289 && mapper!=290 && mapper!=299 && mapper!=300 && mapper!=242 && mapper!=259 && mapper!=287 && mapper!=348 && mapper!=314 && mapper!=319 && mapper!=331 && mapper!=90 && mapper!=260 && mapper!=261 && mapper!=265 && mapper!=285 && mapper!=286 && mapper!=221 && mapper!=59 && mapper!=45 && mapper!=226 && mapper!=233 && mapper!=4 && mapper!=150 && mapper!=141 && mapper!=53 && mapper!=215 && mapper!=332 && mapper!=176 && mapper!=302) return fail("mapper-controlled mirroring unsupported for this board");
    std::vector<uint8_t> pbytes,cbytes;
    for (unsigned i=0;i<16;++i) {
        if ((hasPrgCrc[i] && (!hasPrg[i] || crc32Bytes(prg[i].data(),prg[i].size())!=prgCrc[i])) ||
            (hasChrCrc[i] && (!hasChr[i] || crc32Bytes(chr[i].data(),chr[i].size())!=chrCrc[i])))
            return fail("ROM chunk CRC mismatch");
        pbytes.insert(pbytes.end(),prg[i].begin(),prg[i].end());
        cbytes.insert(cbytes.end(),chr[i].begin(),chr[i].end());
    }
    // Exact archival NROM-128 container lacks MIRR; its independently
    // supplied .NES sibling has identical whole PRG/CHR and explicit H.
    // Both hashes and exact geometry must match; no filename inference.
    if (nrom128 && mirroring==-1 &&
        ciphernes_image::sha256(in.data(),in.size())=="347b58cbb88f1c0764053a53f6c08c518212cd256d0bc74d8989254dadb5823b") {
        std::vector<uint8_t> payload=pbytes;payload.insert(payload.end(),cbytes.begin(),cbytes.end());
        if (ciphernes_image::sha256(payload.data(),payload.size())=="eca41e414e9eb209793d84982b2f48318ff35d1c6bdbe5ee78b2998152fec149") mirroring=0;
    }
    // GS-2004 contains a separate 8 KiB ROM at $6000. Represent the
    // physical chip in whole 16 KiB backend storage without changing
    // the original archive or exposing a nonexistent address window.
    if (mapper==283) {
        if (prg[0].size()!=262144u || !cbytes.empty() ||
            prg[1].size()!=(board=="BMC-GS-2004"?8192u:65536u) ||
            pbytes.size()!=prg[0].size()+prg[1].size()) return fail("unsupported GS-2004/2013 chip layout");
        if (prg[1].size()==8192u) pbytes.insert(pbytes.end(),prg[1].begin(),prg[1].end());
    }
    // Standard NROM has one PRG and one CHR chip, no PRG RAM, and fixed H/V
    // nametable wiring. Require explicit wiring rather than invent a default.
    if (mapper==0 && (pbytes.size()!=(nrom128?0x4000u:0x8000u) ||
        prg[0].size()!=pbytes.size() || cbytes.size()!=0x2000u ||
        chr[0].size()!=cbytes.size() || (mirroring!=0 && mirroring!=1)))
        return fail("unsupported NROM chip geometry or mirroring");
    // Supervision uses 2 MiB game ROM and a 32 KiB menu EPROM at the end
    // of this UNIF layout. Mapper053 already supports the menu-last layout.
    if (mapper==53 && (pbytes.size()!=0x208000u || !cbytes.empty() ||
        prg[0].size()!=0x80000u || prg[1].size()!=0x80000u ||
        prg[2].size()!=0x80000u || prg[3].size()!=0x80000u || prg[4].size()!=0x8000u))
        return fail("unsupported Supervision chip layout");
    // Mapper 55 uses a 32 KiB main ROM and a separate 2 KiB ROM. The
    // iNES representation repeats the small chip into a 16 KiB bank.
    if (mapper==55) {
        if (prg[0].size()!=0x8000u || prg[1].size()!=0x800u ||
            pbytes.size()!=0x8800u || cbytes.size()!=0x2000u)
            return fail("unsupported Malee chip layout");
        for (unsigned i=1;i<8;++i) pbytes.insert(pbytes.end(),prg[1].begin(),prg[1].end());
    }
    if (mapper==256u && (!cbytes.empty() || pbytes.size()!=prg[0].size() || !MapperVt02::geometry(uint16_t(pbytes.size()/16384u),0)))return fail("unsupported OneBus shared-ROM chip geometry");
    if (pbytes.empty() || pbytes.size()%16384u || (cbytes.empty() && !enhanced8025 && mapper!=256 && mapper!=329 && mapper!=283 && mapper!=236 && mapper!=289 && mapper!=242 && mapper!=260 && mapper!=265 && mapper!=285 && mapper!=221 && mapper!=53 && mapper!=226 && mapper!=233 && !MapperKaiserFds::supported(mapper)) || cbytes.size()%8192u ||
        pbytes.size()/16384u>=0xF00 || cbytes.size()/8192u>=0xF00)
        return fail("unsupported ROM geometry");
    // Legacy Super24 UNIF dumps store each physical 512 KiB chip separately.
    // Preserve chip boundaries and reject other layouts until verified.
    if (mapper==176 && !enhanced8025) {
        if (pbytes.size()!=5u*0x80000u || cbytes.size()!=4u*0x80000u)
            return fail("unsupported Super24 chip geometry");
        for (unsigned i=0;i<16;++i) {
            if (prg[i].size()!=(i<5 ? 0x80000u : 0u) || chr[i].size()!=(i<4 ? 0x80000u : 0u))
                return fail("unsupported Super24 chip ordering");
        }
    }
    if (mapper==332 && (pbytes.size()!=128u*1024u || cbytes.size()!=64u*1024u))
        return fail("unsupported WS board geometry");
    if (mapper==150 && (pbytes.size()>128u*1024u || cbytes.size()>64u*1024u))
        return fail("Sachen board ROM exceeds physical capacity");
    if (MapperKaiserFds::supported(mapper) && (!MapperKaiserFds::geometry(mapper,pbytes.size()/16384u) || !cbytes.empty()))
        return fail("unsupported FDS conversion ROM geometry");
    const size_t p=pbytes.size()/16384u, c=cbytes.size()/8192u;
    out.assign(16,0); out[0]='N';out[1]='E';out[2]='S';out[3]=0x1A;
    out[4]=uint8_t(p);out[5]=uint8_t(c);
    out[6]=uint8_t((mapper&15u)<<4) | (mirroring==1?1u:mirroring==4?8u:0u);
    out[7]=uint8_t(mapper&0xF0u)|8u;out[8]=uint8_t(mapper>>8);
    out[9]=uint8_t((p>>8)|((c>>8)<<4));
    if (enhanced8025) {
        // Historic UNIF FK23CA names also occur on extended-address
        // FS005-like hardware; its physical PRG/CHR population distinguishes
        // the common <=1 MiB FK23C and >2 MiB extended-address board.
        // This is board metadata/geometry, not filename or execution-based.
        // Historic UNIF FK23C files use the original six-bit 8025
        // layout for most physical ROM sizes; the 1MiB+1MiB layout
        // selects the eight-bit FK23C decode. Extended-address FK23CA
        // ROM populations identify FS005-like routing in legacy dumps.
        const bool wideFs=(fk23ca && p>=128u)||p>=256u;
        const uint8_t sub=wideFs?2u:(fk23ca||p<=16u||(p==64u&&c==128u)?1u:0u);
        out[8]|=sub<<4;
        if (battery) { out[6]|=2u;out[10]=uint8_t((sub==2u?9u:7u)<<4); }
        else out[10]=sub==2u?9u:7u;
        // The wide-address CHR-RAM-only PCB populates 256 KiB.
        if (sub==2u) out[11]=12u; // extended address CHR-RAM population
        else if(!c || (p==128u&&c==64u)) out[11]=7u;
    }
    if (mapper==55) out[10]=5; // 2 KiB PRG RAM
    if (mapper==125) out[10]=7; // 8 KiB work RAM at $C000
    if (mapper==260) {out[10]=7;if(!c)out[11]=7;}
    if (mapper==287||mapper==348) out[10]=7;
    if (mapper==265||mapper==285||mapper==283) out[11]=7;
    if (mapper==528) {if(battery){out[6]|=2u;out[10]=0x70u;}else out[10]=7u;}
    if (mapper==329) {if(p!=64u || c) return fail("unsupported EDU2000 chip layout");out[10]=battery?0x90u:9u;if(battery)out[6]|=2u;out[11]=7u;}
    if (board=="UNL-8237A") out[8]|=0x10u;
    if (!c && (mapper==236||mapper==289||mapper==242)) out[11]=7;
    // The deprecated BMC-A65AS board label denotes two documented
    // different wiring variants. Identify the exact independently
    // catalogued JY-066 archive, not a filename or a guest-specific hack.
    const bool jy066=board=="BMC-A65AS" && p==32u && c==0u &&
        ciphernes_image::sha256(in.data(),in.size())=="e3128075442361dae26060d5401a53088c713aac2cd8c03d81f9be005d6e70a1";
    if (mapper==285 && (board=="BMC-GF-401CD" || jy066)) out[8]|=0x10u;
    if (mapper==221) out[11]=7; // physically unbanked 8 KiB CHR RAM
    if (mapper==53 || (mapper==176 && !enhanced8025) || ((mapper==226 || mapper==233) && c==0) || MapperKaiserFds::supported(mapper)) out[11]=7; // 8 KiB CHR RAM
    out.insert(out.end(),pbytes.begin(),pbytes.end());out.insert(out.end(),cbytes.begin(),cbytes.end());
    return true;
}

static char pathSep() {
    return '/';
}

static bool ensureDirExists(const std::string& dirName) {
    if (ciphernes_make_dir(dirName)) return true;
    return true; // Best-effort: an existing directory is acceptable.
}

static std::string romStemFromPath(const std::string& romPath) {
    // Strip directories
    size_t slash = romPath.find_last_of("/\\");
    std::string file = (slash == std::string::npos) ? romPath : romPath.substr(slash + 1);

    // Strip extension
    size_t dot = file.find_last_of('.');
    if (dot != std::string::npos) file = file.substr(0, dot);
    if (file.empty()) file = "save";
    return file;
}

static std::string lowerExtension(const std::string& path) {
    const size_t slash = path.find_last_of("/\\");
    const size_t dot = path.find_last_of('.');
    if (dot == std::string::npos || (slash != std::string::npos && dot < slash)) return std::string();
    std::string ext = path.substr(dot);
    for (size_t i=0;i<ext.size();++i) ext[i] = char(std::tolower((unsigned char)ext[i]));
    return ext;
}

static bool readWholeFile(const std::string& path, std::vector<uint8_t>& out) {
    out.clear();
    std::ifstream in(path.c_str(), std::ios::binary);
    if (!in) return false;
    in.seekg(0, std::ios::end);
    const std::streamoff length = in.tellg();
    if (length < 0) return false;
    in.seekg(0, std::ios::beg);
    out.resize(size_t(length));
    if (!out.empty()) in.read(reinterpret_cast<char*>(out.data()), length);
    return bool(in) || out.empty();
}

static std::string executableDirectory() {
    return ciphernes_executable_directory();
}

static bool loadFdsBios(std::vector<uint8_t>& bios, std::string& loadedPath) {
    // Never pull a BIOS from the executable directory; FDS firmware is
    // user-provided and belongs in the application data directory only.
    const std::string biosPath = ciphernes_runtime_directory() + pathSep() +
                                 "bios" + pathSep() + "disksys.rom";
    std::vector<uint8_t> candidate;
    if (readWholeFile(biosPath, candidate) && candidate.size() == 8192u) {
        bios.swap(candidate);
        loadedPath = biosPath;
        return true;
    }
    bios.clear();
    loadedPath.clear();
    return false;
}

static bool isDirectFdsImage(const std::string& path, const std::vector<uint8_t>& bytes, bool& qdFormat) {
    const std::string ext = lowerExtension(path);
    qdFormat = ext == ".qd";
    const bool header = bytes.size() >= 16u && std::memcmp(bytes.data(), "FDS\x1A", 4) == 0;
    if (header) return true;
    if (ext == ".fds") return !bytes.empty() && (bytes.size() % 65500u) == 0;
    if (ext == ".qd") return !bytes.empty() && (bytes.size() % 65536u) == 0;
    return false;
}
}


Cartridge::Cartridge(const std::string& nesFilePath)
    : Cartridge(nesFilePath, nesFilePath) {}

Cartridge::Cartridge(const std::string& nesFilePath, const std::string& saveIdentityPath)
    : Cartridge(nesFilePath, saveIdentityPath, false) {}

Cartridge::Cartridge(const std::string& path, const std::string& identity, MetadataMode mode)
    : Cartridge(path, identity, false, nullptr, 0, false, false, mode) {}
Cartridge::Cartridge(const std::vector<uint8_t>& original, const std::string& identity, MetadataMode mode)
    : Cartridge(identity, identity, false, &original, 0, false, false, mode) {}
Cartridge::Cartridge(const std::vector<uint8_t>& bytes, const std::string& identity, bool isolated)
    : Cartridge(identity,identity,false,&bytes,0,false,false,MetadataMode::Strict,isolated) {}
Cartridge::Cartridge(const std::string& nesFilePath, const std::string& saveIdentityPath, bool pairedMode, const std::vector<uint8_t>* suppliedImage, uint8_t absentPrgMask, bool absentChr, bool raidPrimary, MetadataMode mode, bool isolated) {
    vsD3High = suppliedImage && raidPrimary;
    std::ifstream inputFile;
    if (!suppliedImage) inputFile.open(nesFilePath, std::ios::binary);
    if (!suppliedImage && !inputFile) {
        std::cerr << "Failed to open ROM: " << nesFilePath << "\n";
        valid = false;
        return;
    }

    const std::string identityPath = saveIdentityPath.empty() ? nesFilePath : saveIdentityPath;
    auto initializeFds = [&](const std::vector<uint8_t>& rawDiskImage, bool qdFormat) -> bool {
        if (isolated) return false; // Disk-side persistence is outside the movie contract.
        std::string biosPath;
        if (!loadFdsBios(prgMemory, biosPath)) {
            diagnostic.code = CIPHERNES_ROM_LOAD_MISSING_PREREQUISITE;
            std::cerr << "FDS BIOS not found or invalid. Place an 8192-byte disksys.rom in "
                      << ciphernes_runtime_directory() << pathSep() << "bios" << pathSep()
                      << "disksys.rom\n";
            return false;
        }

        mapper = 20;
        mapperDecoded = true;
        diagnostic.code = CIPHERNES_ROM_LOAD_UNSUPPORTED_BOARD_OR_GEOMETRY;
        prgBankCount = 1;
        chrBankCount = 0;
        mirror = Mirror::VERTICAL;
        batteryBacked = false;
        prgRam.assign(32768u, 0x00);
        chrMemory.assign(8192u, 0x00);
        chrRam.clear();

        ensureDirExists("Saves");
        saveFilePath = std::string("Saves") + pathSep() + romStemFromPath(identityPath) + ".FDS.SAV";
        mapperImpl = std::make_shared<Mapper020>(prgBankCount, chrBankCount, rawDiskImage, saveFilePath, qdFormat);
        if (!mapperImpl || mapperImpl->diskSideCount() == 0) {
            std::cerr << "Invalid or empty FDS disk image: " << nesFilePath << "\n";
            mapperImpl.reset();
            valid = false;
            return false;
        }

        mapperCapabilities = mapperImpl->capabilities();
        mapperUsesCpuClock = mapperImpl->usesCpuClock();
        mapperUsesPpuClock = mapperImpl->usesPpuClock();
        mapperUsesPpuFetchHooks = (mapperCapabilities & MAPPER_CAP_PPU_FETCH_HOOKS) != 0;
        mapperCanAssertIrq = (mapperCapabilities & MAPPER_CAP_IRQ) != 0;
        mapperUsesScanline = (mapperCapabilities & MAPPER_CAP_SCANLINE) != 0;
        mapperUsesPpuAddressBus = (mapperCapabilities & MAPPER_CAP_PPU_ADDRESS_BUS) != 0;
        mapperControlsMirroring = (mapperCapabilities & MAPPER_CAP_MIRRORING) != 0;
        mapperHandlesExternalNametables = false;
        mapperImpl->reset(true);
        mapperImpl->insertDiskSide(0);
        valid = true;
        std::cerr << "Loaded FDS BIOS: " << biosPath << " (" << mapperImpl->diskSideCount() << " side(s))\n";
        return true;
    };

    std::vector<uint8_t> wholeImage;
    const vs_dual_profiles::Pair* pairedProfile=nullptr;
    std::string pairedIdentity;
    if (suppliedImage) wholeImage = *suppliedImage;
    if (suppliedImage || readWholeFile(nesFilePath, wholeImage)) {
#ifdef CIPHERNES_LAB_NTSC_CLOCK
        // Qualify only original ordinary iNES/NES 2.0 home NTSC headers, never
        // a synthetic/assisted metadata view, alternate console or unknown region.
        if(!pairedMode && wholeImage.size()>=16 && std::memcmp(wholeImage.data(),"NES\x1a",4)==0){
            const auto* a=wholeImage.data();const bool nes2=(a[7]&0x0cu)==8u;
            const unsigned m=(a[6]>>4)|(a[7]&0xf0u)|(nes2?(unsigned(a[8]&15u)<<8):0u);
            const unsigned sm=nes2?a[8]>>4:0u;
            const bool cleanLegacy=nes2 || ((a[7]&0x0cu)==0u && a[12]==0 && a[13]==0 && a[14]==0 && a[15]==0);
            const bool ntsc=nes2?((a[12]&3u)==0u):(!(a[9]&1u)&&!(a[10]&3u));
            if(cleanLegacy&&ntsc&&!(a[7]&3u)&&!(a[6]&0x0cu)&&
               ((m==0&&sm==0)||(m==3&&sm<=2))&&(!nes2||(a[15]&63u)<=1u))
                clockProfileOriginalMapper=uint16_t(m);
        }
#endif
        compatibilityId = ciphernes_compat::identify(wholeImage.data(),wholeImage.size());
        if (!pairedMode && wholeImage.size()>=16) {
            if (const auto* selected=ciphernes_compat::alternateHeader(compatibilityId)) {
                metadataOriginal=wholeImage;
                metadataIdentity=identityPath;
                if (mode==MetadataMode::Assisted) {
                    if (ciphernes_compat::isOneBusVt02(compatibilityId) && std::memcmp(wholeImage.data(),"UNIF",4)==0) {
                        // Existing exact UNIF container stays intact and is decoded below.
                    } else if (compatibilityId==ciphernes_compat::OneBusVt02131) {
                        // Entire headerless source payload is cryptographically identical to authorized OneBus donor; add only the known in-memory view metadata.
                        std::vector<uint8_t> view(selected->header,selected->header+16);view.insert(view.end(),wholeImage.begin(),wholeImage.end());wholeImage.swap(view);
                    } else if (const auto* recipe=ciphernes_compat::unifRecipe(compatibilityId)) {
                        std::vector<uint8_t> view;
                        if(!archivalUnifView(wholeImage,*recipe,view)) {valid=false;return;}
                        wholeImage.swap(view);
                    } else {
                    std::copy_n(selected->header,16,wholeImage.begin());
                    // Exact archival layout: the separate 8 KiB PlayChoice instruction
                    // ROM precedes CHR in this supplied image, but ordinary game-side
                    // cartridge images place it after CHR. Reinterpret only the local
                    // working image; metadataOriginal retains every original byte.
                    if (selected->instructionRomBeforeChr) {
                        const size_t firstChr = 16u + size_t(selected->header[4])*16384u;
                        const size_t chrSize = size_t(selected->header[5])*8192u;
                        if (wholeImage.size()!=firstChr+8192u+chrSize) {
                            valid=false; return;
                        }
                        std::rotate(wholeImage.begin()+firstChr,
                                    wholeImage.begin()+firstChr+8192u,
                                    wholeImage.end());
                    }
                    }
                    metadataApplied=true;
                }
            }
        }
        diagnostic.actualBytes = wholeImage.size();
        diagnostic.code = CIPHERNES_ROM_LOAD_INVALID_HEADER;
        if (pairedMode) {
            pairedIdentity=ciphernes_image::sha256(wholeImage.data(),wholeImage.size());
            pairedProfile=vs_dual_profiles::find(pairedIdentity,wholeImage.size());
            if (!pairedProfile) { valid=false; return; }
        }
        zeroPowerOnRamDefault = power_on_ram_profiles::usesZero(wholeImage.data(), wholeImage.size());
        bool qdFormat = false;
        // The in-memory SDK uses an anonymous backing file whose path has
        // no media extension. Use the caller's virtual media filename for
        // format detection only in that case; real filenames and their
        // explicit FDS/QD type keep precedence over save identities.
        const auto diskFilename = lowerExtension(nesFilePath).empty() ? identityPath : nesFilePath;
        if (isDirectFdsImage(diskFilename, wholeImage, qdFormat)) {
            initializeFds(wholeImage, qdFormat);
            return;
        }
    }
    std::istringstream normalized(std::ios::in | std::ios::binary);
    std::istream* input = &inputFile;
    // Exact legacy standalone archive: MAME vstetris verifies the three
    // populated PRG sockets and sole CHR socket. The other stored slots repeat
    // those bytes. Normalize only this full original identity.
    const bool standaloneSparseVs = !pairedMode && !suppliedImage &&
        wholeImage.size()==49168u && wholeImage[4]==2u && wholeImage[5]==2u &&
        wholeImage[6]==0x30u && wholeImage[7]==0x61u &&
        ciphernes_image::sha256(wholeImage.data(),wholeImage.size()) ==
            "7f3c775fde46de44f2fc777a89e01226ac805534fb99566077e554fd6be4a6ae";
    const bool pairedSparseVs = pairedProfile && pairedIdentity==pairedProfile->primary &&
        pairedProfile->layout==vs_dual_profiles::PrimaryLayout::RepeatedSparseSockets;
    if (pairedProfile && pairedIdentity==pairedProfile->primary &&
        pairedProfile->layout==vs_dual_profiles::PrimaryLayout::TrailingEmptyPrg) {
        std::vector<uint8_t> view;
        if (!vs_dual_profiles::trailingEmptyPrgView(wholeImage,view)) {valid=false;return;}
        normalized.str(std::string(reinterpret_cast<const char*>(view.data()),view.size()));
        input=&normalized;
    } else if (standaloneSparseVs || pairedSparseVs) {
        std::vector<uint8_t> view;
        const auto kind=standaloneSparseVs ? vs_dual_profiles::SparseArchiveHeader::StandaloneVsLegacy
                                          : vs_dual_profiles::SparseArchiveHeader::PairedLegacy;
        if (!vs_dual_profiles::repeatedSparseSocketView(wholeImage,view,kind)) { valid=false; return; }
        normalized.str(std::string(reinterpret_cast<const char*>(view.data()),view.size()));
        input=&normalized;
    } else if (suppliedImage || metadataApplied) {
        normalized.str(std::string(reinterpret_cast<const char*>(wholeImage.data()), wholeImage.size()));
        input = &normalized;
    }
    bool fromUnif = false;
    if (wholeImage.size() >= 4 && std::memcmp(wholeImage.data(), "UNIF", 4) == 0) {
        std::vector<uint8_t> image;
        std::string error;
        if (!normalizeUnif(wholeImage, image, error,metadataApplied&&ciphernes_compat::isOneBusVt02(compatibilityId))) {
            diagnostic.code = error.find("unsupported board") == 0 ? CIPHERNES_ROM_LOAD_UNSUPPORTED_BOARD_OR_GEOMETRY : CIPHERNES_ROM_LOAD_INVALID_HEADER;
            std::cerr << "UNIF: " << error << ": " << nesFilePath << "\n";
            valid = false; return;
        }
        // Preserve the stored archival identity even when an explicit optional
        // metadata view was selected; cabinet settings must not follow a normalized header.
        const auto& identityImage = metadataApplied ? metadataOriginal : wholeImage;
        vsSha256 = ciphernes_image::sha256(identityImage.data(), identityImage.size());
        if(metadataApplied&&ciphernes_compat::isOneBusVt02Swapped(compatibilityId)) image[8]=0x21u;
        if(metadataApplied&&ciphernes_compat::isVt03SportsBoard(compatibilityId))image[8]=0x41u;
        wholeImage.swap(image);
        fromUnif = true;
        normalized.str(std::string(reinterpret_cast<const char*>(wholeImage.data()), wholeImage.size()));
        input = &normalized;
    }
    // Exact wrapped-image profiles select intact cartridge bytes, without
    // modifying the source file or changing any program/graphics bytes.
    if (!fromUnif && !pairedMode && (!suppliedImage || isolated)) {
        std::vector<uint8_t> view;
        if (legacy_bank_rotation::normalize(wholeImage.data(),wholeImage.size(),view) ||
            bung561_archives::normalize(wholeImage.data(),wholeImage.size(),view) ||
            legacy_embedded_profiles::normalize(wholeImage.data(),wholeImage.size(),view,&archivalChrLayout)) {
            wholeImage.swap(view);
            normalized.str(std::string(reinterpret_cast<const char*>(wholeImage.data()),wholeImage.size()));
            input = &normalized;
        }
    }
    diagnostic.actualBytes = wholeImage.size();
    std::istream& ifs = *input;
    ifs.clear();
    ifs.seekg(0, std::ios::beg);

    INesHeader header{};
    ifs.read(reinterpret_cast<char*>(&header), sizeof(header));
    if (!ifs) {
        std::cerr << "Not a valid iNES ROM: " << nesFilePath << "\n";
        valid = false;
        return;
    }

    if (pairedMode) {
        if (!pairedProfile || fromUnif) { valid=false; return; }
        // Known 32 KiB stored PRG / 8 or 16 KiB CHR images, no trainer. Normalize only
        // the in-memory header, leaving the original stream and SHA intact.
        // Keep the single-system constructor completely unchanged.
        header.flags6=0x30u;
        header.flags7=0x61u;
    }
    // Known legacy dumper signature overwrites bytes 7-15. Match it exactly
    // rather than discarding legitimate mapper bits or NES 2.0 metadata.
    const uint8_t* rawHeader = reinterpret_cast<const uint8_t*>(&header);
    // CP036: restore only verified legacy header identities before any header
    // decoding or stamp handling. The original stream remains at byte 16.
    // UNIF normalization must not be mistaken for an original legacy image.
    if (!fromUnif) for (const auto& entry : legacy_header_repair::entries) {
        if (!legacy_header_repair::candidate(entry,rawHeader,wholeImage.size())) continue;
        if (legacy_header_repair::match(entry,rawHeader,wholeImage.size(),
                crc32Bytes(wholeImage.data(),wholeImage.size()),
                crc32Bytes(wholeImage.data()+16u,entry.payloadSize))) {
            std::memcpy(&header,entry.canonical,16u);
            break;
        }
    }

    if (!fromUnif && !pairedMode && (!suppliedImage || isolated))
        legacy_payload_profiles::apply(wholeImage.data(),wholeImage.size(),reinterpret_cast<uint8_t*>(&header));

    // Correct only verified full-image FFE metadata; original bytes and trainer remain intact.
    if (!fromUnif && !pairedMode)
        legacy_ffe_profiles::applyHeader(wholeImage.data(),wholeImage.size(),reinterpret_cast<uint8_t*>(&header));

    // A verified exact-image signature repair can be applied above, but
    // arbitrary invalid magic remains rejected before geometry decoding.
    if (!isINesMagic(header)) {
        std::cerr << "Not a valid iNES ROM: " << nesFilePath << "\n";
        valid = false;
        return;
    }

    diagnostic.code = CIPHERNES_ROM_LOAD_UNSUPPORTED_BOARD_OR_GEOMETRY;

    // Some early dump/patch tools overwrite the last six reserved bytes
    // with Ni0330, even when byte 7 accidentally advertises NES 2.0. Other
    // legacy patch tools stamp the full nine-byte reserved region. Check
    // old-format geometry before interpreting either signature as archaic.
    const size_t legacySize = 16u + ((rawHeader[6] & 4u) ? 512u : 0u)
        + size_t(rawHeader[4]) * 16384u + size_t(rawHeader[5]) * 8192u;
    const bool legacyGeometry = rawHeader[4] != 0 &&
        (wholeImage.size() == legacySize || wholeImage.size() == legacySize + 128u);
    const bool archaicStamp = legacyGeometry &&
        (std::memcmp(rawHeader + 10, "Ni0330", 6) == 0 ||
         std::memcmp(rawHeader + 7, "TWO BUMS", 9) == 0 ||
         // NeCo/WIN overwrites all nine mapper/reserved bytes, including
         // the apparent high mapper nibble and PRG-RAM size.
         std::memcmp(rawHeader + 7, " NeCo/WIN", 9) == 0);
    // A legacy patcher stamp occupies all nine mapper/reserved bytes.
    // The observed 127-byte tail is not part of the declared cartridge.
    const bool diskasterStamp = rawHeader[4] != 0 &&
        wholeImage.size() >= legacySize && wholeImage.size() - legacySize <= 128u &&
        std::memcmp(rawHeader + 7, "Diskaster", 9) == 0;
    const bool diskDudeStamp = std::memcmp(rawHeader + 7, "DiskDude!", 9) == 0;
    // Some archival tools zero-filled the remainder of a truncated
    // DiskDude! stamp. A complete legacy payload and an exact nonempty
    // signature prefix followed only by zero bytes are required; ordinary
    // mapper-64..79 iNES and explicit NES2 headers are not such signatures.
    const bool shortDiskDudeStamp = legacyGeometry && [&] {
        constexpr char stamp[] = "DiskDude!";
        size_t matched = 0;
        while (matched < 9u && rawHeader[7u + matched] == uint8_t(stamp[matched]))
            ++matched;
        return matched != 0u && matched < 9u &&
               std::all_of(rawHeader + 7u + matched, rawHeader + 16u,
                           [](uint8_t value) { return value == 0u; });
    }();
    if (diskDudeStamp || shortDiskDudeStamp || diskasterStamp ||
        std::memcmp(rawHeader + 7, "demiforce", 9) == 0 || archaicStamp)
        std::memset(reinterpret_cast<uint8_t*>(&header) + 7, 0, 9);

    // Waixing-F: three identified 640 KiB PRG images were
    // distributed with an incorrect legacy mapper-4 header. Normalize only
    // this exact header and known image checksums; never alter the ROM file.
    // CP021/CP022 evidence: MAME chip SHA-1, Mesen metadata, NES20DB for
    // the second image, and a controlled title-screen comparison.
    // CP024: third variant shares 78/80 PRG banks with both catalogued
    // images; explicit mapper198 trial reproduces title and clean menu.
    // The third exact image has no independent database mapper assignment.
    static constexpr uint8_t legacyWaixingFHeader[16] = {
        'N','E','S',0x1A,0x28,0x00,0x43,0x00,0,0,0,0,0,0,0,0
    };
    if (wholeImage.size() == 16u + 640u * 1024u &&
        std::memcmp(rawHeader, legacyWaixingFHeader, 16) == 0) {
        const uint32_t crc = crc32Bytes(wholeImage.data(), wholeImage.size());
        if (crc == 0x31C302FBu || crc == 0xC9B2CE9Fu || crc == 0xE482F309u) {
            uint8_t* h = reinterpret_cast<uint8_t*>(&header);
            h[6] = 0x62; h[7] = 0xC8; h[10] = 0x76; h[11] = 7;
        }
    }

    // NES 2.0 byte 9 uses either linear 12-bit bank counts or an
    // exponent/multiplier byte count when its nibble is 0xF.
    // Reject unrepresentable sizes instead of silently reading incorrect banks.
    prgBankCount = header.prgChunks;
    chrBankCount = header.chrChunks;
    const bool isNes2 = (header.flags7 & 0x0Cu) == 0x08u;
    // A combined cabinet is not a single cartridge. Never silently run
    // only its primary CPU through the ordinary loader.
    if (isNes2 && (header.flags7 & 3u) == 1u && (header.padding[2] >> 4) >= 5u) {
        diagnostic.code = CIPHERNES_ROM_LOAD_UNSUPPORTED_CONTAINER;
        std::cerr << "Use the Vs. DualSystem loader for combined images\n"; valid=false; return;
    }
    // NROM boards with an 8 KiB program chip do not decode CPU A13/A14.
    // The NES 2.0 exponent is the physical file size; the 16 KiB backend
    // view is filled with a mirror only after the complete payload validates.
    const bool smallNromPrg = isNes2 && !fromUnif && header.prgChunks == (13u<<2)
        && (header.flags9 & 0x0fu)==0x0fu && (header.flags6 & 0xf0u)==0
        && (header.flags7 & 0xf3u)==0 && header.prgRamSize==0;
    if (isNes2) {
        auto decodeNes2Banks = [](uint8_t lsb, uint8_t msb, uint32_t unit,
                                  uint16_t& banks) -> bool {
            if (msb != 0x0Fu) {
                banks = uint16_t((uint16_t(msb) << 8) | lsb);
                return true;
            }
            const uint8_t exponent = uint8_t(lsb >> 2);
            const uint32_t multiplier = uint32_t((lsb & 3u) * 2u + 1u);
            // The mapper memory backend uses whole 16 KiB / 8 KiB banks.
            // Avoid undefined shifts and large/malformed allocations.
            if (exponent >= 32u) return false;
            const uint64_t bytes = (uint64_t(1) << exponent) * multiplier;
            if (bytes % unit != 0u || bytes / unit > 0xFFFFu) return false;
            banks = uint16_t(bytes / unit);
            return true;
        };
        if (smallNromPrg) prgBankCount=1;
        if ((!smallNromPrg && !decodeNes2Banks(header.prgChunks, uint8_t(header.flags9 & 0x0Fu),
                             16384u, prgBankCount)) ||
            !decodeNes2Banks(header.chrChunks, uint8_t(header.flags9 >> 4),
                             8192u, chrBankCount)) {
            std::cerr << "Unsupported NES 2.0 ROM size encoding: " << nesFilePath << "\n";
            valid = false;
            return;
        }
    }

    const bool hasTrainer = (header.flags6 & 0x04) != 0;

    // Mirroring
    // flags6 bit 3: four-screen
    // flags6 bit 0: 0=horizontal, 1=vertical (only if not four-screen)
    if (header.flags6 & 0x08) {
        mirror = Cartridge::Mirror::FOUR_SCREEN;
    } else {
        mirror = (header.flags6 & 0x01) ? Cartridge::Mirror::VERTICAL : Cartridge::Mirror::HORIZONTAL;
    }

    // Detect NES 2.0 header (bits 2-3 of flags7 == 0b10)

// Mapper number:
// iNES 1.0: 8-bit mapper from upper nibble of flags6 + upper nibble of flags7
// NES 2.0: adds upper 4 bits from byte 8 low nibble
uint16_t mapperLo = uint16_t((header.flags7 & 0xF0) | (header.flags6 >> 4));
uint16_t mapperHi = 0;
if (isNes2) {
    mapperHi = uint16_t(header.prgRamSize & 0x0F) << 8; // byte 8 low nibble
}
mapper = mapperLo | mapperHi;
// Legacy iNES mapper 169 was a duplicate assignment of the 168-in-1
// mapper-15 hardware, not a separate electrical board. Restrict the
// historical alias to the documented 1 MiB PRG / writable CHR geometry.
if (!isNes2 && mapper==169u && prgBankCount==64u && !chrBankCount &&
    !hasTrainer && !(header.flags6&2u)) mapper=15u;
mapperDecoded = true;
uint8_t submapperNumber = isNes2 ? uint8_t((header.prgRamSize >> 4) & 0x0F) : 0;
    // Explicit NES 2.0 Mapper 12.1 is the FFE Magic Card 4M, not Huang-1.
    // Its 512 KiB PRG DRAM holds game PRG in the lower half and initial
    // CHR payload in the upper half; the physical CHR RAM is only 32 KiB.
    ffeMagicCard4m = isNes2 && mapper == 12u && submapperNumber == 1u;
    // NES2 latch-format disks with 128 KiB CHR RAM require the Super Magic
    // Card extension: the 1M/2M Magic Card with only 32 KiB CHR lacks it.
    // This exact profile starts in the mapper-6 latch mode, not 17's JMP boot.
    ffeAdvancedLatch = isNes2 && mapper==6u && header.flags10==7 &&
        ((submapperNumber==1 && header.padding[0]==11 && prgBankCount==16u && chrBankCount==0u) ||
         (submapperNumber==5 && header.padding[0]==0 && prgBankCount==2u && chrBankCount==4u)) && (header.flags6&0x0e)==4u && (header.flags7&3u)==0 &&
        header.padding[1]==0 && header.padding[2]==0 && header.padding[3]==0 && header.padding[4]<=1;
    if (ffeMagicCard4m && (prgBankCount < 2u || prgBankCount > 16u || chrBankCount > 32u)) {
        std::cerr << "Unsupported Magic Card 4M payload geometry\n"; valid = false; return;
    }

    // Initial supported Game Doctor disk geometry: PRG-only disk payload,
    // 8 KiB work RAM, 32 KiB CHR RAM; fixed 512-byte OR explicit misc trainer.
    // Reject unknown apertures/auxiliary devices rather than guessing.
    const uint16_t bungPhysical16k = prgBankCount > 16u ? 32u : 16u;
    if (mapper==561u && (!isNes2 || submapperNumber>7 || (hasTrainer && header.padding[3]) ||
        (header.flags6&0x0au) || (header.flags7&3u) || prgBankCount==0 || prgBankCount>32 ||
        chrBankCount!=0 || header.flags10!=7 ||
        (header.padding[0]!=9 && !(header.padding[0]==7 && (submapperNumber==0 || submapperNumber==2))) ||
        header.padding[1]!=0 || header.padding[2]!=0 || header.padding[3]>1 ||
        (header.padding[4]>1 && header.padding[4]!=0x21))) { valid=false; return; }
    // The 4M SMC boot bank registers require at least four 8 KiB pages.
    // NES 2.0 defines only four trainer address submappers for mapper 17.
    if (isNes2 && mapper == 17u && (prgBankCount < 2u || prgBankCount > 32u ||
        chrBankCount > 32u || submapperNumber > 3u)) {
        std::cerr << "Unsupported Super Magic Card payload geometry or submapper\n";
        valid = false; return;
    }
    // Explicit NES2 Magic Card 1M/2M images describe initial disk data,
    // not the size of the physical DRAM chips. Use the smallest documented
    // capacity that can support the declared payload and initial mode.
    // Modes 1-3 can address 256 KiB; other modes use 128 KiB. A short
    // image cannot distinguish actual 1M versus 2M chip population.
    uint16_t ffeLatchPhysicalBanks = 0;
    if (isNes2 && (mapper == 6u || mapper == 8u)) {
        if (prgBankCount == 0u || prgBankCount > 16u || chrBankCount > 4u ||
            (mapper == 6u ? submapperNumber > 7u : submapperNumber != 0u)) {
            std::cerr << "Unsupported Magic Card 1M/2M payload geometry or submapper\n";
            valid = false; return;
        }
        const unsigned mode = mapper == 8u ? 4u : submapperNumber;
        ffeLatchPhysicalBanks = (prgBankCount > 8u || (mode >= 1u && mode <= 3u)) ? 16u : 8u;
    }

    // Legacy VS Platoon images incorrectly declare MMC1 or Sunsoft-4.
    // Only correct the exact catalogued stored images; the arcade board
    // is Sunsoft-3 with RP2C04-0001 and motherboard four-screen VRAM.
    bool legacyVsSunsoft = false;
    if (!isNes2 && !hasTrainer && prgBankCount == 8u && chrBankCount == 16u &&
        wholeImage.size() == 262160u && (mapper == 1u || mapper == 68u)) {
        const uint32_t crc = crc32Bytes(wholeImage.data(), wholeImage.size());
        legacyVsSunsoft = (mapper == 68u && crc == 0x0fd24b59u) ||
                          (mapper == 1u && crc == 0xab4f66e2u);
        if (legacyVsSunsoft) mapper = 67u;
    }
    // VS Top Gun uses an UNROM daughterboard and RC2C05-04. Legacy iNES
    // identifies the VS console but cannot encode the PPU model.
    const bool legacyVsUnrom = !isNes2 && !hasTrainer && mapper == 2u &&
        (header.flags7 & 3u) == 1u && prgBankCount == 8u && chrBankCount == 0u &&
        wholeImage.size() == 131088u && crc32Bytes(wholeImage.data(), wholeImage.size()) == 0xbed1e5b7u;
    // Vs. Freedom Force's complete PRG/CHR chip hashes match the arcade
    // board (CP019/CP021). Legacy iNES 4 cannot express Namco 108 or RGB PPU.
    const bool legacyVs108 = !isNes2 && !hasTrainer && mapper == 4u &&
        (header.flags7 & 3u) == 1u && prgBankCount == 8u && chrBankCount == 8u &&
        wholeImage.size() == 196624u && crc32Bytes(wholeImage.data(), wholeImage.size()) == 0xe2683668u;
    if (legacyVs108) mapper = 206u;
    // This pass only supports the verified non-protection VS lightgun board.
    const bool explicitVs108 = isNes2 && mapper == 206u && submapperNumber == 0u &&
        (header.flags7 & 3u) == 1u && (header.padding[2] >> 4) == 0u &&
        (header.padding[4] & 0x7fu) == 7u && !hasTrainer && prgBankCount == 8u && chrBankCount == 8u &&
        header.flags10 == 5u && header.padding[0] == 0u && (header.flags6 & 2u) == 0u;
    // Exact chip-matched legacy Namco 126 daughterboard images (CP098).
    // The second stored image has two identical 64 KiB PRG halves.
    const bool legacy126 = !isNes2 && !hasTrainer && mapper==151u && chrBankCount==8u &&
        ((prgBankCount==4u && wholeImage.size()==131088u && ciphernes_image::sha256(wholeImage.data(),wholeImage.size())=="a6332035a8cb8532132496eccc91d6d46f241eb5c52360b78d31e453b9edbb9e") ||
         (prgBankCount==8u && wholeImage.size()==196624u && ciphernes_image::sha256(wholeImage.data(),wholeImage.size())=="3f0e20eed1645f389d377ab209235d10a90aa54bed04dedbb02019e63f709483"));
    const bool explicit126 = isNes2 && mapper==206u && submapperNumber==0u &&
        (header.flags7 & 3u)==1u && (header.padding[2]>>4)==2u &&
        vs_ppu::valid(header.padding[2]&15u) && !hasTrainer && prgBankCount==4u && chrBankCount==8u &&
        header.flags10==5u && !(header.flags6&2u);
    const bool vs126 = legacy126 || explicit126;
    // CP099: exact R.B.I. Baseball PRG and CHR match arcade chip reference.
    // The altered-CHR bad-labeled variant is deliberately not inferred.
    const bool legacy127 = !isNes2 && !hasTrainer && mapper==4u &&
        (header.flags7 & 3u)==1u && prgBankCount==4u && chrBankCount==4u &&
        wholeImage.size()==98320u && ciphernes_image::sha256(wholeImage.data(),wholeImage.size())=="82820e09d20b2399dd0180ebc3fe1302436a30e25435456297512ad33a1598fb";
    const bool explicit127 = isNes2 && mapper==206u && submapperNumber==0u &&
        (header.flags7 & 3u)==1u && (header.padding[2]>>4)==1u &&
        vs_ppu::valid(header.padding[2]&15u) && !hasTrainer && prgBankCount==4u && chrBankCount==4u &&
        header.flags10==5u && header.padding[0]==0u && !(header.flags6&2u);
    const bool vs127 = legacy127 || explicit127;
    // CP100/CP160: exact Super Xevious chips in their verified socket order.
    // The second identity preserves the original two differing PRG bytes.
    const bool legacyXevious = !isNes2 && !hasTrainer && mapper==2u &&
        prgBankCount==8u && chrBankCount==4u && wholeImage.size()==163856u &&
        (ciphernes_image::sha256(wholeImage.data(),wholeImage.size())=="0d752afdf8179933c4c7e9be304db64b6af4937bce77a43b600fb20c92a8dc8c" ||
         ciphernes_image::sha256(wholeImage.data(),wholeImage.size())=="d244e29cc423bb0d197a4a093f927f138825f245036938712e05a5cf9ab4c599");
    const bool explicitXevious = isNes2 && mapper==206u && submapperNumber==0u &&
        (header.flags7 & 3u)==1u && (header.padding[2]>>4)==3u &&
        vs_ppu::valid(header.padding[2]&15u) && !hasTrainer && prgBankCount==8u && chrBankCount==4u &&
        header.flags10==5u && header.padding[0]==0u && !(header.flags6&2u);
    const bool vsXevious = legacyXevious || explicitXevious;
    if (legacy126 || legacy127 || legacyXevious) mapper=206u;
    vsZapper = legacyVs108 || explicitVs108;
    // Only established single-system board profiles; do not infer DualSystem.
    // Mapper 99 is also used by NES-compatible bootlegs.
    // Explicit VRC1 UniSystem profile with a dedicated 2 KiB shared-RAM
    // jumper (NES 2.0 metadata only). Preserve home, protected and dual boards.
    const bool explicitVsVrc1 = isNes2 && (mapper == 75u || mapper == 151u) &&
        submapperNumber == 0u && (header.flags7 & 3u) == 1u &&
        (header.padding[2] >> 4) == 0u && vs_ppu::valid(header.padding[2] & 0x0Fu) &&
        !hasTrainer && header.flags10 == 5u && (header.flags6 & 2u) == 0u;
    const uint8_t missingVsModel = (!isNes2 && !fromUnif && !hasTrainer && mapper==99u)
        ? vs_ppu::legacyMissingVsModel(wholeImage.data(),wholeImage.size()) : vs_ppu::Unknown;
    const bool legacyVsMmc1 = !isNes2 && !fromUnif && !pairedMode && mapper==1u &&
        vs_ppu::legacyVsMmc1(wholeImage.data(),wholeImage.size());
    vsUniSystem = legacyVsMmc1 || missingVsModel != vs_ppu::Unknown || vsXevious || vs127 || vs126 || explicitVsVrc1 || vsZapper || legacyVsSunsoft || legacyVsUnrom || ((mapper == 99u || mapper == 67u || (isNes2 && mapper == 2u)) &&
        (header.flags7 & 3u) == 1u && (!isNes2 || (header.padding[2] >> 4) < 5u));
    if (vsUniSystem) {
        if (!fromUnif) {
            const auto& identityImage = metadataApplied ? metadataOriginal : wholeImage;
            vsSha256 = ciphernes_image::sha256(identityImage.data(), identityImage.size());
        }
        mirror = Mirror::FOUR_SCREEN;
        if (pairedProfile) vsPpu = pairedProfile->ppu;
        else if (missingVsModel != vs_ppu::Unknown) vsPpu = missingVsModel;
        else if (legacy126) vsPpu = 4;
        else if (legacy127 || legacyXevious) vsPpu = 2;
        else if (legacyVsSunsoft || legacyVs108) vsPpu = 2;
        else if (legacyVsUnrom) vsPpu = 11;
        else if (legacyVsMmc1) vsPpu = 4; // RP2C04-0003
        else if (isNes2) {
            const uint8_t code = header.padding[2] & 0x0f;
            if (vs_ppu::valid(code)) vsPpu = code;
        } else if (mapper == 99u && !hasTrainer) {
            vsPpu = vs_ppu::legacyModel(wholeImage.size(), crc32Bytes(wholeImage.data(), wholeImage.size()));
            if (vsPpu == vs_ppu::Unknown) vsPpu = vs_ppu::legacyDerivativeModel(wholeImage.data(), wholeImage.size());
        }
    }


    // Strict stored-image identity for a legacy MMC1 translation with a
    // stray high mapper nibble. Never mask legitimate mapper 33 headers.
    if (!isNes2 && mapper == 33u && legacy_mapper_identity::candidate(rawHeader,wholeImage.size()) &&
        legacy_mapper_identity::mmc1(rawHeader,wholeImage.size(),
            crc32Bytes(wholeImage.data()+16u,wholeImage.size()-16u),
            crc32Bytes(wholeImage.data(),wholeImage.size()))) mapper = 1u;

    // These exact legacy CNROM wrappers contain expansion-window latch
    // conversions. Paired PRG comparison and runtime writes at $4810
    // establish Mapper 240; preserve the original PRG/CHR and mirroring.
    if (!isNes2 && !hasTrainer && mapper == 3u && prgBankCount == 2u &&
        chrBankCount == 4u && wholeImage.size() == 65552u) {
        const auto imageSha = ciphernes_image::sha256(wholeImage.data(), wholeImage.size());
        constexpr uint8_t verticalCnromHeader[16] =
            {0x4e,0x45,0x53,0x1a,2,4,0x31,0,0,0,0,0,0,0,0,0};
        if (imageSha == "e19760b325cd45dcad55236571ac86707ac783007d7ea75bb99e7592150608f8" ||
            (!fromUnif && (imageSha == "89967d4911c397f0f6f657333997eac9fcf9f4dba37619d234e8e04efbc47164" ||
             (std::equal(std::begin(verticalCnromHeader), std::end(verticalCnromHeader), wholeImage.begin()) &&
              imageSha == "d48859552e10f4f0b9b4c0fef92ec6ca56dd8c3d3eac138ddfe135df9e826c4f"))))
            mapper = 240u;
    }

    // Exact legacy NROM conversion with an erroneous RAMBO-1 mapper nibble.
    // Match the complete image and payload; preserve ordinary NROM handling.
    if (!isNes2 && mapper == 64u && legacy_mapper_identity::nromFromRamboCandidate(wholeImage.data(),wholeImage.size()) &&
        legacy_mapper_identity::nromFromRambo(wholeImage.data(),wholeImage.size(),
            crc32Bytes(wholeImage.data()+16u,wholeImage.size()-16u),
            crc32Bytes(wholeImage.data(),wholeImage.size()))) mapper = 0u;

    // One legacy 32K fixed-PRG / 8K CHR image with a 512-byte trainer
    // has a stale RAMBO-1 header nibble. Preserve its trainer and all game
    // bytes; similar headers remain user-supplied unless this exact image.
    if (!fromUnif && !pairedMode && !isNes2 && hasTrainer && mapper == 64u &&
        prgBankCount == 2u && chrBankCount == 1u && wholeImage.size() == 41488u &&
        ciphernes_image::sha256(wholeImage.data(),wholeImage.size()) ==
            "034b6dc9d814f397b15f207bbf820f6bf856933e1575c9e3633091b43e0a4180")
        mapper = 0u;

    // One legacy BNROM header describes a documented mapper-241 archival conversion.
    // Independent FCEUmm catalog: PRG CRC32 11611e89. Use the supplied full-image
    // identity, not a filename or a generic rule for oversized BNROM. The existing
    // mapper handles the original bytes; explicit NES 2.0 and other images are untouched.
    if (!fromUnif && !pairedMode && !isNes2 && !hasTrainer && mapper == 34u &&
        prgBankCount == 32u && chrBankCount == 0u && wholeImage.size() == 524304u &&
        ciphernes_image::sha256(wholeImage.data(),wholeImage.size()) ==
            "c79d6268a31ad0291a4d9af947b45dfe4eede9a62960a33f34565716ee75ab66")
        mapper = 241u;

    // The independently catalogued World Hero conversion (body CRC 51e9cd33)
    // uses the ordinary VRC wiring, not the board number stored in its old
    // archive header. The raw-file identity disambiguates other editions.
    if (!fromUnif && !pairedMode && !isNes2 && !hasTrainer && mapper == 166u &&
        prgBankCount == 8u && chrBankCount == 64u && wholeImage.size() == 655376u &&
        ciphernes_image::sha256(wholeImage.data(),wholeImage.size()) ==
            "fcfbc8a00ef66d4021dbbbfa5d096cb0bd8e7181ec08c50f62daf51fcde928c0")
        mapper = 23u;

    // Exact legacy A9711 image mislabeled MMC1. This is metadata only:
    // mapper 121 supplies the actual board, with unmodified PRG/CHR bytes.
    if (!isNes2 && mapper == 1u && legacy_mapper_identity::a9711FromMmc1Candidate(rawHeader,wholeImage.size()) &&
        legacy_mapper_identity::a9711FromMmc1(rawHeader,wholeImage.size(),
            crc32Bytes(wholeImage.data()+16u,wholeImage.size()-16u),
            crc32Bytes(wholeImage.data(),wholeImage.size()))) mapper = 121u;

    // Battery-backed PRG-RAM (SRAM)
    batteryBacked = (header.flags6 & 0x02) != 0;

    // Historical fixed-wiring conversions: qualify by exact header geometry,
    // complete file length, declared PRG+CHR CRC and full stored-image CRC.
    // The extra tail in one known image is included in identity, not mapped.
    if (!isNes2 && !hasTrainer && legacy_fixed_mirroring::candidate(
            prgBankCount, chrBankCount, header.flags6, header.flags7, wholeImage.size())) {
        const size_t bytes = size_t(prgBankCount)*16384u + size_t(chrBankCount)*8192u;
        if (wholeImage.size() >= 16u+bytes && legacy_fixed_mirroring::vertical(
                prgBankCount, chrBankCount, header.flags6, header.flags7, wholeImage.size(),
                crc32Bytes(wholeImage.data()+16u,bytes), crc32Bytes(wholeImage.data(),wholeImage.size())))
            mirror = Mirror::VERTICAL;
    }

    // CP136: two TwinBee archival hacks require vertical CIRAM wiring.
    // Restrict correction to exact originals, including the DiskDude stamp.
    if (!isNes2 && !fromUnif && !hasTrainer && mapper == 3u && prgBankCount == 2u &&
        chrBankCount == 2u && wholeImage.size() == 49168u && mirror == Mirror::HORIZONTAL) {
        const auto sha = ciphernes_image::sha256(wholeImage.data(), wholeImage.size());
        if (sha == "9e6f7c234d4b1278e42ac2307d276efb43db0b2c11eb5f1130ec51ba5c247806" ||
            sha == "a3d73492f7a44c0ec1603db746f9c6a421f7c47a032614c8207c5c80c7f4be0a")
            mirror = Mirror::VERTICAL;
    }

    // Family BASIC NROM boards contain small, mirrored battery SRAM and
    // use the expansion-port keyboard. NES 2.0 byte 15 explicitly identifies
    // the device; legacy iNES requires independently catalogued board IDs.
    uint32_t legacyFamilyRam = 0;
    if (!isNes2 && mapper == 0u && !hasTrainer && prgBankCount == 2u &&
        chrBankCount == 1u && wholeImage.size() == 16u + 40u*1024u) {
        const uint32_t crc = crc32Bytes(wholeImage.data()+16u, 40u*1024u);
        if (crc == 0xF7606810u || crc == 0x895037BCu || crc == 0x912989DCu) legacyFamilyRam = 2048u;
        else if (crc == 0xB2530AFCu ||
                 (crc == 0x69759626u && ciphernes_image::sha256(wholeImage.data(),wholeImage.size()) ==
                  "928621af9316151dad7b7154655d7c912fb82483c2004f4aa7695afd2c44cd97"))
            legacyFamilyRam = 4096u; // V3 warm-entry alternate, same board and expansion keyboard.
    }
    expansionDeviceId=isNes2?uint8_t(header.padding[4]&0x7Fu):0;
    familyKeyboardDefault = legacyFamilyRam != 0 ||
        (isNes2 && (header.padding[4] & 0x3Fu) == 0x23u);

    // The translated Ninja Kid payload retains CNROM's 32 KiB PRG and
    // 32 KiB CHR geometry, but a DiskDude stamp plus incorrect low mapper
    // nibble made it appear to be NROM. Confirm the complete payload CRC;
    // do not infer a mapper from excess CHR alone (many are overdumps).
    // The original NES-NK-USA board is documented as vertical CNROM.
    // https://nesdir.github.io/mapper3.html (original CRC 02CC3973).
    if (diskDudeStamp && !isNes2 && mapper == 0u && !hasTrainer &&
        prgBankCount == 2u && chrBankCount == 4u &&
        wholeImage.size() == 16u + 64u*1024u + 128u &&
        crc32Bytes(wholeImage.data()+16u, 64u*1024u) == 0xD60E10AAu) {
        mapper = 3u; mirror = Mirror::VERTICAL;
    }

    // Exact legacy dump metadata: YS-612 (Mapper 43) and VT5201/T3H53
    // (Mapper 59, formerly 60). These oversized NROM declarations cannot
    // represent their physical bank decoders. Keep original ROM data intact.
    if (!isNes2 && mapper == 0u && !hasTrainer) {
        if (prgBankCount == 5u && chrBankCount == 1u &&
            wholeImage.size() == 16u + 88u*1024u &&
            crc32Bytes(wholeImage.data()+16u, 88u*1024u) == 0x4F9BF9BCu) {
            mapper = 43u; mirror = Mirror::VERTICAL;
        } else if (prgBankCount == 8u && chrBankCount == 8u &&
            wholeImage.size() == 16u + 192u*1024u &&
            crc32Bytes(wholeImage.data()+16u, 192u*1024u) == 0x2BBA037Au) {
            mapper = 59u;
        }
    }

    // Old mapper 60 assignments include the menu-based T3H53 board (59).
    // Exact TN 95-in-1 payload and geometry; leave actual reset carts alone.
    if (!isNes2 && mapper == 60u && !hasTrainer && prgBankCount == 8u &&
        chrBankCount == 8u && wholeImage.size() == 16u + 192u*1024u &&
        crc32Bytes(wholeImage.data()+16u, 192u*1024u) == 0x6D92DFF1u) mapper = 59u;

    // Legacy Ai Sensei images were assigned H3001 (65), but the known
    // 283AD224 payload uses Irem G-101 (32). The alternate has identical PRG
    // CRC FD3FC292 and differs only in CHR; require complete geometry.
    const bool legacyAiSensei = !isNes2 && (mapper == 65u || mapper == 32u) &&
        !hasTrainer && prgBankCount == 16u && chrBankCount == 16u &&
        wholeImage.size() == 16u + 384u*1024u &&
        crc32Bytes(wholeImage.data()+16u, 256u*1024u) == 0xFD3FC292u;
    if (legacyAiSensei) mapper = 32u;

    // Legacy Color Dreams headers also label two distinct catalogued boards.
    // Require complete original payload geometry and independently catalogued CRC.
    if (!isNes2 && mapper == 11u && !hasTrainer) {
        const size_t bytes = size_t(prgBankCount)*16384u + size_t(chrBankCount)*8192u;
        if (wholeImage.size() == 16u + bytes) {
            const uint32_t crc = crc32Bytes(wholeImage.data()+16u, bytes);
            // AGCI-50282, NesCartDB 1223: ROM D0 dominates the write bus.
            if (prgBankCount == 4u && chrBankCount == 8u && crc == 0x5CAA3E61u) mapper = 144u;
            // MLT-MAXI15, NesCartDB 1362: read-triggered outer registers.
            if (prgBankCount == 32u && chrBankCount == 64u && crc == 0x2705EAEBu) mapper = 234u;
        }
    }

    // Independently catalogued Gouder Street Fighter IV board (CRC 07EB2C12).
    // Legacy mapper 189 headers omit its discrete banking/protection chip.
    if (!isNes2 && mapper == 189u && !hasTrainer && prgBankCount == 8u &&
        chrBankCount == 32u && wholeImage.size() == 16u + 384u*1024u &&
        crc32Bytes(wholeImage.data()+16u, 384u*1024u) == 0x07EB2C12u) mapper = 208u;

    // A catalogued 260-in-1 legacy dump has a wrapped 8-bit PRG count
    // and a damaged mapper field. Only normalize the exact header + payload;
    // the original 4 MiB data remains untouched and no banks are discarded.
    const bool legacyGolden260 = !isNes2 && !hasTrainer && prgBankCount == 0u && chrBankCount == 0u &&
        header.flags6 == 0x70u && header.flags7 == 0xC0u &&
        std::memcmp(rawHeader + 8, "\0\0DA\0MAN", 8) == 0 &&
        wholeImage.size() == 16u + 4u*1024u*1024u &&
        crc32Bytes(wholeImage.data()+16u, 4u*1024u*1024u) == 0x0ACFC590u;
    // The other exact archived 4 MiB mapper-235 dump uses the correct
    // mapper ID but a wrapped one-byte PRG count (no missing ROM data).
    const bool legacy235Wrap=!isNes2 && mapper==235u && !hasTrainer && !prgBankCount && !chrBankCount &&
        wholeImage.size()==16u+4u*1024u*1024u &&
        ciphernes_image::sha256(wholeImage.data(),wholeImage.size())=="9006bc5c0d6f206917ebd8cb17c1feb0c2e0a55c0cb0be1b1a4072746a80ae91";
    if (legacyGolden260 || legacy235Wrap) {
        mapper = 235u;
        prgBankCount = 256u;
    }

    // Catalogued Golden Game 150-in-1: legacy mapper 43 header, physical 235 board.
    if (!isNes2 && mapper == 43u && !hasTrainer && prgBankCount == 128u &&
        chrBankCount == 0u && wholeImage.size() == 16u + 2u*1024u*1024u &&
        crc32Bytes(wholeImage.data()+16u, 2u*1024u*1024u) == 0x6175B9A0u) mapper = 235u;

    // Exact catalogued NROM payload carried in a legacy RAMBO-1 header.
    const bool cataloguedNrom = !isNes2 && mapper == 64u && !hasTrainer &&
        prgBankCount == 2u && chrBankCount == 1u && wholeImage.size() == 16u + 40u*1024u &&
        crc32Bytes(wholeImage.data()+16u, 40u*1024u) == 0x2BE254E9u;
    if (cataloguedNrom) { mapper = 0u; mirror = Mirror::VERTICAL; batteryBacked = false; }

    // The two independently documented AVE-NINA-06 revisions use fixed
    // vertical CIRAM wiring, not the HES NTD-8 programmable mirroring latch.
    // NesCartDB profiles 962 and 1447: combined CRCs BEE54426 and 8EAB381C.
    // Require exact complete legacy payload geometry; never override NES 2.0.
    if (!isNes2 && mapper == 113u && !hasTrainer && prgBankCount == 4u &&
        chrBankCount == 8u && wholeImage.size() == 16u + 128u*1024u) {
        const uint32_t crc = crc32Bytes(wholeImage.data()+16u, 128u*1024u);
        if (crc == 0xBEE54426u || crc == 0x8EAB381Cu) {
            mapper = 79u; mirror = Mirror::VERTICAL; batteryBacked = false;
        }
    }

    // Sachen SA-0036 uses D7 CHR selection rather than the HES NTD-8 latch.
    if (!isNes2 && mapper == 113u && !hasTrainer && prgBankCount == 2u &&
        chrBankCount == 2u && wholeImage.size() == 16u + 48u*1024u &&
        crc32Bytes(wholeImage.data()+16u, 48u*1024u) == 0xCC868D4Eu) {
        mapper = 149u; mirror = Mirror::HORIZONTAL; batteryBacked = false;
    }

    // Catalogued 512 KiB JY payload, not the legacy SA-009 assignment.
    if (!isNes2 && mapper == 160u && !hasTrainer && prgBankCount == 16u &&
        chrBankCount == 32u && wholeImage.size() == 16u + 512u*1024u &&
        crc32Bytes(wholeImage.data()+16u, 512u*1024u) == 0x1306EE62u) mapper = 90u;

    // Documented legacy Mapper 244 header error on the two translations
    // of a TLROM/MMC3 cartridge. Both payloads independently identified by
    // CRC and exhibit the MMC3 register protocol, not C&E's discrete latch.
    if (!isNes2 && mapper == 244u && !hasTrainer && prgBankCount == 8u &&
        chrBankCount == 16u && wholeImage.size() == 16u + 256u*1024u) {
        const uint32_t crc = crc32Bytes(wholeImage.data()+16u, 256u*1024u);
        if (crc == 0x1356F6A6u || crc == 0x50FD4FD6u) mapper = 4u;
    }
    // Legacy iNES mapper-243 sets sometimes store CHR banks in the old
    // mapper-document order, not physical SA-015/SA-020A address-line order.
    // Exact payload CRC and geometry select the image layout, not the game
    // name. Modern NES 2.0 and other legacy images retain native wiring.
    // See docs/CP035_ACCURACY_COMPATIBILITY.md for original SHA-256s and
    // paired diagnostic runs. Preserve CP034 mapper IDs for existing states.
    bool legacySachenChrOrder = false;
    if (!isNes2 && mapper == 243u && !hasTrainer) {
        if (prgBankCount == 4u && chrBankCount == 8u && wholeImage.size() == 16u + 128u*1024u) {
            const uint32_t crc = crc32Bytes(wholeImage.data()+16u, 128u*1024u);
            legacySachenChrOrder = crc == 0x19C1ED51u || crc == 0xF56D6D46u;
            // Retain CP034's catalogued TC-020 board identification.
            if (crc == 0x19C1ED51u) mapper = 150u;
        } else if (prgBankCount == 2u && chrBankCount == 16u && wholeImage.size() == 16u + 160u*1024u) {
            const uint32_t crc = crc32Bytes(wholeImage.data()+16u, 160u*1024u);
            legacySachenChrOrder = crc == 0xA472FFD2u || crc == 0x22554861u;
        }
    }

    // Catalogued standard J.Y. ASIC board (extended mirroring enabled),
    // not the mapper-90 jumper-inhibited version. Complete payload identity.
    if (!isNes2 && mapper == 90u && !hasTrainer && prgBankCount == 8u &&
        chrBankCount == 64u && wholeImage.size() == 16u + 640u*1024u &&
        crc32Bytes(wholeImage.data()+16u, 640u*1024u) == 0xDD4D9A62u) mapper = 209u;

    // Legacy Top Gun Japanese revision (payload CRC 957F3D28) is listed
    // as UNROM, horizontal mirroring, with 128 KiB PRG and no CHR-ROM.
    // Its old mapper-66 header cannot address the original UNROM banks.
    // Exact electrical submapper is unverified for this legacy payload.
    // Preserve the existing legacy UxROM default rather than assert conflicts.
    const bool legacyUnrom = !isNes2 && mapper == 66u && !hasTrainer && prgBankCount == 8u &&
        chrBankCount == 0u && wholeImage.size() == 16u + 128u*1024u &&
        crc32Bytes(wholeImage.data()+16u, 128u*1024u) == 0x957F3D28u;
    if (legacyUnrom) {
        mapper = 2u; submapperNumber = 0u; mirror = Mirror::HORIZONTAL; batteryBacked = false;
    }

    // Old PlayChoice images can store the separate Z80 instruction ROM in
    // the iNES CHR slot. Match both catalogued physical chips, not the name.
    // MAME pc_cshwk: yw-u1 (game PRG) and yw-u3 (BIOS instruction ROM).
    // AxROM game-side PPU uses writable CHR RAM; the Z80 ROM is not mapped
    // into it. This is game-side cartridge support, not PlayChoice BIOS.
    const bool legacyPc10InstructionRom = !isNes2 && mapper == 7u && !hasTrainer &&
        prgBankCount == 8u && chrBankCount == 1u && wholeImage.size() == 16u + 136u*1024u &&
        crc32Bytes(wholeImage.data()+16u, 128u*1024u) == 0xA5E0208Au &&
        crc32Bytes(wholeImage.data()+16u+128u*1024u, 8u*1024u) == 0x9D988209u;
    // MAME pc_moglf: ug-u4 game PRG and ug-u2 Z80 instruction ROM.
    // This MMC1 cartridge still requires game-side WRAM; unlike AxROM,
    // leave its existing WRAM/battery configuration intact.
    const bool legacyPc10Mmc1InstructionRom = !isNes2 && mapper == 1u && !hasTrainer &&
        prgBankCount == 16u && chrBankCount == 1u && wholeImage.size() == 16u + 264u*1024u &&
        crc32Bytes(wholeImage.data()+16u, 256u*1024u) == 0x091A6A4Cu &&
        crc32Bytes(wholeImage.data()+16u+256u*1024u, 8u*1024u) == 0xE932FE2Bu;
    if (legacyPc10InstructionRom || legacyPc10Mmc1InstructionRom) chrBankCount = 0u;

    // Catalogued Jaleco JF-11/14 wiring: latch at $6000-$7FFF,
    // not the GxROM $8000-$FFFF latch of mapper 66.
    if (!isNes2 && mapper == 66u && !hasTrainer && prgBankCount == 8u &&
        chrBankCount == 4u && wholeImage.size() == 16u + 160u*1024u &&
        crc32Bytes(wholeImage.data()+16u, 160u*1024u) == 0x3293AFEAu) mapper = 140u;

    // Catalogued A9711 and FS308 boards, not the legacy mapper assignments.
    if (!isNes2 && mapper == 187u && !hasTrainer && prgBankCount == 16u &&
        chrBankCount == 64u && wholeImage.size() == 16u + 768u*1024u &&
        crc32Bytes(wholeImage.data()+16u, 768u*1024u) == 0xDDCFB058u) mapper = 121u;
    if (!isNes2 && mapper == 245u && !hasTrainer && prgBankCount == 32u &&
        chrBankCount == 32u && wholeImage.size() == 16u + 768u*1024u &&
        crc32Bytes(wholeImage.data()+16u, 768u*1024u) == 0x98C1CD4Bu) mapper = 192u;

    // PAL-ZZ uses an MMC3 plus a physical outer bank latch, not TxROM.
    // Both revisions are catalogued by combined PRG+CHR CRC and geometry.
    if (!isNes2 && mapper == 4u && !hasTrainer && prgBankCount == 16u &&
        chrBankCount == 32u && wholeImage.size() == 16u + 512u*1024u) {
        const uint32_t crc = crc32Bytes(wholeImage.data()+16u, 512u*1024u);
        if (crc == 0x73298C87u || crc == 0xF46EF39Au) mapper = 37u;
    }

    // Legacy TC0690 dumps often use mapper 33. Match full declared payload
    // against the supplied NES 2.0 board catalog, never filenames or game logic.
    if (!isNes2 && mapper == 33u) {
        const size_t offset = 16u + (hasTrainer ? 512u : 0u);
        // Catalogued full payload 40C0AD47: 128 KiB PRG, 256 KiB CHR.
        // Some legacy headers declare only 128 KiB CHR. Require the exact
        // full payload checksum and known geometry; do not infer from padding.
        if (wholeImage.size() == offset + 384u*1024u && prgBankCount == 8u && chrBankCount == 16u &&
            crc32Bytes(wholeImage.data()+offset, 384u*1024u) == 0x40C0AD47u)
            chrBankCount = 32u;
        const size_t bytes = size_t(prgBankCount)*16384u + size_t(chrBankCount)*8192u;
        if (wholeImage.size() == offset + bytes) {
            const uint32_t crc = crc32Bytes(wholeImage.data()+offset, bytes);
            switch (crc) {
                case 0x043268BBu: case 0x1500E835u: case 0x40C0AD47u: case 0x6CDC0CD9u:
                case 0x99C395F9u: case 0xA7B0536Cu: case 0xAEBD6549u: case 0xE2C94BC2u:
                    mapper = 48u; break;
                default: break;
            }
        }
    }

    // Older mapper-70 headers conflated fixed mirroring and single-screen
    // boards. The catalog identifies the physical mapper 152 wiring.
    if (!isNes2 && mapper == 70u) {
        const size_t offset = 16u + (hasTrainer ? 512u : 0u);
        const size_t bytes = size_t(prgBankCount)*16384u + size_t(chrBankCount)*8192u;
        if (wholeImage.size() == offset + bytes) {
            switch (crc32Bytes(wholeImage.data()+offset, bytes)) {
                case 0x026C5FCAu: case 0x0F141525u: case 0x20F98F2Au: case 0x40F711BEu:
                case 0x56D38AB3u: case 0x7F9C1DECu: case 0xA17D40EBu: case 0xB1A94B82u:
                case 0xB676224Du: case 0xBDA8F8E4u: case 0xFC8DEBEFu:
                    mapper = 152u; mirror = Mirror::ONE_SCREEN_LO; break;
                default: break;
            }
        }
    }

    // Old iNES mapper 16 was used for several electrically distinct Bandai PCBs.
    // Prefer exact catalogued payload metadata, never program logic or filenames.
    if (!isNes2 && mapper == 16u) {
        const size_t offset = 16u + (hasTrainer ? 512u : 0u);
        const size_t bytes = size_t(prgBankCount)*16384u + size_t(chrBankCount)*8192u;
        if (wholeImage.size() == offset + bytes) {
            const auto* board = legacyBandaiBoard(crc32Bytes(wholeImage.data()+offset, bytes));
            if (board) {
                mapper = board->mapper;
                submapperNumber = board->sub;
                batteryBacked = board->eeprom != 0;
            } else if (chrBankCount == 0 && prgBankCount == 32 && batteryBacked) {
                // 512 KiB PRG, unbanked CHR-RAM and battery WRAM require
                // the outer PRG address line of the BA-JUMP2 (mapper 153).
                mapper = 153u;
                submapperNumber = 5u;
            }
        }
    }

    // Mapper 19 was historically used for the reduced Namco 175/340 ASICs.
    const LegacyNamcoBoard* namcoBoard = nullptr;
    if (!isNes2 && (mapper == 19u || mapper == 210u)) {
        const size_t offset = 16u + (hasTrainer ? 512u : 0u);
        const size_t bytes = size_t(prgBankCount)*16384u + size_t(chrBankCount)*8192u;
        // Hash the complete declared cartridge, not archival trailing bytes.
        // The loader maps only this PRG/CHR span. Keep the bounds check strict
        // so incomplete images never reach the catalog lookup.
        if (bytes != 0 && offset <= wholeImage.size() && bytes <= wholeImage.size()-offset) {
            namcoBoard = legacyNamcoBoard(crc32Bytes(wholeImage.data()+offset, bytes));
            if (namcoBoard) {
                mapper = 210u;
                submapperNumber = namcoBoard->sub;
                mirror = namcoBoard->mirror == 1 ? Mirror::HORIZONTAL : Mirror::VERTICAL;
                batteryBacked = namcoBoard->sram != 0;
            }
        }
    }

    // Resolve independently catalogued BNROM board properties without
    // changing ambiguous legacy or explicit NES 2.0 cartridges.
    const auto* bnromBoard = (mapper == 34u && !isNes2 && !fromUnif && !hasTrainer)
        ? legacy_bnrom_boards::find(wholeImage.data(), wholeImage.size()) : nullptr;

    // Legacy VRC headers omit the physical ASIC and RAM chip geometry.
    const LegacyVrcBoard* vrcBoard = nullptr;
    const bool vrcFamily = mapper == 21u || mapper == 23u || mapper == 25u;
    if (!isNes2 && vrcFamily) {
        const size_t offset = 16u + (hasTrainer ? 512u : 0u);
        const size_t bytes = size_t(prgBankCount)*16384u + size_t(chrBankCount)*8192u;
        if (wholeImage.size() == offset + bytes) {
            vrcBoard = legacyVrcBoard(crc32Bytes(wholeImage.data()+offset, bytes), mapper);
            if (vrcBoard) {
                submapperNumber = vrcBoard->sub;
                batteryBacked = vrcBoard->nvram != 0;
            }
        }
    }

    // MMC1 legacy iNES conflates SxROM variants and ASIC revisions. Exact
    // full-payload metadata selects board wiring and physical RAM capacity.
    const LegacyMmc1Board* mmc1Board = nullptr;
    if (!isNes2 && (mapper == 1u || mapper == 155u)) {
        const size_t offset = 16u + (hasTrainer ? 512u : 0u);
        const size_t bytes = size_t(prgBankCount)*16384u + size_t(chrBankCount)*8192u;
        if (wholeImage.size() == offset + bytes) {
            mmc1Board = legacyMmc1Board(crc32Bytes(wholeImage.data()+offset, bytes));
            if (mmc1Board && (mapper == 1u || mmc1Board->mapper == 155u)) {
                mapper = mmc1Board->mapper;
                submapperNumber = mmc1Board->sub;
                batteryBacked = mmc1Board->nvram != 0;
            } else mmc1Board = nullptr;
        }
    }

    // Legacy mapper 108 omits the PCB submapper; use NESdev's documented
    // geometry/mirroring disambiguation. Explicit NES 2.0 submappers win.
    if (mapper == 108u && submapperNumber == 0u)
        submapperNumber = MapperFdsConversion::legacy108(chrBankCount, mirror == Mirror::HORIZONTAL);
    if ((mapper == 40u && (submapperNumber != 0u || prgBankCount != 4u)) ||
        (mapper == 103u && (submapperNumber != 0u || prgBankCount != 8u)) ||
        (mapper == 108u && (submapperNumber > 4u || prgBankCount < 2u ||
            ((submapperNumber == 1u || submapperNumber == 3u) != (chrBankCount == 0u))))) {
        std::cerr << "Unsupported FDS conversion board geometry\n";
        valid = false; return;
    }

    if (MapperKaiserFds::supported(mapper) && (submapperNumber!=0u || !MapperKaiserFds::geometry(mapper,prgBankCount) ||
        chrBankCount!=0u || hasTrainer || (isNes2 && (header.padding[0]!=7u ||
        header.flags10!=(mapper==125u?7u:0u))))) {
        std::cerr << "Unsupported Kaiser/Whirlwind conversion geometry\n";
        valid=false; return;
    }

    // Some historical mapper-100 conversions omit a trainer. Only exact
    // verified mapper-4 archival identities may use that trainerless layout.
    const bool verifiedLegacy100 = mapper==4u && !isNes2 && !fromUnif &&
        legacy_mmc3_conversion::matches(wholeImage.data(),wholeImage.size());
    if (verifiedLegacy100) mapper=100u;
    if (mapper==100u && (isNes2 || fromUnif || (!hasTrainer && !verifiedLegacy100) ||
        prgBankCount<2 || chrBankCount==0 || header.prgRamSize>1)) {
        std::cerr << "Unsupported legacy mapper 100 geometry or format\n"; valid=false; return;
    }
    // Validate the complete cartridge payload before allocating PRG/CHR or
    // copying a trainer. Board metadata normalization above may correct bank
    // counts; FDS images use a separate disk payload format. Trailing bytes
    // are intentionally permitted (legacy overdumps / PlayChoice data).
    if (mapper != 20u) {
        const size_t payloadOffset = 16u + (hasTrainer ? 512u : 0u);
        const uint64_t required = uint64_t(payloadOffset) +
            (smallNromPrg?8192u:uint64_t(prgBankCount)*16384u) + uint64_t(chrBankCount) * 8192u;
        diagnostic.requiredBytes = required;
        if (wholeImage.size() < required) {
            diagnostic.code = hasTrainer && required - wholeImage.size() == 512u
                ? CIPHERNES_ROM_LOAD_TRAINER_OR_PAYLOAD_SHORT : CIPHERNES_ROM_LOAD_TRUNCATED_PAYLOAD;
            std::cerr << "Truncated cartridge payload: declared " << required
                      << " bytes, got " << wholeImage.size() << " bytes\n";
            // A legacy conversion may have lost its runnable trainer. Size
            // alone cannot distinguish this from a truncated PRG/CHR payload.
            // Never clear the trainer bit or substitute bytes automatically.
            if (hasTrainer && required - wholeImage.size() == 512u)
                std::cerr << "Declared trainer: image is exactly 512 bytes short; "
                             "missing trainer or truncated payload, original dump required.\n";
            valid = false;
            return;
        }
    }

    if (mapper==561u || ffeAdvancedLatch)
        bungStateIdentity=ciphernes_image::sha256(wholeImage.data(),wholeImage.size());
    if (mapper==561u) {
        const size_t endPrg=16u+(hasTrainer ? 512u : 0u)+size_t(prgBankCount)*16384u;
        if (hasTrainer) { trainerAddress=0x7000; bungInit=0x7003; }
        const size_t extra=wholeImage.size()-endPrg;
        if (!header.padding[3]) { if(extra){valid=false;return;} }
        else {
            if(extra<=4 || extra>4u+8192u){valid=false;return;}
            const uint8_t* t=wholeImage.data()+endPrg;
            trainerAddress=uint16_t(t[0]|(uint16_t(t[1])<<8));
            bungInit=uint16_t(t[2]|(uint16_t(t[3])<<8));
            const size_t endAddress=size_t(trainerAddress)+extra-4u;
            const bool cpuMemory=endAddress<=0x0800u;
            const bool workMemory=trainerAddress>=0x6000u && endAddress<=0x8000u;
            if ((!cpuMemory&&!workMemory)||(bungInit>=0x0800u&&bungInit<0x6000u)) {valid=false;return;}
            trainer.assign(t+4,t+extra);
        }
    }
    // Super Magic Card disk conversions include a runnable copier trainer.
    if (hasTrainer && (mapper == 17u || mapper == 6u || mapper == 8u || ffeMagicCard4m)) {
        if (mapper == 17u && submapperNumber > 3u) { valid = false; return; }
        trainerAddress = mapper != 17u || submapperNumber == 0 ? 0x7000u : uint16_t(0x5C00u + 0x100u * submapperNumber);
        trainer.resize(512);
        if (!ifs.read(reinterpret_cast<char*>(trainer.data()), 512)) { valid = false; return; }
    } else if (hasTrainer) {
        // Standard iNES trainer bytes are initially stored at $7000-$71FF.
        // Do not add nonexistent RAM or override an existing ROM/ASIC window.
        // Copier-specific boot addresses above retain their firmware semantics.
        trainer.resize(512);
        if (!ifs.read(reinterpret_cast<char*>(trainer.data()), 512)) { valid = false; return; }
    }

    // Legacy mapper 176 predates submapper metadata. The established
    // board distinctions are battery-backed FS005-like 32 KiB WRAM,
    // 512 KiB-window 8025 geometry, or common eight-bit FK23C banking.
    // Explicit NES 2.0 metadata always wins; Super24 UNIF remains separate.
    if (mapper==176u && !isNes2) {
        submapperNumber=batteryBacked?2u:
            (prgBankCount==128u || (prgBankCount==64u&&chrBankCount==64u))?0u:1u;
    }
    const bool legacySuper24=mapper==176u&&fromUnif&&submapperNumber==0u&&prgBankCount==160u&&chrBankCount==256u;
    // PRG RAM size.
    // iNES 1.0 byte 8 is PRG-RAM in 8KB units, where 0 commonly means 8KB.
    // NES 2.0 byte 8 is mapper/submapper; PRG-RAM size moved to byte 10.
    uint32_t prgRamBytes = 8192u;
    uint32_t mmc5NVRamBytes = 0u;
    if (isNes2) {
        const uint8_t volatileShift = header.flags10 & 0x0F;
        const uint8_t batteryShift = (header.flags10 >> 4) & 0x0F;
        if (mapper == 5u) {
            // NES 2.0 describes separate volatile and battery-backed chips.
            // For ETROM the NVRAM chip is physically wired to chip select 0.
            const uint32_t volatileBytes = volatileShift ? (64u << volatileShift) : 0u;
            mmc5NVRamBytes = batteryShift ? (64u << batteryShift) : 0u;
            prgRamBytes = volatileBytes + mmc5NVRamBytes;
        } else if (volatileShift != 0) prgRamBytes = 64u << volatileShift;
        else if (batteryShift != 0) prgRamBytes = 64u << batteryShift;
        else prgRamBytes = (mapper == 19u || mapper == 5u || mapper == 520u || mapper == 118u) ? 0u : 8192u; // N163 chip-RAM and MMC5 no-SRAM boards.
        if (batteryShift != 0) batteryBacked = true;
    } else {
        prgRamBytes = uint32_t(header.prgRamSize) * 8192u;
        if (prgRamBytes == 0) prgRamBytes = 8192u;
    }

    // MMC2 PNROM has no PRG RAM; MMC4 FxROM normally has 8 KiB.
    // NES 2.0 explicitly describes RAM population for both. Legacy MMC2
    // conversion images can declare a trainer, battery or WRAM size.
    // Retain the old backing allocation for state-format compatibility;
    // the mapper's immutable decode geometry determines if it drives the bus.
    const uint32_t mmcLatchRamBytes = (mapper == 9u || mapper == 10u)
        ? (isNes2 ? (header.flags10 ? prgRamBytes : 0u)
            : ((mapper == 10u || hasTrainer || batteryBacked || header.prgRamSize != 0u)
                ? prgRamBytes : 0u)) : 0u;

    // NROM has no bank selection: the chip geometry determines address mirrors.
    if (legacyFamilyRam) { prgRamBytes = legacyFamilyRam; batteryBacked = true; }
    else if (mapper == 0u && isNes2) {
        const uint8_t work = header.flags10 & 0x0Fu, nv = header.flags10 >> 4;
        prgRamBytes = (work ? 64u << work : 0u) + (nv ? 64u << nv : 0u);
    }

    // UNROM has no WRAM on the catalogued legacy board; NES2 supplies
    // explicit RAM population for UxROM and CNROM (e.g. Namco 2 KiB).
    // Keep ambiguous iNES 1.0 RAM behavior unchanged.
    if (legacyUnrom || legacyPc10InstructionRom) prgRamBytes = 0;
    if (bnromBoard) prgRamBytes = bnromBoard->workRamBytes;
    else if ((mapper == 2u || mapper == 3u || mapper == 7u) && isNes2) {
        const uint8_t work = header.flags10 & 0x0Fu, nv = header.flags10 >> 4;
        prgRamBytes = (work ? 64u << work : 0u) + (nv ? 64u << nv : 0u);
    }

    // MMC6 (NES 2.0 4.1) contains 1 KiB internal SRAM. Other explicit
    // mapper-4 headers describe the external RAM population; do not invent
    // an 8 KiB chip when both RAM shifts are zero. Preserve legacy iNES.
    const bool explicitMmc6 = mapper == 4u && isNes2 && submapperNumber == 1u;
    if (explicitMmc6) prgRamBytes = 1024u;
    else if (mapper == 4u && isNes2) {
        const uint8_t work = header.flags10 & 0x0Fu, nv = header.flags10 >> 4;
        prgRamBytes = (work ? 64u << work : 0u) + (nv ? 64u << nv : 0u);
    }

    // Action 53 has an optional, unbanked PRG RAM aperture. Explicit
    // NES 2.0 headers describe its population; legacy iNES keeps the
    // existing backing geometry. A single physical chip is supported.
    if ((mapper == 28u || mapper == 18u) && isNes2) {
        const uint8_t work = header.flags10 & 0x0Fu, nv = header.flags10 >> 4;
        if ((work && nv) || work > 7u || nv > 7u) {
            std::cerr << "Unsupported Action 53/SS88006 PRG RAM geometry\n";
            valid = false; return;
        }
        prgRamBytes = work ? 64u << work : (nv ? 64u << nv : 0u);
    }

    // Mapper 15 legacy conversions rely on WRAM and writable CHR RAM in
    // all PRG modes (NESdev Mapper 015). A physical K-1029 has neither
    // WRAM nor CHR writes in modes 0/3. Use explicit conversion metadata
    // (trainer, battery or legacy WRAM size), not filenames or execution.
    // A legacy image without those indicators retains strict board behavior.
    // The catalog identifies this legacy container's full 512 KiB PRG
    // as the electrically distinct WAIXING-PS2 board (G-0006). Its
    // separate 8 KiB WRAM and 8 KiB CHR-RAM chips are absent from the
    // old header flags. Decode the existing RAM-wired mapper15 profile.
    // Do not infer that geometry from size alone or change explicit NES2.
    const bool waixingPs2 = mapper == 15u && !isNes2 && !hasTrainer &&
        prgBankCount == 32u && chrBankCount == 0u &&
        wholeImage.size() == 16u + 524288u &&
        ciphernes_image::sha256(wholeImage.data(), wholeImage.size()) ==
            "84d39ba74395ff55e066b5d338fde021c67178e0e616380ed20631b06dcc2ecc";
    if (waixingPs2) batteryBacked = true;
    const bool mapper15Conversion = mapper == 15u && !isNes2 &&
        (hasTrainer || batteryBacked || header.prgRamSize != 0);
    // Published mapper-15 compatibility-format identity, not the physical
    // K-1029/K-1030P board. The archive describes always-writable 8 KiB CHR
    // RAM with no CPU work RAM. Keep the physical circuit's write gates and
    // unmapped WRAM for unrelated images; do not infer from filename or size.
    const bool mapper15HistoricalChrOnly = mapper == 15u && !isNes2 && !hasTrainer &&
        prgBankCount == 16u && chrBankCount == 0u &&
        wholeImage.size() == 16u + 262144u &&
        ciphernes_image::sha256(wholeImage.data(), wholeImage.size()) ==
            "25d345c5ba360a434a3ac1b2db1ab8d02d1d3a77d98d02409fac2787fde22665";
    if (mapper == 15u) {
        if (isNes2) {
            const uint8_t work = header.flags10 & 0x0Fu, nv = header.flags10 >> 4;
            prgRamBytes = (work ? 64u << work : 0u) + (nv ? 64u << nv : 0u);
        } else if (mapper15Conversion) prgRamBytes = 8192u;
        // Preserve legacy allocation on unmarked images for old states,
        // but do not electrically map that backing store.
    }

    // Unlike archaic iNES, NES 2.0 zero RAM shifts explicitly mean no RAM.
    // Mixed SOROM/SZROM storage places the nonvolatile chip first.
    uint32_t mmc1NVRamBytes = batteryBacked ? prgRamBytes : 0u;
    if (mapper == 1u || mapper == 155u) {
        if (mmc1Board) {
            prgRamBytes = uint32_t(mmc1Board->ram) + mmc1Board->nvram;
            mmc1NVRamBytes = mmc1Board->nvram;
        } else if (isNes2) {
            const uint8_t work = header.flags10 & 0x0Fu, nv = header.flags10 >> 4;
            mmc1NVRamBytes = nv ? 64u << nv : 0u;
            prgRamBytes = (work ? 64u << work : 0u) + mmc1NVRamBytes;
            batteryBacked = mmc1NVRamBytes != 0;
        }
    }
    if (vrcBoard) prgRamBytes = uint32_t(vrcBoard->ram) + vrcBoard->nvram;
    else if (vrcFamily && isNes2 && header.flags10 == 0u) prgRamBytes = 0u;
    if (namcoBoard) prgRamBytes = namcoBoard->sram;
    else if (mapper == 210u && (submapperNumber == 2u || (!batteryBacked && !isNes2))) prgRamBytes = 0;
    else if (mapper == 210u && isNes2 && header.flags10 == 0) prgRamBytes = 0;

    // G-101 RAM population is board-specific. Exact catalogued Ai Sensei PRG
    // (both CHR revisions) has 8 KiB WRAM; otherwise use explicit header data.
    if (mapper == 32u) {
        if (isNes2 && header.flags10 == 0u) prgRamBytes = 0u;
        else if (!isNes2 && !batteryBacked && header.prgRamSize == 0u)
            prgRamBytes = legacyAiSensei ? 8192u : 0u;
    }
    // VRC3 has a fixed optional 8 KiB PRG RAM aperture.
    if (mapper == 73u && isNes2 && header.flags10 == 0u) prgRamBytes = 0u;

    // Explicit BNROM-derived Union Bond boards may populate PRG RAM;
    // NINA register writes remain decoded independently of RAM population.
    // Keep ambiguous iNES mapper 34 backing and decode unchanged.
    if (mapper == 34u && isNes2) {
        const uint8_t work = header.flags10 & 0x0Fu, nv = header.flags10 >> 4;
        if ((work && nv) || work > 7u || nv > 7u) {
            std::cerr << "Unsupported mapper 34 PRG RAM geometry\n";
            valid = false; return;
        }
        prgRamBytes = work ? 64u << work : (nv ? 64u << nv : 0u);
        batteryBacked = nv != 0;
    }

    // Mapper 103 has two 8 KiB RAM windows; 40/108 map ROM at $6000.
    if (mapper == 103u) prgRamBytes = 16384u;
    if (mapper == 40u || mapper == 108u) { prgRamBytes = 0u; batteryBacked = false; }

    if (MapperKaiserFds::supported(mapper)) { prgRamBytes=mapper==125u?8192u:0u; batteryBacked=false; }

    // Legacy 16 KiB ExROM uses two 8 KiB chips, only the first retained.
    // Unknown legacy images otherwise keep the historical allocation.
    if (mapper == 5u && !isNes2 && batteryBacked)
        mmc5NVRamBytes = prgRamBytes == 16384u ? 8192u : prgRamBytes;
    batteryPrgRamBytes = mapper == 5u ? mmc5NVRamBytes :
        (mapper == 1u || mapper == 155u ? mmc1NVRamBytes : prgRamBytes);

    if (mapper==186u && isNes2 && header.flags10==0x0au) { prgRamBytes=65536u; batteryPrgRamBytes=0u; }
    if ((mapper==400u || mapper==3870u || mapper==256u) && isNes2 && header.flags10==0u) { prgRamBytes=0u; batteryPrgRamBytes=0u; }
    // Q-Ta chip 0 is external battery WRAM; chip 1 is adapter volatile WRAM.
    if (mapper==547u && isNes2 && header.flags10==0x77u) { prgRamBytes=16384u; batteryPrgRamBytes=8192u; }

    // Bandai serial EEPROM is not CPU-addressable PRG RAM. NES 2.0 byte 10
    // value $20 denotes 256 bytes of EEPROM; legacy iNES battery boards
    // cannot express EEPROM type, so treat mapper 16 battery as LZ93D50.
    const bool bandaiEeprom = mapper == 16 && submapperNumber != 4 &&
        (isNes2 ? (((header.flags10 >> 4) & 0x0Fu) == 2u) : batteryBacked);
    // Bandai hardware does not have generic PRG RAM except mapper 153.
    // NES 2.0 header PRG-NVRAM encodes serial EEPROMs, not WRAM, for 157/159.
    if (cataloguedNrom || mapper == 149 || mapper == 235 || mapper == 37 || mapper == 48 || mapper == 53 || mapper == 16 || mapper == 157 || mapper == 159 || mapper == 138 || mapper == 139 || mapper == 141 || mapper == 332 || legacySuper24) prgRamBytes = 0u;
    if ((vsZapper || vs126 || vs127 || vsXevious) && mapper == 206u) { prgRamBytes = 2048u; batteryPrgRamBytes = 0u; batteryBacked = false; }
    else if (mapper == 206u && (header.flags7 & 3u) == 0u) {
        // The standalone DxROM ASIC does not drive a $6000 RAM window.
        prgRamBytes=0u; batteryPrgRamBytes=0u;
    }
    if (vsUniSystem && mapper == 99u) { prgRamBytes = 2048u; batteryPrgRamBytes = batteryBacked ? 2048u : 0u; }
    if (legacyVsMmc1) { prgRamBytes = 2048u; batteryPrgRamBytes = 0u; batteryBacked = false; }
    // Sunsoft-3 arcade images have no established dedicated shared RAM jumper.
    if (vsUniSystem && mapper == 67u) { prgRamBytes = 0u; batteryPrgRamBytes = 0u; }
    if (mapper==176u && !legacySuper24) {
        const unsigned work=header.flags10&15u,nv=header.flags10>>4;
        if(isNes2){prgRamBytes=(work?64u<<work:0u)+(nv?64u<<nv:0u);batteryPrgRamBytes=nv?64u<<nv:0u;}
        else {prgRamBytes=submapperNumber==2u?32768u:8192u;batteryPrgRamBytes=batteryBacked?prgRamBytes:0u;}
    }
    if (mapper == 555u) {prgRamBytes=16384u;batteryPrgRamBytes=0u;}
    if (mapper == 236u || mapper == 289u || mapper == 290u || mapper == 299u || mapper == 300u || mapper == 314u || mapper == 319u || mapper == 331u) {prgRamBytes=0u;batteryPrgRamBytes=0u;}
    if (mapper == 27u || mapper == 175u || mapper == 355u) {prgRamBytes=0u;batteryPrgRamBytes=0u;}
    if(mapper==281u&&isNes2&&header.flags10==0)prgRamBytes=0;
    if (mapper == 283u || (mapper==215u&&submapperNumber==1u)) {prgRamBytes=0u;batteryPrgRamBytes=0u;}
    if (mapper == 259u || mapper == 291u) {prgRamBytes=0u;batteryPrgRamBytes=0u;}
    if (mapper == 116u || mapper == 219u) {prgRamBytes=0u;batteryPrgRamBytes=0u;}
    if (mapper == 261u || mapper == 265u || mapper == 285u || mapper == 286u) {prgRamBytes=0u;batteryPrgRamBytes=0u;}
    if (mapper == 30u || mapper == 31u || mapper == 63u || mapper == 143u || mapper == 148u || mapper == 154u || mapper == 212u || mapper == 213u || mapper == 214u || mapper == 217u || mapper == 218u || mapper == 221u) { prgRamBytes=0u; batteryPrgRamBytes=0u; }
    if (mapper == 59u) prgRamBytes = 0u; // T3H53/D1038 lacks WRAM.
    if (mapper == 140u) prgRamBytes = 0u; // Discrete latch, no WRAM.
    if (mapper == 115u || mapper == 248u) prgRamBytes = 0u; // SFC-02B family has registers, not WRAM.
    if (mapper == 241u && isNes2 && header.flags10 == 0u) prgRamBytes = 0u;
    // X1-005 has exactly 128 bytes of on-chip SRAM (mirrored at $7F80).
    // No external 8 KiB WRAM is present on mapper 80 or its mapper-207 board.
    // Restrict .SAV output to the physical region; old 8 KiB .SAV files are
    // still readable because the first 128 bytes retain the same layout.
    if (mapper == 80 || mapper == 207) prgRamBytes = 128u;
    // X1-017 (both historical mapper 82 and NES 2.0 mapper 552) contains
    // three permission-gated internal RAM windows totaling 2+2+1 KiB.
    if (mapper == 82 || mapper == 552) prgRamBytes = 5u * 1024u;
    // Fong Shen Bang mapper 246 has a single 2 KiB SRAM at $6800-$6FFF.
    if (mapper == 246 || mapper == 55) prgRamBytes = 2048u;
    // Mapper 242 has two electrically different boards. A battery-backed
    // FW-01/Waixing RPG board contains 8 KiB WRAM; ordinary multicarts have
    // no WRAM and use CHR write protection instead. Select by hardware
    // metadata, never by game filename, CRC or PRG contents.
    const bool waixing242 = mapper == 242 && batteryBacked;
    if (mapper == 242) prgRamBytes = waixing242 ? 8192u : 0u;
    if (mapper == 227u && chrBankCount == 0u) prgRamBytes = batteryBacked ? 8192u : 0u;
    if (mapper == 153) { prgRamBytes = 8192u; batteryBacked = true; }
    if (mapper == 159) batteryBacked = true; // dedicated X24C01 cartridge.
    const bool datachExternal = mapper == 157 &&
        (isNes2 ? (((header.flags10 >> 4) & 0x0Fu) == 1u) : batteryBacked);
    if (mapper == 157) batteryBacked = datachExternal;
    if (bandaiEeprom) batteryBacked = true;

    // Legacy iNES mapper-20 dumps contain the disk image after the 16-byte
    // header (and optional trainer), rather than PRG/CHR cartridge data.
    if (mapper == 20) {
        std::vector<uint8_t> diskPayload;
        const std::streampos payloadPos = ifs.tellg();
        ifs.clear();
        ifs.seekg(0, std::ios::end);
        const std::streampos payloadEnd = ifs.tellg();
        if (payloadPos != std::streampos(-1) && payloadEnd > payloadPos) {
            diskPayload.resize(size_t(payloadEnd - payloadPos));
            ifs.seekg(payloadPos, std::ios::beg);
            ifs.read(reinterpret_cast<char*>(diskPayload.data()), std::streamsize(diskPayload.size()));
        }
        bool qdFormat = lowerExtension(nesFilePath) == ".qd";
        initializeFds(diskPayload, qdFormat);
        return;
    }

    if (mapper == 17u || ffeMagicCard4m || ffeAdvancedLatch) {
        // Scratch RAM ($5000-$5FFF) plus the play-mode WRAM bank 0.
        prgRamBytes = 0x9000u + 0x80000u; // Scratch + WRAM + 512 KiB PRG DRAM.
        batteryBacked = false;
        batteryPrgRamBytes = 0;
    }
    if (mapper==561u) {
        prgRamBytes=8192u+uint32_t(bungPhysical16k)*16384u;
        batteryBacked=false;batteryPrgRamBytes=0;
    }
    if ((mapper == 6u || mapper == 8u) && !ffeAdvancedLatch) { prgRamBytes = 8192u + uint32_t(ffeLatchPhysicalBanks ? ffeLatchPhysicalBanks : prgBankCount) * 16384u; batteryBacked = false; batteryPrgRamBytes = 0; }
    if (mapper == 163u) {
        // FC-001: supported ROM populations, 8 KiB battery WRAM and CHR RAM.
        // Submapper 1 voice hardware and nonstandard RAM layouts are excluded.
        if (submapperNumber != 0u || hasTrainer || chrBankCount != 0u ||
            (prgBankCount != 32u && prgBankCount != 64u && prgBankCount != 128u) ||
            (isNes2 && (header.flags10 != 0x70u || header.padding[0] != 7u))) {
            std::cerr << "Unsupported Mapper 163 board geometry/submapper\n";valid=false;return;
        }
        prgRamBytes=8192u;batteryPrgRamBytes=8192u;batteryBacked=true;
    }
    if (mapper == 164u) {
        // Volatile SRAM is separate from the 512-byte 93C66 EEPROM.
        // Legacy iNES cannot describe the 0/2 KiB chip population; default
        // to a mirrored 2 KiB chip. Respect explicit NES 2.0 work RAM sizes.
        const uint8_t work = header.flags10 & 0x0fu;
        prgRamBytes = isNes2 ? (work ? 64u << work : 0u) : 2048u;
        batteryBacked = true;
        batteryPrgRamBytes = 0;
        if (submapperNumber != 0u || (prgBankCount != 32u && prgBankCount != 64u && prgBankCount != 128u) ||
            chrBankCount != 0u || (prgRamBytes != 0u && prgRamBytes != 2048u && prgRamBytes != 8192u)) {
            std::cerr << "Unsupported Mapper 164 board geometry/submapper\n"; valid = false; return;
        }
    }
    // Mapper 198: the currently tested 640 KiB battery-backed Waixing-F layout.
    // Other mapper-198 configurations are not yet validated.
    if (mapper == 198) {
        if (!isNes2 || submapperNumber != 0 || prgBankCount != 40 || chrBankCount != 0 ||
            header.flags10 != 0x76 || header.padding[0] != 7) { valid = false; return; }
        prgRamBytes = 12288; batteryPrgRamBytes = 8192; batteryBacked = true;
    }
    // Allocate cartridge work RAM before the mapper begins serving CPU reads.
    // Without this, every mapper's PRG_RAM_FLAG mapping silently reads as 0
    // and discards writes, including the $6000 test result channel used by
    // Blargg's MMC3/APU/CPU validation ROMs. The header-derived size above
    // was previously calculated but never applied to prgRam.
    // Famicom Jump II's boot code assumes non-zero battery WRAM on initial
    // power-up; an all-zero synthetic save hangs on a black screen. Real
    // uninitialized SRAM is undefined, so use erased ($FF) on first create.
    prgRam.assign(size_t(prgRamBytes), mapper == 153 ? 0xFFu : 0x00u);

    // Load PRG ROM
    const size_t prgBytes = size_t(prgBankCount) * 16384;
    prgMemory.resize(prgBytes);
    if (prgBytes > 0) {
        ifs.read(reinterpret_cast<char*>(prgMemory.data()), smallNromPrg ? 8192u : prgBytes);
        if (!ifs) {
            diagnostic.code = CIPHERNES_ROM_LOAD_IO;
            std::cerr << "Failed reading PRG data\n";
            valid = false;
            return;
        }
    }

    if (smallNromPrg) std::copy_n(prgMemory.begin(),8192u,prgMemory.begin()+8192u);

    // The SMC loads disk PRG data into physical writable DRAM. Keep the
    // original image immutable for hard reset and migration of older states.
    if (mapper == 17u || ffeMagicCard4m || ffeAdvancedLatch) {
        if (prgMemory.size() > 0x80000u) { valid = false; return; }
        ffeLegacyPrgPreload = !isNes2;
        restoreFfePrgDram();
    } else if (mapper == 6u || mapper == 8u || mapper==561u) {
        // Preserve existing image-derived bank geometry, but give the
        // FFE latch board writable, separately serialized PRG DRAM.
        restoreFfePrgDram();
    }

    // Load CHR ROM (or allocate CHR RAM if chrBanks == 0)
    const size_t chrBytes = size_t(chrBankCount) * 8192;
    if (chrBytes > 0) {
        chrMemory.resize(chrBytes);
        ifs.read(reinterpret_cast<char*>(chrMemory.data()), chrBytes);
        if (!ifs) {
            diagnostic.code = CIPHERNES_ROM_LOAD_IO;
            std::cerr << "Failed reading CHR data\n";
            valid = false;
            return;
        }
    } else {
        // CHR RAM. Action 53 mapper 28 exposes four banked 8KB pages.
        size_t chrRamBytes =
            (mapper == 6 || mapper == 8 || mapper == 28 || mapper == 29 || mapper == 30 || mapper == 96 || mapper==561u)
                ? 32768u
                : (mapper == 17 ? 262144u : ((mapper == 13 || mapper == 111) ? 16384u : 8192u));
        // Explicit NES 2.0 MMC1/MMC3 volatile CHR RAM geometry. Legacy iNES
        // remains at 8 KiB. CHR NVRAM persistence is not implemented here.
        if ((mapper == 1u || mapper == 155u || mapper == 4u) && isNes2 && (header.padding[0] >> 4) == 0u) {
            const uint8_t shift = header.padding[0] & 0x0Fu; // byte 11
            chrRamBytes = shift ? (size_t(64) << shift) : 0u;
            if (chrRamBytes > (mapper == 4u ? 262144u : 131072u)) {
                std::cerr << "Unsupported MMC1/MMC3 CHR RAM geometry\n";
                valid = false; return;
            }
        }
        // NROM's fixed 8 KiB aperture honors explicit volatile NES 2.0
        // population; legacy headers and unsupported CHR NVRAM are unchanged.
        if (mapper == 0u && isNes2 && (header.padding[0] >> 4) == 0u) {
            const uint8_t shift = header.padding[0] & 0x0Fu;
            chrRamBytes = shift ? (size_t(64) << shift) : 0u;
            if (chrRamBytes > 8192u) {
                std::cerr << "Unsupported NROM CHR RAM geometry\n";
                valid = false; return;
            }
        }
        // Discrete CHR bank latch D4-D7 can address up to 16 8 KiB
        // pages, irrespective of whether the installed memory is ROM or RAM.
        if ((mapper == 11u || mapper == 78u) && isNes2 && (header.padding[0] >> 4) == 0u) {
            const uint8_t shift = header.padding[0] & 0x0Fu;
            chrRamBytes = shift ? (size_t(64) << shift) : 0u;
            if (chrRamBytes > 131072u) {
                std::cerr << "Unsupported discrete CHR RAM geometry\n";
                valid = false; return;
            }
        }
        if (mapper == 28u && isNes2 && (header.padding[0] >> 4) == 0u) {
            const uint8_t shift = header.padding[0] & 0x0Fu;
            chrRamBytes = shift ? (size_t(64) << shift) : 0u;
            if (chrRamBytes > 32768u) {
                std::cerr << "Unsupported Action 53 CHR RAM geometry\n";
                valid = false; return;
            }
        }
        if ((mapper == 29u || mapper == 30u || (mapper==176u && !legacySuper24)) && isNes2) {
            const uint8_t shift = header.padding[0] & 0x0fu;
            chrRamBytes = shift ? size_t(64) << shift : 0u;
        }
        if (mapper==268u && isNes2 && submapperNumber==1u && header.padding[0]==12u) chrRamBytes=262144u;
        if (mapper==400u && isNes2 && header.padding[0]==9u) chrRamBytes=32768u;
        if (mapper==256u && isNes2 && header.padding[0]==0u) chrRamBytes=0u; // shared read-only ROM, not fabricated CHR-RAM
        if (mapper == 218u) chrRamBytes=2048u; // console CIRAM, shared pattern/nametable backing
        if (suppliedImage && absentChr) chrRamBytes = 0;
        chrMemory.resize(chrRamBytes, 0x00);
    }

    if (pairedProfile && pairedIdentity==pairedProfile->primary &&
        pairedProfile->layout==vs_dual_profiles::PrimaryLayout::ReversedChr) {
        // This exact verified legacy side contains both sockets; restore
        // physical order in memory, leaving the stored-image identity intact.
        if (chrBytes != 16384u) { valid=false; return; }
        std::swap_ranges(chrMemory.begin(),chrMemory.begin()+8192u,chrMemory.begin()+8192u);
    }

    // FFE images preload physical CHR RAM, even when the iNES header
    // describes the initial contents as CHR ROM. Keep a power-on image.
    if (mapper == 17u || ffeMagicCard4m || ffeAdvancedLatch) {
        if (ffeMagicCard4m) {
            if (chrBankCount) ffe4mChrPayload = chrMemory;
            chrMemory.assign(32768u, 0);
            restoreFfePrgDram();
        } else chrMemory.resize(262144u, 0);
        ffeInitialChr = chrMemory;
    } else if (mapper == 6u || mapper == 8u || mapper==561u) {
        if (chrMemory.size() < 32768u) chrMemory.resize(32768u, 0);
        ffeInitialChr = chrMemory;
    }

    // Legacy iNES cannot reliably describe MMC5 PCB population or battery.
    // Match independently catalogued PRG+CHR payloads, then use ordinary
    // physical RAM mapping. Explicit NES 2.0 declarations take precedence.
    if (mapper == 5u && !isNes2 && chrBankCount != 0) {
        const size_t payloadOffset = 16u + (hasTrainer ? 512u : 0u);
        if (wholeImage.size() >= payloadOffset + prgBytes + chrBytes) {
            auto board = mmc5LegacyBoard(crc32Bytes(wholeImage.data() + payloadOffset,
                                                    prgBytes + chrBytes));
            if (board == Mmc5Board::Unknown)
                board = mmc5ExactLegacyBoard(wholeImage.data(), wholeImage.size());
            if (board != Mmc5Board::Unknown) {
                const uint32_t nv = board == Mmc5Board::EWROM ? 32768u :
                    board == Mmc5Board::ELROM ? 0u : 8192u;
                const uint32_t work = board == Mmc5Board::ETROM ? 8192u : 0u;
                mmc5NVRamBytes = nv;
                batteryPrgRamBytes = nv;
                batteryBacked = nv != 0;
                prgRam.assign(nv + work, 0);
            }
        }
    }

    // iNES 1.0 has no way to express protected CNROM chip-select wiring.
    // Resolve only independently catalogued board metadata, never program behavior.
    // An explicit NES 2.0 submapper always takes precedence.
    bool cnrom185D0Pullup = false;
    if (mapper == 185u && chrBankCount == 1) {
        const size_t payloadOffset = 16u + (hasTrainer ? 512u : 0u);
        if (wholeImage.size() == payloadOffset + prgBytes + chrBytes) {
            const uint32_t crc = crc32Bytes(wholeImage.data() + payloadOffset, prgBytes + chrBytes);
            if (submapperNumber == 0) submapperNumber = cnrom185LegacySubmapper(crc);
            cnrom185D0Pullup = cnrom185BoardD0Pullup(crc);
        }
    }

    // Mixed CHR-ROM/CHR-RAM boards keep RAM electrically separate from ROM.
    // Sizes are physical board sizes, not inferred aliases into CHR-ROM.
    size_t mixedChrRamBytes = 0;
    switch (mapper) {
        case 74: mixedChrRamBytes = 2u * 1024u; break;
        case 192: mixedChrRamBytes = 4u * 1024u; break;
        case 77: mixedChrRamBytes = 6u * 1024u; break;
        case 119: mixedChrRamBytes = 8u * 1024u; break;
        case 165: mixedChrRamBytes = 4u * 1024u; break;
        case 547: case 555: mixedChrRamBytes = 8u * 1024u; break;
        case 176:
            if (legacySuper24) mixedChrRamBytes=8192u;
            else if(chrBankCount && isNes2 && (header.padding[0]&15u))
                mixedChrRamBytes=size_t(64u)<<(header.padding[0]&15u);
            break;
        case 195: mixedChrRamBytes = 4u * 1024u; break;
        case 199: mixedChrRamBytes = 8u * 1024u; break;
        default: break;
    }
    if (mixedChrRamBytes) chrRam.assign(mixedChrRamBytes, 0x00);

    switch (mapper) {
        case 0:
            mapperImpl = std::make_shared<Mapper000>(prgBankCount, chrBankCount, uint32_t(prgRam.size()), uint32_t(chrMemory.size()));
            break;
        case 1: case 155:
            mapperImpl = std::make_shared<Mapper001>(prgBankCount, chrBankCount, submapperNumber,
                mapper == 155u, uint32_t(prgRam.size()), mmc1NVRamBytes,
                uint32_t(chrBankCount == 0 ? chrMemory.size() : 0u), legacyVsMmc1);
            break;
        case 2:
            mapperImpl = std::make_shared<Mapper002>(prgBankCount, chrBankCount, submapperNumber, prgRamBytes);
            break;
        case 3:
            mapperImpl = std::make_shared<Mapper003>(prgBankCount, chrBankCount, submapperNumber, uint32_t(prgRam.size()));
            break;
        case 4:
            mapperImpl = std::make_shared<Mapper004>(prgBankCount, chrBankCount, prgRamBytes,
                explicitMmc6, mirror == Mirror::FOUR_SCREEN || (isNes2 && submapperNumber == 2),
                uint32_t(chrBankCount == 0 ? chrMemory.size() : 0u),
                isNes2 && submapperNumber == 3, isNes2 && submapperNumber == 5,
                metadataApplied && compatibilityId==ciphernes_compat::BlomquistIrqDemo,
                metadataApplied && compatibilityId==ciphernes_compat::HBlankDiagnosticFrameIrq);
            // NES 2.0 submapper 4 denotes alternate MMC3 IRQ behavior.
            // MMC6 (submapper 1) also uses the alternate IRQ behavior, as
            // documented by the original MMC6 IRQ diagnostic. Only exact
            // catalogued legacy iNES images use the hash fallback; NES 2.0
            // metadata and normalized UNIF boards are never overridden.
            if (explicitMmc6 || (isNes2 && submapperNumber == 4) ||
                (!isNes2 && !fromUnif && legacy_mmc3_irq_profiles::usesAlternate(
                    wholeImage.data(), wholeImage.size())))
                mapperImpl->setMmc3AlternateIrqRevision(true);
            break;
        case 100:
            mapperImpl = std::make_shared<MapperLegacy100>(prgBankCount,chrBankCount);
            break;
        case 5:
            mapperImpl = std::make_shared<Mapper005>(prgBankCount, chrBankCount, uint32_t(prgRam.size()), mmc5NVRamBytes);
            break;
        case 561:
            mapperImpl=std::make_shared<Mapper561>(bungPhysical16k,submapperNumber);break;
        case 6:
            if (ffeAdvancedLatch) {mapperImpl=std::make_shared<Mapper017>(prgBankCount,chrBankCount,mirror==Mirror::VERTICAL,false,submapperNumber);break;}
            mapperImpl = std::make_shared<Mapper006>(ffeLatchPhysicalBanks ? ffeLatchPhysicalBanks : prgBankCount, ffeLatchPhysicalBanks ? 4u : chrBankCount, 6, isNes2 ? submapperNumber : 1u);
            break;
        case 7:
            // Licensed AxROM has no work RAM. Explicit NES 2.0 RAM or a
            // legacy trainer-bearing conversion describes a RAM-backed variant.
            mapperImpl = std::make_shared<Mapper007>(prgBankCount, chrBankCount, submapperNumber,
                (isNes2 || hasTrainer) ? uint32_t(prgRam.size()) : 0u);
            break;
        case 8:
            mapperImpl = std::make_shared<Mapper006>(ffeLatchPhysicalBanks ? ffeLatchPhysicalBanks : prgBankCount, ffeLatchPhysicalBanks ? 4u : chrBankCount, 8);
            break;
        case 9:
            mapperImpl = std::make_shared<Mapper009>(prgBankCount, chrBankCount, mmcLatchRamBytes);
            break;
        case 10:
            mapperImpl = std::make_shared<Mapper010>(prgBankCount, chrBankCount, mmcLatchRamBytes);
            break;
        case 144:
            mapperImpl = std::make_shared<Mapper011>(prgBankCount, chrBankCount, 2);
            break;
        case 11:
            mapperImpl = std::make_shared<Mapper011>(prgBankCount, chrBankCount, submapperNumber, uint32_t(chrMemory.size()));
            break;
        case 12:
            if (ffeMagicCard4m) mapperImpl = std::make_shared<Mapper017>(prgBankCount, chrBankCount, mirror == Mirror::VERTICAL, true);
            else mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 12);
            break;
        case 13:
            mapperImpl = std::make_shared<Mapper013>(prgBankCount, chrBankCount);
            break;
        case 15:
            mapperImpl = std::make_shared<Mapper015>(prgBankCount, chrBankCount, mapper15Conversion || mapper15HistoricalChrOnly,
                (mapper15Conversion || isNes2) ? prgRamBytes : 0u);
            break;
        case 16:
            mapperImpl = std::make_shared<Mapper016>(prgBankCount, chrBankCount, submapperNumber, bandaiEeprom);
            break;
        case 153:
            mapperImpl = std::make_shared<Mapper016>(prgBankCount, chrBankCount, 5, false, 153);
            break;
        case 157:
            mapperImpl = std::make_shared<Mapper016>(prgBankCount, chrBankCount, 5, true, 157, datachExternal);
            break;
        case 159:
            mapperImpl = std::make_shared<Mapper016>(prgBankCount, chrBankCount, 5, true, 159);
            break;
        case 17:
            mapperImpl = std::make_shared<Mapper017>(prgBankCount, chrBankCount, mirror == Mirror::VERTICAL);
            break;
        case 18:
            mapperImpl = std::make_shared<Mapper018>(prgBankCount, chrBankCount, uint32_t(prgRam.size()));
            break;
        case 19:
            // Two old cartridge conversions omit the N163 nametable setup.
            // Apply fixed vertical CIRAM only to the full original image identities.
            mapperImpl = std::make_shared<Mapper019>(prgBankCount, chrBankCount,
                !isNes2 && !fromUnif &&
                ((wholeImage.size() == 262160u && ciphernes_image::sha256(wholeImage.data(),wholeImage.size()) == "49501516b1500cc10d02bc1a7457dba18731a221ad167253905b1d8000c91bbf") ||
                 (wholeImage.size() == 786464u && ciphernes_image::sha256(wholeImage.data(),wholeImage.size()) == "920f45136a1474750a043f15b12defa68c409cd457ceeafd06d999ae4972f439"))
                    ? Mapper019::LegacyFixedVerticalNametables : submapperNumber, !prgRam.empty());
            break;
        case 21:
            mapperImpl = std::make_shared<Mapper023>(prgBankCount, chrBankCount, 21, submapperNumber, uint32_t(prgRam.size()), isNes2 || vrcBoard != nullptr);
            break;
        case 22:
            mapperImpl = std::make_shared<Mapper022>(prgBankCount, chrBankCount);
            break;
        case 23:
            mapperImpl = std::make_shared<Mapper023>(prgBankCount, chrBankCount, 23, submapperNumber, uint32_t(prgRam.size()), isNes2 || vrcBoard != nullptr);
            break;
        case 24:
            mapperImpl = std::make_shared<MapperVrc6>(prgBankCount, chrBankCount, 24);
            break;
        case 25:
            mapperImpl = std::make_shared<Mapper023>(prgBankCount, chrBankCount, 25, submapperNumber, uint32_t(prgRam.size()), isNes2 || vrcBoard != nullptr);
            break;
        case 26:
            mapperImpl = std::make_shared<MapperVrc6>(prgBankCount, chrBankCount, 26);
            break;
        case 27:
            if (!isNes2 || submapperNumber || hasTrainer || batteryBacked || header.flags10 || prgBankCount!=2u || chrBankCount!=1u) {
                std::cerr<<"Unsupported CC-27 wiring or geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperCC27>();break;
        case 28:
            mapperImpl = std::make_shared<Mapper028>(prgBankCount, chrBankCount, uint32_t(prgRam.size()),
                uint32_t(chrBankCount == 0 ? chrMemory.size() : 0u));
            break;
        case 29:
            if (submapperNumber || hasTrainer || batteryBacked || (header.flags6&9u)!=1u || (header.flags7&3u) ||
                (isNes2 && (header.flags10!=0x07u || header.padding[0]!=0x09u)) ||
                !Mapper029::geometry(prgBankCount,chrBankCount,uint32_t(prgRam.size()),uint32_t(chrMemory.size()))) {
                std::cerr<<"Unsupported RET-CUFROM board geometry or metadata\n"; valid=false;return;
            }
            mapperImpl=std::make_shared<Mapper029>();break;
        case 30: {
            const bool vertical = (header.flags6 & 1u) != 0, alternate = (header.flags6 & 8u) != 0;
            const bool four = vertical && alternate && submapperNumber != 3u;
            if (chrBankCount || hasTrainer || (header.flags7 & 3u) || (isNes2 && (header.flags10 || (header.padding[0] >> 4))) ||
                !MapperUnrom512::geometry(prgBankCount, uint32_t(chrMemory.size()), submapperNumber, batteryBacked, four)) {
                std::cerr<<"Unsupported UNROM-512 board geometry\n"; valid=false; return;
            }
            mapperImpl=std::make_shared<MapperUnrom512>(prgBankCount,uint32_t(chrMemory.size()),submapperNumber,
                batteryBacked,vertical,alternate,prgMemory);
            break;
        }
        case 31:
            if (submapperNumber || chrBankCount || chrMemory.size()!=8192u || batteryBacked ||
                (isNes2 && header.flags10) || !Mapper031Board::geometry(prgBankCount)) { std::cerr<<"Unsupported Mapper 31 board geometry\n"; valid=false; return; }
            mapperImpl=std::make_shared<Mapper031Board>(prgBankCount);
            break;
        case 32:
            mapperImpl = std::make_shared<Mapper032>(prgBankCount, chrBankCount, submapperNumber, prgRamBytes);
            break;
        case 33:
        case 48:
            mapperImpl = std::make_shared<Mapper033>(prgBankCount, chrBankCount, mapper == 48);
            break;
        case 34:
            mapperImpl = std::make_shared<Mapper034>(prgBankCount, chrBankCount, submapperNumber,
                (isNes2 || bnromBoard) ? prgRamBytes : UINT32_MAX,
                !isNes2 && !fromUnif && hasTrainer &&
                legacy_mapper34_conversion::matches(wholeImage.data(),wholeImage.size()),
                !bnromBoard || bnromBoard->prgBusConflicts);
            break;
        case 125: case 302: case 305: case 306:
            mapperImpl = std::make_shared<MapperKaiserFds>(prgBankCount, mapper);
            break;
        case 40: case 103: case 108:
            mapperImpl = std::make_shared<MapperFdsConversion>(prgBankCount, chrBankCount, mapper, submapperNumber);
            break;
        case 41:
            mapperImpl = std::make_shared<MapperCommonBoards>(prgBankCount, chrBankCount, 41);
            break;
        case 42:
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 42);
            break;
        case 37:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 37);
            break;
        case 43:
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 43);
            break;
        case 44:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 44);
            break;
        case 45:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 45);
            break;
        case 46:
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 46);
            break;
        case 47:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 47);
            break;
        case 49:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 49);
            break;
        case 50:
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 50);
            break;
        case 51:
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 51);
            break;
        case 52:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 52);
            break;
        case 53: {
            // Historical dumps exist in both concatenation orders.  The menu
            // EPROM's first 32 KiB has a stable CRC used by established emulators.
            const size_t probeSize = std::min<size_t>(0x8000u, prgMemory.size());
            const bool menuFirst = probeSize == 0x8000u &&
                crc32Bytes(prgMemory.data(), probeSize) == 0x63794E25u;
            mapperImpl = std::make_shared<Mapper053>(prgBankCount, chrBankCount, menuFirst);
            break;
        }
        case 56:
            mapperImpl = std::make_shared<MapperKaiser202>(prgBankCount, chrBankCount, 56);
            break;
        case 57:
            mapperImpl = std::make_shared<MapperCommonBoards>(prgBankCount, chrBankCount, 57);
            break;
        case 58:
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 58);
            break;
        case 59:
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 59);
            break;
        case 60:
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 60);
            break;
        case 61:
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 61);
            break;
        case 62:
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 62);
            break;
        case 64:
        case 158:
            mapperImpl = std::make_shared<Mapper064>(prgBankCount, chrBankCount, mapper == 158);
            break;
        case 63: case 143: case 148: case 213: case 214: case 217: case 221:
            if (batteryBacked || hasTrainer || (header.flags7&3u) || (isNes2&&header.flags10) ||
                !MapperNewDiscrete::geometry(prgBankCount,chrBankCount,mapper,submapperNumber)) {
                std::cerr<<"Unsupported discrete board geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperNewDiscrete>(prgBankCount,chrBankCount,mapper,submapperNumber);
            break;
        case 154:
            if (batteryBacked || hasTrainer || submapperNumber || (header.flags7&3u) || (isNes2&&header.flags10) ||
                (prgBankCount!=2u&&prgBankCount!=4u&&prgBankCount!=8u) || (chrBankCount!=8u&&chrBankCount!=16u)){
                std::cerr<<"Unsupported Namcot 3453 board geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperNamcot3453>(prgBankCount,chrBankCount);break;
        case 156:
            if (hasTrainer||submapperNumber||(header.flags7&3u)||prgRamBytes!=8192u||
               (prgBankCount!=2u&&prgBankCount!=4u&&prgBankCount!=8u&&prgBankCount!=16u)||
               !chrBankCount||chrBankCount>64u||(chrBankCount&(chrBankCount-1u))){
                std::cerr<<"Unsupported Daou board geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperDaou156>(prgBankCount,chrBankCount,prgRamBytes);break;
        case 218:
            if (batteryBacked||hasTrainer||submapperNumber||(header.flags7&1u)||(isNes2&&header.flags10)||
                chrBankCount||chrMemory.size()!=2048u||(prgBankCount!=1u&&prgBankCount!=2u)){
                std::cerr<<"Unsupported shared CIRAM board geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperCiram218>(prgBankCount,(header.flags6&1u)!=0,(header.flags6&8u)!=0);break;
        case 65:
            mapperImpl = std::make_shared<Mapper065>(prgBankCount, chrBankCount);
            break;
        case 66: {
            const bool extendedChr = !isNes2 && !fromUnif && !hasTrainer &&
                prgBankCount == 8u && chrBankCount == 16u &&
                legacy_gxrom_profiles::usesExtendedChr(wholeImage.data(), wholeImage.size());
            mapperImpl = std::make_shared<Mapper066>(prgBankCount, chrBankCount,
                !extendedChr && (isNes2 || !legacy_gxrom_profiles::usesConflictFree(wholeImage.data(), wholeImage.size())),
                extendedChr);
            break;
        }
        case 67:
            mapperImpl = std::make_shared<Mapper067>(prgBankCount, chrBankCount);
            break;
        case 68:
            mapperImpl = std::make_shared<Mapper068>(prgBankCount, chrBankCount);
            break;
        case 69:
            mapperImpl = std::make_shared<Mapper069>(prgBankCount, chrBankCount);
            break;
        case 70:
        case 152:
            mapperImpl = std::make_shared<Mapper070>(prgBankCount, chrBankCount, mapper == 152);
            break;
        case 71:
            mapperImpl = std::make_shared<Mapper071>(prgBankCount, chrBankCount);
            break;
        case 72:
            mapperImpl = std::make_shared<MapperJalecoSimple>(prgBankCount, chrBankCount, 72);
            break;
        case 73:
            mapperImpl = std::make_shared<Mapper073>(prgBankCount, chrBankCount, prgRamBytes);
            break;
        case 74:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 74);
            break;
        case 75:
            mapperImpl = std::make_shared<Mapper075>(prgBankCount, chrBankCount, explicitVsVrc1);
            break;
        case 77:
            mapperImpl = std::make_shared<Mapper077>(prgBankCount, chrBankCount);
            break;
        case 78: {
            // NES 2.0 78.1 routes latch D3 directly to CIRAM A10; 78.3
            // selects H/V routing. Both legacy dumps can set header bit 3;
            // it is neither a reliable board identifier nor physical 4-screen RAM.
            // This one legacy identity matches the dumped JALECO JF-16 chips:
            // https://nescartdb.com/profile/view/3968/uchuusen-cosmo-carrier
            const bool cataloguedJf16 = !isNes2 && !fromUnif && !pairedMode &&
                header.flags6 == 0xE8u && header.flags7 == 0x40u &&
                prgBankCount == 8u && chrBankCount == 16u && wholeImage.size() == 262160u &&
                ciphernes_image::sha256(wholeImage.data(), wholeImage.size()) ==
                    "b9f46c956ca652a930d8f4d4d8a9abb23cece8a4b311159069a65cf33eb30b78";
            auto wiring = Mapper078::Wiring::LegacyUnspecified;
            if (submapperNumber == 1u || cataloguedJf16)
                wiring = Mapper078::Wiring::SingleScreen;
            else if (submapperNumber == 3u)
                wiring = Mapper078::Wiring::HorizontalVertical;
            mapperImpl = std::make_shared<Mapper078>(prgBankCount, chrBankCount, wiring, uint32_t(chrMemory.size()));
            break;
        }
        case 76:
            mapperImpl = std::make_shared<MapperNamco108>(prgBankCount, chrBankCount, 76);
            break;
        case 79:
            mapperImpl = std::make_shared<Mapper079>(prgBankCount, chrBankCount);
            break;
        case 80:
        case 207:
            mapperImpl = std::make_shared<Mapper080>(prgBankCount, chrBankCount, mapper == 207);
            break;
        case 82:
        case 552:
            mapperImpl = std::make_shared<Mapper082>(prgBankCount, chrBankCount, mapper == 552);
            break;
        case 83:
            mapperImpl = std::make_shared<Mapper083>(prgBankCount, chrBankCount);
            break;
        case 85:
            mapperImpl = std::make_shared<Mapper085>(prgBankCount, chrBankCount);
            break;
        case 86:
            mapperImpl = std::make_shared<MapperJalecoSimple>(prgBankCount, chrBankCount, 86);
            break;
        case 87:
            mapperImpl = std::make_shared<Mapper087>(prgBankCount, chrBankCount);
            break;
        case 88:
            mapperImpl = std::make_shared<MapperNamco108>(prgBankCount, chrBankCount, 88);
            break;
        case 89:
            mapperImpl = std::make_shared<MapperCommonBoards>(prgBankCount, chrBankCount, 89);
            break;
        case 90:
            mapperImpl = std::make_shared<MapperJY>(prgBankCount, chrBankCount, 90);
            break;
        case 91:
            mapperImpl = std::make_shared<Mapper091>(prgBankCount, chrBankCount);
            break;
        case 92:
            mapperImpl = std::make_shared<MapperJalecoSimple>(prgBankCount, chrBankCount, 92);
            break;
        case 93:
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 93);
            break;
        case 94:
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 94);
            break;
        case 95:
            mapperImpl = std::make_shared<MapperNamco108>(prgBankCount, chrBankCount, 95);
            break;
        case 96:
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 96);
            break;
        case 97:
            mapperImpl = std::make_shared<Mapper097>(prgBankCount, chrBankCount);
            break;
        case 99:
            mapperImpl = std::make_shared<Mapper099>(prgBankCount, chrBankCount, vsUniSystem, uint8_t(((standaloneSparseVs || (pairedProfile && pairedProfile->emptyFirstPrg)) ? 1u : 0u) | (suppliedImage ? absentPrgMask : 0u)), suppliedImage && absentChr);
            break;
        case 105:
            mapperImpl = std::make_shared<Mapper105>(prgBankCount, chrBankCount);
            break;
        case 107:
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 107);
            break;
        case 111:
            mapperImpl = std::make_shared<Mapper111>(prgBankCount, chrBankCount);
            break;
        case 112:
            mapperImpl = std::make_shared<MapperCommonBoards>(prgBankCount, chrBankCount, 112);
            break;
        case 113:
            mapperImpl = std::make_shared<Mapper113>(prgBankCount, chrBankCount);
            break;
        case 114:
        case 115:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, mapper);
            break;
        case 117:
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 117);
            break;
        case 116:
            if (hasTrainer || !MapperSomari116::geometry(prgBankCount,chrBankCount,submapperNumber)){
                std::cerr<<"Unsupported SOMARI-P board geometry or submapper\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperSomari116>(prgBankCount,chrBankCount,submapperNumber);break;
        case 118:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 118, false, prgRamBytes);
            break;
        case 119:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 119);
            break;
        case 120:
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 120);
            break;
        case 121:
            // A9711/A9713 known PRG geometries only.
            if (prgBankCount != 16u && prgBankCount != 32u) {
                std::cerr << "Unsupported Mapper 121 PRG geometry\n"; valid = false; return;
            }
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 121);
            break;
        case 123:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 123);
            break;
        case 128:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 128);
            break;
        case 129:
            // Legacy iNES assignment: electrically the same board as mapper 58.
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 58);
            break;
        case 130:
            mapperImpl = std::make_shared<Mapper130>(prgBankCount, chrBankCount);
            break;
        case 133:
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 133);
            break;
        case 149:
            if (submapperNumber != 0 || prgBankCount != 2u || chrBankCount != 2u) {
                std::cerr << "Unsupported Mapper 149 board geometry/submapper\n"; valid = false; return;
            }
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 149);
            break;
        case 140:
            mapperImpl = std::make_shared<MapperJalecoSimple>(prgBankCount, chrBankCount, 140);
            break;
        case 142:
            mapperImpl = std::make_shared<MapperKaiser202>(prgBankCount, chrBankCount, 142);
            break;
        case 151:
            mapperImpl = std::make_shared<Mapper075>(prgBankCount, chrBankCount, explicitVsVrc1);
            break;
        case 160:
            mapperImpl = std::make_shared<Mapper160>(prgBankCount, chrBankCount);
            break;
        case 161:
            // Legacy iNES assignment: duplicate of MMC1 (mapper 1).
            mapperImpl = std::make_shared<Mapper001>(uint8_t(prgBankCount), uint8_t(chrBankCount));
            break;
        case 162:
            if (hasTrainer || submapperNumber || chrBankCount || prgBankCount<2u ||
                (prgBankCount&(prgBankCount-1u)) || prgBankCount>128u ||
                prgRamBytes!=8192u || chrMemory.size()!=8192u) {
                std::cerr<<"Unsupported Waixing FS304 geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperWaixing162>(prgBankCount);break;
        case 163:
            mapperImpl = std::make_shared<Mapper163>(prgBankCount);
            break;
        case 164:
            mapperImpl = std::make_shared<Mapper164>(prgBankCount, chrBankCount, prgRamBytes);
            break;
        case 165:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 165);
            break;
        case 166:
            mapperImpl = std::make_shared<MapperAdditionalBoards>(prgBankCount, chrBankCount, 166);
            break;
        case 175:
            if (submapperNumber || hasTrainer || batteryBacked || prgBankCount!=16u || chrBankCount!=16u || (isNes2 && header.flags10)) {
                std::cerr<<"Unsupported KS-122 geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperKaiser175>(prgBankCount,chrBankCount);break;
        case 176: {
            if (legacySuper24) { mapperImpl=std::make_shared<MapperMmc3Variant>(prgBankCount,chrBankCount,176);break; }
            const size_t ram=chrBankCount?chrRam.size():chrMemory.size();
            if (hasTrainer || (header.flags7&3u) || (isNes2&&(header.padding[0]>>4)) ||
                !Mapper8025::geometry(prgBankCount,chrBankCount,submapperNumber,prgRamBytes,uint32_t(ram))){
                std::cerr<<"Unsupported 8025 board geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<Mapper8025>(prgBankCount,chrBankCount,submapperNumber,prgRamBytes,uint32_t(ram));
            break;
        }
        case 178:
            if (hasTrainer || submapperNumber || !MapperEducation178::geometry(prgBankCount,chrBankCount,prgRamBytes) || chrMemory.size()!=8192u) {
                std::cerr<<"Unsupported Mapper 178 board geometry or accessory\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperEducation178>(prgBankCount,chrBankCount,prgRamBytes);break;
        case 180:
            mapperImpl = std::make_shared<Mapper180>(prgBankCount, chrBankCount);
            break;
        case 182:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 182);
            break;
        case 184:
            mapperImpl = std::make_shared<Mapper184>(prgBankCount, chrBankCount);
            break;
        case 185:
            mapperImpl = std::make_shared<Mapper185>(prgBankCount, chrBankCount, submapperNumber, cnrom185D0Pullup);
            break;
        case 187:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 187);
            break;
        case 188:
            mapperImpl = std::make_shared<Mapper188>(prgBankCount, chrBankCount);
            break;
        case 189:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 189);
            break;
        case 192:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 192);
            break;
        case 193:
            // Preserve measured TC-112 legacy startup; honor explicitly
            // specified NES 2.0 vertical power-on wiring. The mapper
            // latch can still change arrangement after guest writes.
            mapperImpl = std::make_shared<Mapper193>(prgBankCount, chrBankCount,
                isNes2 && mirror == Mirror::VERTICAL);
            break;
        case 195:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 195);
            break;
        case 196:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 196);
            break;
        case 198:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 198);
            break;
        case 199:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 199);
            break;
        case 200:
            mapperImpl = std::make_shared<MapperCommonBoards>(prgBankCount, chrBankCount, 200);
            break;
        case 201:
            mapperImpl = std::make_shared<MapperCommonBoards>(prgBankCount, chrBankCount, 201);
            break;
        case 202:
            mapperImpl = std::make_shared<MapperCommonBoards>(prgBankCount, chrBankCount, 202);
            break;
        case 203:
            mapperImpl = std::make_shared<MapperCommonBoards>(prgBankCount, chrBankCount, 203);
            break;
        case 204:
            mapperImpl = std::make_shared<MapperCommonBoards>(prgBankCount, chrBankCount, 204);
            break;
        case 205:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 205);
            break;
        case 206:
            if (vsZapper || vs126 || vs127 || vsXevious) {
                if (!vs_ppu::valid(vsPpu)) { std::cerr << "Unsupported Mapper 206 Vs. PPU\n"; valid=false; return; }
                mapperImpl = std::make_shared<MapperNamco108>(prgBankCount, chrBankCount, 206, vs126 ? 126u : (vs127 ? 127u : (vsXevious ? MapperNamco108::XeviousProtection : 0u)));
            } else if (!vsUniSystem && (header.flags7 & 3u)==0u && !batteryBacked &&
                       (!isNes2 || header.flags10==0u) &&
                       MapperDxROM::geometry(prgBankCount,chrBankCount,submapperNumber)) {
                mapperImpl = std::make_shared<MapperDxROM>(prgBankCount,chrBankCount,submapperNumber==1u);
            } else { std::cerr << "Unsupported Mapper 206 board profile\n"; valid=false; return; }
            break;
        case 208:
            if (submapperNumber != 0) { std::cerr << "Unsupported Mapper 208 submapper\n"; valid = false; return; }
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 208);
            break;
        case 210:
            mapperImpl = std::make_shared<Mapper210>(prgBankCount, chrBankCount, submapperNumber, batteryBacked || !prgRam.empty(), uint32_t(prgRam.size()));
            break;
        case 209:
        case 211:
            mapperImpl = std::make_shared<MapperJY>(prgBankCount, chrBankCount, mapper);
            break;
        case 212: {
            const bool partialMenu=metadataApplied &&
                (compatibilityId==ciphernes_compat::Archival79 || compatibilityId==ciphernes_compat::Archival80) &&
                prgBankCount==1u && chrBankCount==1u && !hasTrainer;
            if (submapperNumber || batteryBacked || (isNes2 && header.flags10) ||
                (!partialMenu && !Mapper212::geometry(prgBankCount,chrBankCount))) {
                std::cerr<<"Unsupported Mapper 212 board geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<Mapper212>(prgBankCount,chrBankCount,partialMenu);
            break;
        }
        case 215:
            if (submapperNumber==1u) {
                if (hasTrainer||batteryBacked||header.flags10||prgBankCount!=128u||chrBankCount!=256u) {
                    std::cerr<<"Unsupported UNL-8237A geometry\n";valid=false;return;
                }
                mapperImpl=std::make_shared<Mapper8237A>(prgBankCount,chrBankCount);break;
            }
            if (submapperNumber != 0) { std::cerr << "Unsupported Mapper 215 submapper\n"; valid = false; return; }
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 215);
            break;
        case 219:
            if(hasTrainer || !MapperA9461_219::geometry(prgBankCount,chrBankCount,submapperNumber)){
                std::cerr<<"Unsupported A9461 board geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperA9461_219>(prgBankCount,chrBankCount);break;
        case 222:
            mapperImpl = std::make_shared<Mapper222>(prgBankCount, chrBankCount);
            break;
        case 224:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 224);
            break;
        case 225:
            mapperImpl = std::make_shared<MapperMulticart>(prgBankCount, chrBankCount, 225);
            break;
        case 226:
            mapperImpl = std::make_shared<MapperMulticart>(prgBankCount, chrBankCount, 226);
            break;
        case 227:
            // Exact legacy concatenated 32-game image, not the CHR-RAM 810449 board.
            mapperImpl = std::make_shared<MapperMulticart>(prgBankCount, chrBankCount, 227, prgRamBytes,
                !isNes2 && !fromUnif && wholeImage.size() == 786448u &&
                ciphernes_image::sha256(wholeImage.data(), wholeImage.size()) ==
                    "7a3b7469056972c01ba36ef4bd9fc817a65e3a7bafd56c6e6535d6d7497f13c7");
            break;
        case 228:
            mapperImpl = std::make_shared<MapperMulticart>(prgBankCount, chrBankCount, 228);
            break;
        case 229:
            mapperImpl = std::make_shared<MapperMulticart>(prgBankCount, chrBankCount, 229);
            break;
        case 230:
            mapperImpl = std::make_shared<MapperMulticart>(prgBankCount, chrBankCount, 230);
            break;
        case 231:
            mapperImpl = std::make_shared<MapperMulticart>(prgBankCount, chrBankCount, 231);
            break;
        case 233:
            // This exact legacy dump is a concatenated reset-selected NROM
            // collection, not the generic 42-in-1 data-latch board.
            mapperImpl = std::make_shared<MapperMulticart>(prgBankCount, chrBankCount, 233, 0,
                !isNes2 && !fromUnif && wholeImage.size() == 786448u &&
                ciphernes_image::sha256(wholeImage.data(), wholeImage.size()) ==
                    "87f5111d08640ab2aa4b59a04b733ad2579208e65cd9f34fe5c9f82156729a83");
            break;
        case 234:
            mapperImpl = std::make_shared<Mapper234>(prgBankCount, chrBankCount);
            break;
        case 235:
            if (submapperNumber != 0 || (prgBankCount != 128u && !(prgBankCount==256u&&(isNes2||legacyGolden260||legacy235Wrap))) || chrBankCount != 0u) {
                std::cerr << "Unsupported Mapper 235 board geometry/submapper\n"; valid = false; return;
            }
            mapperImpl = std::make_shared<MapperMulticart>(prgBankCount, chrBankCount, 235);
            break;
        case 240:
            mapperImpl = std::make_shared<MapperMulticart>(prgBankCount, chrBankCount, 240);
            break;
        case 241:
            mapperImpl = std::make_shared<MapperMulticart>(prgBankCount, chrBankCount, 241, prgRamBytes);
            break;
        case 242:
            mapperImpl = std::make_shared<MapperCommonBoards>(prgBankCount, chrBankCount, 242, waixing242);
            break;
        case 134:
            if (hasTrainer || submapperNumber || !MapperOuter134::geometry(prgBankCount,chrBankCount,prgRamBytes)){
                std::cerr<<"Unsupported Mapper 134 board geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperOuter134>(prgBankCount,chrBankCount,prgRamBytes);break;
        case 138:
        case 139:
        case 141:
        case 55:
        case 150:
        case 243:
            mapperImpl = std::make_shared<MapperCommonBoards>(prgBankCount, chrBankCount, mapper, false, 0, legacySachenChrOrder);
            break;
        case 244:
            mapperImpl = std::make_shared<MapperMulticart>(prgBankCount, chrBankCount, 244);
            break;
        case 245:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 245, isNes2 && submapperNumber == 0u);
            break;
        case 246:
            mapperImpl = std::make_shared<MapperCommonBoards>(prgBankCount, chrBankCount, 246);
            break;
        case 248:
            // Obsolete duplicate assignment; NESdev specifies mapper 115 hardware.
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 115);
            break;
        case 249:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 249);
            break;
        case 250:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 250);
            break;
        case 251:
            // Obsolete iNES assignment; same board/register wiring as mapper 45.
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 45);
            break;
        case 252:
            // Waixing VRC4 board: an 8 KiB work-RAM aperture independent of
            // ROM banking. Honor an explicit NES 2.0 unpopulated aperture.
            mapperImpl = std::make_shared<Mapper252>(prgBankCount, chrBankCount,
                isNes2 && header.flags10 == 0u ? 0u : static_cast<uint32_t>(prgRam.size()));
            break;
        case 254:
            mapperImpl = std::make_shared<MapperMmc3Variant>(prgBankCount, chrBankCount, 254);
            break;
        case 255:
            mapperImpl = std::make_shared<MapperMulticart>(prgBankCount, chrBankCount, 255);
            break;
        case 260:
            if (submapperNumber || hasTrainer || !MapperHP260::geometry(prgBankCount,chrBankCount,prgRamBytes)) {
                std::cerr<<"Unsupported HP260 board geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperHP260>(prgBankCount,chrBankCount,prgRamBytes);break;
        case 261: case 265: case 285: case 286:
            if (hasTrainer || batteryBacked || !MapperArchivalMulticarts::geometry(prgBankCount,chrBankCount,mapper,submapperNumber)) {
                std::cerr<<"Unsupported archival multicart board geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperArchivalMulticarts>(prgBankCount,chrBankCount,mapper,submapperNumber);break;
        case 355: {
            if (!isNes2 || submapperNumber || hasTrainer || batteryBacked || prgBankCount!=2u || chrBankCount ||
                header.flags10 || header.padding[0]!=7u || header.padding[3]!=1u || wholeImage.size()!=16u+32768u+1024u) {
                std::cerr<<"Mapper 355 requires complete 32 KiB PRG, 8 KiB CHR RAM and 1024-byte PIC16C54 firmware\n";valid=false;return;
            }
            auto board=std::make_shared<MapperPic355>(wholeImage.data()+16u+32768u,1024u);
            if (!board->imageValid()) {std::cerr<<"Invalid 12-bit PIC firmware words\n";valid=false;return;}
            mapperImpl=board;break;
        }
        case 104:
            if (hasTrainer || batteryBacked || submapperNumber || prgBankCount!=80u ||
                chrBankCount || prgRamBytes!=8192u || chrMemory.size()!=8192u) {
                std::cerr<<"Unsupported Pegasus 5-in-1 board geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperPegasus104>();break;
        case 281:
            if (!isNes2 || hasTrainer || submapperNumber || batteryBacked || header.flags10 ||
                (prgBankCount!=32u&&prgBankCount!=64u) || chrBankCount!=prgBankCount*2u) {
                std::cerr<<"Unsupported JY 281 board geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperJY>(prgBankCount,chrBankCount,281u);break;
        case 366:
            if (!isNes2 || hasTrainer || submapperNumber || batteryBacked || header.flags10!=7u ||
                prgBankCount!=32u || chrBankCount!=64u || prgRamBytes!=8192u) {
                std::cerr<<"Unsupported GN-45 board geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperGn366>();break;
        case 126: {
            if (hasTrainer || batteryBacked || submapperNumber || prgBankCount!=128u || chrBankCount!=128u ||
                prgRamBytes!=8192u || (isNes2 && header.flags10!=7u)) {
                std::cerr<<"Unsupported TEC9719 126 geometry\n";valid=false;return;
            }
            const bool oldOrder=!isNes2 && ciphernes_image::sha256(wholeImage.data(),wholeImage.size())==
                "1c74160bcd68be0151913d1b66d0be233585967d9029023f999037ee3655346b";
            mapperImpl=std::make_shared<MapperTec126>(prgBankCount,chrBankCount,oldOrder,
                metadataApplied && compatibilityId==ciphernes_compat::Tec126LegacyLatch);break;
        }
        case 268:
            if (!isNes2 || submapperNumber!=1u || hasTrainer || prgBankCount!=128u || chrBankCount ||
                prgRamBytes!=8192u || chrMemory.size()!=262144u ||
                header.padding[0]!=12u || header.flags10!=(batteryBacked?0x70u:7u)) {
                std::cerr<<"Unsupported COOLBOY submapper 1 geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperCoolboy268>();break;
        case 369:
            if (!isNes2 || hasTrainer || batteryBacked || submapperNumber || prgBankCount!=32u ||
                chrBankCount!=48u || header.flags10!=7u || header.padding[0]) {
                std::cerr<<"Unsupported N49C-300 geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperParty369>();break;
        case 329:
            if (!fromUnif || hasTrainer || submapperNumber || prgBankCount!=64u || chrBankCount ||
                prgRamBytes!=32768u || chrMemory.size()!=8192u ||
                header.flags10!=(batteryBacked?0x90u:9u)) {
                std::cerr<<"Unsupported EDU2000 geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperEdu329>();break;
        case 283:
            if (!fromUnif || hasTrainer || batteryBacked || submapperNumber || chrBankCount || chrMemory.size()!=8192u ||
                (prgBankCount!=17u&&prgBankCount!=20u)) {
                std::cerr<<"Unsupported GS-Tetris chip geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperTetris283>(prgBankCount);break;
        case 520:
            // Documented VRC4e multicart: 512 KiB PRG, banked 8 KiB
            // CHR-RAM whose selected bit3 drives PRG A18. Explicit volatile
            // WRAM geometry only; never infer a battery or foreign runtime.
            if (!isNes2 || submapperNumber || hasTrainer || batteryBacked ||
                prgBankCount!=32u || chrBankCount || chrMemory.size()!=8192u ||
                header.padding[0]!=7u || (header.flags10!=0u && header.flags10!=7u)) {
                std::cerr<<"Unsupported VRC4e 520 board geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<Mapper023>(prgBankCount,chrBankCount,520u,2u,uint32_t(prgRam.size()),true);break;
        case 186:
            // Complete supplied SBX-01 firmware geometry. The no-cassette
            // transport does not supply invented tape data or IRQs.
            if (!isNes2 || submapperNumber || hasTrainer || batteryBacked ||
                header.flags10!=0x0au || header.padding[0]!=7u || mirror!=Mirror::FOUR_SCREEN ||
                !Mapper186::geometry(prgBankCount,chrBankCount,uint32_t(prgRam.size()),uint32_t(chrMemory.size()))) {
                std::cerr<<"Unsupported StudyBox firmware board geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<Mapper186>();break;
        case 256:
            if (!metadataApplied || !ciphernes_compat::isOneBusVt02(compatibilityId) || !isNes2 ||
                submapperNumber!=(ciphernes_compat::isVt03SportsBoard(compatibilityId)?4u:(ciphernes_compat::isOneBusWaixing(compatibilityId)?1u:(ciphernes_compat::isOneBusVt02Swapped(compatibilityId)?2u:0u))) || hasTrainer || batteryBacked || header.flags10 || header.padding[0] || !prgRam.empty() ||
                !(ciphernes_compat::isOneBusWaixing(compatibilityId)?(prgBankCount==16&&chrBankCount==32):MapperVt02::geometry(prgBankCount,chrBankCount))) {
                diagnostic.code=CIPHERNES_ROM_LOAD_UNSUPPORTED_MAPPER;
                std::cerr<<"VT02/OneBus needs an explicit supported separate-console mode\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperVt02>(prgBankCount,submapperNumber==2u,submapperNumber==1u?chrBankCount:0u,ciphernes_compat::isOneBusVt03(compatibilityId),submapperNumber==4u);break;
        case 3870:
            // Historical RAINBOW512 prototype board, distinct from mapper682.
            // Exact physical geometry, local offline serial controller only.
            if (!isNes2 || submapperNumber || hasTrainer || (header.flags6&0x09u) || (header.flags7&3u) ||
                header.flags10 || header.padding[0]!=7u || !MapperRainbow512::geometry(prgBankCount,chrBankCount,uint32_t(chrMemory.size()),uint32_t(prgRam.size()),batteryBacked)) {
                std::cerr<<"Unsupported historical RAINBOW512 prototype geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperRainbow512>(prgMemory);break;
        case 400:
            if (!isNes2 || submapperNumber || hasTrainer || batteryBacked || header.flags10 ||
                header.padding[0]!=9u || !Mapper400::geometry(prgBankCount,chrBankCount,uint32_t(prgRam.size()),uint32_t(chrMemory.size()))) {
                std::cerr<<"Unsupported retroUSB XMAS LCD cartridge geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<Mapper400>(prgBankCount);break;
        case 547:
            // Explicit NES2 Q-Ta adapter plus its 40-pin educational cartridge.
            if (!isNes2 || submapperNumber || hasTrainer || !batteryBacked ||
                header.flags10!=0x77u || header.padding[0]!=7u ||
                !Mapper547::geometry(prgBankCount,chrBankCount,uint32_t(prgRam.size()),uint32_t(chrRam.size()))) {
                std::cerr<<"Unsupported Q-Ta adapter geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<Mapper547>();break;
        case 528:
            if (hasTrainer || submapperNumber || prgBankCount!=24u || chrBankCount!=64u || prgRamBytes!=8192u ||
                (isNes2&&header.flags10!=(batteryBacked?0x70u:7u))) {
                std::cerr<<"Unsupported UNL-831128C geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperRugby528>();break;
        case 291:
            if (!isNes2 || submapperNumber || hasTrainer || batteryBacked ||
                header.flags10 || header.padding[0] || prgBankCount!=16u || chrBankCount!=64u) {
                std::cerr<<"Unsupported NT-639 board geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperNt639>();break;
        case 259: case 287: case 348:
            if (hasTrainer || batteryBacked || (mapper==259u?prgRamBytes!=0u:prgRamBytes!=8192u) ||
                !MapperUnifMmc3::geometry(mapper,prgBankCount,chrBankCount,submapperNumber)) {
                std::cerr<<"Unsupported outer-latch MMC3 board geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperUnifMmc3>(prgBankCount,chrBankCount,mapper);break;
        case 236: case 289: case 290: case 299: case 300: case 314: case 319: case 331:
            if (hasTrainer || batteryBacked || (isNes2&&header.flags10) ||
                !MapperUnifDiscrete::geometry(mapper,prgBankCount,chrBankCount,submapperNumber) ||
                (!chrBankCount&&chrMemory.size()!=8192u)) {
                std::cerr<<"Unsupported discrete multicart PCB geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperUnifDiscrete>(prgBankCount,chrBankCount,mapper,mapper==319u&&fromUnif);break;
        case 555:
            if (!isNes2 || submapperNumber || hasTrainer || batteryBacked || prgBankCount!=32u || chrBankCount!=32u ||
                header.flags10!=8u || header.padding[0]!=7u || header.padding[3]) {
                std::cerr<<"Unsupported Campus Challenge reproduction PCB geometry\n";valid=false;return;
            }
            mapperImpl=std::make_shared<MapperEvent2_555>();break;
        case 332:
            // Base WS board only; do not claim extended variants.
            if (prgBankCount != 8u || chrBankCount != 8u || submapperNumber != 0u) {
                std::cerr << "Unsupported Mapper 332 geometry or submapper\n";
                valid = false; return;
            }
            mapperImpl = std::make_shared<Mapper332>(prgBankCount, chrBankCount);
            break;
        case 232:
            mapperImpl = std::make_shared<Mapper232>(prgBankCount, chrBankCount, submapperNumber);
            break;
        default:
            diagnostic.code = CIPHERNES_ROM_LOAD_UNSUPPORTED_MAPPER;
            std::cerr << "Unsupported mapper: " << int(mapper) << " (0x" << std::hex << int(mapper) << std::dec << ")\n";
            mapperImpl.reset();
            valid = false;
            return;
    }

    mapperCapabilities = mapperImpl->capabilities();
    mapperUsesCpuClock = mapperImpl->usesCpuClock();
    mapperUsesPpuClock = mapperImpl->usesPpuClock();
    mapperUsesPpuFetchHooks = (mapperCapabilities & MAPPER_CAP_PPU_FETCH_HOOKS) != 0;
    mapperCanAssertIrq = (mapperCapabilities & MAPPER_CAP_IRQ) != 0;
    mapperUsesScanline = (mapperCapabilities & MAPPER_CAP_SCANLINE) != 0;
    mapperUsesPpuAddressBus = (mapperCapabilities & MAPPER_CAP_PPU_ADDRESS_BUS) != 0;
    mapperControlsMirroring = (mapperCapabilities & MAPPER_CAP_MIRRORING) != 0;
    mapperHandlesExternalNametables = (mapperCapabilities &
        (MAPPER_CAP_NAMETABLE | MAPPER_CAP_ATTRIBUTE | MAPPER_CAP_PPU_DIRECT |
         MAPPER_CAP_PPU_ADDR_LATCH | MAPPER_CAP_PPU_OBSERVE)) != 0;
    mapperImpl->reset(true);

    // Setup and load/create SRAM save file if cartridge has battery-backed PRG-RAM.
    if (!isolated && batteryBacked && (batteryPrgRamBytes || mapperImpl->persistentRamSize())) {
        initSaveFilePath(metadataApplied ? identityPath+".metadata-"+std::to_string(compatibilityId)+".nes" : identityPath);
        loadOrCreateSave();
    }

    if (!isolated && mapper == 157) {
        // The Datach reader/adapter EEPROM is a shared accessory, not a
        // subcartridge. Keep its data distinct from optional game EEPROM.
        ensureDirExists("Saves");
        // Optional override is useful for portable deployments and isolated
        // test environments; default path is shared by all Datach games.
        const char* datachPath = std::getenv("CIPHERNES_DATACH_SAVE_PATH");
        sharedSaveFilePath = (datachPath && datachPath[0]) ? datachPath : "Saves/Datach_Main_Unit.SAV";
        loadSharedSave();
    }
    valid = true;
}


void Cartridge::installBungCpuTrainer(uint8_t* cpuRam, size_t size) const {
    if (mapper==561u && trainerAddress<0x0800u && !trainer.empty() &&
        size_t(trainerAddress)+trainer.size()<=size)
        std::copy(trainer.begin(),trainer.end(),cpuRam+trainerAddress);
}

void Cartridge::restoreFfePrgDram() {
    // NES 2.0 disk images specify the hardware preload; the remaining
    // DRAM starts at our deterministic zero power-on value. For ambiguous
    // legacy images retain CP052's payload-mirrored initialization, but
    // each physical page is independent after the preload.
    if ((mapper == 6u || mapper == 8u || mapper==561u) && !ffeAdvancedLatch) {
        std::copy(prgMemory.begin(), prgMemory.end(), prgRam.begin() + 0x2000u);
        return;
    }
    auto first = prgRam.begin() + 0x9000u;
    std::fill(first, prgRam.end(), 0);
    if (prgMemory.empty()) return;
    if (ffeAdvancedLatch && prgBankCount==2u) {
        // CNROM-256 mode maps only 32 KiB bank 3; this format contains exactly
        // that fixed CPU window. Uninitialized physical pages remain distinct.
        std::copy(prgMemory.begin(),prgMemory.end(),first+0x18000u);return;
    }
    for (size_t pos = 0; pos < 0x80000u; pos += prgMemory.size()) {
        const size_t count = std::min(prgMemory.size(), size_t(0x80000u) - pos);
        std::copy_n(prgMemory.begin(), count, first + pos);
        if (!ffeLegacyPrgPreload) break;
    }
    if (ffeMagicCard4m) std::copy(ffe4mChrPayload.begin(), ffe4mChrPayload.end(), first + 0x40000u);
}

void Cartridge::clearAudioTesterAssistedChrRam() {
    // Only the exact opted-in NROM CHR-RAM utility. A profile transition
    // cannot carry the permissive writes into a strict power-cycle session.
    if (compatibilityImageId()==ciphernes_compat::AudioTester13LegacyWriter && mapper==0 && chrBankCount==0) {
        std::fill(chrMemory.begin(),chrMemory.end(),0);
        std::fill(chrRam.begin(),chrRam.end(),0);
    }
}

void Cartridge::resetMapper(bool hardReset) {
    if (mapperImpl) mapperImpl->reset(hardReset);
    if (hardReset && (mapper == 17u || mapper == 6u || mapper == 8u || mapper==561u || ffeMagicCard4m)) {
        std::fill(prgRam.begin(), prgRam.end(), 0);
        restoreFfePrgDram();
        if (!ffeInitialChr.empty()) chrMemory = ffeInitialChr;
        const uint16_t base = (mapper == 17u || ffeMagicCard4m || ffeAdvancedLatch) ? 0x5000u : 0x6000u;
        if (trainerAddress >= base && size_t(trainerAddress - base) + trainer.size() <= prgRam.size())
            std::copy(trainer.begin(), trainer.end(), prgRam.begin() + (trainerAddress - base));
    } else if (hardReset && mapperImpl && trainer.size() == 512 && trainerAddress == 0) {
        // Initialize only electrically mapped work RAM, without CPU writes to
        // mapper registers or synthesizing an instruction pointer override.
        // Preflight the whole window so partially mapped pages are never patched.
        uint32_t offsets[512];
        bool mappedRam = true;
        for (unsigned i = 0; i < 512; ++i) {
            uint32_t addr = 0;
            if (!mapperImpl->cpuMapRead(uint16_t(0x7000u + i), addr) ||
                !(addr & Mapper::PRG_RAM_FLAG) || (addr & ~Mapper::PRG_RAM_FLAG) >= prgRam.size()) {
                mappedRam = false; break;
            }
            offsets[i] = addr & ~Mapper::PRG_RAM_FLAG;
        }
        if (mappedRam) for (unsigned i = 0; i < 512; ++i) prgRam[offsets[i]] = trainer[i];
    }
    // The disk-loader initializes these specific SMC registers before
    // handing off to the converted game/trainer. Scratch RAM caches the
    // corresponding writes. Keep the modeled reset register state coherent
    // with the documented cached values, also on the existing soft reset.
    if (mapper == 17u || ffeMagicCard4m || ffeAdvancedLatch) {
        prgRam[0x500u] = ffeMagicCard4m || ffeAdvancedLatch ? 0x42u : 0x47u;
        const unsigned pages = unsigned(prgBankCount) * 2u;
        for (unsigned i=0;i<4;++i)
            prgRam[0x504u+i] = uint8_t(pages >= 4u-i ? pages-4u+i : 0u);
    }
}

bool Cartridge::isDiskSystem() const { return mapperImpl && mapperImpl->isDiskSystem(); }
uint32_t Cartridge::diskSideCount() const { return mapperImpl ? mapperImpl->diskSideCount() : 0u; }
uint32_t Cartridge::currentDiskSide() const { return mapperImpl ? mapperImpl->currentDiskSide() : 0xFFFFFFFFu; }
bool Cartridge::insertDiskSide(uint32_t side) { return mapperImpl && mapperImpl->insertDiskSide(side); }
void Cartridge::ejectDisk() { if (mapperImpl) mapperImpl->ejectDisk(); }

Cartridge::~Cartridge() {
    // Persist SRAM on shutdown
    flushSave();
}

void Cartridge::initSaveFilePath(const std::string& nesFilePath) {
    // The frontend selects the platform-specific user-data directory.
    const std::string savesDir = "Saves";
    ensureDirExists(savesDir);

    const std::string stem = romStemFromPath(nesFilePath);
    // Save files are relative to the user-data directory, never the program.
    saveFilePath = savesDir + std::string(1, pathSep()) + stem + ".SAV";
}

void Cartridge::loadOrCreateSave() {
    if (!batteryBacked || saveFilePath.empty()) return;
    const size_t chipBytes = mapperImpl ? mapperImpl->persistentRamSize() : 0;
    const size_t savePrgBytes = std::min(batteryPrgRamBytes, prgRam.size());
    std::ifstream ifs(saveFilePath.c_str(), std::ios::binary);
    if (ifs.good()) {
        if (mapper == 246 && prgRam.size() == 2048u) {
            // Convert saves from CipherNES <= CP009: the formerly oversized
            // 8 KiB buffer stored $6800-$6FFF in bytes $0800-$0FFF.
            ifs.seekg(0, std::ios::end);
            const std::streampos size = ifs.tellg();
            ifs.clear();
            ifs.seekg(size >= std::streampos(8192) ? 2048 : 0, std::ios::beg);
        }
        size_t readPrgBytes = savePrgBytes;
        bool oldShortMmc5Save = false;
        if (mapper == 5u && savePrgBytes > 8192u && chipBytes == 1024u) {
            ifs.seekg(0, std::ios::end);
            const auto length = ifs.tellg();
            ifs.seekg(0, std::ios::beg);
            if (length == std::streamoff(8192u + chipBytes)) {
                readPrgBytes = 8192u;
                oldShortMmc5Save = true;
            }
        }
        if (readPrgBytes)
            ifs.read(reinterpret_cast<char*>(prgRam.data()), std::streamsize(readPrgBytes));
        // Support legacy .SAV files containing only PRG RAM: an absent chip
        // RAM trailer leaves the mapper's initialized chip RAM untouched.
        if (chipBytes) {
            std::vector<uint8_t> extra(chipBytes);
            ifs.clear();
            // CP016 saved all PRG RAM, even volatile banks. Locate an old
            // trailing chip-RAM block without sacrificing existing saves.
            ifs.seekg(0, std::ios::end);
            const std::streamoff fileBytes = ifs.tellg();
            const size_t extraStart = oldShortMmc5Save ? readPrgBytes : (mapper == 5u && savePrgBytes < prgRam.size() &&
                fileBytes >= std::streamoff(prgRam.size() + chipBytes))
                ? prgRam.size() : savePrgBytes;
            ifs.seekg(std::streamoff(extraStart), std::ios::beg);
            const bool oldMmc5SaveWithoutExRam = mapper == 5u &&
                savePrgBytes < prgRam.size() && fileBytes == std::streamoff(prgRam.size());
            if (!oldMmc5SaveWithoutExRam && ((mapper != 164u && mapper != 30u) || fileBytes == std::streamoff(chipBytes)) &&
                ifs.read(reinterpret_cast<char*>(extra.data()), std::streamsize(chipBytes)))
                mapperImpl->restorePersistentRam(extra.data(), extra.size());
        }
    } else {
        std::ofstream ofs(saveFilePath.c_str(), std::ios::binary | std::ios::trunc);
        if (ofs) {
            if (savePrgBytes)
                ofs.write(reinterpret_cast<const char*>(prgRam.data()), std::streamsize(savePrgBytes));
            if (chipBytes) {
                std::vector<uint8_t> extra(chipBytes);
                mapperImpl->copyPersistentRam(extra.data(), extra.size());
                ofs.write(reinterpret_cast<const char*>(extra.data()), std::streamsize(extra.size()));
            }
        }
    }
    prgRamDirty = false;
    if (mapperImpl) mapperImpl->clearPersistentRamDirty();
}

size_t Cartridge::sessionBatterySize() const {
    return batteryBacked && mapperImpl ? std::min(batteryPrgRamBytes,prgRam.size())+mapperImpl->persistentRamSize() : 0;
}
bool Cartridge::sessionBattery(uint8_t* bytes,size_t size,bool restore) {
    if(!mapperImpl || !bytes || size!=sessionBatterySize() || !size) return false;
    size_t ram=std::min(batteryPrgRamBytes,prgRam.size()), extra=size-ram;
    if(restore) {
        if(ram) std::copy_n(bytes,ram,prgRam.data());
        if(extra) mapperImpl->restorePersistentRam(bytes+ram,extra);
    } else {
        if(ram) std::copy_n(prgRam.data(),ram,bytes);
        if(extra) mapperImpl->copyPersistentRam(bytes+ram,extra);
    }
    return true;
}
void Cartridge::flushSave() {
    if (mapperImpl) mapperImpl->flushPersistentData();
    flushSharedSave();
    if (!batteryBacked || saveFilePath.empty()) return;
    const size_t chipBytes = mapperImpl ? mapperImpl->persistentRamSize() : 0;
    const size_t savePrgBytes = std::min(batteryPrgRamBytes, prgRam.size());
    if (!prgRamDirty && !(mapperImpl && mapperImpl->persistentRamDirty())) return;

    std::ofstream ofs(saveFilePath.c_str(), std::ios::binary | std::ios::trunc);
    if (ofs) {
        if (savePrgBytes)
            ofs.write(reinterpret_cast<const char*>(prgRam.data()), std::streamsize(savePrgBytes));
        if (chipBytes) {
            std::vector<uint8_t> extra(chipBytes);
            mapperImpl->copyPersistentRam(extra.data(), extra.size());
            ofs.write(reinterpret_cast<const char*>(extra.data()), std::streamsize(extra.size()));
        }
        if (ofs.good()) {
            prgRamDirty = false;
            if (mapperImpl) mapperImpl->clearPersistentRamDirty();
        }
    }
}

bool Cartridge::exportMotherboardCiram(uint8_t* out) const {
    if(!out||!mapperImpl)return false;
    switch(mapper){
      case 5:static_cast<const Mapper005*>(mapperImpl.get())->exportMotherboardCiram(out);return true;
      case 19:static_cast<const Mapper019*>(mapperImpl.get())->exportMotherboardCiram(out);return true;
      case 158:static_cast<const Mapper064*>(mapperImpl.get())->exportMotherboardCiram(out);return true;
      case 207:static_cast<const Mapper080*>(mapperImpl.get())->exportMotherboardCiram(out);return true;
      case 218:if(chrMemory.size()==2048u){std::copy_n(chrMemory.begin(),2048,out);return true;}return false;
      default:return false;
    }
}
bool Cartridge::importMotherboardCiram(const uint8_t* in) {
    if(!in||!mapperImpl)return false;
    switch(mapper){
      case 5:static_cast<Mapper005*>(mapperImpl.get())->importMotherboardCiram(in);return true;
      case 19:static_cast<Mapper019*>(mapperImpl.get())->importMotherboardCiram(in);return true;
      case 158:static_cast<Mapper064*>(mapperImpl.get())->importMotherboardCiram(in);return true;
      case 207:static_cast<Mapper080*>(mapperImpl.get())->importMotherboardCiram(in);return true;
      case 218:if(chrMemory.size()==2048u){std::copy_n(in,2048,chrMemory.begin());return true;}return false;
      default:return false;
    }
}
bool Cartridge::flushForVirtualSwap() {
    flushSave();
    return (!batteryBacked || (!prgRamDirty && !(mapperImpl&&mapperImpl->persistentRamDirty()))) &&
           !(mapperImpl && mapperImpl->sharedPersistentRamDirty());
}

bool Cartridge::setKaraokeInput(uint8_t pressed, bool level) {
    auto* karaoke = dynamic_cast<Mapper188*>(mapperImpl.get());
    if (!karaoke || !valid || pressed>3u) return false;
    karaoke->setMicrophoneInput(pressed, level);
    return true;
}

bool Cartridge::queueDatachBarcode(const std::string& digits) {
    return mapperImpl && mapperImpl->queueDatachBarcode(digits);
}

void Cartridge::loadSharedSave() {
    if (!mapperImpl || sharedSaveFilePath.empty()) return;
    const size_t count = mapperImpl->sharedPersistentRamSize();
    if (!count) return;
    std::ifstream file(sharedSaveFilePath.c_str(), std::ios::binary);
    if (file) {
        std::vector<uint8_t> chip(count);
        if (file.read(reinterpret_cast<char*>(chip.data()), std::streamsize(count)))
            mapperImpl->restoreSharedPersistentRam(chip.data(),chip.size());
    } else {
        std::ofstream output(sharedSaveFilePath.c_str(), std::ios::binary|std::ios::trunc);
        if (output) {
            std::vector<uint8_t> chip(count);
            mapperImpl->copySharedPersistentRam(chip.data(),chip.size());
            output.write(reinterpret_cast<const char*>(chip.data()),std::streamsize(chip.size()));
        }
    }
    mapperImpl->clearSharedPersistentRamDirty();
}
void Cartridge::flushSharedSave() {
    if (!mapperImpl || sharedSaveFilePath.empty() ||
        !mapperImpl->sharedPersistentRamDirty()) return;
    const size_t count=mapperImpl->sharedPersistentRamSize();
    if (!count) return;
    std::vector<uint8_t> chip(count);
    mapperImpl->copySharedPersistentRam(chip.data(),chip.size());
    std::ofstream file(sharedSaveFilePath.c_str(),std::ios::binary|std::ios::trunc);
    if (file) {
        file.write(reinterpret_cast<const char*>(chip.data()),std::streamsize(count));
        if (file.good()) mapperImpl->clearSharedPersistentRamDirty();
    }
}

bool Cartridge::vt03Enabled() const {
    return mapper==256u&&mapperImpl&&static_cast<const MapperVt02*>(mapperImpl.get())->isVt03();
}
uint8_t Cartridge::vt03Control() const {
    return vt03Enabled()?static_cast<const MapperVt02*>(mapperImpl.get())->videoControl():0u;
}
uint8_t Cartridge::vt03Pattern(uint16_t addr,uint8_t kind,uint8_t attr,unsigned plane)const {
    uint32_t m=0;
    if(!vt03Enabled()||!static_cast<const MapperVt02*>(mapperImpl.get())->mapVt03Plane(addr,kind,attr,plane,m))return 0u;
    if(m==Mapper::CHR_OPEN_BUS)return uint8_t(addr);
    return m<prgMemory.size()?prgMemory[m]:0u;
}
Cartridge::Mirror Cartridge::mirroring() const {
    if (vsUniSystem) return Mirror::FOUR_SCREEN; // arcade motherboard bypasses mapper CIRAM wiring
    if (mapperImpl && (mapperCapabilities & MAPPER_CAP_MIRRORING)) {
        uint8_t ovr = mapperImpl->mirroringOverride();
        if (ovr != 0xFF) {
            if (ovr == 0) return Mirror::HORIZONTAL;
            if (ovr == 1) return Mirror::VERTICAL;
            if (ovr == 2) return Mirror::FOUR_SCREEN;
            if (ovr == 3) return Mirror::ONE_SCREEN_LO;
            if (ovr == 4) return Mirror::ONE_SCREEN_HI;
        }
    }
    return mirror;
}

namespace {
// The kiosk piggybacks MMC5 and its existing cartridge capability dispatch.
// Standard NES cartridge read/write/pattern paths do not inspect kiosk state.
class MapperDemoBoy final : public Mapper005 {
    ciphernes_demoboy::CaptureBoard& board;
public:
    MapperDemoBoy(uint8_t p,uint8_t c,uint32_t ram,ciphernes_demoboy::CaptureBoard& b)
        :Mapper005(p,c,ram,0,true),board(b){}
    uint32_t capabilities()const override {
        return Mapper005::capabilities()|MAPPER_CAP_PPU_DIRECT|MAPPER_CAP_CPU_PARTIAL_BUS;
    }
    bool cpuReadDirect(uint16_t addr,uint8_t& data) override {
        if(addr<=0x1fff){data=board.cpuRamRead(addr);return true;}
        if(addr==0x4016){data=board.read4016(data);return true;}
        return Mapper005::cpuReadDirect(addr,data);
    }
    bool cpuPeekDirect(uint16_t addr,uint8_t& data) const override {
        if(addr<=0x1fff){data=board.cpuRamRead(addr);return true;}
        if(addr==0x4016){data=board.read4016(data);return true;}
        return Mapper005::cpuPeekDirect(addr,data);
    }
    bool cpuWriteDirect(uint16_t addr,uint8_t data) override {
        if(addr<=0x1fff){board.cpuRamWrite(addr,data);return true;}
        if(addr==0x4016){board.write4016(data);return true;}
        return Mapper005::cpuWriteDirect(addr,data);
    }
    bool ppuReadDirect(uint16_t addr,uint8_t& data) override {
        uint32_t mapped=0;
        if(addr>0x1fff||!Mapper005::ppuMapRead(addr,mapped))return false;
        if(!board.chrRead(mapped,data))data=uint8_t(addr);
        return true;
    }
    bool irqState() const override {return board.irq()||Mapper005::irqState();}
    void cpuClock()override{board.clockIrq();Mapper005::cpuClock();}
};
}
bool Cartridge::attachDemoBoyBoard(ciphernes_demoboy::CaptureBoard* board) {
    if(mapper!=5||!valid||!board||chrMemory.size()!=32768||prgMemory.size()!=16384)return false;
    mapperImpl=std::make_shared<MapperDemoBoy>(prgBankCount,chrBankCount,uint32_t(prgRam.size()),*board);
    mapperCapabilities=mapperImpl->capabilities();
    mapperImpl->reset(true);
    return true;
}

bool Cartridge::irqState() const {
    return (mapperCapabilities & MAPPER_CAP_IRQ) && mapperImpl && mapperImpl->irqState();
}

void Cartridge::irqClear() {
    if (mapperImpl) mapperImpl->irqClear();
}

void Cartridge::scanline() {
    if ((mapperCapabilities & MAPPER_CAP_SCANLINE) && mapperImpl) mapperImpl->scanline();
}

bool Cartridge::motherboardRamReadPassive() const {
    return (mapper==0 || mapper==1 || mapper==4)
        && (mapperCapabilities & MAPPER_CAP_CPU_RAM_READ_PASSIVE)
        && !(mapperCapabilities & (MAPPER_CAP_CPU_OBSERVE | MAPPER_CAP_CPU_DIRECT |
                                  MAPPER_CAP_CPU_READ_FILTER | MAPPER_CAP_CPU_PARTIAL_BUS))
        && !isVsUniSystem() && !usesVsZapper();
}

bool Cartridge::usesCpuClock() const {
    return mapperUsesCpuClock;
}

void Cartridge::cpuClock() {
    if (mapperImpl) mapperImpl->cpuClock();
}

void Cartridge::cpuClockEx(uint64_t masterClock, uint16_t cpuAddressBus, bool cpuIsWriteCycle, bool dmaActive) {
    if (mapperImpl) mapperImpl->cpuClockEx(masterClock, cpuAddressBus, cpuIsWriteCycle, dmaActive);
}

bool Cartridge::usesPpuClock() const {
    return mapperUsesPpuClock;
}

void Cartridge::ppuClock(int16_t scanline, int16_t cycle, uint64_t masterClock) {
    if (mapperImpl) mapperImpl->ppuClock(scanline, cycle, masterClock);
}

void Cartridge::beforePpuFetch(uint16_t addr, uint8_t kind, int16_t scanline, int16_t cycle, uint64_t masterClock) {
    if (mapperImpl) mapperImpl->beforePpuFetch(addr, kind, scanline, cycle, masterClock);
}

void Cartridge::afterPpuFetch(uint16_t addr, uint8_t kind, int16_t scanline, int16_t cycle, uint64_t masterClock, uint8_t data) {
    if (mapperImpl) mapperImpl->afterPpuFetch(addr, kind, scanline, cycle, masterClock, data);
}

void Cartridge::ppuAddressBus(uint16_t addr) {
    if (mapperUsesPpuAddressBus && mapperImpl) mapperImpl->ppuAddressBus(addr);
}

bool Cartridge::setMmc3AlternateIrqRevision(bool alternate) {
    if (mapper != 4 || !mapperImpl) return false;
    mapperImpl->setMmc3AlternateIrqRevision(alternate);
    return true;
}

void Cartridge::observeInternalCpuRead(uint16_t addr, uint8_t data) {
    if (mapper == 5 && mapperImpl) mapperImpl->afterCpuRead(addr, data);
}

bool Cartridge::cpuRead(uint16_t addr, uint8_t& data, bool readOnly, uint8_t openBus) {
    if (!mapperImpl) return false;
    // Ordinary 16/32 KiB NROM has a fixed, passive PRG address decoder.
    // Retain the general mapper path for unusual geometry (including
    // NROM-368), absent/short images, observed reads and all lower addresses.
    if (mapper == 0 && addr >= 0x8000u &&
        mapperCapabilities == MAPPER_CAP_CPU_RAM_READ_PASSIVE &&
        (prgBankCount == 1 || prgBankCount == 2)) {
        const uint32_t offset=addr & (prgBankCount == 1 ? 0x3fffu : 0x7fffu);
        data=offset<prgMemory.size() ? prgMemory[offset] : 0x00u;
        return true;
    }
    // MMC5 read-only accesses must not acknowledge IRQs or snoop PCM/NMI.
    // Sachen ASIC register reads are side-effect-free and drive only D0-D2.
    // Namco 163 sound RAM peeks must not advance the chip address.
    // Other mappers retain their existing debugger semantics.
    const bool peek = readOnly && (mapper == 5 || mapper == 19 || mapper == 30 || mapper == 3870 || mapper == 111 || mapper == 150 || mapper == 175 || mapper == 188 || mapper == 243 || (mapper == 206 && (mapperCapabilities & MAPPER_CAP_CPU_DIRECT)));
    const bool observe = !peek && (mapperCapabilities & MAPPER_CAP_CPU_OBSERVE) != 0;
    if (observe) mapperImpl->beforeCpuRead(addr);

    if (mapperCapabilities & MAPPER_CAP_CPU_PARTIAL_BUS) data = openBus;
    if ((mapperCapabilities & MAPPER_CAP_CPU_DIRECT) && (peek ? mapperImpl->cpuPeekDirect(addr, data) : mapperImpl->cpuReadDirect(addr, data))) {
        if (mapperCapabilities & MAPPER_CAP_CPU_READ_FILTER) mapperImpl->cpuFilterRead(addr, data);
        if (observe) mapperImpl->afterCpuRead(addr, data);
        return true;
    }

    uint32_t mapped = 0;
    if (mapperImpl->cpuMapRead(addr, mapped)) {
        if (!peek && mapper == 28) CN_TRACE("M28_CPU_MAP_READ", addr, mapped);
        if (mapped & 0x80000000u) {
            uint32_t idx = mapped & 0x7FFFFFFFu;
            data = (idx < prgRam.size()) ? prgRam[idx] : 0x00;
        } else {
            data = (mapped < prgMemory.size()) ? prgMemory[mapped] : 0x00;
        }
        if (mapperCapabilities & MAPPER_CAP_CPU_READ_FILTER) mapperImpl->cpuFilterRead(addr, data);
        if (observe) mapperImpl->afterCpuRead(addr, data);
        return true;
    }
    return false;
}

bool Cartridge::cpuWrite(uint16_t addr, uint8_t data) {
    if (!mapperImpl) return false;
    // SMC write-only register shadows are physical scratch-RAM bytes.
    // Observe writes on the CPU bus without claiming the internal device's
    // address or changing its normal side effects.
    if (mapper == 17u || ffeMagicCard4m || ffeAdvancedLatch) {
        if (addr >= 0x2000u && addr < 0x4000u)
            prgRam[0x800u + (addr & 7u)] = data;
        else if (addr >= 0x4000u && addr <= 0x4015u)
            prgRam[addr - 0x4000u] = data;
        else if (addr >= 0x4500u && addr <= 0x451Fu)
            prgRam[0x500u + (addr - 0x4500u)] = data;
    }
    const bool observe = (mapperCapabilities & MAPPER_CAP_CPU_OBSERVE) != 0;
    if (observe) mapperImpl->beforeCpuWrite(addr, data);

    if ((mapperCapabilities & MAPPER_CAP_CPU_DIRECT) && mapperImpl->cpuWriteDirect(addr, data)) {
        if (observe) mapperImpl->afterCpuWrite(addr, data);
        return true;
    }

    uint8_t mapperData = data;
    if ((mapperCapabilities & MAPPER_CAP_BUS_CONFLICT) && addr >= 0x8000u) {
        uint32_t conflictMapped = 0;
        if (mapperImpl->cpuMapRead(addr, conflictMapped) &&
            (conflictMapped & Mapper::PRG_RAM_FLAG) == 0 && conflictMapped < prgMemory.size()) {
            // AGCI-50282 has a series resistor on CPU D0: ROM D0 wins.
            const uint8_t romData = prgMemory[conflictMapped];
            mapperData = uint8_t((mapperData | (mapper == 144u ? 1u : 0u)) & romData);
        }
    }

    uint32_t mapped = 0;
    if (mapperImpl->cpuMapWrite(addr, mapped, mapperData)) {
        CN_TRACE("MAPPER_WRITE", addr, data, mapperData, mapped, mapper, static_cast<unsigned>(mirroring()));
        if (mapped & 0x80000000u) {
            uint32_t idx = mapped & 0x7FFFFFFFu;
            if (idx < prgRam.size()) {
                prgRam[idx] = data;
                if (batteryBacked && idx < batteryPrgRamBytes) prgRamDirty = true;
            }
        } else {
            // Writes to PRG ROM are ignored.
            (void)data;
        }
        if (observe) mapperImpl->afterCpuWrite(addr, data);
        return true;
    }
    return false;
}

bool Cartridge::supportsPassiveSpritePresentation() const {
    // Direct/generated CHR, fetch-context mapping and read-triggered latches
    // cannot be represented by an ordinary passive address translation.
    constexpr uint32_t unsupported = MAPPER_CAP_PPU_DIRECT | MAPPER_CAP_PPU_FETCH_HOOKS |
        MAPPER_CAP_PPU_OBSERVE | MAPPER_CAP_PPU_ADDR_LATCH;
    return mapperImpl && !(mapperCapabilities & unsupported) && mapper != 256u;
}

bool Cartridge::peekSpritePattern(uint16_t addr, uint8_t& data) {
    if (addr >= 0x2000 || !supportsPassiveSpritePresentation()) return false;
    uint32_t mapped=0;
    // ppuMapRead translates an address; no before/after read hooks, fetch
    // callbacks, address-bus observation or latch clocks are allowed here.
    if (!mapperImpl->ppuMapRead(addr,mapped) || mapped==Mapper::CHR_OPEN_BUS ||
        mapped==Mapper::CHR_OPEN_BUS_D0_PULLUP) return false;
    if (mapped & Mapper::CHR_RAM_FLAG) {
        const uint32_t i=mapped&0x3fffffffu;
        data=i<chrRam.size()?chrRam[i]:0;
    } else data=mapped<chrMemory.size()?chrMemory[mapped]:0;
    return true;
}

bool Cartridge::ppuRead(uint16_t addr, uint8_t& data) {
    if (!mapperImpl) return false;
    const bool observe = (mapperCapabilities & MAPPER_CAP_PPU_OBSERVE) != 0;
    if (observe) mapperImpl->beforePpuRead(addr);

    if ((mapperCapabilities & MAPPER_CAP_ATTRIBUTE) && (addr & 0x3FFFu) >= 0x2000u &&
        (addr & 0x03FFu) >= 0x03C0u && mapperImpl->attributeRead(addr, data)) {
        if (observe) mapperImpl->afterPpuRead(addr, data);
        return true;
    }
    if ((mapperCapabilities & MAPPER_CAP_NAMETABLE) && (addr & 0x3FFFu) >= 0x2000u &&
        mapperImpl->nametableRead(addr, data)) {
        if (observe) mapperImpl->afterPpuRead(addr, data);
        return true;
    }

    if ((mapperCapabilities & MAPPER_CAP_NAMETABLE) &&
        (addr & 0x3FFFu) >= 0x2000u && (addr & 0x3FFFu) < 0x3F00u) {
        uint32_t ntMapped = 0;
        if (mapperImpl->nametableMapRead(addr, ntMapped)) {
            if (ntMapped & Mapper::CHR_RAM_FLAG) {
                const uint32_t idx = ntMapped & 0x3FFFFFFFu;
                data = (idx < chrRam.size()) ? chrRam[idx] : 0;
            } else {
                data = (ntMapped < chrMemory.size()) ? chrMemory[ntMapped] : 0;
            }
            if (observe) mapperImpl->afterPpuRead(addr, data);
            return true;
        }
    }

    if ((mapperCapabilities & MAPPER_CAP_PPU_DIRECT) && mapperImpl->ppuReadDirect(addr, data)) {
        if (observe) mapperImpl->afterPpuRead(addr, data);
        return true;
    }

    uint32_t mapped = 0;
    if (mapperImpl->ppuMapRead(addr, mapped)) {
        if (mapped == Mapper::CHR_OPEN_BUS || mapped == Mapper::CHR_OPEN_BUS_D0_PULLUP) {
            // AD0-AD7 retain the low address during an undriven external read.
            data = uint8_t(addr) | (mapped == Mapper::CHR_OPEN_BUS_D0_PULLUP ? 1u : 0u);
        } else if (mapped & Mapper::CHR_RAM_FLAG) {
            const uint32_t idx = mapped & 0x3FFFFFFFu;
            data = (idx < chrRam.size()) ? chrRam[idx] : 0x00;
        } else if (mapper==256u&&!chrBankCount) {
            // OneBus selects the same physical read-only chip from CPU and PPU.
            data = (mapped < prgMemory.size()) ? prgMemory[mapped] : 0x00;
        } else {
            data = (mapped < chrMemory.size()) ? chrMemory[mapped] : 0x00;
        }
        CN_TRACE("CHR_READ", addr, mapped, data, mapper);
        // MMC2/MMC4 latch on the completed pattern fetch, not before it.
        if (addr <= 0x1FFFu && (mapperCapabilities & MAPPER_CAP_PPU_ADDR_LATCH))
            mapperImpl->ppuAddressLatch(addr);
        if (observe) mapperImpl->afterPpuRead(addr, data);
        return true;
    }
    return false;
}

bool Cartridge::ppuWrite(uint16_t addr, uint8_t data) {
    if (!mapperImpl) return false;
    const bool observe = (mapperCapabilities & MAPPER_CAP_PPU_OBSERVE) != 0;
    if (observe) mapperImpl->beforePpuWrite(addr, data);

    if ((mapperCapabilities & MAPPER_CAP_ATTRIBUTE) && (addr & 0x3FFFu) >= 0x2000u &&
        (addr & 0x03FFu) >= 0x03C0u && mapperImpl->attributeWrite(addr, data)) {
        if (observe) mapperImpl->afterPpuWrite(addr, data);
        return true;
    }
    if ((mapperCapabilities & MAPPER_CAP_NAMETABLE) && (addr & 0x3FFFu) >= 0x2000u &&
        mapperImpl->nametableWrite(addr, data)) {
        if (observe) mapperImpl->afterPpuWrite(addr, data);
        return true;
    }

    if ((mapperCapabilities & MAPPER_CAP_NAMETABLE) &&
        (addr & 0x3FFFu) >= 0x2000u && (addr & 0x3FFFu) < 0x3F00u) {
        uint32_t ntMapped = 0;
        if (mapperImpl->nametableMapWrite(addr, ntMapped)) {
            if (ntMapped & Mapper::CHR_RAM_FLAG) {
                const uint32_t idx = ntMapped & 0x3FFFFFFFu;
                if (idx < chrRam.size()) chrRam[idx] = data;
            } else if ((chrBankCount == 0 || mapper == 17u || ffeMagicCard4m || ffeAdvancedLatch) && ntMapped < chrMemory.size()) {
                chrMemory[ntMapped] = data;
            }
            if (observe) mapperImpl->afterPpuWrite(addr, data);
            return true;
        }
    }

    if ((mapperCapabilities & MAPPER_CAP_PPU_DIRECT) && mapperImpl->ppuWriteDirect(addr, data)) {
        if (observe) mapperImpl->afterPpuWrite(addr, data);
        return true;
    }

    uint32_t mapped = 0;
    if (mapperImpl->ppuMapWrite(addr, mapped, data)) {
        CN_TRACE("CHR_WRITE", addr, mapped, data, mapper);
        if (mapped & Mapper::CHR_RAM_FLAG) {
            const uint32_t idx = mapped & 0x3FFFFFFFu;
            if (idx < chrRam.size()) chrRam[idx] = data;
        } else if (mapped < chrMemory.size()) {
            chrMemory[mapped] = data;
        }
        if (observe) mapperImpl->afterPpuWrite(addr, data);
        return true;
    }
    return false;
}

void Cartridge::setExpansionAudioSampleRate(double sampleRateHz) {
    if (mapperImpl) mapperImpl->setAudioSampleRate(sampleRateHz);
}

bool Cartridge::hasExpansionAudioHardware() const {
    return mapperImpl && (mapperCapabilities & MAPPER_CAP_EXPANSION_AUDIO);
}

float Cartridge::expansionAudioAtSample() {
    if (!mapperImpl || !(mapperCapabilities & MAPPER_CAP_EXPANSION_AUDIO) ||
        !mapperImpl->usesExpansionAudio()) return 0.0f;
    return mapperImpl->audioSample();
}

void Cartridge::processCartridgeAudioPath(float* samples, int count) {
    if (!samples || count <= 0 || !mapperImpl || !(mapperCapabilities & MAPPER_CAP_EXPANSION_AUDIO) || !mapperImpl->usesExpansionAudio()) return;
    for (int i = 0; i < count; ++i) {
        samples[i] += mapperImpl->audioSample();
        if (samples[i] > 1.0f) samples[i] = 1.0f;
        else if (samples[i] < -1.0f) samples[i] = -1.0f;
    }
}

void Cartridge::processCartridgeAudioPathI16(int16_t* samples, int count) {
    if (!samples || count <= 0 || !mapperImpl || !(mapperCapabilities & MAPPER_CAP_EXPANSION_AUDIO) || !mapperImpl->usesExpansionAudio()) return;
    for (int i = 0; i < count; ++i) {
        int v = (int)samples[i] + (int)(mapperImpl->audioSample() * 32767.0f);
        if (v > 32767) v = 32767;
        else if (v < -32768) v = -32768;
        samples[i] = (int16_t)v;
    }
}

uint32_t Cartridge::copyAccessoryLcd(uint16_t* pixels,uint32_t capacity,uint16_t* width,uint16_t* height,uint8_t* ledMask) const {
    const auto* panel=mapper==400u?dynamic_cast<const Mapper400*>(mapperImpl.get()):nullptr;
    if(width)*width=panel?Mapper400::LCDWidth:0;if(height)*height=panel?Mapper400::LCDHeight:0;
    if(ledMask)*ledMask=panel?panel->litLEDs():0;
    if(!panel)return 0;
    const uint32_t n=Mapper400::LCDWidth*Mapper400::LCDHeight;
    if(pixels&&capacity>=n){
        if(panel->panelVisible())std::copy_n(panel->gram(),n,pixels);
        else std::fill_n(pixels,n,0u);
    }
    return n;
}

std::string Cartridge::mapperDebugText() const {
    return mapperImpl ? mapperImpl->debugText() : std::string();
}

bool Cartridge::mapperNametableRead(uint16_t addr, uint8_t& data) { return mapperImpl ? mapperImpl->nametableRead(addr, data) : false; }
bool Cartridge::mapperNametableWrite(uint16_t addr, uint8_t data) { return mapperImpl ? mapperImpl->nametableWrite(addr, data) : false; }

// ------------------------------
// Save-state support
// ------------------------------
void Cartridge::saveState(std::vector<uint8_t>& out) const {
    using namespace ciphernes_state;
    write_bool(out, valid);
    write_u16(out, mapper);
    // Distinguish explicit 12.1 states from earlier incorrect MMC3 states.
    if (ffeAdvancedLatch) write_u32(out,0x36434d53u);
    if (ffeMagicCard4m) write_u32(out, 0x34454646u);
    if (mapper==561u || ffeAdvancedLatch) write_bytes(out,bungStateIdentity.data(),bungStateIdentity.size());
    write_u16(out, prgBankCount);
    write_u16(out, chrBankCount);
    write_u8(out, (uint8_t)mirror);

    // Mutable cartridge memory
    write_vec(out, prgRam);
    write_vec(out, chrMemory);
    write_vec(out, chrRam);

    write_bool(out, batteryBacked);
    write_bool(out, prgRamDirty);

    // Mapper internal state
    if (mapperImpl) {
        write_bool(out, true);
        mapperImpl->saveState(out);
    } else {
        write_bool(out, false);
    }
}

bool Cartridge::loadState(const uint8_t*& p, const uint8_t* end, uint32_t stateVersion) {
    // FFE cartridge state includes writable program DRAM, CHR RAM and
    // the complete register/IRQ state. Stage it before mutating the live
    // cartridge: a truncated or malformed state must not alter any of them.
    // Ordinary boards retain their existing state loading path.
    if (mapper != 6u && mapper != 8u && mapper != 17u && mapper!=561u && !ffeMagicCard4m)
        return loadStateInternal(p, end, stateVersion);
    if (!valid || !mapperImpl) return false;
    Cartridge staged(*this);
    staged.saveFilePath.clear();
    staged.sharedSaveFilePath.clear();
    if (const auto* latch = dynamic_cast<const Mapper006*>(mapperImpl.get()))
        staged.mapperImpl = std::make_shared<Mapper006>(*latch);
    else if (const auto* bung = dynamic_cast<const Mapper561*>(mapperImpl.get()))
        staged.mapperImpl = std::make_shared<Mapper561>(*bung);
    else if (const auto* smc = dynamic_cast<const Mapper017*>(mapperImpl.get()))
        staged.mapperImpl = std::make_shared<Mapper017>(*smc);
    else return false;
    const uint8_t* next = p;
    if (!staged.loadStateInternal(next, end, stateVersion)) return false;
    // Immutable ROM identity and geometry never come from the state.
    mirror = staged.mirror;
    prgRam.swap(staged.prgRam);
    chrMemory.swap(staged.chrMemory);
    chrRam.swap(staged.chrRam);
    prgRamDirty = staged.prgRamDirty;
    mapperImpl.swap(staged.mapperImpl);
    p = next;
    return true;
}

bool Cartridge::loadStateInternal(const uint8_t*& p, const uint8_t* end, uint32_t stateVersion) {
    using namespace ciphernes_state;
    // A serialized mapper must match the installed board implementation.
    // In particular, old legacy-header states cannot be loaded into a
    // newly identified NINA-06 board using the old mapper-113 layout.
    bool savedValid = false;
    uint16_t savedMapper = 0;
    if (!read_bool(p,end,savedValid)) return false;
    if (!read_u16(p,end,savedMapper) || savedMapper != mapper) return false;
    if (ffeAdvancedLatch) {uint32_t tag=0;if(!read_u32(p,end,tag)||tag!=0x36434d53u)return false;}
    if (ffeMagicCard4m) { uint32_t tag=0; if (!read_u32(p,end,tag) || tag != 0x34454646u) return false; }
    if (mapper==561u || ffeAdvancedLatch) {
        if (stateVersion<28u || bungStateIdentity.size()!=64u || size_t(end-p)<64u ||
            std::memcmp(p,bungStateIdentity.data(),64u)) return false;
        p+=64u;
    }
    const bool ffeRam = mapper==561u || mapper == 17u || mapper == 6u || mapper == 8u || ffeMagicCard4m;
    if (ffeRam && !savedValid) return false;
    valid = savedValid;
    uint16_t savedPrg = 0, savedChr = 0;
    if (!read_u16(p,end,savedPrg) || !read_u16(p,end,savedChr)) return false;
    if ((ffeRam || archivalChrLayout || mapper==100u || mapper==184u || MapperKaiserFds::supported(mapper)) && (savedPrg != prgBankCount || savedChr != chrBankCount)) return false;
    prgBankCount = savedPrg; chrBankCount = savedChr;
    uint8_t mir=0; if (!read_u8(p,end,mir) || (ffeRam && mir > uint8_t(Mirror::ONE_SCREEN_HI))) return false; mirror = vsUniSystem ? Mirror::FOUR_SCREEN : (Mirror)mir;

    const size_t configuredRamBytes = prgRam.size();
    const bool configuredBattery = batteryBacked;
    // Validate FFE vector geometry before replacing live storage; a failed
    // load must not leave the mapper referencing a shrunken DRAM buffer.
    if (ffeRam) {
        std::vector<uint8_t> savedRam;
        if (!read_vec(p,end,savedRam)) return false;
        const size_t n = savedRam.size();
        if (mapper == 17u || ffeMagicCard4m || ffeAdvancedLatch) {
            if (stateVersion >= 16u && n != configuredRamBytes) return false;
            if (stateVersion < 16u && n != 0x9000u && n != configuredRamBytes) return false;
        } else if (n != configuredRamBytes &&
                   !(stateVersion < 26u && (n == 0x2000u ||
                     (n == 0x2000u + prgMemory.size() && n < configuredRamBytes)))) return false;
        prgRam.swap(savedRam);
    } else if (!read_vec(p,end,prgRam)) return false;
    if (mapper == 17u || ffeMagicCard4m || ffeAdvancedLatch) {
        if (stateVersion >= 16u && prgRam.size() != configuredRamBytes) return false;
        prgRam.resize(configuredRamBytes, 0);
        // CP052 and earlier did not serialize PRG DRAM. Restore its disk
        // preload while preserving the saved scratch/work RAM bytes.
        if (stateVersion < 16u) restoreFfePrgDram();
    } else if (mapper == 6u || mapper == 8u) {
        // Older checkpoints serialized only the 8 KiB WRAM. Recreate
        // the initial PRG DRAM while retaining those saved WRAM bytes.
        if (stateVersion < 26u && prgRam.size() == 0x2000u) {
            prgRam.resize(configuredRamBytes);
            restoreFfePrgDram();
        } else if (stateVersion < 26u && prgRam.size() == 0x2000u + prgMemory.size() &&
                   prgRam.size() < configuredRamBytes) {
            // v25 and older allocated only the payload; preserve every
            // saved byte, expanding the newly distinct physical pages.
            prgRam.resize(configuredRamBytes, 0);
        } else if (prgRam.size() != configuredRamBytes) return false;
    } else if (MapperKaiserFds::supported(mapper) || mapper==100u || mapper==547u || mapper==400u || mapper==186u) {
        if (prgRam.size()!=configuredRamBytes) return false;
    } else if (ciphernes_compat::usesShenLongConversion(compatibilityId)) {
        if(prgRam.size()!=configuredRamBytes)return false;
    } else if (vsUniSystem || mapper == 4u || mapper == 5u || mapper == 9u || mapper == 10u || mapper == 15u || mapper == 18u || mapper == 28u || mapper == 34u || mapper == 40u || mapper == 103u || mapper == 108u || mapper == 118u || (mapper == 0u && familyKeyboardDefault)) prgRam.resize(configuredRamBytes, 0);
    if (mapper == 246 && prgRam.size() == 8192u) {
        // CP009 and older serialized the physical 2 KiB SRAM into offset
        // $0800 of a mistakenly oversized 8 KiB buffer. Keep old states
        // readable without changing the global state format for other boards.
        std::copy(prgRam.begin()+2048u, prgRam.begin()+4096u,prgRam.begin());
        prgRam.resize(2048u);
    }
    const size_t configuredChrBytes = chrMemory.size();
    if ((mapper==184u || mapper==547u || archivalChrLayout) && chrBankCount!=0u) {
        // The installed CHR ROM is immutable. Reject pre-normalization states
        // containing a different archival layout instead of replacing it.
        std::vector<uint8_t> savedChrRom;
        if (!read_vec(p,end,savedChrRom) || savedChrRom!=chrMemory) return false;
    } else if (!read_vec(p,end,chrMemory)) return false;
    if ((MapperKaiserFds::supported(mapper) || archivalChrLayout || mapper==100u || mapper==184u || mapper==400u || mapper==186u || mapper==256u) && chrMemory.size()!=configuredChrBytes) return false;
    if ((mapper == 0u || mapper == 1u || mapper == 155u || mapper == 4u || mapper == 28u || mapper == 11u || mapper == 78u) && chrBankCount == 0u) chrMemory.resize(configuredChrBytes, 0);
    if (ffeRam && stateVersion >= 26u && chrMemory.size() != configuredChrBytes) return false;
    if (mapper == 17u || mapper == 6u || mapper == 8u || ffeMagicCard4m) chrMemory.resize(ffeInitialChr.size(),0);
    const size_t configuredSeparateChrRamBytes = chrRam.size();
    if (!read_vec(p,end,chrRam) || ((ffeRam || mapper==547u || mapper==400u || mapper==186u) && chrRam.size() != configuredSeparateChrRamBytes)) return false;

    if (!read_bool(p,end,batteryBacked)) return false;
    if ((mapper==561u || mapper==547u || mapper==400u || mapper==186u || ffeAdvancedLatch) && batteryBacked!=configuredBattery) return false;
    if (mapper == 5u || mapper == 17u || mapper == 6u || mapper == 8u || ffeMagicCard4m || (mapper == 0u && familyKeyboardDefault)) batteryBacked = configuredBattery;
    if (!read_bool(p,end,prgRamDirty)) return false;

    bool hasMapper=false; if(!read_bool(p,end,hasMapper) || ((ffeRam || mapper==547u || mapper==400u || mapper==186u) && !hasMapper)) return false;
    if (hasMapper) {
        if (!mapperImpl) return false;
        if (stateVersion < 15u && (mapper == 6u || mapper == 8u)) {
            auto* ffe = dynamic_cast<Mapper006*>(mapperImpl.get());
            if (!ffe || !ffe->loadLegacyState(p,end)) return false;
        } else if (stateVersion < 15u && mapper == 17u) {
            auto* ffe = dynamic_cast<Mapper017*>(mapperImpl.get());
            if (!ffe || !ffe->loadLegacyState(p,end)) return false;
        } else if (stateVersion == 15u && (mapper == 6u || mapper == 8u)) {
            auto* ffe = dynamic_cast<Mapper006*>(mapperImpl.get());
            if (!ffe || !ffe->loadStateV15(p,end)) return false;
        } else if (stateVersion == 15u && mapper == 17u) {
            auto* ffe = dynamic_cast<Mapper017*>(mapperImpl.get());
            if (!ffe || !ffe->loadStateV15(p,end)) return false;
        } else if (stateVersion < 25u && (mapper == 6u || mapper == 8u)) {
            auto* ffe = dynamic_cast<Mapper006*>(mapperImpl.get());
            if (!ffe || !ffe->loadStateV24(p,end)) return false;
        } else if (!mapperImpl->loadState(p,end)) return false;
    }
    return true;
}

void Cartridge::selectShenLongConversion(bool on) {
    if(!ciphernes_compat::usesShenLongConversion(compatibilityId) || mapper!=16u ||
       trainer.size()!=512u || prgMemory.size()!=131072u || chrMemory.size()!=32768u || batteryBacked) return;
    if(auto* board=dynamic_cast<Mapper016*>(mapperImpl.get())) {
        board->selectShenLongConversion(on);
        // Only the original 512-byte helper is mapped. The ordinary hard-reset
        // routine preloads it after the mapping is selected. No CPU/ROM patch.
        prgRam.resize(on?512u:0u);
    }
}

void Cartridge::selectAssistedMapper15(bool on) {
    if (!ciphernes_compat::usesBoard15(compatibilityId) || batteryBacked ||
        chrBankCount != 0 || prgRam.size() != 8192u || chrMemory.size() != 8192u) return;
    if (auto* board = dynamic_cast<Mapper015*>(mapperImpl.get())) {
        // Only on this opt-in board's power cycle or when returning to strict
        // wiring. The strictly loaded unassisted image is left untouched.
        const bool changed = board->selectAssistedRam(on && compatibilityId != ciphernes_compat::GoldMarsM15, on);
        if (on || changed) {
            std::fill(prgRam.begin(), prgRam.end(), 0);
            std::fill(chrMemory.begin(), chrMemory.end(), 0);
        }
    }
}

void Cartridge::selectHybridConversion(bool on) {
    if (compatibilityId!=ciphernes_compat::BioSenshiM34) return;
    if (auto* board=dynamic_cast<Mapper034*>(mapperImpl.get())) board->selectHybridConversion(on);
}

void Cartridge::selectEmptyFammy(bool on) {
    if (compatibilityId!=ciphernes_compat::FammyEmptyStartup || mapper!=20u) return;
    if (auto* board=dynamic_cast<Mapper020*>(mapperImpl.get())) board->selectEmptyFammy(on);
}

void Cartridge::selectLegacyVrc4HostGate(bool on) {
    if (compatibilityId!=ciphernes_compat::KidDraculaLauncherGate || mapper!=23u) return;
    if (auto* board=dynamic_cast<Mapper023*>(mapperImpl.get())) board->selectLegacyHostGate(on);
}

void Cartridge::selectLogicalLastBank(bool on) {
    if (!ciphernes_compat::usesLogicalLast(compatibilityId)) return;
    if (auto* mmc1=dynamic_cast<Mapper001*>(mapperImpl.get())) mmc1->selectLogicalLastBank(on);
}

void Cartridge::selectLegacyDemoRendering(bool on) {
    if (!ciphernes_compat::usesFolly(compatibilityId)) return;
    if (auto* mapper5 = dynamic_cast<Mapper005*>(mapperImpl.get()))
        mapper5->setLegacyDemoRendering(on);
}
