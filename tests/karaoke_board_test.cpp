// Mapper 188: digital microphone lines, open bus, physical bank windows,
// bus conflicts, CHR RAM, legacy state migration and public API.
#include "Mappers/Mapper188.h"
#include "cartridge.h"
#include "ciphernes_core.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
int main(){
    for(unsigned banks:{8u,16u,32u}){
        Mapper188 m(banks,0); uint8_t d; uint32_t a;const unsigned internal=banks==32?16:8;
        assert(m.cpuMapRead(0xc000,a)&&a==(internal-1)*16384u);
        for(unsigned buttons=0;buttons<4;++buttons)for(unsigned level=0;level<2;++level){
            m.setMicrophoneInput(buttons,level!=0);
            for(unsigned bus=0;bus<256;++bus){d=bus;assert(m.cpuReadDirect(0x6000,d)&&d==((bus&0xf8)|((buttons^3)|level*4)));d=bus;assert(m.cpuPeekDirect(0x7fff,d)&&d==((bus&0xf8)|((buttons^3)|level*4)));}
        }
        for(unsigned bank=0;bank<16;++bank){
            assert(m.cpuMapWrite(0x8000,a,0x10|bank));assert(m.cpuMapRead(0x8000,a)&&a==(bank%internal)*16384u);
            assert(m.cpuMapWrite(0xffff,a,0x20|bank));assert(m.mirroringOverride()==0);
            if(banks==8)assert(!m.cpuMapRead(0x8000,a));else assert(m.cpuMapRead(0x8000,a)&&a==(internal+bank%(banks-internal))*16384u);
        }
        m.setMicrophoneInput(1,true);std::vector<uint8_t> state;m.saveState(state);Mapper188 n(banks,0);const uint8_t*p=state.data();assert(n.loadState(p,p+state.size())&&p==state.data()+state.size());d=0xa0;assert(n.cpuReadDirect(0x6000,d)&&d==0xa6);
        const uint8_t old[]={0,0,0,1};p=old;assert(n.loadState(p,old+sizeof(old)));d=0xf8;assert(n.cpuReadDirect(0x6000,d)&&d==0xfb);
        n.reset();d=0;assert(n.cpuReadDirect(0x6000,d)&&d==3);assert(n.ppuMapWrite(0x1fff,a,0)&&a==0x1fff);
    }
    std::vector<uint8_t> r(16+16*16384,0xff);for(unsigned i=0;i<16;++i)r[16+i*16384]=uint8_t(i);for(unsigned i=0;i<16;++i)r[16+i*16384+1]=0xff;
    for(unsigned i=0;i<16;++i)r[i]=0;r[0]='N';r[1]='E';r[2]='S';r[3]=26;r[4]=16;r[6]=0xc0;r[7]=0xb0;
    {std::ofstream f("karaoke.nes",std::ios::binary);f.write((const char*)r.data(),r.size());}
    Cartridge c("karaoke.nes");assert(c.imageValid()&&c.mapperId()==188);uint8_t d=0;assert(c.cpuRead(0x6000,d,false,0xa8)&&d==0xab);assert(c.setKaraokeInput(3,true));assert(c.cpuRead(0x7fff,d,true,0x50)&&d==0x54);
    assert(c.cpuWrite(0x8001,0x13));assert(c.cpuRead(0x8000,d)&&d==3);assert(c.cpuWrite(0x8000,0x12));assert(c.cpuRead(0x8000,d)&&d==10); // 0x12 AND 3 -> 2, external bank 2
    assert(c.ppuWrite(0x1fff,0x59)&&c.ppuRead(0x1fff,d)&&d==0x59);
    auto*h=ciphernes_create();assert(!ciphernes_has_karaoke_input(h));assert(!ciphernes_set_karaoke_input(h,1,1));assert(ciphernes_load_rom(h,"karaoke.nes"));assert(ciphernes_has_karaoke_input(h));assert(!ciphernes_set_karaoke_input(h,4,0));assert(!ciphernes_set_karaoke_input(h,0,2));assert(ciphernes_set_karaoke_input(h,2,1));
    std::vector<uint8_t> blob(ciphernes_get_state_size(h));assert(ciphernes_save_state(h,blob.data(),blob.size())==blob.size());assert(ciphernes_set_karaoke_input(h,0,0));assert(ciphernes_load_state(h,blob.data(),blob.size()));std::vector<uint8_t> copy(ciphernes_get_state_size(h));assert(ciphernes_save_state(h,copy.data(),copy.size())==copy.size()&&blob==copy);ciphernes_destroy(h);
    std::remove("karaoke.nes");std::puts("PASS mapper 188: 12,288 ADC/open-bus read combinations, PRG/CHR, conflicts, legacy state and public API roundtrip");
}
