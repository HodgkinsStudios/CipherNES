#include "../CipherNES_Ubuntu/miracle_host.h"
#include <cassert>
#include <cstdio>
int main(){MiracleHost h;std::vector<int16_t> tone(1024);h.byte(0x90);h.byte(60);h.byte(90);h.byte(0x91);h.byte(60);h.byte(80);assert(h.channels[0].voices[60].key&&h.channels[1].voices[60].key);h.message(0x80,60,0);assert(!h.channels[0].voices[60].key&&h.channels[1].voices[60].key);h.byte(0xc1);h.byte(16);assert(h.channels[1].program==16);h.mix(tone,44100,1);assert(std::any_of(tone.begin(),tone.end(),[](auto s){return s!=0;}));h.message(0xb1,64,127);h.message(0x81,60,0);assert(h.channels[1].voices[60].goal>0);h.message(0xb1,64,0);assert(h.channels[1].voices[60].goal==0);
 for(unsigned char b:{0xf0,0,0,0x42,1,6,1,3,11,0xf7})h.byte(b);assert(h.channels[1].split&&h.channels[1].lowPatch==3&&h.channels[1].highPatch==11);
 h.silence();std::fill(tone.begin(),tone.end(),0);h.mix(tone,44100,1);assert(std::all_of(tone.begin(),tone.end(),[](auto s){return s==0;}));puts("Generic Miracle host monitor: independent channels, program, split patch, sustain and silence PASS");}
