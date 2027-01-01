// Independent SDL fixture: all interactions are ordinary App events; no changes
// to production entry points or instrumentation in the emulation hot path.
#define main ciphernes_desktop_entry_for_idle_fixture
#include "../CipherNES_Ubuntu/main_ubuntu.cpp"
#undef main
#include <sys/resource.h>
int main(int argc, char** argv) {
    if (argc != 3 || !std::getenv("CIPHERNES_RUNTIME_DIR")) return 2;
    const auto rom = absoluteBeforeChdir(argv[1]);
    const std::string mode = argv[2]; const bool home=mode=="home";
    if (!home && mode!="short" && mode!="million") return 2;
    if (!enterRuntimeDirectory()) return 2;
    const std::string project=std::filesystem::absolute("idle.cntas").string();
    if (!home) {
        tas::Bytes image; std::string error; tas::MovieDocument d;
        if (!tas::loadImage(rom,image,error)) return 3;
        d.origin.romSha=tas::hash(image); d.origin.region=0;
        const size_t count=mode=="million"?1000000:16;
        tas::Rows rows(count); d.branch().track.replace(0,0,rows);
        if (!tas::saveMovie(project,d,false,error)) return 3;
    }
    App app; if (!app.initialize()) return 4;
    void* lib=dlopen("libSDL2-2.0.so.0",RTLD_NOW);
    auto push=reinterpret_cast<int(*)(SDL_Event*)>(dlsym(lib,"SDL_PushEvent"));
    auto dup=reinterpret_cast<char*(*)(const char*)>(dlsym(lib,"SDL_strdup"));
    if (!push || !dup) return 5;
    double cpuMs=0,wallMs=0; long rss=0;
    auto cpu=[](){timespec t{};clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);return t.tv_sec*1000.+t.tv_nsec*1e-6;};
    auto key=[&](int k,int mod=0){SDL_Event e{};e.type=SDL_KEYDOWN;e.key.keysym.scancode=k;e.key.keysym.mod=mod;push(&e);e.type=SDL_KEYUP;push(&e);};
    auto pause=[](int n){std::this_thread::sleep_for(std::chrono::milliseconds(n));};
    std::thread driver([&] {
        pause(600);
        if (!home) {SDL_Event drop{};drop.type=SDL_DROPFILE;drop.drop.file=dup(project.c_str());push(&drop);}
        pause(2200); // let the initial project load and the temporary toast expire
        auto start=std::chrono::steady_clock::now();double c=cpu();
        pause(4000);
        cpuMs=cpu()-c;wallMs=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();
        struct rusage u{};getrusage(RUSAGE_SELF,&u);rss=u.ru_maxrss;
        if(!home) {key(SDL_SCANCODE_S,KMOD_CTRL);pause(800);}
        SDL_Event quit{};quit.type=SDL_QUIT;push(&quit);
    });
    int result=app.run(home?"":rom);driver.join();
    if (!home && !std::filesystem::is_regular_file(project+".bak")) {std::cerr<<"Studio save was not observed\n";return 6;}
    std::cout<<"IDLE "<<mode<<" wall_ms="<<wallMs<<" process_cpu_ms="<<cpuMs
             <<" one_core_percent="<<cpuMs/wallMs*100.<<" peak_process_KiB="<<rss<<"\n";
    return result;
}

