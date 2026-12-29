#include "ciphernes_core.h"
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <vector>
#include <cstring>
// Synthetic fixture: private test-only ROM, no original FDS BIOS content.
static void write(const char* name,const std::vector<uint8_t>&b){
 std::ofstream o(name,std::ios::binary);o.write(reinterpret_cast<const char*>(b.data()),b.size());assert(o);
}
static std::vector<uint8_t> state(CIPHERNES_Handle*h){
 std::vector<uint8_t>b(ciphernes_get_state_size(h));auto n=ciphernes_save_state_transient(h,b.data(),b.size());assert(n);b.resize(n);return b;
}
static void runPair(const char*name,const std::vector<uint8_t>&disk,int expected){
 write(name,disk);auto*p=ciphernes_create();auto*q=ciphernes_create();assert(p&&q);
 assert(ciphernes_load_rom(p,name)&&ciphernes_load_rom_image(q,disk.data(),uint32_t(disk.size()),name));
 assert(ciphernes_is_fds(p)&&ciphernes_is_fds(q));
 assert(ciphernes_fds_get_side_count(p)==expected&&ciphernes_fds_get_side_count(q)==expected);
 assert(ciphernes_fds_get_current_side(p)==0&&ciphernes_fds_get_current_side(q)==0);
 for(unsigned i=0;i<3;++i){assert(ciphernes_run_frame_with_input(p,0,0)&&ciphernes_run_frame_with_input(q,0,0));}
 assert(state(p)==state(q));
 ciphernes_fds_eject(p);ciphernes_fds_eject(q);assert(ciphernes_fds_get_current_side(p)==-1&&ciphernes_fds_get_current_side(q)==-1);
 for(int i=0;i<expected;++i){assert(ciphernes_fds_insert_next_side(p)&&ciphernes_fds_insert_next_side(q));assert(ciphernes_fds_get_current_side(p)==i&&ciphernes_fds_get_current_side(q)==i);}
 assert(state(p)==state(q));
 ciphernes_destroy(p);ciphernes_destroy(q);assert(std::remove(name)==0);
}
int main(){
 std::filesystem::create_directories("bios");
 #ifdef _WIN32
 _putenv_s("CIPHERNES_RUNTIME_DIR",std::filesystem::current_path().string().c_str());
 #else
 setenv("CIPHERNES_RUNTIME_DIR",std::filesystem::current_path().string().c_str(),1);
 #endif
 std::vector<uint8_t> bios(8192,0xea);
 // SEI and JMP to reset entry; all vectors point to this mock loop.
 bios[0]=0x78;bios[1]=0x4c;bios[2]=0;bios[3]=0xe0;
 for(unsigned i=8186;i<8192;i+=2){bios[i]=0;bios[i+1]=0xe0;}
 write("bios/disksys.rom",bios);
 for(size_t size:{65500u,65536u}){
  std::vector<uint8_t> disk(size*2);
  for(unsigned i=0;i<2;++i){const size_t off=i*size;disk[off]=1;std::memcpy(disk.data()+off+1,"*NINTENDO-HVC*",14);disk[off+21]=uint8_t(i);disk[off+56+(size==65536u?2:0)]=2;}
  runPair(size==65500u?"virtual.FDS":"virtual.QD",disk,2);
  auto*h=ciphernes_create();assert(h);
  assert(!ciphernes_load_rom_image(h,disk.data(),uint32_t(disk.size()),"not-a-disk.nes"));ciphernes_destroy(h);
  if(size==65500u){std::vector<uint8_t> header(16,0);std::memcpy(header.data(),"FDS\x1a",4);header[4]=2;header.insert(header.end(),disk.begin(),disk.end());runPair("headered.fds",header,2);}
 }
 std::puts("PASS raw FDS/QD path and virtual-image parity, side transitions and state, standard header retained, non-disk extension rejected");
}
