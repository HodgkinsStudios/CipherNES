#include "../CipherNES_Core/demoboy_session.h"
#include <fstream>
#include <iostream>
#include <set>
#include <map>
using namespace ciphernes_demoboy;
static std::vector<uint8_t> fixture(){
 std::vector<uint8_t> gb(32768); gb[0x100]=0xc3;gb[0x101]=0x50;gb[0x102]=0x01;
 std::vector<uint8_t> code;
 auto emit=[&](std::initializer_list<uint8_t> b){code.insert(code.end(),b);};
 emit({0x3e,0,0xe0,0x40}); // disable LCD
 // Copy original, asymmetric four-shade tiles into VRAM.
 for(unsigned t=0;t<4;++t){
    emit({0x21,uint8_t(t*16),0x80});
    for(unsigned row=0;row<8;++row){
       const uint8_t lo=uint8_t((0x80u>>(row&7))|(t&1?0x0f:0x30));
       const uint8_t hi=uint8_t((1u<<(row&7))|(t&2?0xf0:0x0c));
       emit({0x3e,lo,0x22,0x3e,hi,0x22});
    }
 }
 // Clear 32x32 map, removing any pre-boot logo tiles.
 emit({0x21,0,0x98,0x01,0,4});
 emit({0xaf,0x22,0x0b,0x78,0xb1,0x20,0xf9});
 // Place distinct corner and middle markers.
 for(auto [addr,tile]:std::vector<std::pair<unsigned,unsigned>>{{0x9800,1},{0x9813,2},{0x9a20,3},{0x9a33,1},{0x990a,2},{0x992b,3}}){
    emit({0x3e,uint8_t(tile),0xea,uint8_t(addr),uint8_t(addr>>8)});
 }
 emit({0x3e,0xe4,0xe0,0x47,0x3e,0x91,0xe0,0x40});
 // Poll A input and invert the palette when pressed.
 emit({0x3e,0x10,0xe0,0x00,0xf0,0x00,0xe6,1,0x28,0x06,0x3e,0xe4,0xe0,0x47,0x18,0xf1,0x3e,0x1b,0xe0,0x47,0x18,0xeb});
 std::copy(code.begin(),code.end(),gb.begin()+0x150);
 uint8_t check=0;for(unsigned i=0x134;i<=0x14c;++i)check=uint8_t(check-gb[i]-1);gb[0x14d]=check;
 return gb;
}
template<class T> static uint64_t digest(const T& pix){uint64_t h=14695981039346656037ull;for(auto p:pix){h^=p;h*=1099511628211ull;}return h;}
int main(int argc,char** argv){
 if(argc==3&&std::string(argv[1])=="--fixture"){auto b=fixture();std::ofstream f(argv[2],std::ios::binary);return f.write(reinterpret_cast<char*>(b.data()),b.size())?0:2;}
 if(argc<2)return 2;std::ifstream f(argv[1],std::ios::binary);std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(f)),{});
 Firmware fw;if(!fw.load(bytes)){std::cerr<<"firmware rejected\n";return 2;}
 std::cout<<"Verified firmware "<<fw.stableId<<" "<<fw.hash<<"\n";
 Handheld h;if(!h.load(fixture()))return 3;
 unsigned vblank=0;for(unsigned i=0;i<200000&&vblank<3;++i){if(!h.step())return 4;if(h.takeVblank())++vblank;}
 std::set<unsigned> shade(h.shades(),h.shades()+23040);
 std::cout<<"Standalone authored DMG fixture vblank="<<vblank<<" shades="<<shade.size()<<" clock="<<h.cycles()<<"\n";
 if(vblank!=3||shade.size()<2)return 5;
 KioskSession session(fw,fixture());if(!session.valid())return 6;
 uint64_t before=0,after=0;
 for(unsigned i=0;i<180;++i){if(i==90)session.input(0xfe);if(!session.runFrame())return 7;
   if(i%30==29){const auto& fb=session.framebuffer();std::set<uint32_t> colors(fb.begin(),fb.end());
    std::cout<<"tv="<<session.tvFrames()<<" gb="<<session.gbFrames()<<" pc="<<std::hex<<session.pc()<<std::dec<<" gbCycles="<<session.gbCycles()<<" tvDots="<<session.tvDots()<<" bank="<<session.activeBank()<<" held="<<session.held()<<" colors="<<colors.size()<<" hash="<<std::hex<<digest(fb)<<std::dec<<"\n";}
   if(i==89)before=digest(session.framebuffer());if(i==179)after=digest(session.framebuffer());
 }
 if(argc==3){std::ofstream out(argv[2],std::ios::binary);out<<"P6\n256 240\n255\n";for(auto p:session.framebuffer()){char rgb[]={char(p>>16),char(p>>8),char(p)};out.write(rgb,3);}}
 // Evaluate all 23,040 native PPU image pixels against the actual
 // final DMG shades, allowing only the firmware's four-color palette.
 std::array<std::map<uint32_t,unsigned>,4> votes;
 for(unsigned y=0;y<144;++y)for(unsigned x=0;x<160;++x){
    unsigned shade=session.gbShades()[y*160+x]&3;votes[shade][session.framebuffer()[(y+48)*256+x+48]]++;
 }
 unsigned matches=0;std::set<uint32_t> palette;
 for(const auto& v:votes){auto best=std::max_element(v.begin(),v.end(),[](auto a,auto b){return a.second<b.second;});if(best!=v.end()){matches+=best->second;palette.insert(best->first);}}
 std::cout<<"native crop matched pixels "<<matches<<"/23040, unique shade colors "<<palette.size()<<"\n";
 std::cout<<"pre/post hashes "<<std::hex<<before<<" "<<after<<std::dec<<"\n";
 KioskSession negative(std::move(fw),fixture(),{},false);
 if(!negative.valid())return 9;
 uint64_t staticBefore=0,staticAfter=0;
 for(unsigned i=0;i<180;++i){if(i==90)negative.input(0xfe);if(!negative.runFrame())return 10;
   if(i==89)staticBefore=digest(negative.framebuffer());
   if(i==179)staticAfter=digest(negative.framebuffer());
 }
 std::cout<<"Negative (capture disconnected): "<<std::hex<<staticBefore<<" "<<staticAfter<<std::dec<<"\n";
 return session.gbFrames()>100&&before!=after&&matches==23040&&palette.size()==4&&negative.gbFrames()>100&&staticBefore==staticAfter?0:8;
}
