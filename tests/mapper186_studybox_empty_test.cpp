#include "cartridge.h"
#include "Mappers/Mapper186.h"
#include <cassert>
#include <cstdio>
#include <vector>
static std::vector<uint8_t> fixture(){
 std::vector<uint8_t>b(16+256u*1024u,0);uint8_t h[16]={0x4e,0x45,0x53,0x1a,16,0,0xa8,0xb8,0,0,0x0a,7,0,0,0,1};
 for(unsigned i=0;i<16;++i)b[i]=h[i];
 for(unsigned n=0;n<16;++n){b[16+n*16384]=n;b[16+n*16384+16383]=uint8_t(0x80+n);}
 return b;
}
int main(){
 auto b=fixture();Cartridge c(b,"studybox-empty-synthetic.nes",Cartridge::MetadataMode::Strict);
 assert(c.imageValid()&&c.mapperId()==186&&c.prgRamMem().size()==65536&&c.chrMem().size()==8192&&c.mirroring()==Cartridge::Mirror::FOUR_SCREEN);
 uint8_t d=0;
 for(unsigned n=0;n<256;++n){assert(c.cpuWrite(0x4201,n)&&c.cpuRead(0x8000,d)&&d==(n&15)&&c.cpuRead(0xc000,d)&&d==0&&c.cpuRead(0xffff,d)&&d==0x80);}
 assert(!c.cpuRead(0x43ff,d)&&!c.cpuWrite(0x43ff,2));
 // RAM A and B separate 4K/8K pages, plus physical partial RAM A fixed page.
 for(unsigned n=0;n<4;++n){assert(c.cpuWrite(0x4200,n|n<<6)&&c.cpuWrite(0x5400,0x10+n)&&c.cpuWrite(0x6000,0x20+n));}
 for(unsigned n=0;n<4;++n){assert(c.cpuWrite(0x4200,n|n<<6)&&c.cpuRead(0x5400,d)&&d==0x10+n&&c.cpuRead(0x6000,d)&&d==0x20+n);}
 assert(c.cpuRead(0x4400,d)&&d==0x10&&c.cpuWrite(0x4400,0x55)&&c.cpuWrite(0x4200,0)&&c.cpuRead(0x5400,d)&&d==0x55);
 assert(c.ppuWrite(0x1234,0x7c)&&c.ppuRead(0x1234,d)&&d==0x7c);
 // Powered/no cassette: decoder does not invent a byte or drive data
 // ready, supplies documented status bits while preserving unspecified bus.
 assert(c.cpuRead(0x4200,d,false,0x35)&&d==0x35);
 assert(c.cpuRead(0x4202,d,false,0xff)&&(d&0x48u)==0);
 assert(!c.irqState());
 // Clock input edges are tracked without asserting an acknowledgement.
 Mapper186 m;m.cpuWriteDirect(0x4202,0x0);
 for(unsigned i=0;i<8;++i){uint8_t d=(0xa5u&(0x80u>>i))?0x80u:0;m.cpuWriteDirect(0x4202,d|0x60u);m.cpuWriteDirect(0x4202,d|0x40u);}
 assert(m.debugText().find("last=165")!=std::string::npos&&!m.irqState());
 assert(c.cpuWrite(0x4200,0xc3)&&c.cpuWrite(0x4201,7));
 std::vector<uint8_t> s;c.saveState(s);c.resetMapper(true);const uint8_t*p=s.data();assert(c.loadState(p,p+s.size(),26)&&c.cpuRead(0x8000,d)&&d==7&&c.cpuRead(0x5400,d)&&d==0x13&&c.cpuRead(0x6000,d)&&d==0x23);
 auto bad=b;bad[10]=9;Cartridge x(bad,"studybox-bad-synthetic.nes",Cartridge::MetadataMode::Strict);assert(!x.imageValid());
 std::puts("StudyBox SBX-01 firmware banks, disjoint RAM, four-screen, empty media status and observed control-edge state passed");
}
