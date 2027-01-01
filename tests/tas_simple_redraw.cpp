// Include the real desktop in a separate benchmark process. Compile this
// fixture only with -fno-access-control; production APIs are unchanged.
#define main ciphernes_runtime_entry_for_redraw
#include "main_ubuntu.cpp"
#undef main
#include <sys/resource.h>
int main(int argc,char**argv){
 if(argc!=3||!std::getenv("CIPHERNES_RUNTIME_DIR"))return 2;
 auto rom=absoluteBeforeChdir(argv[1]);const size_t count=std::stoul(argv[2]);if(!count||count>1000000||!enterRuntimeDirectory())return 3;
 App app;if(!app.initialize()||!app.loadRom(rom))return 4;
 tas::MovieDocument doc;tas::Bytes b;std::string e;if(!tas::loadImage(rom,b,e))return 5;
 doc.origin.romSha=tas::hash(b);tas::Rows rows(count);for(size_t i=0;i<count;i++)rows[i].port1=uint8_t(i);
 doc.branch().track.replace(0,0,rows);if(!tas::saveMovie("redraw.cntas",doc,false,e)||!app.studioOpen("redraw.cntas",false))return 6;
 app.toastUntil=0;for(int i=0;i<10;++i)app.render(true);
 auto cpu=[](){timespec t{};clock_gettime(CLOCK_THREAD_CPUTIME_ID,&t);return t.tv_sec*1000.+t.tv_nsec*1e-6;};
 const unsigned runs=100;auto start=cpu();for(unsigned i=0;i<runs;++i){app.studioTop=(uint64_t(i)*523)%(count>40?count-40:1);app.render(true);}
 const auto ms=(cpu()-start)/runs;
 int w=0,h=0;app.sdl.GetRendererOutputSize(app.renderer,&w,&h);std::vector<uint32_t> rgba(size_t(w)*h);
 if(app.sdl.RenderReadPixels(app.renderer,nullptr,SDL_PIXELFORMAT_ARGB8888,rgba.data(),w*4))return 7;
 rusage u{};getrusage(RUSAGE_SELF,&u);std::cout<<"DRAW rows="<<count<<" redraws="<<runs<<" thread_cpu_ms="<<ms<<" peak_KiB="<<u.ru_maxrss
   <<" width="<<w<<" height="<<h<<" final_top="<<app.studioTop<<"\n";
}
