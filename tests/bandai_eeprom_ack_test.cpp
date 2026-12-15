#include "Mappers/Mapper016.h"
#include <cassert>
#include <cstdio>
#include <vector>
// Reproduce the actual Bandai register sequence: host drives SDA low
// for the ninth clock, then enables input while SCL is already high.
static void drive(Mapper016& m,uint8_t d){uint32_t a=0;assert(m.cpuMapWrite(0x800d,a,d));}
static bool sda(Mapper016& m){uint8_t d=0;assert(m.cpuReadDirect(0x7f00,d));return d&0x10;}
static void start(Mapper016& m){drive(m,0);drive(m,0x40);drive(m,0x60);drive(m,0x20);drive(m,0);}
static void bits(Mapper016& m,uint8_t d){for(int i=7;i>=0;--i){uint8_t b=(d&(1u<<i))?0x40:0;drive(m,b);drive(m,b|0x20);drive(m,b);}}
static bool ack(Mapper016& m){drive(m,0);drive(m,0x20);drive(m,0xa0);bool a=!sda(m);drive(m,0);return a;}
static void stop(Mapper016& m){drive(m,0);drive(m,0x20);drive(m,0x60);}
static void check(uint16_t board){
 Mapper016 m(16,16,5,true,board);start(m);bits(m,board==159?0x24:0xa0);assert(ack(m));
 if(board==16){bits(m,0x12);assert(ack(m));}
 bits(m,0x5a);drive(m,0);drive(m,0x20);drive(m,0xa0);assert(!sda(m));
 // Restore in the high-clock ACK phase, then finish the transaction.
 std::vector<uint8_t> state;m.saveState(state);Mapper016 restored(16,16,5,true,board);auto*p=static_cast<const uint8_t*>(state.data());assert(restored.loadState(p,p+state.size()));assert(p==state.data()+state.size());assert(!sda(restored));
 drive(restored,0);stop(restored);std::vector<uint8_t> mem(restored.persistentRamSize());restored.copyPersistentRam(mem.data(),mem.size());assert(mem[0x12]==0x5a);assert(restored.persistentRamDirty());
 // A busy EEPROM must NACK (host release really raises SDA), then ACK
 // after the write cycle. Genuine START/STOP cannot be disabled globally.
 start(restored);bits(restored,board==159?0x24:0xa0);assert(!ack(restored));stop(restored);
 for(unsigned i=0;i<BandaiSerialEeprom::kWriteCycles;++i)restored.cpuClock();
 start(restored);bits(restored,board==159?0x24:0xa0);assert(ack(restored));stop(restored);
}
int main(){check(16);check(159);std::puts("Bandai EEPROM resolved SDA ACK, STOP, busy and state PASS");}
