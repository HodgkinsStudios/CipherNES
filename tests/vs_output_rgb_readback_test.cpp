#define main cabinet_fixture_main
#include "vs_cabinet_input_test.cpp"
#undef main
#include "ppu2C02.h"
#include <cstring>
static void ticks(PPU2C02& p,unsigned n){while(n--)p.clock();}
static void address(PPU2C02& p,uint16_t a){p.cpuRead(2);p.cpuWrite(6,a>>8);p.cpuWrite(6,a&255);ticks(p,5);}
static void readback(const std::shared_ptr<Cartridge>& cart,bool arcade){
    PPU2C02 p;p.connectCartridge(cart);p.reset();
    p.cpuWrite(3,0x20);p.cpuWrite(4,0x65);p.cpuWrite(3,0x20);p.cpuWrite(5,0xa7);
    assert(p.cpuRead(4,true)==(arcade?0xa7:0x65));
    assert(p.cpuRead(4)==(arcade?0xa7:0x65));
    p.ppuWrite(0x2000,0x63);p.ppuWrite(0x2f00,0x95);p.ppuWrite(0x3f00,0x2a);
    address(p,0x2000);p.cpuRead(7);ticks(p,8); // prime buffered external VRAM read
    address(p,0x3f00);p.cpuWrite(3,0xc0);
    assert(p.cpuRead(7,true)==0x63);
    assert(p.cpuRead(7)==(arcade?0x63:0xea));ticks(p,8);
    // Reading palette space still refreshes the external VRAM buffer.
    assert(p.cpuRead(7,true)==0x95);
    assert((p.ppuRead(0x3f00)&63)==0x2a);
}
int main(){
    fixture("vs.nes",true);fixture("home.nes",false);fixture("gun.nes",true,true);
    auto vs=std::make_shared<Cartridge>("vs.nes"),home=std::make_shared<Cartridge>("home.nes"),gun=std::make_shared<Cartridge>("gun.nes");
    assert(vs->imageValid()&&home->imageValid()&&gun->imageValid());
    readback(vs,true);readback(home,false);readback(gun,true);
    Bus b;b.insertCartridge(vs);
    unsigned checks=0;
    for(unsigned a=0x4000;a<0x6000;++a){
        bool decoded=bool(a&0x20);b.cpuWrite(0x4020,0);b.cpuWrite(uint16_t(a),1);
        assert(b.vsCoinOutputLine()==decoded);
        b.cpuWrite(0,0);b.cpuRead(uint16_t(a),true);assert(b.vsCoinOutputLine()==decoded);
        b.cpuRead(uint16_t(a));assert(!b.vsCoinOutputLine());
        b.cpuWrite(0,1);b.cpuRead(uint16_t(a));assert(b.vsCoinOutputLine()==decoded);++checks;
    }
    b.cpuWrite(0x4020,1);assert(b.vsCoinOutputLine());std::vector<uint8_t> st;b.saveState(st);
    b.reset(false);assert(!b.vsCoinOutputLine());auto* q=static_cast<const uint8_t*>(st.data());assert(b.loadState(q,q+st.size(),27)&&q==st.data()+st.size()&&b.vsCoinOutputLine());
    b.reset(true);assert(!b.vsCoinOutputLine());
    auto old=st;old.pop_back();q=old.data();assert(b.loadState(q,q+old.size(),26)&&q==old.data()+old.size()&&!b.vsCoinOutputLine());
    st.back()=2;q=st.data();assert(!b.loadState(q,q+st.size(),27));
    b.cpuWrite(0x4020,1);b.insertCartridge(home);assert(!b.vsCoinOutputLine());b.cpuWrite(0x4020,1);assert(!b.vsCoinOutputLine());
    b.insertCartridge(gun);b.cpuWrite(0x5fff,1);assert(b.vsCoinOutputLine());
    auto link=std::make_shared<VsDualLink>();Bus a,c;a.insertCartridge(vs);c.insertCartridge(vs);
    assert(a.attachVsDualLink(link,VsDualLink::Side::Primary)&&c.attachVsDualLink(link,VsDualLink::Side::Secondary));
    a.cpuWrite(0x4020,1);assert(a.vsCoinOutputLine()&&!c.vsCoinOutputLine());c.cpuWrite(0x5fff,1);assert(c.vsCoinOutputLine());a.cpuWrite(0x4020,0);assert(!a.vsCoinOutputLine()&&c.vsCoinOutputLine());
    auto* h=ciphernes_create();assert(h&&ciphernes_get_vs_coin_line(h)==-1);assert(ciphernes_load_rom(h,"vs.nes")&&ciphernes_get_vs_coin_line(h)==0);
    auto* d=ciphernes_vs_dual_create();assert(d&&ciphernes_vs_dual_coin_line(d,0)==-1&&ciphernes_vs_dual_coin_line(d,2)==-1);ciphernes_vs_dual_destroy(d);
    ciphernes_destroy(h);std::remove("vs.nes");std::remove("home.nes");std::remove("gun.nes");
    printf("PASS %u motherboard mirror addresses, open-bus and peek isolation, hard/soft reset, v26 migration, v27 restoration, paired independence, API guards; RGB OAM/palette readback versus home controls\n",checks);
}
