#include "../CipherNES_Ubuntu/vs_arcade.h"
#include <cassert>
#include <cstdio>
using namespace vs_arcade;
int main(){
 PulseBank p;assert(!p.request(-1)&&!p.request(3));
 // Held keys on entry cannot trigger, release arms the edge.
 p.observe(0,true,true);assert(!p.next(60).coins);p.observe(0,false,true);p.observe(0,true,true);
 for(int i=0;i<4;++i){auto f=p.next(60);assert(f.coins==1&&f.started==(i==0?1u:0u));p.observe(0,true,true);}
 for(int i=0;i<20;++i)assert(!p.next(60).coins);
 p.observe(0,false,true);p.observe(0,true,true);assert(p.request(0)&&p.request(1)&&p.request(2));
 for(int i=0;i<3;++i){auto f=p.next(50);assert(f.coins==3&&f.service==1&&f.started==(i==0?7u:0u));}
 for(int i=0;i<2;++i){auto f=p.next(50);assert(!f.coins&&!f.service);}
 for(int i=0;i<3;++i)assert(p.next(50).coins==1);p.cancel();assert(!p.next(60).coins);
 for(int i=0;i<8;++i)assert(p.request(1));assert(!p.request(1));p.cancel();
 Settings s;s.dips=0xa5;s.coins={{123,456}};auto path=std::filesystem::path("Arcade/test.cfg");assert(s.save(path));Settings read;assert(read.load(path)&&read.dips==s.dips&&read.coins==s.coins);assert(!read.load("missing")&&read.dips==0&&read.coins[0]==0);
 {std::ofstream f(path);f<<"CipherNES-VS-1\n256 1 2\n";}assert(!read.load(path)&&read.dips==0);
 assert(validHash(std::string(64,'a'))&&!validHash("../file")&&!validHash(std::string(64,'z')));
 std::puts("PASS cabinet pulse timing, held input, queue/gap, cancellation, raw DIP and persistent counter storage");
}
