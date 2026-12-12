// External original-image metadata probe; no ROM data is bundled.
#include "cartridge.h"
#include <cstdio>
int main(int argc,char** argv) {
    if(argc!=2) return 2;
    Cartridge c(argv[1]); if(!c.imageValid()) return 3;
    std::printf("mapper=%u vs_model=%u\n",unsigned(c.mapperId()),unsigned(c.vsPpuModel()));
    return 0;
}
