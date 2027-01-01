#pragma once
#include "demoboy_board.h"
#include "image_identity.h"
#include <algorithm>
#include <string>
#include <vector>
namespace ciphernes_demoboy {
struct Firmware {
    std::string hash, stableId;
    std::vector<uint8_t> original;
    CaptureBoard::Border border{};
    bool load(std::vector<uint8_t> data){
        if(data.size()!=24592)return false;
        const auto h=ciphernes_image::sha256(data.data(),data.size());
        const FirmwareIdentity* id=nullptr;
        for(const auto& c:candidates)if(h==c.sha256)id=&c;
        if(!id||!std::equal(data.begin()+16,data.begin()+8208,data.begin()+8208))return false;
        if(ciphernes_image::sha256(data.data()+16,8192)!="f6246a61c10e3513810677b776da1f8d10fb907d87795a76bb65da0a15cd5a23"||
           ciphernes_image::sha256(data.data()+16400,8192)!="2e7ae16d38dccbe8ce3ab91f77faceafc6502d3ac08ac6aa6cb73847bf02fdaf")return false;
        hash=h;stableId=id->stableId;std::copy_n(data.data()+16400,border.size(),border.begin());
        original=std::move(data);return true;
    }
    // Explicit kiosk internal bus image, never written back to an original
    // or admitted to the ordinary cartridge/compatibility pipeline.
    std::vector<uint8_t> kioskBusImage()const{
        if(original.size()!=24592)return {};
        std::vector<uint8_t> image(16+16384+32768,0);
        image[0]='N';image[1]='E';image[2]='S';image[3]=0x1a;
        image[4]=1; image[5]=4;image[6]=0x50;
        std::copy_n(original.data()+16,16384,image.data()+16);
        std::copy(border.begin(),border.end(),image.begin()+16+16384+16384);
        return image;
    }
};
}
