#include "../CipherNES_Core/demoboy_session.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <algorithm>
using namespace ciphernes_demoboy;
static std::vector<uint8_t> fixture(){
 std::vector<uint8_t> gb(32768);gb[0x100]=0xc3;gb[0x101]=0x50;gb[0x102]=1;
 gb[0x147]=3;gb[0x149]=2;
 const uint8_t code[]={0x3e,0x0a,0xea,0,0,0x3e,0x7b,0xea,0,0xa0,
 0x3e,0x80,0xe0,0x26,0x3e,0x77,0xe0,0x24,0x3e,0x11,0xe0,0x25,
 0x3e,0x80,0xe0,0x11,0x3e,0xf0,0xe0,0x12,0x3e,0x70,0xe0,0x13,
 0x3e,0x87,0xe0,0x14,0x18,0xfe};
 std::copy(std::begin(code),std::end(code),gb.begin()+0x150);
 uint8_t check=0;for(unsigned i=0x134;i<=0x14c;++i)check=uint8_t(check-gb[i]-1);gb[0x14d]=check;
 return gb;
}
int main(int argc,char** argv){
 if(argc!=3)return 2;
 std::ifstream file(argv[1],std::ios::binary);std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(file)),{});
 Firmware fw;if(!fw.load(bytes))return 2;
 auto gb=fixture();Handheld h;
 if(!h.load(gb))return 3;
 Handheld::Battery given{},observed{};for(unsigned i=0;i<given.size();++i)given[i]=uint8_t(i*37);
 if(!h.importBattery(given)||!h.resetPreservingBattery()||!h.exportBattery(observed)||given!=observed)return 4;
 std::cout<<"MiloGB assembly ERAM reset preservation exact (32768 bytes)\n";
 auto saveDir=std::filesystem::path(argv[2]);
 auto save=saveDir/(ciphernes_image::sha256(gb.data(),gb.size())+".sav");
 {
   KioskSession kiosk(fw,gb,saveDir.string());if(!kiosk.valid())return 5;
   kiosk.setSampleRate(48000);
   bool varying=false;unsigned samples=0;int16_t out[4096];
   for(unsigned i=0;i<100;++i){if(!kiosk.runFrame())return 6;int count=kiosk.takeAudio(out,4096);samples+=count;
    for(int j=1;j<count;++j)if(out[j]!=out[0])varying=true;}
   if(!kiosk.flushBattery()||!varying||samples<70000)return 7;
   std::cout<<"Actual handheld sound "<<samples<<" PCM samples at 48000 Hz, varying signal\n";
 }
 std::ifstream saved(save,std::ios::binary);std::vector<uint8_t> data((std::istreambuf_iterator<char>(saved)),{});
 if(data.size()!=8192||data[0]!=0x7b)return 8;
 std::cout<<"Battery persisted 8192 bytes, correct A000 signature\n";
 {
   KioskSession kiosk(fw,gb,saveDir.string());if(!kiosk.valid())return 9;
   kiosk.setDip(0); // documented 1 minute timer
   uint64_t prev=0;bool firmwareReset=false;unsigned resetFrame=0;
   for(unsigned i=0;i<3950;++i){if(!kiosk.runFrame())return 10;
      uint64_t curr=kiosk.gbCycles();
      if(i>3000&&curr<prev){firmwareReset=true;resetFrame=i+1;break;}prev=curr;
   }
   std::cout<<"Firmware-controlled minute expiry reset: "<<(firmwareReset?"observed":"not observed")<<" TV frame="<<resetFrame<<"\n";
   if(!firmwareReset||!kiosk.flushBattery())return 11;
 }
 std::ifstream finalFile(save,std::ios::binary);std::vector<uint8_t> final((std::istreambuf_iterator<char>(finalFile)),{});
 return final.size()==8192&&final[0]==0x7b?0:12;
}
