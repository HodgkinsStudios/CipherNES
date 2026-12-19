// Separate public paired API. Uses sealed, private in-memory original images
// so VDS1 restoration never depends on caller buffers or mutable filenames.
#include "vs_dual_machine.h"
#include <limits>
#ifndef MFD_ALLOW_SEALING
#define MFD_ALLOW_SEALING 0x0002U
#endif
namespace ciphernes_dual_detail {
struct DualSession {
    std::array<int,2> files{{-1,-1}};
    std::unique_ptr<VsDualMachine> machine;
    ~DualSession() { machine.reset(); for(int fd:files) if(fd>=0) ::close(fd); }
};
constexpr uint32_t dualMaxState=2u*1024u*1024u;
constexpr uint32_t dualRamSize=2048;
bool dualImageSize(uint32_t n) { return n==40976u||n==49168u; }
int dualSealedImage(const uint8_t* bytes,uint32_t size) {
    int fd=static_cast<int>(::syscall(SYS_memfd_create,"ciphernes-vs",MFD_CLOEXEC|MFD_ALLOW_SEALING));
    if(fd<0)return -1;
    uint32_t offset=0;
    while(offset<size) {
        auto n=::write(fd,bytes+offset,size-offset);
        if(n<0&&errno==EINTR)continue;
        if(n<=0){::close(fd);return -1;}
        offset+=static_cast<uint32_t>(n);
    }
    if(::lseek(fd,0,SEEK_SET)<0 || ::fcntl(fd,F_ADD_SEALS,F_SEAL_WRITE|F_SEAL_GROW|F_SEAL_SHRINK|F_SEAL_SEAL)<0){::close(fd);return -1;}
    return fd;
}
bool dualReadFile(const char* path,std::vector<uint8_t>& bytes) {
    if(!path||!*path)return false;
    std::ifstream in(path,std::ios::binary|std::ios::ate);
    if(!in)return false;
    auto size=in.tellg();
    if(size!=40976&&size!=49168)return false;
    bytes.resize(static_cast<size_t>(size));in.seekg(0);
    return bool(in.read(reinterpret_cast<char*>(bytes.data()),size))&&in.peek()==std::char_traits<char>::eof();
}
bool dualValidInput(const CIPHERNES_VsDualInput* p){return p&&p->coin_contacts<=3&&p->service<=1;}
}
using namespace ciphernes_dual_detail;
struct CIPHERNES_VsDualHandle {
    std::unique_ptr<ciphernes_dual_detail::DualSession> session;
    double sampleRate=44100.;
};
namespace {
VsDualMachine* dualMachine(CIPHERNES_VsDualHandle* h){return h&&h->session?h->session->machine.get():nullptr;}
}
CIPHERNES_API CIPHERNES_VsDualHandle* ciphernes_vs_dual_create(){try{return new CIPHERNES_VsDualHandle;}catch(...){return nullptr;}}
CIPHERNES_API void ciphernes_vs_dual_destroy(CIPHERNES_VsDualHandle* h){delete h;}
CIPHERNES_API void ciphernes_vs_dual_unload(CIPHERNES_VsDualHandle* h){if(h)h->session.reset();}
CIPHERNES_API int ciphernes_vs_dual_is_loaded(CIPHERNES_VsDualHandle* h){return dualMachine(h)!=nullptr;}
CIPHERNES_API int ciphernes_vs_dual_load_pair_images(CIPHERNES_VsDualHandle* h,const uint8_t* a,uint32_t na,const uint8_t* b,uint32_t nb){
    if(!h||!a||!b||!dualImageSize(na)||!dualImageSize(nb))return 0;
    try {
        auto sa=ciphernes_image::sha256(a,na),sb=ciphernes_image::sha256(b,nb);
        auto* p=vs_dual_profiles::match(sa,sb);if(!p)p=vs_dual_profiles::match(sb,sa);
        if(!p||!p->contains(sa,na)||!p->contains(sb,nb))return 0;
        auto next=std::make_unique<DualSession>();
        next->files[0]=dualSealedImage(a,na);if(next->files[0]<0)return 0;
        next->files[1]=dualSealedImage(b,nb);if(next->files[1]<0)return 0;
        auto path=[](int fd){return std::string("/proc/self/fd/")+std::to_string(fd);};
        next->machine=VsDualMachine::openVerifiedPair(path(next->files[0]),path(next->files[1]));
        if(!next->machine)return 0;
        next->machine->setAudioRate(h->sampleRate);
        h->session=std::move(next);return 1;
    }catch(...){return 0;}
}
CIPHERNES_API int ciphernes_vs_dual_load_pair(CIPHERNES_VsDualHandle* h,const char* a,const char* b){
    if(!h)return 0;
    try{std::vector<uint8_t> va,vb;if(!dualReadFile(a,va)||!dualReadFile(b,vb))return 0;return ciphernes_vs_dual_load_pair_images(h,va.data(),uint32_t(va.size()),vb.data(),uint32_t(vb.size()));}catch(...){return 0;}
}
CIPHERNES_API int ciphernes_vs_dual_load_combined_image(CIPHERNES_VsDualHandle* h,const uint8_t* image,uint32_t size){
    if(!h)return 0;try{auto next=std::make_unique<DualSession>();next->machine=VsDualMachine::openCombinedImage(image,size);
        if(!next->machine)return 0;next->machine->setAudioRate(h->sampleRate);h->session=std::move(next);return 1;}catch(...){return 0;}
}
CIPHERNES_API int ciphernes_vs_dual_load_combined(CIPHERNES_VsDualHandle* h,const char* path){
    if(!h||!path||!*path)return 0;try{auto next=std::make_unique<DualSession>();next->machine=VsDualMachine::openCombinedFile(path);
        if(!next->machine)return 0;next->machine->setAudioRate(h->sampleRate);h->session=std::move(next);return 1;}catch(...){return 0;}
}
CIPHERNES_API const char* ciphernes_vs_dual_get_sha256(CIPHERNES_VsDualHandle* h,unsigned side){auto* m=dualMachine(h);return m&&side<2?m->bus(side).cartridge->vsImageSha256().c_str():"";}
CIPHERNES_API uint64_t ciphernes_vs_dual_run_frame(CIPHERNES_VsDualHandle* h,const CIPHERNES_VsDualInput* primary,const CIPHERNES_VsDualInput* secondary){
    auto* m=dualMachine(h);if(!m||!dualValidInput(primary)||!dualValidInput(secondary))return 0;
    const CIPHERNES_VsDualInput* inputs[]={primary,secondary};
    for(unsigned s=0;s<2;++s){const auto& p=*inputs[s];m->setController(s,0,p.port1);m->setController(s,1,p.port2);m->setCabinet(s,p.dips,p.coin_contacts,p.service!=0);}
    return m->runFrame();
}
CIPHERNES_API int ciphernes_vs_dual_reset(CIPHERNES_VsDualHandle* h,int hard){auto* m=dualMachine(h);if(!m||(hard!=0&&hard!=1))return 0;m->reset(hard!=0);return 1;}
CIPHERNES_API int ciphernes_vs_dual_set_audio_rate(CIPHERNES_VsDualHandle* h,double rate){if(!h||!std::isfinite(rate)||rate<8000||rate>192000)return 0;h->sampleRate=rate;if(auto* m=dualMachine(h))m->setAudioRate(rate);return 1;}
CIPHERNES_API const uint32_t* ciphernes_vs_dual_framebuffer(CIPHERNES_VsDualHandle* h,unsigned side){auto* m=dualMachine(h);return m?m->framebuffer(side):nullptr;}
CIPHERNES_API int ciphernes_vs_dual_take_audio(CIPHERNES_VsDualHandle* h,unsigned side,int16_t* out,int cap){auto* m=dualMachine(h);return m?m->takeAudio(side,out,cap):0;}
CIPHERNES_API int ciphernes_vs_dual_coin_line(CIPHERNES_VsDualHandle* h,unsigned side){auto* m=dualMachine(h);return m&&side<2?int(m->bus(side).vsCoinOutputLine()):-1;}
CIPHERNES_API uint64_t ciphernes_vs_dual_watchdog_resets(CIPHERNES_VsDualHandle* h){auto* m=dualMachine(h);return m?m->watchdogResetCount():0;}
CIPHERNES_API uint32_t ciphernes_vs_dual_state_size(CIPHERNES_VsDualHandle* h){auto* m=dualMachine(h);if(!m)return 0;try{return uint32_t(m->savePairedState().size());}catch(...){return 0;}}
CIPHERNES_API uint32_t ciphernes_vs_dual_save_state(CIPHERNES_VsDualHandle* h,uint8_t* out,uint32_t cap){auto* m=dualMachine(h);if(!m||!out)return 0;try{auto s=m->savePairedState();if(s.empty()||s.size()>cap)return 0;std::memcpy(out,s.data(),s.size());return uint32_t(s.size());}catch(...){return 0;}}
CIPHERNES_API int ciphernes_vs_dual_load_state(CIPHERNES_VsDualHandle* h,const uint8_t* in,uint32_t size){auto* m=dualMachine(h);if(!m||!in||size<72||size>dualMaxState)return 0;try{auto next=m->restorePairedState(std::vector<uint8_t>(in,in+size));if(!next)return 0;next->setAudioRate(h->sampleRate);h->session->machine=std::move(next);return 1;}catch(...){return 0;}}
CIPHERNES_API uint32_t ciphernes_vs_dual_export_ram(CIPHERNES_VsDualHandle* h,uint8_t* out,uint32_t cap){auto* m=dualMachine(h);if(!m||!out||cap<dualRamSize)return 0;const auto& ram=m->persistentRam();static_assert(sizeof(ram)==dualRamSize);std::memcpy(out,ram.data(),dualRamSize);return dualRamSize;}
CIPHERNES_API int ciphernes_vs_dual_import_ram(CIPHERNES_VsDualHandle* h,const uint8_t* in,uint32_t size){auto* m=dualMachine(h);if(!m||!in||size!=dualRamSize)return 0;VsDualLink::Ram ram{};std::memcpy(ram.data(),in,size);m->restorePersistentRam(ram);return 1;}
