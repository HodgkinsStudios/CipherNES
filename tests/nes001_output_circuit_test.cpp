#include "nes001_audio_output.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <vector>
static constexpr double guest=1789773.0*2.0;
static constexpr double rate=44100;
static constexpr double pi=3.14159265358979323846;
static double ratio(double f){
 Nes001AudioOutput a;
 assert(a.configure(1/guest,rate));
 double sum=0;int n=0,pos=0;
 for(int i=0;i<800000;++i)a.feed(std::sin(2*pi*f*i/guest),[&](float y){if(pos++>4410){sum+=double(y)*y;++n;}});
 assert(std::abs(pos - 800000*rate/guest)<1.1);
 return std::sqrt(2*sum/n);
}
int main(){
 const auto& w=Nes001AudioOutput::weights();
 double gain=0;for(unsigned i=0;i<w.size();++i){gain+=w[i];assert(std::abs(w[i]-w[w.size()-i-1])<1e-13);}
 assert(std::abs(gain-1)<1e-13);
 const auto expected=[](double f){double x=2*pi*f*Nes001AudioOutput::highPassSeconds,y=2*pi*f*Nes001AudioOutput::lowPassSeconds;return x/std::sqrt((1+x*x)*(1+y*y));};
 for(auto f:{20.,200.,1000.,10000.}){auto a=ratio(f);assert(std::abs(a-expected(f))<0.009);printf("analytic-conformance %.0f %.8f %.8f\n",f,a,expected(f));}
 const auto high=ratio(40000.0);assert(high<0.0002);
 printf("40000 Hz alias residual %.8g\n",high);
 for(int first:{3331,9051,17771,29999}){
  Nes001AudioOutput s,t;
  assert(s.configure(1/guest,rate)&&t.configure(1/guest,rate));
  auto gen=[](int n){return (n%1201)/1200.0;};
  for(int j=0;j<first;++j)s.feed(gen(j),[](float){});
  auto start=s.snapshot();
  assert(t.restore(start));
  auto bad=start;bad.head=9999;assert(!t.restore(bad));bad=start;bad.phase=255;assert(!t.restore(bad));
  bad=start;bad.history[17]=std::numeric_limits<float>::quiet_NaN();assert(!t.restore(bad));
  std::vector<float> left,right;
  for(int j=first;j<first+40001;++j){s.feed(gen(j),[&](float v){left.push_back(v);});t.feed(gen(j),[&](float v){right.push_back(v);});}
  assert(left==right);
  printf("resume host samples %zu, restorer cut %d\n",left.size(),first);
 }
}
