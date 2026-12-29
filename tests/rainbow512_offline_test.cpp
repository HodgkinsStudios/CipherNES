#include "Mappers/MapperRainbow512.h"
#include "cartridge.h"
#include <cassert>
#include <cstdio>
int main(){std::vector<uint8_t> rom(512*1024);for(unsigned i=0;i<32;i++)std::fill_n(rom.data()+i*16384,16384,uint8_t(i));MapperRainbow512 d(rom);uint8_t x=0;uint32_t a=0;
 assert(d.cpuReadDirect(0x5c03,x)&&x==0x20&&d.cpuReadDirect(0x5001,x)&&x==0x41&&!d.irqState());
 assert(d.cpuReadDirect(0x8000,x)&&x==0);assert(d.cpuMapWrite(0xc000,a,5)&&d.cpuReadDirect(0x8000,x)&&x==5&&d.cpuReadDirect(0xc000,x)&&x==31);assert(d.ppuMapWrite(0x1234,a,0x33)&&a==0x1234);
 // Only local processor query causes genuine serial ready, never WiFi/server connection.
 assert(d.cpuWriteDirect(0x5000,1)&&d.cpuWriteDirect(0x5000,0)&&d.irqState()&&d.cpuReadDirect(0x5001,x)&&x==0xc1);
 assert(d.cpuPeekDirect(0x5000,x)&&x==0&&d.cpuPeekDirect(0x5000,x)&&x==0);
 for(uint8_t v:{0,1,0})assert(d.cpuReadDirect(0x5000,x)&&x==v);
 assert(!d.irqState()&&d.cpuReadDirect(0x5001,x)&&x==0x41);
 d.cpuWriteDirect(0x5000,1);d.cpuWriteDirect(0x5000,8);d.cpuReadDirect(0x5000,x);assert(x==0);for(uint8_t v:{2,3,6})assert(d.cpuReadDirect(0x5000,x)&&x==v);assert(!d.irqState());
 d.cpuWriteDirect(0x5000,1);d.cpuWriteDirect(0x5000,17);d.cpuReadDirect(0x5000,x);assert(x==6);for(uint8_t v:{2,8,0})assert(d.cpuReadDirect(0x5000,x)&&x==v);assert(!d.irqState());
 // Unsupported connect command cannot generate a server packet or active network.
 d.cpuWriteDirect(0x5000,1);d.cpuWriteDirect(0x5000,24);assert(!d.irqState()&&d.debugText().find("unsupported=1")!=std::string::npos);
 d.cpuWriteDirect(0x5000,1);d.cpuWriteDirect(0x5000,0);d.cpuWriteDirect(0x5001,1);assert(!d.irqState()&&d.cpuReadDirect(0x5001,x)&&x==0x81);
 std::vector<uint8_t>s;d.saveState(s);d.reset(true);const uint8_t*p=s.data();assert(d.loadState(p,p+s.size())&&d.cpuReadDirect(0x5001,x)&&x==0x81&&d.cpuReadDirect(0x8000,x)&&x==5);d.cpuWriteDirect(0x5001,0x41);assert(d.irqState());d.cpuWriteDirect(0x5001,0);assert(!d.irqState()&&d.cpuReadDirect(0x5001,x)&&x==0);
 // Genuine NES2 historical geometry, synthetic PRG fixture only. The mapper
 // has flash-backed persistent RAM but no ordinary external CPU SRAM.
 std::vector<uint8_t> image(16);uint8_t h[16]={0x4e,0x45,0x53,0x1a,32,0,0xe2,0x18,0x0f,0,0,7,1,0,0,0};std::copy_n(h,16,image.begin());image.insert(image.end(),rom.begin(),rom.end());Cartridge c(image,"rainbow512-synthetic.nes",Cartridge::MetadataMode::Strict);assert(c.imageValid()&&c.mapperId()==3870&&c.prgRamMem().empty()&&c.chrMem().size()==8192);
 assert(c.cpuRead(0x5c03,x)&&x==0x20);image[11]=8;Cartridge bad(image,"bad-rainbow512-synthetic.nes",Cartridge::MetadataMode::Strict);assert(!bad.imageValid());
 std::puts("historical Rainbow512 banking, offline local serial framing and disconnected status, IRQ gating, state, debug peek and exact geometry passed");}
