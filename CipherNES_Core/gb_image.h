#pragma once
#include <cstddef>
#include <cstdint>
namespace ciphernes_demoboy {
// Header/geometry gate used before constructing or listing a DMG candidate.
inline bool gbGeometry(const uint8_t* data,size_t size){
    if(!data||size<32768||size>8u*1024u*1024u||size%16384)return false;
    uint8_t checksum=0;for(unsigned i=0x134;i<=0x14c;++i)checksum=uint8_t(checksum-data[i]-1);
    unsigned code=data[0x148];
    uint64_t expected=code<=8?(32768ull<<code):code==0x52?72ull*16384:code==0x53?80ull*16384:code==0x54?96ull*16384:0;
    return checksum==data[0x14d]&&expected==size;
}
inline bool gbEligible(const uint8_t* data,size_t size){
    if(!gbGeometry(data,size)||data[0x143]==0xc0)return false;
    unsigned type=data[0x147],ramSize=data[0x149];
    if(type!=0&&!(type>=1&&type<=3)&&type!=5&&type!=6&&!(type>=0x19&&type<=0x1b))return false;
    if(ramSize>3||ramSize==1)return false;
    if((type==3||type==0x1b)&&ramSize!=2&&ramSize!=3)return false;
    return true;
}
}
