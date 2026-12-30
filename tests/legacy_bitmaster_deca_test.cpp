#include "bus.h"
#include "cartridge.h"
#include "cpu6502.h"
#include "ciphernes_core.h"
#include <cassert>
#include <vector>
#include <cstdint>
#include <fstream>
int main(){
 std::vector<uint8_t> b(16+0x8000+0x2000); b[0]='N';b[1]='E';b[2]='S';b[3]=0x1a;b[4]=2;b[5]=1;
 b[16+5]=0x3a;b[16+6]=0xea;b[16+0x15]=0x3a;b[16+0x16]=0xea;b[16+0x7ffc]=0;b[16+0x7ffd]=0x80;
 {std::ofstream f("fixture.nes",std::ios::binary);f.write((const char*)b.data(),b.size());assert(f.good());}
 auto cart=std::make_shared<Cartridge>("fixture.nes");assert(cart->imageValid());
 Bus bus;CPU6502 cpu;cpu.connect(&bus);bus.cpu=&cpu;bus.connectBusCartridge(cart);cpu.reset(true);while(!cpu.complete())cpu.clock();
 auto run=[&](bool enabled,uint16_t adr,bool genie,uint8_t a,uint8_t expect,uint8_t flags){cpu.setLegacyBitmasterDecA(enabled);bus.genieSession=genie;cpu.PC=adr;cpu.A=a;cpu.P=CPU6502::U|CPU6502::C;assert(cpu.step()==2&&cpu.PC==adr+1&&cpu.A==expect&&cpu.P==(CPU6502::U|CPU6502::C|flags));};
 run(false,0x8005,false,1,1,0);run(true,0x8005,false,1,0,CPU6502::Z);run(true,0x8005,false,0,255,CPU6502::N);run(true,0x8015,false,1,1,0);run(true,0x8005,true,1,1,0);run(false,0x8005,false,1,1,0);
 auto*h=ciphernes_create();assert(h&&!ciphernes_get_compatibility_mode(h));assert(ciphernes_set_compatibility_mode(h,1));assert(ciphernes_load_rom_image(h,b.data(),b.size(),"unlisted-3a.nes"));assert(ciphernes_active_compatibility_profile(h)==0);ciphernes_destroy(h);
}
