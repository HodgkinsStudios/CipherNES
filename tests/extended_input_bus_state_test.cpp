#include "ciphernes_core.cpp"
#include <cassert>
#include <cstdio>
#include <vector>
static std::vector<uint8_t> image(){
 std::vector<uint8_t>a(16+32768+8192);a[0]='N';a[1]='E';a[2]='S';a[3]=26;a[4]=2;a[5]=1;a[7]=8;a[15]=0x2b;
 a[16]=0x4c;a[17]=0;a[18]=0x80;for(int i:{0x7ffa,0x7ffc,0x7ffe}){a[16+i]=0;a[17+i]=0x80;}return a;
}
static void tick(CIPHERNES_Handle*h,int n=12){while(n--)h->bus.clock();}
static void latch(CIPHERNES_Handle*h){h->bus.cpuWrite(0x4016,1);tick(h);h->bus.cpuWrite(0x4016,0);tick(h);}
static uint32_t read(CIPHERNES_Handle*h,int addr,int mask,int n){uint32_t v=0;while(n--){int x=h->bus.cpuRead(addr,true)&mask;assert((h->bus.cpuRead(addr,true)&mask)==x);assert((h->bus.cpuRead(addr,false)&mask)==x);v=(v<<1)|(x!=0);tick(h,96);}return v;}
static std::vector<uint8_t> save(CIPHERNES_Handle*h){std::vector<uint8_t>b(ciphernes_get_state_size(h));assert(!b.empty());assert(ciphernes_save_state_transient(h,b.data(),b.size())==b.size());return b;}
int main(){
 auto a=image();auto*h=ciphernes_create();auto*j=ciphernes_create();assert(h&&j);
 assert(ciphernes_load_rom_image(h,a.data(),a.size(),"synthetic-input.nes"));assert(ciphernes_load_rom_image(j,a.data(),a.size(),"synthetic-input.nes"));
 assert(ciphernes_default_input_device(h)==0x2b);auto legacy=save(h);assert(legacy[4]>=28&&legacy[4]<=31);
 assert(ciphernes_set_extended_input_device(h,0,CIPHERNES_INPUT_SNES_PAD));assert(ciphernes_set_extended_input_device(h,3,CIPHERNES_INPUT_SNES_MOUSE));
 assert(ciphernes_set_extended_pad(h,0,0xa5d0));assert(ciphernes_add_pointer_motion(h,3,-5,3,3));latch(h);
 assert(read(h,0x4016,1,5)==0x14);auto mid=save(h);assert(mid[4]==32);assert(ciphernes_load_state(j,mid.data(),mid.size()));
 assert(read(h,0x4016,1,11)==0x5d0);assert(read(j,0x4016,1,11)==0x5d0);
 assert(read(h,0x4017,2,32)==0x00c10385);assert(read(j,0x4017,2,32)==0x00c10385);
 assert(save(h)==save(j));
 // Truncated extension and conflicting nested device state must not mutate
 // the current report, attachment or ordinary machine state.
 auto before=save(j);auto truncated=mid;truncated.pop_back();assert(!ciphernes_load_state(j,truncated.data(),truncated.size()));assert(save(j)==before);
 auto bad=mid;const uint8_t* q=bad.data();const uint8_t* e=q+bad.size();uint32_t tmp=0;uint8_t b=0;uint64_t t=0;bool flag=false;std::string str;
 using namespace ciphernes_state;assert(read_u32(q,e,tmp)&&read_u32(q,e,tmp)&&read_u8(q,e,b)&&read_bool(q,e,flag)&&read_u64(q,e,t)&&read_string(q,e,str)&&read_u8(q,e,b)&&read_u32(q,e,tmp));
 const size_t offset=size_t(q-bad.data())+tmp;assert(offset<bad.size());bad[offset]=0xff;
 assert(!ciphernes_load_state(j,bad.data(),bad.size()));assert(save(j)==before);
 assert(ciphernes_load_state(j,legacy.data(),legacy.size()));assert(ciphernes_get_extended_input_device(j,0)==0&&ciphernes_get_extended_input_device(j,3)==0);
 assert(ciphernes_set_extended_input_device(h,3,CIPHERNES_INPUT_PARTY_TAP));assert(ciphernes_set_party_tap(h,0x2d));latch(h);assert((h->bus.cpuRead(0x4017)&28)==20);tick(h);assert((h->bus.cpuRead(0x4017)&28)==20);tick(h);assert((h->bus.cpuRead(0x4017)&28)==20);
 assert(!ciphernes_set_vaus_chain_mode(h,1));assert(ciphernes_set_extended_input_device(h,3,0));assert(ciphernes_set_vaus_chain_mode(h,1));assert(ciphernes_set_vaus_input(h,2,170,1));assert(ciphernes_set_vaus_input(h,3,340,1));latch(h);tick(h,30000);
 assert(h->bus.cpuRead(0x4016,true)&2);assert(h->bus.cpuRead(0x4017,true)&8);
 const auto s=save(h);assert(s[4]==32);assert(ciphernes_load_state(j,s.data(),s.size()));assert(ciphernes_get_vaus_chain_mode(j)==1);assert(read(h,0x4017,2,8)==read(j,0x4017,2,8));assert(read(h,0x4017,16,8)==read(j,0x4017,16,8));
 assert(ciphernes_set_vaus_connected(h,2,0));assert(ciphernes_set_vaus_chain_mode(h,2));assert(ciphernes_set_vaus_input(h,2,170,1));assert(ciphernes_set_vaus_input(h,3,340,0));latch(h);tick(h,30000);assert((h->bus.cpuRead(0x4017,true)&24)==8);assert(read(h,0x4016,2,9)&1);assert(read(h,0x4017,2,9)&1);assert(ciphernes_set_vaus_connected(h,2,0));
 assert(ciphernes_set_extended_input_device(h,0,CIPHERNES_INPUT_MIRACLE_PIANO));assert(ciphernes_piano_note(h,60,91));h->bus.cpuWrite(0x4016,1);tick(h,36);h->bus.cpuWrite(0x4016,0);tick(h);assert(read(h,0x4016,1,1)==1);assert(read(h,0x4016,1,8)==uint8_t(~0x90));auto p=save(h);assert(ciphernes_load_state(j,p.data(),p.size()));assert(ciphernes_get_extended_input_device(j,0)==CIPHERNES_INPUT_MIRACLE_PIANO);
 for(int region:{1,2}){auto*k=ciphernes_create();assert(ciphernes_set_timing_region(k,region));assert(ciphernes_load_rom_image(k,a.data(),a.size(),"synthetic-input.nes"));assert(ciphernes_set_extended_input_device(k,1,CIPHERNES_INPUT_SNES_PAD));assert(ciphernes_set_extended_pad(k,1,0x9010));latch(k);assert(read(k,0x4017,1,16)==0x9010);ciphernes_destroy(k);}
 ciphernes_destroy(h);ciphernes_destroy(j);puts("Extended bus / CPU clocks / pin coexistence / version32 roundtrip / v28-31 migration PASS");
}
