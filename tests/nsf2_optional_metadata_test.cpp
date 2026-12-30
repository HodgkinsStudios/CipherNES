#include "nsf_memory.h"
#include <cassert>
#include <iostream>
using Bytes=std::vector<uint8_t>;
static void chunk(Bytes& v,const char* id,const Bytes& d){
    uint32_t n=d.size();for(int i=0;i<4;++i)v.push_back(uint8_t(n>>(8*i)));
    v.insert(v.end(),id,id+4);v.insert(v.end(),d.begin(),d.end());
}
static Bytes nsf(){
    Bytes v(128+8192,0);const uint8_t h[]={'N','E','S','M',26,2,1,1,0,0x80,0,0x80,1,0x80};
    std::copy(h,h+sizeof h,v.begin());v[125]=0;v[126]=32;v[128]=0x60;v[129]=0x60;return v;
}
int main(){
    NsfMemory m;auto b=nsf();
    auto parse=[&](const Bytes& v){return m.parse(v.data(),v.size());};
    assert(parse(b));
    chunk(b,"text",{'T',0});assert(parse(b)&&m.payload.size()==8192);
    auto complete=b;chunk(complete,"tlbl",{'A',0});assert(parse(complete)&&m.labels.size()==1&&m.labels[0]=="A");
    auto trunc=b;trunc.pop_back();assert(!parse(trunc));
    auto partial=b;partial.push_back(0);assert(!parse(partial));
    auto required=b;required[124]=0x80;assert(!parse(required));chunk(required,"NEND",{});assert(parse(required));
    auto badEnd=b;chunk(badEnd,"NEND",{1});assert(!parse(badEnd));
    auto trailing=b;chunk(trailing,"NEND",{});trailing.push_back(0);assert(!parse(trailing));
    auto unknown=b;chunk(unknown,"BAD!",{});assert(!parse(unknown));
    auto dup=b;chunk(dup,"text",{'A',0});assert(!parse(dup));
    Bytes ne={'N','S','F','E'};chunk(ne,"INFO",{0,0x80,0,0x80,1,0x80,0,0,1,0});
    chunk(ne,"DATA",{0x60,0x60});chunk(ne,"text",{'T',0});assert(!parse(ne));chunk(ne,"NEND",{});assert(parse(ne));
    std::cout<<"NSF2 optional complete EOF; strict required/NSFe terminators; malformed/truncated/duplicate and unknown mandatory metadata PASS\n";
}
