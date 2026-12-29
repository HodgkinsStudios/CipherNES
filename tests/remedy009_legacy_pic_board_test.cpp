#include "Mappers/MapperLegacy27_175.h"
#include "Mappers/MapperPic355.h"
#include <cassert>
#include <array>
#include <vector>
static uint32_t p(Mapper&m,uint16_t a){uint32_t n;assert(m.cpuMapRead(a,n));return n;}
static uint32_t c(Mapper&m,uint16_t a){uint32_t n;assert(m.ppuMapRead(a,n));return n;}
static void w(Mapper&m,uint16_t a,uint8_t d){uint32_t n;assert(m.cpuMapWrite(a,n,d));}
int main(){
 MapperCC27 t;assert(c(t,0x125)==0x125&&c(t,0x1125)==0x125&&t.mirroringOverride()==3);
 w(t,0x8000,1);assert(c(t,0x125)==0x1125&&c(t,0x1125)==0x1125&&t.mirroringOverride()==4);
 w(t,0x8002,1);assert(c(t,0x125)==0x125&&t.mirroringOverride()==3);
 w(t,0x9fff,0);assert(c(t,0x125)==0x1125);
 MapperKaiser175 k(16,16);
 w(k,0xa000,5);assert(p(k,0x8000)==0&&p(k,0xc000)==0&&p(k,0xe000)==11*8192u&&c(k,0)==5*8192u);
 assert(p(k,0xfffc)==11*8192u+0x1ffc&&p(k,0xc000)==0);
 k.beforeCpuRead(0xfffc);assert(p(k,0x8000)==10*8192u&&p(k,0xc000)==10*8192u);
 w(k,0x8000,4);assert(k.mirroringOverride()==0);
 std::vector<uint8_t> b;k.saveState(b);const auto* ptr=b.data();k.reset();assert(k.loadState(ptr,b.data()+b.size())&&p(k,0x8000)==10*8192u);
 // Authored synthetic PIC: reset vector branches to code, RA0 becomes
 // output, RB0 observes A12. A high A12 keeps RA0 high (IRQ inactive).
 // Low A12 follows the bit-test skip and clears RA0 (IRQ active).
 std::array<uint8_t,1024> data{};auto op=[&](unsigned a,unsigned v){data[2*a]=v;data[2*a+1]=v>>8;};
 op(511,0xa00);op(0,0xc0f);op(1,0x025);op(2,0xc0e);op(3,0x005);
 op(4,0x505);op(5,0x606);op(6,0xa04);op(7,0x405);op(8,0xa08);
 Pic16C54 pic;assert(pic.loadProgram(data.data(),data.size()));assert(pic.programCounter()==511&&!pic.irq());
 for(int i=0;i<100;++i)pic.clock(0x1000);assert(!pic.irq());
 for(int i=0;i<32;++i)pic.clock(0);assert(pic.irq());
 b.clear();pic.save(b);ptr=b.data();pic.reset(true);assert(!pic.irq());assert(pic.restore(ptr,b.data()+b.size())&&pic.irq());
 data[40]=1;Pic16C54 other;assert(other.loadProgram(data.data(),data.size()));ptr=b.data();assert(!other.restore(ptr,b.data()+b.size()));
 data[41]=0x10;assert(!other.loadProgram(data.data(),data.size()));
}
