#include "ppu2C02.h"
#include <array>
#include <cstdio>
#include <cstdlib>
#include "cartridge.h"
#include <memory>
#include <vector>
#include <fstream>
#include <filesystem>
#include <unistd.h>
static unsigned long totals=0,fail[4]={};
static void at(PPU2C02&p,int y,int x){for(int n=0;n<130000;n++){if(p.currentScanline()==y&&p.currentCycle()==x)return;p.clock();}std::abort();}
static std::shared_ptr<Cartridge> vc;
static std::shared_ptr<Cartridge> makeVs(){
 const std::string name=std::string("oam-guard-")+std::to_string(getpid())+".nes";
 std::vector<uint8_t>b(16+32768+16384);b[0]='N';b[1]='E';b[2]='S';b[3]=26;b[4]=2;b[5]=2;b[6]=0x30;b[7]=0x69;
 std::ofstream f(name,std::ios::binary);f.write((const char*)b.data(),b.size());f.close();
 vc=std::make_shared<Cartridge>(name);std::filesystem::remove(name);if(!vc->imageValid()||!vc->isVsUniSystem())std::abort();return vc;
}
static void trial(int region,unsigned mask,unsigned address){
 PPU2C02 p;p.reset();p.setTimingRegion(region==3?0:region);if(region==3)p.connectCartridge(vc);at(p,p.preRenderLine()-1,301);
 p.cpuWrite(1,mask);at(p,p.preRenderLine()-1,320);std::array<uint8_t,256> ox;
 for(unsigned j=0;j<256;j++)ox[j]=p.oam[j]=uint8_t((j*97+157)^(j>>3));p.cpuWrite(3,address);
 at(p,p.preRenderLine(),1);
 for(unsigned j=0;j<=8;j++){
   for(unsigned k=0;k<256;k++){
    const bool copy=(region==0&&mask&&(address&0xf8)&&k<j);
    const unsigned exp=copy?ox[(address&0xf8)+k]:ox[k];
    totals++;if(p.oam[k]!=exp)fail[region]++;
   }p.clock();
 }}
int main(){
 auto vs=makeVs();

 for(unsigned r=0;r<4;r++)for(unsigned mask:{0u,8u,16u,24u})for(unsigned a:{0u,1u,7u,8u,9u,15u,16u,17u,127u,128u,248u,255u})trial(r,mask,a);
 std::printf("combinations=192 checks=%lu mismatches_NTSC=%lu mismatches_PAL=%lu mismatches_Dendy=%lu mismatches_Vs=%lu\n",totals,fail[0],fail[1],fail[2],fail[3]);
 return fail[0]||fail[1]||fail[2]||fail[3];}
