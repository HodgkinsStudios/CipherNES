#include "Mappers/MapperMmc3Variant.h"
#include <cassert>
#include <cstdio>
static void wr(MapperMmc3Variant& m,uint16_t a,uint8_t v){uint32_t p=0;assert(m.cpuMapWrite(a,p,v));}
static uint32_t chr(MapperMmc3Variant& m,uint16_t a){uint32_t p;assert(m.ppuMapRead(a,p));return p;}
static uint32_t prg(MapperMmc3Variant& m,uint16_t a){uint32_t p;assert(m.cpuMapRead(a,p));return p;}
static void outer(MapperMmc3Variant& m,uint8_t c,uint8_t p,uint8_t s,uint8_t l){wr(m,0x6000,c);wr(m,0x6000,p);wr(m,0x6000,s);wr(m,0x6000,l);}
int main(){
 MapperMmc3Variant m(32,46,45);outer(m,0xf0,0x30,0x8e,0x30);wr(m,0x8000,0);wr(m,0x8001,0x20);wr(m,0x8000,1);wr(m,0x8001,2);
 // 368 KiB CHR: A20/A21 not connected, selected low bits from MMC3.
 assert(chr(m,0)==160*1024 && chr(m,1024)==161*1024 && chr(m,2048)==130*1024 && chr(m,3072)==131*1024);
 wr(m,0x8000,6);wr(m,0x8001,0x3d);assert(prg(m,0x8000)==61*8192);assert(prg(m,0xe000)==63*8192);
 std::vector<uint8_t> data;m.saveState(data);MapperMmc3Variant restored(32,46,45);const auto*p=data.data();assert(restored.loadState(p,p+data.size()));assert(chr(restored,0)==chr(m,0));assert(prg(restored,0x8000)==prg(m,0x8000));
 // Separate reset/lock including mirrored address, no MMC3 register reset.
 wr(m,0x6001,0);outer(m,0xff,0x01,0x0f,0x40);assert(chr(m,0)==32*1024);uint32_t unused=0;m.cpuMapWrite(0x6000,unused,0);assert(chr(m,0)==32*1024);wr(m,0x6fff,0);outer(m,0x80,0x20,0x0e,0x20);assert(chr(m,0)==160*1024);
 // High address register bits become physical PRG A21/A22 on large boards.
 MapperMmc3Variant big(512,512,45);outer(big,0,0,0xc0,0);wr(big,0x8000,6);wr(big,0x8001,0x01);assert(prg(big,0x8000)==769*8192);
 // A non-populated address hole is not folded back to another chip.
 MapperMmc3Variant sparse(32,46,45);outer(sparse,0,0,0x1f,0);wr(sparse,0x8000,0);wr(sparse,0x8001,0xf0);assert(chr(sparse,0)==Mapper::CHR_OPEN_BUS);
 std::puts("Mapper45 address-source selection, high pins, sparse hole, reset/lock, state passed");
}
