#define main fixture_main
#include "vs_dual_machine_test.cpp"
#undef main
#include "vs_dual_timeline.h"
using namespace vs_dual_timeline;
static void drain(VsDualMachine& m){int16_t a[4096];for(unsigned s=0;s<2;++s)while(m.takeAudio(s,a,4096)>0){}}
static void rehash(std::vector<uint8_t>& v){auto h=ciphernes_image::sha256(v.data(),v.size()-64);std::copy(h.begin(),h.end(),v.end()-64);}
int main(){
    fixture("primary.nes",false);fixture("secondary.nes",true);
    auto m=VsDualMachine::openLaboratoryPair("primary.nes","secondary.nes");assert(m);m->setAudioRate(48000);
    Movie movie;History hist(8*1024*1024,5);Input in{};
    assert(!movie.start(*m,48000));assert(!hist.capture(*m,0));assert(step(*m,in));drain(*m);assert(movie.start(*m,48000));assert(hist.capture(*m,0));
    std::vector<std::vector<uint8_t>> states{m->savePairedState()};
    for(unsigned f=1;f<=8;++f){in[0].port1=uint8_t(f);in[1].port2=uint8_t(f*7);in[0].dips=uint8_t(f);in[1].coin_contacts=f%4;in[0].service=f%2;assert(step(*m,in));drain(*m);assert(movie.append(in));assert(hist.capture(*m,f));states.push_back(m->savePairedState());assert(hist.size()<=5&&hist.usedBytes()<=8*1024*1024);}
    size_t cursor=0;for(size_t target=7;target>=4;--target){assert(hist.back(m,cursor)&&cursor==target);if(target==4)break;}assert(!hist.back(m,cursor));assert(cursor==4);movie.frames.resize(cursor);
    // Replay original fifth input after branch; exact serialized frame state.
    in[0].port1=5;in[1].port2=35;in[0].dips=5;in[1].coin_contacts=1;in[0].service=1;
    assert(step(*m,in));drain(*m);assert(movie.append(in));assert(hist.capture(*m,5));assert(m->savePairedState()==states[5]);
    auto bytes=movie.encode();assert(!bytes.empty());Movie restored;assert(Movie::decode(bytes,restored));assert(restored.frames.size()==5&&restored.initial==movie.initial);
    auto original=restored.encode();auto bad=bytes;bad[40]^=1;assert(!Movie::decode(bad,restored)&&restored.encode()==original);
    bad=bytes;bad.pop_back();assert(!Movie::decode(bad,restored));bad=bytes;bad[16+movie.initial.size()+3]=4;rehash(bad);assert(!Movie::decode(bad,restored));
    bad=bytes;std::fill(bad.begin()+12,bad.begin()+16,255);rehash(bad);assert(!Movie::decode(bad,restored));
    assert(!restored.restore(*m,44100));auto p=restored.restore(*m,48000);assert(p);for(auto& f:restored.frames){assert(step(*p,f));drain(*p);}assert(p->savePairedState()==states[5]);
    auto reversed=VsDualMachine::openLaboratoryPair("secondary.nes","primary.nes");assert(reversed&&!restored.restore(*reversed,48000));
    History tiny(64,1);assert(!tiny.capture(*m,0)&&tiny.size()==0&&tiny.usedBytes()==0);
    auto before=m->savePairedState();in[1].service=2;assert(!step(*m,in)&&!movie.append(in)&&before==m->savePairedState());
    std::remove("primary.nes");std::remove("secondary.nes");puts("PASS paired rewind branch, bounded history, four ports/cabinet movie, exact state, corruption/rate/identity guards");
}
