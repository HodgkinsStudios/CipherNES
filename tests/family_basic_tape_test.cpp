#include "bus.h"
#include "cartridge.h"
#include "ciphernes_core.h"
#include "../CipherNES_Ubuntu/family_basic_keys.h"
#include "../CipherNES_Ubuntu/family_basic_wav.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <set>

static void fixture(const char* file,bool pal){
 std::vector<uint8_t> r(16+32768+8192,0);r[0]='N';r[1]='E';r[2]='S';r[3]=26;r[4]=2;r[5]=1;r[7]=8;r[10]=5;r[12]=pal;r[15]=0x23;
 // Write alternating output levels, with K enable, then repeat.
 const uint8_t code[]={0x78,0xa9,5,0x8d,0x16,0x40,0xa2,80,0xca,0xd0,0xfd,0xa9,4,0x8d,0x16,0x40,0xa2,80,0xca,0xd0,0xfd,0x4c,1,0x80};
 std::copy(std::begin(code),std::end(code),r.begin()+16);for(int i=0;i<3;++i){r[16+0x7ffa+i*2]=0;r[16+0x7ffb+i*2]=0x80;}
 std::ofstream f(file,std::ios::binary);f.write((char*)r.data(),r.size());
}
int main(){
 std::set<int> unique(familyKeys.begin(),familyKeys.end());assert(unique.size()==72);
 for(int k=0;k<72;++k){std::array<uint8_t,512> host{};host[familyKeys[k]]=1;auto m=familyMatrix(host.data(),host.size(),familyKeys,{});for(int r=0;r<9;++r)assert(m[r]==(r==k/8?(1u<<(k%8)):0));}
 unsigned matrix=0;
 for(bool pal:{false,true}){
  fixture("basic.nes",pal);auto cart=std::make_shared<Cartridge>("basic.nes");Bus b;b.insertCartridge(cart);b.reset();b.palTiming=pal;assert(b.familyKeyboard.connected);
  for(unsigned row=0;row<9;++row){for(unsigned mask=0;mask<256;++mask){b.familyKeyboard.keys.fill(0);b.familyKeyboard.keys[row]=uint8_t(mask);b.cpuWrite(0x4016,5);b.cpuWrite(0x4016,4);for(unsigned i=0;i<row;++i){b.cpuWrite(0x4016,6);b.cpuWrite(0x4016,4);}assert((b.cpuRead(0x4017,true)&30)==((~mask&15)<<1));b.cpuWrite(0x4016,6);assert((b.cpuRead(0x4017,true)&30)==((~(mask>>4)&15)<<1));matrix+=2;}}
  auto& t=b.familyTape;t.create(pal);assert(t.record(pal));b.cpuWrite(0x4016,5);for(unsigned i=0;i<1024;++i)t.tick(pal);b.cpuWrite(0x4016,4);for(unsigned i=0;i<512;++i)t.tick(pal);t.mode=0;assert(t.length()==1536&&t.runs.size()==2);assert(t.position()==1536);t.rewind();assert(t.play());assert(b.cpuRead(0x4016,true)&2);b.cpuWrite(0x4016,0);assert(!(b.cpuRead(0x4016,true)&2));b.cpuWrite(0x4016,4);for(int i=0;i<1024;++i)t.tick(pal);assert(!(b.cpuRead(0x4016,true)&2));for(int i=0;i<512;++i)t.tick(pal);assert(t.mode==0&&t.position()==1536);
  auto encoded=t.encode();FamilyBasicTape decoded;assert(decoded.decode(encoded.data(),encoded.size()));assert(decoded.runs==t.runs);auto corrupt=encoded;corrupt[12]^=1;assert(!decoded.decode(corrupt.data(),corrupt.size()));assert(decoded.runs==t.runs);assert(!decoded.decode(encoded.data(),encoded.size()-1));
  decoded.seek(800);assert(decoded.play());for(int i=0;i<123;++i)decoded.tick(pal);std::vector<uint8_t> state;decoded.save(state);auto p=static_cast<const uint8_t*>(state.data());FamilyBasicTape restored;assert(restored.load(p,p+state.size(),pal)&&restored.position()==923&&restored.mode==1);assert(restored.read(true)==2);restored.tick(pal);assert(restored.position()==924);
  // Cross-clock playback consumes exactly the rational number of source clocks.
  FamilyBasicTape cross;assert(cross.decode(encoded.data(),encoded.size()));assert(cross.play());
  for(int j=0;j<700;++j)cross.tick(!pal);
  assert(cross.position()==uint64_t(700)*FamilyBasicTape::hz(pal)/FamilyBasicTape::hz(!pal));
  cross.seek(UINT64_MAX);assert(cross.position()==cross.length()&&cross.mode==0);
  FamilyBasicTape bounded;bounded.create(pal);const uint64_t limit=uint64_t(bounded.rate)*bounded.MaxSeconds;uint64_t left=limit;
  while(left){auto n=uint32_t(std::min<uint64_t>(left,bounded.MaxRun));assert(bounded.append(true,n));left-=n;}
  assert(bounded.length()==limit&&!bounded.append(false));bounded.end();assert(!bounded.record(pal));auto full=bounded.encode();FamilyBasicTape checkFull;assert(checkFull.decode(full.data(),full.size()));assert(checkFull.length()==limit);std::vector<uint8_t> tooLong;assert(!family_wav::exportPcm(checkFull,tooLong));
  decoded.rewind();assert(!decoded.record(pal));decoded.end();assert(decoded.record(pal));decoded.tick(pal);assert(decoded.length()==1537);decoded.mode=0;
  std::vector<uint8_t> wav;assert(family_wav::exportPcm(t,wav));FamilyBasicTape fromWav;assert(family_wav::import(wav,pal,fromWav));assert(fromWav.runs.size()==2);assert(fromWav.runs[0]>>31);assert(t.length()-fromWav.length()<40);wav[0]='x';assert(!family_wav::import(wav,pal,fromWav));
  auto h=ciphernes_create();assert(ciphernes_set_pal_timing(h,pal));assert(ciphernes_load_rom(h,"basic.nes"));assert(ciphernes_get_family_keyboard_connected(h));assert(!ciphernes_set_power_pad_connected(h,2,1));assert(!ciphernes_set_zapper_connected(h,1,1));assert(ciphernes_tape_command(h,5)&&ciphernes_tape_command(h,2));assert(ciphernes_run_frame_with_input(h,0,0));assert(ciphernes_tape_length(h)>10000);assert(ciphernes_tape_command(h,0));auto n=ciphernes_tape_export(h,nullptr,0);assert(n>100);std::vector<uint8_t> data(n);assert(ciphernes_tape_export(h,data.data(),n)==n);assert(ciphernes_tape_command(h,3)&&ciphernes_tape_command(h,1));auto cap=ciphernes_get_state_size(h);std::vector<uint8_t> save(cap);assert(ciphernes_save_state_transient(h,save.data(),cap)==cap);assert(ciphernes_tape_command(h,6));assert(ciphernes_load_state(h,save.data(),cap));assert(ciphernes_tape_mode(h)==1&&ciphernes_tape_position(h)==0);assert(ciphernes_tape_length(h)>10000);assert(ciphernes_run_frame_with_input(h,0,0));assert(ciphernes_tape_position(h)>10000);assert(ciphernes_tape_import(h,data.data(),n));assert(ciphernes_tape_position(h)==0);assert(ciphernes_set_family_keyboard_connected(h,0));assert(ciphernes_tape_mode(h)==0);assert(ciphernes_set_power_pad_connected(h,2,1));ciphernes_destroy(h);
 }
 std::printf("PASS %u matrix column checks, all 72 SDL mappings, NTSC/PAL cycle pulses, WAV/native validation, duration cap, cross-clock playback, actual 6502 recording, API conflicts and state round-trip\n",matrix);
}
