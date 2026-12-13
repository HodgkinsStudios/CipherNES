#include "ciphernes_core.h"
#include "cartridge.h"
#include "bus.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>
static void fixture(const char* name,bool vs,bool gun=false){
 std::vector<uint8_t> b(16+(gun?131072:32768)+(gun?65536:8192),0);
 b[0]='N';b[1]='E';b[2]='S';b[3]=26;
 b[4]=gun?8:2;b[5]=gun?8:1;b[6]=gun?0xe8:0x30;b[7]=gun?0xc9:uint8_t(vs?0x61:0x60);
 if(gun){b[10]=5;b[13]=2;b[15]=7;}
 std::ofstream f(name,std::ios::binary);f.write(reinterpret_cast<const char*>(b.data()),b.size());
}
int main(){
 fixture("vs.nes",true);fixture("home.nes",false);fixture("gun.nes",true,true);
 auto vs=std::make_shared<Cartridge>("vs.nes"), home=std::make_shared<Cartridge>("home.nes"),gun=std::make_shared<Cartridge>("gun.nes");
 assert(vs->imageValid()&&vs->isVsUniSystem()&&home->imageValid()&&!home->isVsUniSystem()&&gun->usesVsZapper());
 Bus bus;bus.insertCartridge(vs);bus.controllerStrobe=true;
 unsigned checks=0;
 for(unsigned dip=0;dip<256;dip++)for(unsigned coin=0;coin<4;coin++)for(unsigned service=0;service<2;service++)for(unsigned serial=0;serial<4;serial++){
   bus.vsDipSwitches=dip;bus.vsCoinContacts=coin;bus.vsServiceContact=service;
   bus.controller[0]=(serial&1)?128:0;bus.controller[1]=(serial&2)?128:0;
   // Construct expected pin level individually (not the production mask expression).
   unsigned right=serial&1,left=(serial>>1)&1;
   if(service)right|=4;if(coin&1)right|=32;if(coin&2)right|=64;
   for(unsigned i=0;i<8;i++)if(dip&(1u<<i)){if(i<2)right|=1u<<(i+3);else left|=1u<<i;}
   assert(bus.controllerPortValue(0,0xff)==right);assert(bus.controllerPortValue(1,0xff)==left);
   assert(bus.cpuRead(0x4016,true)==right&&bus.cpuRead(0x4017,true)==left);
   checks+=4;
 }
 // Both independent coin switches, gun D0, strobe and open-bus isolation.
 bus.insertCartridge(gun);bus.vsDipSwitches=0xa5;bus.vsCoinContacts=2;bus.vsServiceContact=true;
 bus.controllerStrobe=false;bus.controllerState[0]=0x80;
 assert(bus.controllerPortValue(0,0xff)==0x4d);assert(bus.controllerPortValue(1,0xff)==0xa4);
 bus.controllerStrobe=true;assert(bus.controllerPortValue(0,0xff)==0x4c);
 bus.reset(false);assert(bus.vsDipSwitches==0xa5&&bus.vsCoinContacts==2&&bus.vsServiceContact);
 bus.insertCartridge(home);assert(!bus.vsDipSwitches&&!bus.vsCoinContacts&&!bus.vsServiceContact);
 bus.controllerStrobe=true;bus.controller[0]=128;bus.controller[1]=0;bus.vsCoinContacts=3;bus.vsDipSwitches=255;bus.vsServiceContact=true;
 assert(bus.controllerPortValue(0,0xe0)==0xe1);assert(bus.controllerPortValue(1,0xe0)==0xe0);
 auto*h=ciphernes_create();assert(h);assert(!ciphernes_set_vs_cabinet_inputs(nullptr,0,0,0));assert(!ciphernes_set_vs_cabinet_inputs(h,0,1,0));
 assert(ciphernes_load_rom(h,"vs.nes"));assert(ciphernes_set_vs_cabinet_inputs(h,0xa5,1,1));
 assert(!ciphernes_set_vs_cabinet_inputs(h,0,4,0)&&!ciphernes_set_vs_cabinet_inputs(h,0,-1,0)&&!ciphernes_set_vs_cabinet_inputs(h,0,0,2));
 assert(ciphernes_set_vs_cabinet_inputs(h,0,0,0));assert(ciphernes_load_rom(h,"home.nes"));assert(!ciphernes_set_vs_cabinet_inputs(h,0,1,0));
 assert(ciphernes_load_rom(h,"gun.nes"));assert(ciphernes_set_vs_cabinet_inputs(h,0,2,0));ciphernes_unload_rom(h);assert(!ciphernes_set_vs_cabinet_inputs(h,0,1,0));ciphernes_destroy(h);
 printf("PASS %u port/peek checks, independent coin inputs, serial gun, reset/session isolation and API validation\n",checks);
}
