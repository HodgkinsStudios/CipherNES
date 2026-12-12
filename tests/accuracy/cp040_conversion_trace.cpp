// Read-only diagnosis of legacy mapper-4 conversions. Observe actual bus
// accesses and instruction-boundary samples; do not modify cartridge data.
#include "ciphernes_core.cpp"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <tuple>
int main(int argc,char**argv){
 if(argc!=3)return 2;const unsigned frames=std::strtoul(argv[2],nullptr,10);if(!frames||frames>1800)return 2;
 auto*h=ciphernes_create();if(!h)return 2;if(!ciphernes_load_rom(h,argv[1])){ciphernes_destroy(h);return 3;}
 auto&bus=h->bus;auto&cpu=h->cpu;auto&ppu=bus.ppu;
 std::array<uint64_t,8>trainerWrites{},otherWrites{};
 std::map<std::tuple<unsigned,unsigned,unsigned>,uint64_t> mapperWrites;
 std::map<uint16_t,uint64_t> trainerVisits;
 uint64_t trainerSamples=0; unsigned currentPc=0;
 for(unsigned f=1;f<=frames;f++){
  ciphernes_set_controller(h,0,(f>=301&&f<=305)?CIPHERNES_BTN_START:0);ppu.frame_complete=false;
  while(!ppu.frame_complete){
   const bool slot=bus.cpuClockDivider==0; const bool eligible=slot&&!bus.dmaTransfer;
   if(eligible&&cpu.complete()){currentPc=cpu.PC;if(currentPc>=0x7000&&currentPc<=0x71ff){++trainerVisits[uint16_t(currentPc)];++trainerSamples;}}
   uint16_t a=0;bool wr=false;bool write=eligible&&cpu.upcomingBusAccess(a,wr)&&wr&&a>=0x8000;
   bus.clock();if(write){unsigned reg=((a>>12)&6)|(a&1);bool trainer=currentPc>=0x7000&&currentPc<=0x71ff; (trainer?trainerWrites:otherWrites)[reg]++;++mapperWrites[{trainer?1u:0u,a,bus.cpuOpenBus}];}
  }
  int16_t audio[4096];while(ciphernes_take_audio_samples_i16(h,audio,4096)>0){}
 }
 printf("mapper=%u frames=%u trainer_boundary_samples=%llu distinct_trainer_pcs=%zu\n",h->cart->mapperId(),frames,(unsigned long long)trainerSamples,trainerVisits.size());
 for(unsigned r=0;r<8;r++)printf("reg=%04x trainer=%llu other=%llu\n",0x8000+(r/2)*0x2000+(r&1),(unsigned long long)trainerWrites[r],(unsigned long long)otherWrites[r]);
 for(auto&[k,count]:mapperWrites){auto[t,a,v]=k;printf("write trainer=%u addr=%04x data=%02x count=%llu\n",t,a,v,(unsigned long long)count);}
 for(auto&[pc,count]:trainerVisits)printf("trainer_pc=%04x samples=%llu\n",pc,(unsigned long long)count);
 ciphernes_destroy(h);return 0;
}
