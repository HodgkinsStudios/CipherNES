#include "sprite_shift_lanes.h"
#include <cassert>
#include <cstdio>
#include <random>
using namespace ciphernes_sprite_lanes;
int main(){
 std::mt19937 r(0x39);
 for(unsigned i=0;i<1000000;++i){
   Bytes l{},h{},x{},c{};
   for(unsigned j=0;j<8;++j){l[j]=uint8_t(r());h[j]=uint8_t(r());x[j]=i%3?uint8_t(r()):uint8_t(r()%2);c[j]=i%3?uint8_t(r()%2):uint8_t(r());}
   auto a=l,b=h,d=x,e=c;
   unsigned n=i%9;
   assert(eligibleScalar(l,h,c,n)==eligible(l,h,c,n));
   shiftScalar(a,b,d,e,n);shift(l,h,x,c,n);
   assert(a==l&&b==h&&d==x&&e==c);
 }
 puts("PASS 1000000 exact sprite lane state and eligibility comparisons");
}
