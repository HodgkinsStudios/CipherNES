#include "ciphernes_core.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <vector>
// 100 Hz PLAY increments WRAM, INIT programs a steady pulse. Independent
// checks of PLAY cadence, PCM count and pulse frequency, not UI labels.
static std::vector<uint8_t> image(){
    std::vector<uint8_t> b(128+4096,0xea);
    std::fill(b.begin(),b.begin()+128,0);
    const uint8_t hdr[]={'N','E','S','M',0x1a,1,2,2,0,0x80,0,0x80,0x40,0x80};
    std::copy(hdr,hdr+sizeof hdr,b.begin());b[110]=0x10;b[111]=0x27;
    const uint8_t init[]={0x8d,0x00,0x60,0xa9,0x01,0x8d,0x15,0x40,0xa9,0xbf,0x8d,0x00,0x40,0xa9,0xff,0x8d,0x02,0x40,0xa9,0x08,0x8d,0x03,0x40,0x60};
    const uint8_t play[]={0xee,0x01,0x60,0x60};
    std::copy(init,init+sizeof init,b.begin()+128);std::copy(play,play+sizeof play,b.begin()+128+0x40);return b;
}
struct Measurement{int samples=0,cross=0;double seconds=0;uint64_t calls=0,ticks=0;};
static Measurement measure(CIPHERNES_Handle* h,int frames){
    Measurement m;int16_t prev=0,a[4096];auto old=ciphernes_nsf_elapsed(h);auto calls=ciphernes_nsf_play_calls(h);
    for(int i=0;i<frames;++i){m.ticks+=ciphernes_run_frame(h);int n;while((n=ciphernes_take_audio_samples_i16(h,a,4096))>0){m.samples+=n;for(int j=0;j<n;j++){m.cross+=prev<=0&&a[j]>0;prev=a[j];}}}
    m.seconds=ciphernes_nsf_elapsed(h)-old;m.calls=ciphernes_nsf_play_calls(h)-calls;return m;
}
static void near(double a,double b,double tolerance){if(std::abs(a-b)>tolerance){std::cerr<<"expected "<<b<<" +/- "<<tolerance<<", got "<<a<<"\n";std::abort();}}
int main(){
    auto h=ciphernes_create();auto b=image();assert(ciphernes_load_rom_image(h,b.data(),b.size(),"clock.nsf"));assert(ciphernes_nsf_get_track(h)==2);
    assert(ciphernes_nsf_get_clock(h)==1789773&&ciphernes_nsf_get_original_play_rate(h)==100);
    measure(h,12);auto orig=measure(h,60);near(orig.calls,100*orig.seconds,1);near(orig.samples,44100*orig.seconds,2);near(orig.cross,1789773.0/(16*256)*orig.seconds,3);
    auto elapsed=ciphernes_nsf_elapsed(h);auto calls=ciphernes_nsf_play_calls(h);assert(ciphernes_nsf_set_timing(h,894886.5,0));assert(ciphernes_nsf_elapsed(h)==elapsed&&ciphernes_nsf_play_calls(h)==calls&&ciphernes_nsf_get_track(h)==2&&ciphernes_nsf_peek(h,0x6000)==1);
    measure(h,12);auto half=measure(h,60);near(half.seconds,orig.seconds,1e-6);near(half.ticks,orig.ticks*.5,1);near(half.calls,100*half.seconds,1);near(half.samples,44100*half.seconds,2);near(half.cross,orig.cross*.5,3);
    assert(ciphernes_nsf_set_timing(h,1789773,50));measure(h,12);auto tempo=measure(h,60);near(tempo.calls,50*tempo.seconds,1);near(tempo.cross,orig.cross,3);
    assert(ciphernes_nsf_set_timing(h,3579546,200));measure(h,12);auto linked=measure(h,60);near(linked.calls,200*linked.seconds,1);near(linked.cross,orig.cross*2,4);
    for(int rate:{22050,32000,44100,48000,96000}){assert(ciphernes_nsf_set_sample_rate(h,rate));measure(h,12);auto m=measure(h,60);near(m.samples,rate*m.seconds,3);near(m.calls,200*m.seconds,1);near(m.cross,orig.cross*2,4);std::cout<<rate<<" Hz: "<<m.samples<<" samples, "<<m.calls<<" PLAY calls, "<<m.cross<<" pulse crossings\n";}
    for(double bad:{0.,499999.,4000001.,std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN()})assert(!ciphernes_nsf_set_timing(h,bad,100));
    for(double bad:{-1.,9.99,240.01,std::numeric_limits<double>::quiet_NaN()})assert(!ciphernes_nsf_set_timing(h,1789773,bad));
    assert(!ciphernes_nsf_set_sample_rate(h,0)&&!ciphernes_nsf_set_sample_rate(h,200000));assert(ciphernes_nsf_get_clock(h)==3579546&&ciphernes_nsf_get_play_rate(h)==200);
    assert(ciphernes_nsf_select_track(h,1));assert(ciphernes_nsf_elapsed(h)==0&&ciphernes_nsf_get_clock(h)==3579546&&ciphernes_nsf_get_play_rate(h)==200);
    assert(ciphernes_nsf_set_timing(h,1789773,0));assert(ciphernes_nsf_set_sample_rate(h,44100));assert(ciphernes_nsf_select_track(h,2));measure(h,12);auto restored=measure(h,60);near(restored.samples,orig.samples,1);near(restored.cross,orig.cross,1);near(restored.calls,orig.calls,1);
    ciphernes_nsf_stop(h);assert(ciphernes_nsf_set_timing(h,2000000,80));assert(ciphernes_run_frame(h)==0&&ciphernes_nsf_elapsed(h)==0);
    std::vector<uint8_t> nes(16+16384+8192,0);nes[0]='N';nes[1]='E';nes[2]='S';nes[3]=0x1a;nes[4]=1;nes[5]=1;assert(ciphernes_load_rom_image(h,nes.data(),nes.size(),"game.nes"));assert(!ciphernes_nsf_set_timing(h,2000000,80)&&!ciphernes_nsf_set_sample_rate(h,96000)&&ciphernes_nsf_get_clock(h)==0&&ciphernes_get_state_size(h)>0);assert(ciphernes_load_rom_image(h,b.data(),b.size(),"clock.nsf"));assert(ciphernes_nsf_get_clock(h)==1789773&&ciphernes_nsf_get_play_rate(h)==100);
    ciphernes_destroy(h);std::cout<<"Original: "<<orig.samples<<" samples / "<<orig.cross<<" crossings / "<<orig.calls<<" calls; half clock: "<<half.cross<<" crossings / "<<half.calls<<" calls; half tempo: "<<tempo.cross<<" crossings / "<<tempo.calls<<" calls; linked 2x: "<<linked.cross<<" crossings / "<<linked.calls<<" calls\nNSF independent timing, continuity, bounds, sample rates, track/mode isolation passed\n";
}
