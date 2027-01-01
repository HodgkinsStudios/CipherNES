// Compare interactive frame-back scrubbing and long forward seeks using an
// authored polling cartridge. The identical fixture also compiles against M6.
#include "tas_studio.h"
#include <chrono>
#include <iostream>
#include <filesystem>
#include <stdexcept>
using namespace tas;
using Clock=std::chrono::steady_clock;
int main(int argc,char**argv){try{
 if(argc!=3)return 2;std::string mode=argv[2];Bytes rom;std::string err;
 if(!loadImage(argv[1],rom,err))throw std::runtime_error(err);
 MovieDocument d;Rows rows;for(size_t i=0;i<2050;++i)rows.emplace_back(i*3,i*7,i==1802?2:0);d.branch().track.replace(0,0,rows);
 TasSession s;if(!s.open(rom,d)||!s.setDiskCache("cache"))return 3;
 unsigned long long checksum=0;
 auto digest=[&](){auto state=s.bridge().capture();std::string sh=hash(state.state);Bytes p;for(auto x:state.image)for(int i=0;i<4;++i)p.push_back(x>>(8*i));
    std::cout<<" state="<<sh<<" pixels="<<hash(p);};
 auto start=Clock::now();if(mode=="scrub"){if(!s.seek(110))return 3;start=Clock::now();for(unsigned i=0;i<12;++i){if(!s.seek(s.cursor-1))return 3;
     auto x=s.bridge().pixels();checksum+=x[i];}}else if(mode=="seek"){if(!s.seek(2030))return 3;}else return 2;
 const double wall=std::chrono::duration<double>(Clock::now()-start).count();
 std::cout<<mode<<" seconds="<<wall<<" hot_bytes="<<s.cacheBytes()<<" checksum="<<checksum;digest();std::cout<<"\n";return 0;
 }catch(const std::exception& e){std::cerr<<e.what();return 1;}}
