#include "ntsc_composite.h"
#include "rewind_history.h"
#include <chrono>
#include <cstdio>
#include <random>
using Clock=std::chrono::steady_clock;
int main(){
 std::vector<uint16_t> codes(256*240); std::vector<uint32_t> pixels(codes.size()); std::mt19937 rng(123); for(size_t n=0;n<codes.size();++n) codes[n]=uint16_t((rng()%512)|(((n%3)*8%12)<<9));
 ciphernes_composite::decode(codes.data(),pixels.data()); uint64_t sink=0;
 auto t=Clock::now(); for(int k=0;k<60;++k){ciphernes_composite::decode(codes.data(),pixels.data()); sink+=pixels[k];} printf("composite synthetic decode: %.3f ms/frame, checksum %llu\n",std::chrono::duration<double,std::milli>(Clock::now()-t).count()/60,(unsigned long long)sink);
 std::vector<uint8_t> state(32768); for(size_t j=0;j<state.size();j+=7) state[j]=uint8_t(rng()); std::vector<int16_t> audio(735); ciphernes_rewind::History h; h.append(state,pixels.data(),audio,0); t=Clock::now(); for(int k=0;k<600;++k){for(int j=0;j<1024;++j)pixels[(k*1024+j)%pixels.size()]^=0x00ff0000; state[k%state.size()]^=0x5a; h.append(state,pixels.data(),audio,k);} printf("rewind synthetic append: %.3f ms/frame, retained %zu, bytes %zu\n",std::chrono::duration<double,std::milli>(Clock::now()-t).count()/600,h.size(),h.usedBytes());
}
