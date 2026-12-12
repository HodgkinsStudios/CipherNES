#include "ntsc_composite.h"
#include "ppu2C02.h"
#include "ciphernes_core.h"
#include <cassert>
#include <cstdio>
#include <array>
#include <vector>
#include <algorithm>
using namespace ciphernes_composite;
static std::array<uint16_t,width*height> codes;
static std::array<uint32_t,width*height> rgb;
static uint32_t solid(uint16_t code, unsigned phase=0){codes.fill(code|(phase<<9));decode(codes.data(),rgb.data());return rgb[width*100+100];}
static unsigned r(uint32_t p){return (p>>16)&255;}static unsigned g(uint32_t p){return(p>>8)&255;}static unsigned b(uint32_t p){return p&255;}
int main(){
 assert(solid(0x0f)==0xff000000u);assert(solid(0x30)==0xffffffffu);
 auto blue=solid(0x21),red=solid(0x26),green=solid(0x2a);
 assert(b(blue)>r(blue)&&b(blue)>g(blue));assert(r(red)>g(red)&&r(red)>b(red));assert(g(green)>r(green)&&g(green)>b(green));
 assert(solid(0x21,4)==blue&&solid(0x21,8)==blue);
 assert(solid(0x30|0x1c0)!=0xffffffffu);assert(solid(0x0f|0x1c0)==0xff000000u);
 // Identical pixel codes arranged differently produce phase-dependent luma/chroma.
 for(int y=0;y<height;++y)for(int x=0;x<width;++x)codes[y*width+x]=uint16_t(0x21+4*(x%3));
 decode(codes.data(),rgb.data());auto first=rgb;for(auto&c:codes)c|=4<<9;decode(codes.data(),rgb.data());assert(first!=rgb);
 // Capture cannot affect native output or timing; PAL falls back to RGB.
 PPU2C02 a,bp; a.reset();bp.reset();bp.setCompositeCapture(true);
 for(int f=0;f<2;++f){a.frame_complete=bp.frame_complete=false;while(!a.frame_complete){a.clock();bp.clock();assert(a.currentCycle()==bp.currentCycle()&&a.currentScanline()==bp.currentScanline());}assert(bp.frame_complete&&a.getFrame()==bp.getFrame());}
 assert(bp.compositeAvailable());bp.setPalTiming(true);assert(!bp.compositeAvailable());bp.setPalTiming(false);bp.setCompositeCapture(false);assert(!bp.compositeAvailable());
 auto*h=ciphernes_create();assert(h);assert(ciphernes_get_composite_framebuffer(h)==ciphernes_get_framebuffer(h));
 // Frame-boundary replay: existing saved master clock restores signal phase.
 std::vector<uint8_t> rom(16+16384,0);rom[0]='N';rom[1]='E';rom[2]='S';rom[3]=26;rom[4]=1;
 rom[16]=0x4c;rom[17]=0;rom[18]=0x80;for(unsigned j=0x3ffa;j<0x4000;j+=2){rom[16+j]=0;rom[16+j+1]=0x80;}
 assert(ciphernes_load_rom_image(h,rom.data(),rom.size(),"composite-fixture.nes"));ciphernes_enable_composite_video(h,1);
 assert(ciphernes_run_frame(h));assert(ciphernes_run_frame(h));
 std::vector<uint8_t> st(ciphernes_get_state_size(h));assert(ciphernes_save_state_transient(h,st.data(),st.size())==st.size());
 assert(ciphernes_run_frame(h));auto* image=ciphernes_get_composite_framebuffer(h);std::vector<uint32_t> expected(image,image+width*height);
 assert(ciphernes_load_state(h,st.data(),st.size()));assert(ciphernes_get_composite_framebuffer(h)==ciphernes_get_framebuffer(h));
 assert(ciphernes_run_frame(h));image=ciphernes_get_composite_framebuffer(h);assert(std::equal(expected.begin(),expected.end(),image));
 ciphernes_destroy(h);
 std::puts("PASS NTSC waveform, hue order, phase-dependent crosstalk, capture isolation and RGB fallback");
}
