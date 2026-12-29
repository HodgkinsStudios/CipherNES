#include "cartridge.h"
#include "Mappers/Mapper547.h"
#include <cassert>
#include <cstdio>
#include <vector>

static std::vector<uint8_t> fixture(){
 std::vector<uint8_t>b(16+640u*1024u+128u*1024u,0);uint8_t h[16]={0x4e,0x45,0x53,0x1a,40,16,0x32,0x28,2,0,0x77,7,0,0,0,1};
 for(unsigned i=0;i<16;++i)b[i]=h[i];
 for(unsigned i=0;i<80;++i){b[16+i*8192]=uint8_t(i);b[16+i*8192+8191]=uint8_t(0x80+i);}
 const unsigned chr=16+640u*1024u;for(unsigned i=0;i<128u*1024u;++i)b[chr+i]=uint8_t((i^(i>>8)^(i>>16))&255u);
 return b;
}
int main(){
 auto b=fixture();Cartridge c(b,"qta-synthetic.nes",Cartridge::MetadataMode::Strict);assert(c.imageValid()&&c.mapperId()==547&&c.prgRamMem().size()==16384);
 uint8_t d=0;assert(c.cpuRead(0xe000,d)&&d==79);assert(c.cpuRead(0xffff,d)&&d==207);
 // Register mirroring and physical chip select lines. Inner PRG has 4
 // connected bank address bits; external 6. Each of the three slots is independent.
 for(unsigned r=2;r<5;++r)for(unsigned x=0;x<256;++x){
  assert(c.cpuWrite(uint16_t(0xd000+r*256+(x^0x45)),uint8_t(x)));
  unsigned bank=x&64?16+(x&63):x&15;
  uint16_t a=uint16_t(0x8000+(r-2)*8192);
  assert(c.cpuRead(a,d)&&d==bank);assert(c.cpuRead(a+8191,d)&&d==128+bank);
 }
 // Two 4K banks in each 8K SRAM chip, separate external persistent and
 // internal volatile backing regions. Both CPU windows can address each.
 for(unsigned i=0;i<4;++i){
  unsigned reg=(i&1)|((i&2)?8:0);
  assert(c.cpuWrite(0xd000,reg)&&c.cpuWrite(0x6000,0x40+i));
  assert(c.cpuWrite(0xd100,reg)&&c.cpuRead(0x7000,d)&&d==0x40+i);
 }
 for(unsigned i=0;i<4;++i){assert(c.cpuWrite(0xd100,(i&1)|((i&2)?8:0))&&c.cpuRead(0x7000,d)&&d==0x40+i);}
 // CPU and sprite pattern access always separate CHR-RAM, not Kanji ROM.
 assert(c.cpuWrite(0xd500,0)&&c.ppuWrite(0x0123,0xa1));
 assert(c.cpuWrite(0xd500,1)&&c.ppuWrite(0x0123,0xa2));
 assert(c.ppuRead(0x1123,d)&&d==0xa2);
 assert(c.cpuWrite(0xd500,0)&&c.ppuRead(0x0123,d)&&d==0xa1);
 assert(c.cpuWrite(0xda00,0)&&c.mirroring()==Cartridge::Mirror::VERTICAL);
 assert(!c.ppuWrite(0x2000,4)); // console CIRAM, not cart shadow.
 assert(c.cpuWrite(0xda00,1)&&c.ppuWrite(0x2000,1));
 // Mirrored nametable shadow selection and BG pattern source versus sprite.
 c.beforePpuFetch(0x2800,1,1,1,0);c.afterPpuFetch(0x2800,1,1,1,0,0);
 c.beforePpuFetch(0x0123,3,1,5,0);assert(c.ppuRead(0x0123,d)&&d==0xa2);
 c.afterPpuFetch(0x0123,3,1,5,0,d);assert(c.ppuRead(0x0123,d)&&d==0xa1);
 // Packed mask ROM mapping and generated alternate high bitplane.
 assert(c.ppuWrite(0x2000,0x45));
 c.beforePpuFetch(0x2000,1,1,1,0);c.afterPpuFetch(0x2000,1,1,1,0,0);
 c.beforePpuFetch(0x0123,3,1,5,0);
 const unsigned v=0x5123,phys=((v&7)<<1)|((v&0x10)>>4)|((v&0x3ffe0)>>1);
 assert(c.ppuRead(0x0123,d)&&d==b[16+640u*1024u+phys]);
 c.afterPpuFetch(0x0123,3,1,5,0,d);
 c.beforePpuFetch(0x012b,4,1,7,0);assert(c.ppuRead(0x012b,d)&&d==0);c.afterPpuFetch(0x012b,4,1,7,0,d);
 assert(c.ppuWrite(0x2000,0xc5));c.beforePpuFetch(0x2000,1,1,1,0);c.afterPpuFetch(0x2000,1,1,1,0,0);
 c.beforePpuFetch(0x012b,4,1,7,0);assert(c.ppuRead(0x012b,d)&&d==0xff);c.afterPpuFetch(0x012b,4,1,7,0,d);
 // Actual translation register outputs, JIS $21,$21 (space, table
 // indexing from $20 -> row1/column1, glyph33, tiles132..135).
 assert(c.cpuWrite(0xdc00,0x21)&&c.cpuWrite(0xdd00,0x21)&&c.cpuWrite(0xdb00,0));
 assert(c.cpuRead(0xdc00,d)&&d==132&&c.cpuRead(0xdd00,d)&&d==0x40);
 assert(c.cpuWrite(0xdb00,7)&&c.cpuRead(0xdc00,d)&&d==135&&c.cpuRead(0xdd00,d)&&d==0xc0);
 // Cycle IRQ state machine, assertion on 16 bit rollover, level ack, reload.
 Mapper547 m;m.cpuWriteDirect(0xd600,0xfe);m.cpuWriteDirect(0xd700,0xff);m.cpuWriteDirect(0xd900,3);
 assert(!m.irqState());m.cpuClock();assert(!m.irqState());m.cpuClock();assert(m.irqState());
 m.cpuWriteDirect(0xd800,0);assert(!m.irqState());m.cpuClock();m.cpuClock();assert(m.irqState());
 m.cpuWriteDirect(0xd900,0);assert(!m.irqState());for(int i=0;i<5;++i)m.cpuClock();assert(!m.irqState());
 // Serialization of all private mapper state, QTRAM and distinct RAM.
 assert(c.cpuWrite(0xda00,3)&&c.mirroring()==Cartridge::Mirror::HORIZONTAL);
 std::vector<uint8_t> st;c.saveState(st);c.resetMapper(true);
 const uint8_t*p=st.data();assert(c.loadState(p,p+st.size(),26));
 assert(c.mirroring()==Cartridge::Mirror::HORIZONTAL);
 c.cpuWrite(0xd100,9);assert(c.cpuRead(0x7000,d)&&d==0x43);
 assert(c.cpuWrite(0xda00,1));c.beforePpuFetch(0x2800,1,1,1,0);c.afterPpuFetch(0x2800,1,1,1,0,0);
 c.beforePpuFetch(0x012b,4,1,7,0);assert(c.ppuRead(0x012b,d)&&d==0xff);c.afterPpuFetch(0x012b,4,1,7,0,d);
 for(unsigned i=0;i<4;++i){auto bad=b;bad[i==0?10:i==1?11:i==2?8:6]=i==0?7:i==1?0:i==2?0x12:0x36;Cartridge x(bad,"qta-invalid.nes",Cartridge::MetadataMode::Strict);assert(!x.imageValid());}
 std::puts("Q-Ta VRC5 CPU bank truth table, two SRAM chips, pattern bank, QTRAM mirror/plane, glyph translation, IRQ and state validated");
}
