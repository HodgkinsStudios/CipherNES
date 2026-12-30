#include "ciphernes_core.cpp"
#include "rewind_state_view.h"
#include <cassert>
#include <fstream>
#include <iostream>
#include <filesystem>
using Bytes=std::vector<uint8_t>;
static void put(const char* name,const Bytes& v){std::ofstream f(name,std::ios::binary);f.write(reinterpret_cast<const char*>(v.data()),v.size());assert(f.good());}
static Bytes image(bool source,uint8_t value){
 Bytes v(16+32768+8192,0xea);std::fill(v.begin(),v.begin()+16,0);
 v[0]='N';v[1]='E';v[2]='S';v[3]=26;v[4]=2;v[5]=1;
 if(source){
  v[6]=2; // genuine source fixture with battery-backed PRG RAM
  const Bytes ram={0xe6,0x00,0xad,0x00,0x80,0x85,0x01,0x4c,0x00,0x02};
  Bytes code={0x78,0xd8,0xa2,0x00,0xbd,0x40,0x80,0x9d,0x00,0x02,0xe8,0xe0,uint8_t(ram.size()),0xd0,0xf5,0x4c,0x00,0x02};
  std::copy(code.begin(),code.end(),v.begin()+16);
  std::copy(ram.begin(),ram.end(),v.begin()+16+0x40);
 } else v[16]=value;
 for(int at:{0x7ffa,0x7ffc,0x7ffe}){v[16+at]=0;v[16+at+1]=0x80;}
 return v;
}
static Bytes boardImage(unsigned mapper,bool source){
 auto v=image(source,0x42);v[6]=uint8_t((mapper&15u)<<4);v[7]=uint8_t(mapper&0xf0u);
 if(mapper==218u){v[5]=0;v.resize(16+32768);}
 return v;
}
static std::array<uint8_t,2048> ciramPattern(){
 std::array<uint8_t,2048> v{};for(unsigned i=0;i<v.size();++i)v[i]=uint8_t(i*73u+(i>>10)*29u+(i>>4));
 return v;
}
static Bytes save(CIPHERNES_Handle*h){Bytes v(ciphernes_get_state_size(h));assert(v.size()>8&&ciphernes_save_state_transient(h,v.data(),v.size())==v.size());return v;}
static bool toRam(CIPHERNES_Handle*h){for(unsigned i=0;i<5000;++i){if(ciphernes_virtual_swap_status(h)==CIPHERNES_SWAP_READY)return true;h->bus.clock();}return false;}
int main(){
 put("vswap-source.nes",image(true,0));put("vswap-target.nes",image(false,0x42));put("vswap-invalid.nes",Bytes(16,0));
 auto*h=ciphernes_create();assert(ciphernes_virtual_swap_status(h)==CIPHERNES_SWAP_UNSUPPORTED);
 assert(ciphernes_load_rom(h,"vswap-source.nes"));ciphernes_set_audio_enabled(h,0);uint32_t dots=99;
 auto initial=save(h);
 assert(ciphernes_virtual_swap_cartridge(h,"vswap-target.nes",&dots)==CIPHERNES_SWAP_NOT_RAM&&dots==0&&save(h)==initial);
 assert(toRam(h));auto before=save(h);
 assert(ciphernes_virtual_swap_cartridge(h,"vswap-invalid.nes",&dots)==CIPHERNES_SWAP_INVALID_TARGET&&dots==0&&save(h)==before);
 assert(ciphernes_set_compatibility_mode(h,1));assert(ciphernes_virtual_swap_status(h)==CIPHERNES_SWAP_UNSUPPORTED);
 assert(ciphernes_set_compatibility_mode(h,0));assert(toRam(h));
 assert(ciphernes_set_four_score(h,1));assert(ciphernes_virtual_swap_status(h)==CIPHERNES_SWAP_UNSUPPORTED);assert(ciphernes_set_four_score(h,0));assert(toRam(h));
 h->bus.cpuWrite(0x4014,0x02);assert(ciphernes_virtual_swap_status(h)==CIPHERNES_SWAP_BUS_BUSY);
 assert(toRam(h));h->bus.cpuWrite(0x6000,0x5a); // source fixture's actual battery RAM
 ciphernes_set_controller(h,0,0x81);
 const char* codes[]={"SXIOPO"};assert(ciphernes_set_game_genie_codes(h,codes,1)==1&&h->bus.hasPatches);
 auto ram=h->bus.ram;auto oam=h->bus.ppu.oam;auto p=h->cpu.PC;auto a=h->cpu.A;auto clk=h->bus.systemClockCounter;auto oldcart=h->cart;
 const auto sl=h->bus.ppu.currentScanline(),cy=h->bus.ppu.currentCycle();
 Bytes cpu0,apu0;h->cpu.saveState(cpu0);h->bus.apu.saveState(apu0);
 assert(ciphernes_virtual_swap_cartridge(h,"vswap-source.nes",&dots)==CIPHERNES_SWAP_BACKING_CONFLICT&&dots==0);
 assert(ciphernes_virtual_swap_cartridge(h,"vswap-target.nes",&dots)==CIPHERNES_SWAP_READY&&dots==0);
 assert(ciphernes_virtual_swap_active(h)&&h->cart!=oldcart&&h->bus.cartridge==h->cart);
 assert(h->bus.ram==ram&&h->bus.ppu.oam==oam&&h->cpu.PC==p&&h->cpu.A==a&&h->bus.systemClockCounter==clk&&h->bus.controller[0]==0x81&&!h->bus.hasPatches);
 assert(h->bus.ppu.currentScanline()==sl&&h->bus.ppu.currentCycle()==cy);
 Bytes cpu1,apu1;h->cpu.saveState(cpu1);h->bus.apu.saveState(apu1);assert(cpu0==cpu1&&apu0==apu1);
 assert(ciphernes_get_state_size(h)==0&&!ciphernes_rewind_state::borrow(h)&&!ciphernes_load_state(h,before.data(),before.size()));
 assert(!ciphernes_set_compatibility_mode(h,1)&&!ciphernes_set_game_genie_codes(h,codes,1)&&!h->bus.hasPatches);
 ciphernes_reset_hard(h);ciphernes_reset_soft(h);assert(h->cpu.PC==p&&h->bus.ram==ram);
 {std::ifstream f("Saves/vswap-source.SAV",std::ios::binary);if(!f){f.open("Saves/vswap-source.sav",std::ios::binary);}assert(f&&f.get()==0x5a);}
 for(unsigned i=0;i<180;++i)h->bus.clock();
 assert(h->bus.ram[1]==0x42&&h->bus.ram[0]!=ram[0]); // actual RAM resident guest observes replacement
 assert(ciphernes_virtual_swap_cartridge(h,"vswap-source.nes",&dots)==CIPHERNES_SWAP_UNSUPPORTED);
 assert(ciphernes_load_rom(h,"vswap-source.nes")&&!ciphernes_virtual_swap_active(h)&&ciphernes_get_state_size(h)>0);
 assert(toRam(h));
 // Finish a real in-flight RAM instruction, bounded, not a forced PC or
 // register jump. Invalid target at that same position still advances zero.
 while(ciphernes_virtual_swap_status(h)!=CIPHERNES_SWAP_FINISH_INSTRUCTION)h->bus.clock();
 before=save(h);assert(ciphernes_virtual_swap_cartridge(h,"vswap-invalid.nes",&dots)==CIPHERNES_SWAP_INVALID_TARGET&&dots==0&&save(h)==before);
 assert(ciphernes_virtual_swap_cartridge(h,"vswap-target.nes",&dots)==CIPHERNES_SWAP_READY&&dots>0&&dots<=24u);
 assert(ciphernes_virtual_swap_active(h));ciphernes_unload_rom(h);assert(!ciphernes_virtual_swap_active(h));
 ciphernes_destroy(h);
 // All five existing mapper-specific storage representations of the same
 // console CIRAM must receive exactly the two actual physical pages, not the
 // old cartridge's CHR or an invented framebuffer.
 const auto expected=ciramPattern();
 // A malformed mapper218 image advertising a cartridge CHR chip cannot
 // represent its physical 2KiB motherboard-only CIRAM, and is not a
 // supported virtual target even if an old broad loader accepts it.
 auto malformed218=image(false,0x42);malformed218[6]=0xa0;malformed218[7]=0xd0;
 put("vswap-invalid218.nes",malformed218);
 h=ciphernes_create();assert(ciphernes_load_rom(h,"vswap-source.nes"));ciphernes_set_audio_enabled(h,0);assert(toRam(h));
 before=save(h);assert(ciphernes_virtual_swap_cartridge(h,"vswap-invalid218.nes",&dots)==CIPHERNES_SWAP_INVALID_TARGET&&dots==0&&save(h)==before);ciphernes_destroy(h);
 for(unsigned mapper:{5u,19u,158u,207u,218u}){
  const auto name="vswap-ciram-"+std::to_string(mapper)+".nes";put(name.c_str(),boardImage(mapper,false));
  h=ciphernes_create();assert(ciphernes_load_rom(h,"vswap-source.nes"));ciphernes_set_audio_enabled(h,0);assert(toRam(h));
  for(unsigned i=0;i<1024;++i){h->bus.ppu.ppuWrite(0x2000+i,expected[i]);h->bus.ppu.ppuWrite(0x2800+i,expected[1024+i]);}
  std::array<uint8_t,2048> physical{};h->bus.ppu.exportMotherboardCiram(physical.data());assert(physical==expected);
  assert(ciphernes_virtual_swap_cartridge(h,name.c_str(),&dots)==CIPHERNES_SWAP_READY&&dots==0);
  assert(h->cart->exportMotherboardCiram(physical.data())&&physical==expected);
  assert(ciphernes_virtual_swap_active(h));ciphernes_destroy(h);
  std::cout<<"CIRAM exact physical pages transferred to mapper "<<mapper<<"\n";
 }
 // Reverse direction: mapper 218's actual shared pattern/nametable array
 // is the source console CIRAM, not the PPU's stale local backing.
 put("vswap-ciram218-source.nes",boardImage(218,true));
 h=ciphernes_create();assert(ciphernes_load_rom(h,"vswap-ciram218-source.nes"));ciphernes_set_audio_enabled(h,0);assert(toRam(h));
 for(unsigned i=0;i<1024;++i){h->bus.ppu.ppuWrite(0x2000+i,expected[i]);h->bus.ppu.ppuWrite(0x2800+i,expected[1024+i]);}
 std::array<uint8_t,2048> physical{};assert(h->cart->exportMotherboardCiram(physical.data())&&physical==expected);
 assert(ciphernes_virtual_swap_cartridge(h,"vswap-target.nes",&dots)==CIPHERNES_SWAP_READY&&dots==0);
 h->bus.ppu.exportMotherboardCiram(physical.data());assert(physical==expected);
 for(unsigned i=0;i<1024;++i){assert(h->bus.ppu.ppuRead(0x2000+i,true)==expected[i]);assert(h->bus.ppu.ppuRead(0x2800+i,true)==expected[1024+i]);}
 ciphernes_destroy(h);
 std::cout<<"Reverse mapper218-to-normal physical CIRAM pages PASS\n";
 std::cout<<"Virtual cartridge stable-power boundary, exact motherboard preservation, strict validation, battery persistence, actual RAM-resident guest, timeline guards and bounded finish PASS\n";
}
