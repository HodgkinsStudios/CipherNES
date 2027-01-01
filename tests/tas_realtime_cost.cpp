#include "tas_studio.h"
#include <chrono>
#include <iostream>
#include <algorithm>
using namespace tas;
using Clock=std::chrono::steady_clock;
int main(int argc,char**argv){
 if(argc!=3)return 2;Bytes rom;std::string e;if(!loadImage(argv[1],rom,e))return 3;
 std::string mode=argv[2];MovieDocument d;const size_t rows=mode=="long-record"?1000000:mode=="record"?0:10000;
 d.branch().track.replace(0,0,Rows(rows));TasSession s;if(!s.open(rom,d))return 4;
 std::vector<double> costs;auto begin=Clock::now();
 for(unsigned i=0;i<180;++i){auto a=Clock::now();
    if(mode=="play"){if(!s.step())return 5;}
    else if(!s.record(TasInputFrame{uint8_t(i),0,0}))return 6;
    if(i>=20)costs.push_back(std::chrono::duration<double,std::milli>(Clock::now()-a).count());
 }
 std::sort(costs.begin(),costs.end());std::cout<<"SESSION "<<mode<<" ms="<<costs[80]<<","<<costs[151]<<","<<costs[158]<<" history="<<s.historyBytes()<<" cache="<<s.cacheBytes()<<" state="<<hash(s.bridge().capture().state)<<"\n";
}
