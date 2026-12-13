#include "vs_dual_timeline.h"
#include <cassert>
#include <cstdio>
#include <cstring>
using namespace vs_dual_timeline;
static Input input(int f){Input v{};for(unsigned s=0;s<2;++s){v[s].port1=(f%13==s)?0x80:0;v[s].port2=(f%17==s)?0x20:0;v[s].dips=0;v[s].coin_contacts=(f>=20&&f<23)?1:0;v[s].service=(f==30&&s==1)?1:0;}return v;}
struct Sample {std::vector<uint8_t> state;std::array<std::vector<int16_t>,2> audio;};
static Sample sample(VsDualMachine& m){Sample s;int16_t a[4096];for(unsigned i=0;i<2;++i){int n=m.takeAudio(i,a,4096);s.audio[i].assign(a,a+n);}s.state=m.savePairedState();assert(!s.state.empty());return s;}
int main(int argc,char**argv){assert(argc==5);auto m=VsDualMachine::openVerifiedPair(argv[1],argv[2]);assert(m);m->setAudioRate(48000);for(int i=0;i<10;++i){assert(step(*m,Input{}));sample(*m);}Movie movie;assert(movie.start(*m,48000));History h(64*1024*1024,40);assert(h.capture(*m,0));std::vector<Sample> samples;for(int f=1;f<=30;++f){auto v=input(f);assert(step(*m,v)&&movie.append(v));samples.push_back(sample(*m));assert(h.capture(*m,f));}size_t memory=h.usedBytes();size_t cursor=0;unsigned rewind=0;for(int i=29;i>=20;--i){assert(h.back(m,cursor)&&cursor==unsigned(i));assert(m->savePairedState()==samples[i-1].state);++rewind;}movie.frames.resize(cursor);
    unsigned branch=0;for(int f=21;f<=30;++f){auto v=input(f);assert(step(*m,v)&&movie.append(v));auto s=sample(*m);assert(s.state==samples[f-1].state&&s.audio==samples[f-1].audio);assert(h.capture(*m,f));++branch;}
    auto encoded=movie.encode();Movie loaded;assert(Movie::decode(encoded,loaded));assert(!loaded.restore(*m,44100));auto wrong=VsDualMachine::openVerifiedPair(argv[3],argv[4]);assert(wrong&&!loaded.restore(*wrong,48000));auto replay=loaded.restore(*m,48000);assert(replay);unsigned matches=0;for(auto& v:loaded.frames){assert(step(*replay,v));auto s=sample(*replay);assert(s.state==samples[matches].state&&s.audio==samples[matches].audio);++matches;}
    assert(m->watchdogResetCount()==0&&replay->watchdogResetCount()==0);printf("rewind=%u branch_state_pcm=%u movie_state_pcm=%u history_bytes=%zu movie_bytes=%zu watchdog=0\n",rewind,branch,matches,memory,encoded.size());}
