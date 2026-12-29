#include "cartridge.h"
#include "Mappers/Mapper400.h"
#include "ciphernes_core.h"
#include <cassert>
#include <cstdio>
#include <vector>

static std::vector<uint8_t> fixture(){
 std::vector<uint8_t>b(16+128u*16384u,0);uint8_t h[16]={0x4e,0x45,0x53,0x1a,128,0,1,0x98,1,0,0,9,0,0,0,1};
 for(unsigned i=0;i<16;++i)b[i]=h[i];
 for(unsigned n=0;n<128;++n){b[16+n*16384]=n;b[16+n*16384+16383]=uint8_t(0x80u|n);}
 return b;
}
static void busWrite(Mapper400& m,uint16_t a,uint8_t d){m.beforeCpuWrite(a,d);m.cpuWriteDirect(a,d);}
static void command(Mapper400& m,uint8_t c,std::initializer_list<uint8_t> bytes={}){
 busWrite(m,0x6800,0);busWrite(m,0x00ff,c);busWrite(m,0x6800,2);
 for(uint8_t d:bytes)busWrite(m,0x00ff,d);
 busWrite(m,0x6800,3);
}
int main(){
 auto b=fixture();Cartridge c(b,"xmas-lcd-synthetic.nes",Cartridge::MetadataMode::Strict);assert(c.imageValid()&&c.mapperId()==400&&c.prgRamMem().empty()&&c.chrMem().size()==32768);
 uint8_t d=0;assert(c.cpuRead(0xc000,d)&&d==7&&c.cpuRead(0x8000,d)&&d==0);
 for(unsigned n=0;n<32;++n){
  assert(c.cpuWrite(0x7000,n<<3)&&c.cpuWrite(0x7800,n<<3|1));
  for(unsigned k=0;k<8;++k){assert(c.cpuWrite(0xffff,k)&&c.cpuRead(0x8000,d)&&d==((n*8+k)&127u));}
  assert(c.cpuRead(0xc000,d)&&d==((n*8+7)&127u));
  assert(c.mirroring()==((n&4)?Cartridge::Mirror::HORIZONTAL:Cartridge::Mirror::VERTICAL));
  assert(!c.cpuWrite(0x7015,0));assert(c.cpuRead(0x8000,d)&&d==((n*8+7)&127u));
 }
 for(unsigned n=0;n<4;++n){c.cpuWrite(0xc000,n<<5);assert(c.ppuWrite(0x1ff0,0x50+n));}
 for(unsigned n=0;n<4;++n){c.cpuWrite(0xc000,n<<5);assert(c.ppuRead(0x1ff0,d)&&d==0x50+n);}
 uint16_t w=0,h=0;uint8_t leds=0;c.cpuWrite(0x8000,0xa5);
 assert(c.copyAccessoryLcd(nullptr,0,&w,&h,&leds)==76800&&w==240&&h==320&&leds==0x5a); // separate panel.
 std::vector<uint16_t> rgb(76800,0xffff);assert(c.copyAccessoryLcd(rgb.data(),1,&w,&h,&leds)==76800&&rgb[0]==0xffff);
 c.copyAccessoryLcd(rgb.data(),rgb.size(),&w,&h,&leds);assert(rgb[0]==0&&rgb.back()==0);
 // Digital controller command bytes must be driven while CS selected;
 // preserve normal CPU bus writes. Verify pixel order, clipped padded columns,
 // sleep/display flags and the generated LED state.
 Mapper400 panel(128);panel.reset(true);
 busWrite(panel,0xff,0x29);assert(!panel.panelVisible());
 command(panel,0x11);command(panel,0x29);command(panel,0x3a,{0x55});
 assert(panel.panelVisible());
 command(panel,0x2a,{0,0,0,1});command(panel,0x2b,{0,0,0,0});
 command(panel,0x2c,{0xf8,0x00,0x07,0xe0});assert(panel.gram()[0]==0xf800&&panel.gram()[1]==0x07e0&&panel.pixelsWritten()==2);
 command(panel,0x36,{0x40});command(panel,0x2c,{0x00,0x1f,0xff,0xff});assert(panel.gram()[239]==0x001f&&panel.gram()[238]==0xffff);
 command(panel,0x36,{8});command(panel,0x2c,{0xf8,0x00,0,0});assert(panel.gram()[0]==0x001f&&panel.gram()[1]==0);
 command(panel,0x36,{0});command(panel,0x2a,{0,239,0,239});
 // The next invalid CASET is ignored; extra pixels after one valid
 // window cell are ignored by default WEMODE=0, not wrapped over earlier GRAM.
 command(panel,0x2a,{0,239,0,240});command(panel,0x2c,{0xf8,0,0,31});
 assert(panel.gram()[239]==0xf800&&panel.clippedPixels()==1);
 // Unrelated actual program CPU writes during CS-low are not panel strobes.
 busWrite(panel,0x6800,0);busWrite(panel,0xff,0x2c);busWrite(panel,0x6800,2);
 busWrite(panel,0x0001,0x55);busWrite(panel,0x01f1,0x55);
 busWrite(panel,0xff,0xab);busWrite(panel,0xff,0xcd);busWrite(panel,0x6800,3);
 assert(panel.gram()[239]==0xabcd&&panel.clippedPixels()==1);
 command(panel,0x28);assert(!panel.panelVisible());command(panel,0x29);assert(panel.panelVisible());
 command(panel,0x10);assert(!panel.panelVisible());command(panel,0x11);assert(panel.panelVisible());
 // State round-trip with a pixel's high byte already received.
 command(panel,0x2a,{0,2,0,2});command(panel,0x2b,{0,3,0,3});
 busWrite(panel,0x6800,0);busWrite(panel,0xff,0x2c);busWrite(panel,0x6800,2);busWrite(panel,0xff,0xab);
 std::vector<uint8_t> st;panel.saveState(st);Mapper400 loaded(128);const uint8_t*p=st.data();assert(loaded.loadState(p,p+st.size())&&p==st.data()+st.size());
 busWrite(panel,0xff,0xcd);busWrite(loaded,0xff,0xcd);
 assert(panel.gram()[3*240+2]==0xabcd&&loaded.gram()[3*240+2]==0xabcd&&panel.pixelsWritten()==loaded.pixelsWritten());
 // SDK absent display returns no output, no normal PPU mutation.
 auto* core=ciphernes_create();assert(core);
 assert(ciphernes_copy_accessory_lcd(core,nullptr,0,&w,&h,&leds)==0&&w==0&&h==0);
 assert(ciphernes_load_rom_image(core,b.data(),b.size(),"xmas-lcd-synthetic.nes"));
 assert(ciphernes_copy_accessory_lcd(core,nullptr,0,&w,&h,&leds)==76800&&w==240&&h==320);
 ciphernes_destroy(core);
 std::puts("XMAS 400 mapper full bank latch, CHR pages, active-low LEDs, separate ILI9341 pixel commands, sleep and state validated");
}
