#pragma once
#include <cstdint>
#include <fstream>
#include <string>
#include <vector>
// Mono signed 16-bit PCM RIFF writer. Close on file/mode changes and exit.
class NsfWavWriter {
    std::ofstream out;
    uint32_t bytes=0;
    void u16(uint16_t n){char b[2]={char(n),char(n>>8)};out.write(b,2);}
    void u32(uint32_t n){u16(uint16_t(n));u16(uint16_t(n>>16));}
public:
    ~NsfWavWriter(){close();}
    bool active()const{return out.is_open();}
    bool open(const std::string& path,uint32_t rate,uint16_t channels=1){if(channels!=1&&channels!=2)return false;close();out.clear();out.open(path,std::ios::binary|std::ios::trunc);if(!out)return false;bytes=0;out.write("RIFF",4);u32(36);out.write("WAVEfmt ",8);u32(16);u16(1);u16(channels);u32(rate);u32(rate*2*channels);u16(2*channels);u16(16);out.write("data",4);u32(0);if(!out){close();return false;}return true;}
    bool append(const std::vector<int16_t>& samples){if(!active())return false;if(samples.size()>(0xffffff00u-bytes)/2)return false;for(auto v:samples)u16(uint16_t(v));if(!out)return false;bytes+=uint32_t(samples.size()*2);return true;}
    bool close(){if(!active())return true;out.seekp(4);u32(bytes+36);out.seekp(40);u32(bytes);bool ok=bool(out);out.close();return ok&&!out.fail();}
};
