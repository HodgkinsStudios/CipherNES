#include "tas_studio.h"
#include <chrono>
#include <filesystem>
#include <iostream>
#include <fstream>
#include <stdexcept>
using namespace tas;
using Clock=std::chrono::steady_clock;
static void require(bool v,const char* msg){if(!v)throw std::runtime_error(msg);std::cout<<"PASS "<<msg<<"\n";}
int main(int argc,char**argv){try{
 if(argc!=2)return 2;Bytes rom;std::string e;require(loadImage(argv[1],rom,e),"load synthetic image");
 MovieDocument d;Rows track;for(size_t i=0;i<2050;++i)track.emplace_back(i*3,i*7,i==1802?2:0);d.branch().track.replace(0,0,track);
 TasSession linear;require(linear.open(rom,d)&&linear.setDiskCache("sparse"),"enable optional disk cache");
 auto t=Clock::now();require(linear.seek(2030),"cold long seek");auto gold=linear.bridge().capture();
 auto linearTime=std::chrono::duration<double>(Clock::now()-t).count();size_t n=0;std::filesystem::path cache;
 for(auto& f:std::filesystem::directory_iterator("sparse"))if(f.path().extension()==".cncache"){++n;cache=f.path();}
 size_t originalBytes=std::filesystem::file_size(cache);require(n==1&&originalBytes<(20u<<20),"one bounded disposable sparse checkpoint");
 TasSession fresh;require(fresh.open(rom,d)&&fresh.setDiskCache("sparse"),"fresh cache reader");t=Clock::now();require(fresh.seek(2030),"sparse fresh seek");
 auto diskTime=std::chrono::duration<double>(Clock::now()-t).count();require(fresh.bridge().capture().state==gold.state&&fresh.bridge().capture().image==gold.image,"disk-assisted state and pixels identical");
 if(!fresh.edit(64,1,{{128,64,2}}))return 2;TasSession changed;require(changed.open(rom,fresh.doc())&&changed.seek(2030),"changed prefix cold");
 require(fresh.seek(2030)&&fresh.bridge().capture().state==changed.bridge().capture().state,"old disk suffix never applied after input edit");
 {std::ofstream f(cache,std::ios::binary|std::ios::trunc);f<<"not a cache";}
 TasSession recover;require(recover.open(rom,d)&&recover.setDiskCache("sparse")&&recover.seek(2030)&&recover.bridge().capture().state==gold.state,"corrupt disposable disk cache replays from origin");
 require(linear.cacheBytes()<=(32u<<20),"hot state budget enforced");
 Track longMovie;Rows million(1000000);for(size_t i=0;i<million.size();++i)million[i].port1=uint8_t(i);
 longMovie.replace(0,0,million);auto other=longMovie;other.replace(500000,1,{{0xff,0xff}});require(longMovie.at(500000).port1!=other.at(500000).port1,"one-million-row COW fork");
 t=Clock::now();volatile size_t observations=0;for(size_t i=0;i<100000;++i)observations+=longMovie.at((i*41)%1000000).port1;auto scroll=std::chrono::duration<double>(Clock::now()-t).count();
 std::cout<<"BENCH cold_2030_s="<<linearTime<<" sparse_2030_s="<<diskTime<<" hot_bytes="<<linear.cacheBytes()<<" sparse_bytes="<<originalBytes<<" lookup_100000_s="<<scroll<<" checksum="<<observations<<"\n";return 0;
 }catch(const std::exception& x){std::cerr<<x.what()<<"\n";return 1;}}

