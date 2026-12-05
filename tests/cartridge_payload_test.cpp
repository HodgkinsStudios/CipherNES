// Check payload bounds before allocation; no commercial ROMs required.
#include "cartridge.h"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <vector>
static void fixture(const char* name, size_t bytes, bool trainer, bool nes2=false) {
    std::vector<uint8_t> data(bytes,0);
    data[0]='N';data[1]='E';data[2]='S';data[3]=26;
    data[4]=2;data[5]=1;data[6]=trainer?4:0;
    if(nes2){data[7]=8;data[9]=0xEE;}
    std::ofstream f(name,std::ios::binary);f.write(reinterpret_cast<const char*>(data.data()),data.size());
}
int main(){
    constexpr size_t size=16+32768+8192;
    fixture("payload_ok.nes",size,false);assert(Cartridge("payload_ok.nes").imageValid());
    fixture("payload_tail.nes",size+128,false);assert(Cartridge("payload_tail.nes").imageValid());
    fixture("payload_short.nes",size-1,false);assert(!Cartridge("payload_short.nes").imageValid());
    fixture("trainer_missing.nes",size,true);assert(!Cartridge("trainer_missing.nes").imageValid());
    fixture("trainer_ok.nes",size+512,true);assert(Cartridge("trainer_ok.nes").imageValid());
    fixture("nes2_oversized.nes",size,false,true);assert(!Cartridge("nes2_oversized.nes").imageValid());
    fixture("diskaster.nes",size+127,false);
    { std::fstream f("diskaster.nes",std::ios::in|std::ios::out|std::ios::binary); f.seekp(7);f.write("Diskaster",9); }
    Cartridge stamped("diskaster.nes");assert(stamped.imageValid()&&stamped.mapperId()==0);
    fixture("diskaster_short.nes",size-1,false);
    { std::fstream f("diskaster_short.nes",std::ios::in|std::ios::out|std::ios::binary); f.seekp(7);f.write("Diskaster",9); }
    assert(!Cartridge("diskaster_short.nes").imageValid());
    std::remove("diskaster.nes");std::remove("diskaster_short.nes");
    for(auto f:{"payload_ok.nes","payload_tail.nes","payload_short.nes","trainer_missing.nes","trainer_ok.nes","nes2_oversized.nes"})std::remove(f);
}
