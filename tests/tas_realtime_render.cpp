// Exercise actual SDL rendering, exact gameplay pixels and input sampling
// through the active transport (not just paused preview). Build fixture with
// -fno-access-control; production interfaces remain private.
#define main ciphernes_realtime_test_entry
#include "main_ubuntu.cpp"
#undef main
#include <iostream>
int main(int argc,char**argv){
 if(argc!=3||!std::getenv("CIPHERNES_RUNTIME_DIR"))return 2;
 auto rom=absoluteBeforeChdir(argv[1]),output=absoluteBeforeChdir(argv[2]);if(!enterRuntimeDirectory())return 3;
 App app;if(!app.initialize()||!app.loadRom(rom)||!app.studioOpen("",false))return 4;
 app.toastUntil=0;app.muted=true;
 tas::Rows rows(160);for(size_t i=0;i<rows.size();++i)rows[i].port1=uint8_t(i);if(!app.studio.edit(0,0,rows))return 5;
 tas::Bytes romBytes;std::string err;tas::loadImage(rom,romBytes,err);tas::TasSession linear;if(!linear.open(romBytes,app.studio.doc()))return 6;
 app.studioAction(studio_ui::Play);
 unsigned n=0, successes=0;
 auto read=[&](){int w=0,h=0;app.sdl.GetRendererOutputSize(app.renderer,&w,&h);std::vector<uint32_t> data(size_t(w)*h);
 if(app.sdl.RenderReadPixels(app.renderer,nullptr,SDL_PIXELFORMAT_ARGB8888,data.data(),w*4)!=0)throw std::runtime_error("renderer read");return data;};
 for(unsigned i=0;i<48;++i){
   app.studioNext=0;app.studioTick();if(!linear.step())return 7;
   if(app.studio.bridge().capture().state!=linear.bridge().capture().state||
      app.studio.bridge().capture().image!=linear.bridge().capture().image||
      app.studio.bridge().audio()!=linear.bridge().audio())return 8;
   app.studioChromeDirty=true;app.render(true);
   auto active=read();int w=0,h=0;app.uiDimensions(w,h);studio_ui::Layout l(w,h);
   app.render(false);auto exact=read();if(active!=exact){std::cerr<<"full desktop mismatch at "<<i<<std::endl;return 14;}
   int pitch=app.rendererOutputW;float scale=app.renderUiScale;
   for(int y=int((l.view.y+1)*scale);y<int((l.view.y+l.view.h-1)*scale);++y)
      for(int x=int((l.view.x+1)*scale);x<int((l.view.x+l.view.w-1)*scale);++x)
        if(active[size_t(y)*pitch+x]!=exact[size_t(y)*pitch+x])return 9;
   // render(false) invalidates the cache; exercise a second active render
   // without invalidation to take the steady-state cached path.
   app.render(true);app.render(true);if(app.studioChrome&&!app.studioTargetUnavailable)++successes;
   ++n;
 }
 app.studioPause();app.render(false);auto full=read();int w=app.rendererOutputW,h=app.rendererOutputH;
 if(!writePng(output,full.data(),w,h))return 10;
 app.studioAction(studio_ui::Record);Uint8 keys[512]{};app.keyboardState=keys;app.keyboardStateCount=512;
 app.resumeInputGuard=false;app.matFocus=true;keys[app.controllerKeys[0][4]]=1;
 // Held controller input must reach the next guest row, independent of the
 // cached 8/15 Hz timeline. A change after the first sample affects next row.
 app.studioNext=0;app.studioTick();
 if(app.studio.cursor!=49||app.studio.doc().branch().track.at(48).port1!=128)return 11;
 keys[app.controllerKeys[0][4]]=0;app.studioNext=0;app.studioTick();
 if(app.studio.cursor!=50||app.studio.doc().branch().track.at(49).port1)return 15;
 app.keyboardState=nullptr;app.keyboardStateCount=0;
 app.studioPause();
 if(!app.studioSave()||!app.studioOpen(app.studioPath,false)||!app.studio.seek(50))return 12;
 std::cout<<"REALTIME SDL "<<n<<" exact full SDL image, state and per-row PCM comparisons and "<<successes<<" actual target cache passes; press/release recorded on immediately following guest rows and save/reopen PASS\n";
 return successes==n?0:13;
}
