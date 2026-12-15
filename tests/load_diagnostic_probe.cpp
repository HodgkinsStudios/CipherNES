// Read-only batch probe. Each input is an exact file; no emulation frames run.
#include "ciphernes_core.h"
#include <cstdio>
int main(int argc,char**argv){
    for(int i=1;i<argc;++i){
        auto* h=ciphernes_create();
        int ok=ciphernes_load_rom(h,argv[i]);
        CIPHERNES_RomLoadDiagnostic d{};
        if(!ciphernes_get_last_rom_load_diagnostic(h,&d))return 2;
        std::printf("%d\t%d\t%u\t%u\t%llu\t%llu\n",i,ok,d.code,d.mapper,(unsigned long long)d.actualBytes,(unsigned long long)d.requiredBytes);
        ciphernes_destroy(h);
    }
}
