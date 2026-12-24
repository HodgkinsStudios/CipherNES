#include "ciphernes_core.h"
#include "bus.h"
#include "cpu6502.h"
#include "state_io.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <vector>
static void at(PPU2C02& p,int y,int x){for(int i=0;i<106393;++i){if(p.currentScanline()==y&&p.currentCycle()==x)return;p.clock();}assert(false);}
static std::vector<uint8_t> save(CIPHERNES_Handle* h){std::vector<uint8_t> s(ciphernes_get_state_size(h));assert(ciphernes_save_state_transient(h,s.data(),s.size())==s.size());return s;}
int main(){
 Bus b; CPU6502 c;c.connect(&b);b.cpu=&c;b.setTimingRegion(2);b.reset();
 for(int i=0;i<106392;i++)b.clock();std::vector<uint8_t> a;b.apu.saveState(a);const uint8_t* p=a.data()+2+4*sizeof(double);uint64_t cpu=0;assert(ciphernes_state::read_u64(p,a.data()+a.size(),cpu)&&cpu==35464);
 PPU2C02 v;v.setTimingRegion(2);v.reset();v.cpuWrite(0,0x80);
 at(v,241,4);assert(!(v.cpuRead(2,true)&0x80)&&!v.nmiLineActive());
 at(v,290,340);assert(!(v.cpuRead(2,true)&0x80));
 at(v,291,4);assert((v.cpuRead(2,true)&0x80)&&v.nmiLineActive());
 v.cpuWrite(3,0x20);v.dmaWriteOam(0x77);assert(v.oam[0x20]==0x77); // no PAL-only forced OAM refresh
 at(v,311,3);assert(!(v.cpuRead(2,true)&0x80)&&!v.nmiLineActive());
 v.cpuWrite(1,0x18);at(v,0,0);for(int f=0;f<3;++f){v.frame_complete=false;unsigned n=0;while(!v.frame_complete){v.clock();++n;assert(n<=106392);}assert(n==106392);}
 // NES2 or legacy headers are untouched; explicit region selection is session-wide.
 std::vector<uint8_t> rom(16+16384,0);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=0x1a;rom[4]=1;rom[16]=0x4c;rom[18]=0x80;for(unsigned i=0x3ffa;i<0x4000;i+=2)rom[16+i+1]=0x80;
 auto* h=ciphernes_create();assert(ciphernes_get_timing_region(h)==0&&!ciphernes_set_timing_region(h,3));assert(ciphernes_set_timing_region(h,2)&&!ciphernes_get_pal_timing(h));assert(ciphernes_load_rom_image(h,rom.data(),rom.size(),"dendy-timing.nes"));assert(!ciphernes_set_timing_region(h,1));assert(std::abs(ciphernes_get_nominal_frame_rate(h)-50.00698)<0.01);
 unsigned samples=0;int16_t buf[4096];for(int f=0;f<5;f++){assert(ciphernes_run_frame(h)==106392);int n;while((n=ciphernes_take_audio_samples_i16(h,buf,4096))>0)samples+=n;}assert(samples>=4408&&samples<=4412);
 // Dendy has no in-flight home NTSC M2 write. This must stay a backward-readable v28 save.
 auto s=save(h);assert(s.size()>8&&s[4]==28&&s[5]==0&&s[6]==0&&s[7]==0&&s[8]==2);ciphernes_run_frame(h);auto next=save(h);assert(ciphernes_load_state(h,s.data(),s.size()));ciphernes_run_frame(h);assert(save(h)==next);
 for(int r=0;r<2;r++){auto* old=ciphernes_create();assert(ciphernes_set_timing_region(old,r));assert(ciphernes_load_rom_image(old,rom.data(),rom.size(),"dendy-timing.nes"));assert(!ciphernes_load_state(old,s.data(),s.size()));auto legacy=save(old);legacy[4]=22;assert(ciphernes_load_state(old,legacy.data(),legacy.size()));assert(!ciphernes_load_state(h,legacy.data(),legacy.size()));ciphernes_destroy(old);}
 FamilyBasicTape t;t.create(2);assert(t.rate==1773448&&t.record(2));t.tick(2);auto tape=t.encode();FamilyBasicTape restored;assert(restored.decode(tape.data(),tape.size())&&restored.rate==1773448&&restored.length()==1);
 ciphernes_destroy(h);std::printf("PASS Dendy 3:1 CPU/PPU, 312 lines, delayed vblank/NMI, OAM, no odd skip, %u audio samples/5 frames, region isolation and v22 compatibility, tape clock\n",samples);
}
