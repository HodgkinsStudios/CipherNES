// One editor, one timeline. Playback, undo and atomic file publication are
// owned by the deterministic session, not by the presentation layer.
namespace studio_ui {
enum Action { Play, Back, Forward, Record, GoTo, Insert, Delete, Undo, Open, Save,
              Export, EditCopy, Redo, Toggle, Copy, Paste, ToSelection, Return, Count };
struct Command {const char* text; int key; bool ctrl;};
constexpr Command commands[Count]={
 {"Play",SDL_SCANCODE_SPACE,false},{"Back",SDL_SCANCODE_F6,false},{"Advance",SDL_SCANCODE_F7,false},{"Record",SDL_SCANCODE_F4,false},
 {"Go to",SDL_SCANCODE_G,true},{"Add row",SDL_SCANCODE_I,false},{"Delete row",SDL_SCANCODE_DELETE,false},{"Undo",SDL_SCANCODE_Z,true},
 {"Open",SDL_SCANCODE_O,true},{"Save",SDL_SCANCODE_S,true},{"Export",SDL_SCANCODE_E,true},{"Edit copy",SDL_SCANCODE_B,true},
 {"Redo",SDL_SCANCODE_Y,true},{"Toggle input",SDL_SCANCODE_T,false},{"Copy",SDL_SCANCODE_C,true},{"Paste",SDL_SCANCODE_V,true},
 {"Seek to row",SDL_SCANCODE_RETURN,false},{"Return",SDL_SCANCODE_ESCAPE,false}};
struct Layout {
 SDL_Rect b,view,grid; int rows,cell;
 Layout(int w,int h){b=workspace_ui::body(w,h);int gw=std::max(176,b.w*52/100),vw=std::max(96,b.w-gw-14);
    int usable=std::max(100,b.h-182),vh=std::min(vw*240/256,usable);vw=vh*256/240;
    view={b.x,b.y+55,vw,vh};grid={b.x+b.w-gw,b.y+55,gw,usable};rows=std::max(1,(usable-38)/17);cell=std::max(5,(gw-58)/17);}
 SDL_Rect button(int i)const{int c=(b.w-12)/4;return {b.x+(i%4)*(c+4),b.y+b.h-92+(i/4)*31,c,27};}
};
static std::string unusedReplay(const std::string& project){
 std::filesystem::path p(project);p.replace_extension(".cnmovie");auto stem=p.parent_path()/p.stem();
 for(unsigned n=2;std::filesystem::exists(p);++n)p=stem.string()+"-"+std::to_string(n)+".cnmovie";
 return p.string();
}
}
bool App::studioEditorKey(int k)const{
 return k==SDL_SCANCODE_SPACE||k==SDL_SCANCODE_F4||k==SDL_SCANCODE_ESCAPE;
}
std::string App::studioBlocked()const{
 if(!romLoaded||isNsf())return "Load an ordinary home cartridge first.";
 if(clockSelected())return "Measured clock does not support TAS state restore. Select Legacy.";
 if(virtualSwapActive()||hasArcade()||ciphernes_is_fds(core))return "Disk, arcade or virtual-swap origin is not supported.";
 if(ggSessionActive()||cheatsEnabled||ciphernes_active_compatibility_profile(core))return "Disable active cheats, Game Genie or compatibility substitutions.";
 if(avi.isOpen()||tasMode!=TAS_IDLE)return "Stop the existing capture or legacy recording first.";
 if(hasZapper()||hasMat()||hasBasic()||hasExtended()||fourScore()||consoleModel()!=0||ciphernes_has_karaoke_input(core))return "Only NES-001 standard or disconnected pads are supported.";
 if(requestedMmc3IrqProfile>=0)return "Select the cartridge-default IRQ hardware profile.";
 return {};
}
std::string App::studioLatestRecovery()const{
 std::string best;std::filesystem::file_time_type newest{};
 for(auto file:{"TAS/Studio.autosave","TAS/SimpleStudio.autosave","TAS/SimpleStudio-alt.autosave"}){
   std::error_code ec;if(!std::filesystem::is_regular_file(file,ec))continue;auto t=std::filesystem::last_write_time(file,ec);
   if(!ec&&(best.empty()||t>=newest)){best=file;newest=t;}
 }return best;
}
void App::studioPause(){studioChromeDirty=true;studioPlay=studioRecord=studioLive=false;studioField.clear();beginText(false);if(studio.mode!=tas::Mode::Closed&&studio.mode!=tas::Mode::Faulted)studio.mode=studio.cursor==studio.doc().branch().track.size()?tas::Mode::Finished:tas::Mode::Paused;resetAudioQueue(false);}
bool App::studioSave(bool recovery){
 if(studio.mode==tas::Mode::Closed)return true;std::string e;
 if(!tas::saveMovie(recovery?studioRecoveryPath:studioPath,studio.doc(),false,e)){studioMessage=e;toast(e,4000);return false;}
 if(!recovery){studio.dirty=false;studioMessage="Saved "+baseName(studioPath);}
 studioAutosaveAt=0;return true;
}
bool App::studioLeave(){if(!studio.dirty)return true;return studioSave(true);}
bool App::studioOpen(const std::string& path,bool quick,int originKind){
    if(kioskActive()){toast("NES TAS Studio unavailable during Demo Boy II sessions");return false;}
 auto e=studioBlocked();if(!e.empty()){toast(e,3500);return false;}tas::MovieDocument d;tas::Bytes rom;
 if(!tas::loadImage(romPath,rom,e)||tas::hash(rom)!=currentGame.hash){toast("Cartridge changed: reopen the game first.",3500);return false;}
 if(!path.empty()&&!tas::loadMovie(path,d,e)){toast(e,3500);return false;}
 int region=ciphernes_get_timing_region(core),connected=(ciphernes_get_standard_pad_connected(core,0)?1:0)|(ciphernes_get_standard_pad_connected(core,1)?2:0);
 if(path.empty()){d.origin.romSha=currentGame.hash;d.origin.romName=romBase;d.origin.region=region;d.origin.connected=connected;}
 if(d.origin.region<0)d.origin.region=region;if(d.origin.region!=region){toast("Movie region differs. Reopen game in the matching region.");return false;}
 // A native project can retain CI provenance; only a bare legacy import lacks a bound origin.
 const bool bareCi=d.origin.source=="CI" && d.origin.romSha.empty();
 if(bareCi)d.origin.connected=connected;
 if(d.origin.connected!=connected){toast("Movie port layout differs. Set connected/absent pads to match.");return false;}
 if(originKind==1||(quick&&bareCi)){
   d.origin.initialState=captureState(false);if(d.origin.initialState.empty()){toast("Cannot capture state origin.");return false;}
   auto pixels=ciphernes_get_framebuffer(core);if(pixels)d.origin.initialImage.assign(pixels,pixels+NES_W*NES_H);
   if(quick&&bareCi&&tasResetBeforeInputRecording){
      tas::TasCoreBridge copy;if(!copy.start(rom,d.origin,e)){toast(e);return false;}ciphernes_reset_hard(copy.core());auto s=copy.capture();d.origin.initialState=std::move(s.state);d.origin.initialImage.clear();}
 }else if(path.empty()&&originKind==2){
   d.origin.initialBattery.resize(ciphernes_movie_battery_size(core));
   if(d.origin.initialBattery.empty()||!ciphernes_movie_battery(core,d.origin.initialBattery.data(),d.origin.initialBattery.size(),0)){toast("No supported battery data on this cartridge.");return false;}
 }
 // M6 can store multiple takes and markers. Display its selected take but
 // require an explicitly requested, separately named copy before editing.
 const bool legacy=!d.readOnly && (d.branches.size()!=1 || d.branch().locked || !d.branch().markers.empty());
 if(legacy)d.readOnly=true;
 if(!studioLeave())return false;
 if(!studio.open(rom,std::move(d))){toast(studio.error,3500);return false;}
 studio.setDiskCache("TAS/StudioCache");
 studioPause();studioLegacyCopy=legacy;studioTextureValid=false;studioLive=false;studioTop=studioAnchor=0;studioColumn=0;
 studioSourcePath=path;
 studioRecoveryPath="TAS/SimpleStudio.autosave";
 // Recovery of a previous autosave must not replace that source before
 // an explicit save. Alternate between the two current recovery files.
 std::error_code same;
 if(!path.empty()&&std::filesystem::equivalent(path,studioRecoveryPath,same))studioRecoveryPath="TAS/SimpleStudio-alt.autosave";
 studioPath=path.empty()||studio.doc().readOnly||!hasExtension(path,".cntas")?"":path;
 if(studioPath.empty()){std::string base="TAS/"+currentGame.hash.substr(0,12)+"-studio";studioPath=base+".cntas";
 for(int n=2;fileExists(studioPath)||fileExists(std::filesystem::path(studioPath).replace_extension(".cnmovie").string());++n)studioPath=base+"-"+std::to_string(n)+".cntas";}
 studioMessage=legacy?"Older project: selected take only. Edit copy leaves the original intact.":studio.doc().origin.unknownStart?"Legacy start not recorded: replay unverified.":studio.doc().origin.source=="BK2"?"BK2 readable; foreign settings and sync not verified.":"Ready. Click an input cell to edit. The original game is suspended.";
 openPage(SCREEN_STUDIO);uiDirty=true;frameTextureDirty=true;studioPlay=quick;studioNext=nowSeconds();
 return true;
}
void App::studioAction(int action){
 using namespace studio_ui;if(studio.mode==tas::Mode::Closed)return;
 const auto& doc=studio.doc();const size_t n=doc.branch().track.size(),p=std::min(studio.selection,n);
 const auto first=std::min(studioAnchor,p),last=std::min(n,std::max(studioAnchor,p)+1);
 const bool locked=doc.readOnly||doc.branch().locked;
 auto edited=[&](bool ok){if(ok){studioAutosaveAt=nowSeconds()+1;studioMessage="Edited";studioTextureValid=false;}
                          else studioMessage=studio.error.empty()?"Nothing to change.":studio.error;};
 auto prompt=[&](std::string field){studioPause();studioField=std::move(field);studioText.clear();beginText(true);};
 uiDirty=true;
 switch(action){
 case Play:
    if(studioPlay||studioRecord){studioPause();break;}
    if(studio.cursor==n&&!studio.seek(0)){studioMessage=studio.error;break;}
    studioPlay=n!=0;studioNext=nowSeconds();break;
 case Back:case Forward:case ToSelection:
    studioPause();if(action==Back){if(!studio.seek(studio.cursor?studio.cursor-1:0))studioMessage=studio.error;}
    else if(action==Forward)studio.singleStep();else if(!studio.seek(p))studioMessage=studio.error;
    studio.selection=studioAnchor=studio.cursor;break;
 case GoTo:prompt("Go to frame");break;
 case Record:
    if(studioRecord){studioPause();break;}if(locked){studioMessage="Read-only. Choose Edit copy to record.";break;}
    studioPause();studioLive=studioRecord=true;studio.mode=tas::Mode::Recording;studioNext=nowSeconds();
    studioMessage="Recording controller input from this frame. F4 stops.";break;
 case EditCopy:
    if(!locked){studioMessage="This timeline is already editable.";break;}
    if(doc.origin.source=="CI"&&hasExtension(studioSourcePath,".ci")){prompt("CI origin: fresh or state");studioText="fresh";break;}
    if(studioLegacyCopy){prompt("Copy selected take only? Enter=yes, Esc=no");break;}
    studioPause();edited(studio.editActiveCopy());studioMessage="Editable copy. Save writes a new project.";break;
 case Insert:case Delete:case Toggle:case Paste:case Undo:case Redo:{
    if(locked){studioMessage="Read-only. Choose Edit copy first.";break;}studioPause();
    if(action==Insert)edited(studio.edit(p,0,{TasInputFrame{}}));
    if(action==Delete&&last>first)edited(studio.edit(first,last-first,{}));
    if(action==Paste&&!studioClipboard.empty())edited(studio.edit(p,0,studioClipboard));
    if(action==Toggle&&p<n){auto row=doc.branch().track.at(p);
       if(studioColumn==16)row.commands=(row.commands+1)%3;
       else {auto& port=studioColumn<8?row.port1:row.port2;port^=uint8_t(0x80>>(studioColumn%8));}
       edited(studio.edit(p,1,{row}));}
    if(action==Undo||action==Redo)edited(studio.undo(action==Redo));
    studioAnchor=studio.selection=std::min(studio.selection,doc.branch().track.size());break;}
 case Copy:studioClipboard=doc.branch().track.slice(first,last);studioMessage=std::to_string(studioClipboard.size())+" rows copied";break;
 case Open:studioPause();studioOpenQuick=false;openBrowser(5);break;
 case Save:if(locked){studioMessage="Read-only. Edit copy first; the original will not be changed.";break;}studioSave();break;
 case Export:{auto path=unusedReplay(studioPath);std::string error;
    studioMessage=tas::saveMovie(path,doc,true,error)?"Exported "+baseName(path):error;break;}
 case Return:if(studioLeave()){studioPause();returnPage();}break;
 }
 if(action==Back||action==Forward||action==ToSelection)
    if(studio.cursor<studioTop||studio.cursor>studioTop+8)studioTop=studio.cursor>4?studio.cursor-4:0;
}
void App::studioKey(const SDL_KeyboardEvent& ev){
 using namespace studio_ui;const int k=ev.keysym.scancode;bool ctrl=ev.keysym.mod&KMOD_CTRL;
 const bool shift=ev.keysym.mod&(KMOD_LSHIFT|KMOD_RSHIFT);uiDirty=true;
 if(!studioField.empty()){
    if(k==SDL_SCANCODE_ESCAPE){studioField.clear();beginText(false);return;}
    if(k==SDL_SCANCODE_BACKSPACE){if(!studioText.empty())studioText.pop_back();return;}
    if(k!=SDL_SCANCODE_RETURN)return;
    auto field=studioField,value=studioText;studioField.clear();beginText(false);
    if(field=="Go to frame"){
       try{size_t used=0;auto n=std::stoull(value,&used);if(used!=value.size()||value[0]=='-')throw std::runtime_error("");
           if(studio.seek(n)){studioTop=studioAnchor=studio.selection=studio.cursor;}
           else studioMessage=studio.error;}catch(...){studioMessage="Enter a frame number.";}
    }else{
       if(field=="CI origin: fresh or state"){
           if(value!="fresh"&&value!="state"){studioMessage="Choose fresh or state to create your copy.";return;}
           auto src=studioSourcePath;if(!studioOpen(src,false,value=="state"?1:0))return;
       }
       if(studio.editActiveCopy()){studioLegacyCopy=false;studioAutosaveAt=nowSeconds()+1;
           studioMessage="Selected timeline copied. Save leaves the original intact.";}
    }return;
 }
 if(!ctrl&&!studioLive&&(k==SDL_SCANCODE_UP||k==SDL_SCANCODE_DOWN||k==SDL_SCANCODE_PAGEUP||k==SDL_SCANCODE_PAGEDOWN||k==SDL_SCANCODE_LEFT||k==SDL_SCANCODE_RIGHT)){
    if(k==SDL_SCANCODE_LEFT||k==SDL_SCANCODE_RIGHT)studioColumn=(studioColumn+(k==SDL_SCANCODE_LEFT?16:1))%17;
    else{int d=k==SDL_SCANCODE_UP?-1:k==SDL_SCANCODE_DOWN?1:k==SDL_SCANCODE_PAGEUP?-10:10;
      studio.selection=size_t(std::clamp<int64_t>(int64_t(studio.selection)+d,0,studio.doc().branch().track.size()));
      if(!shift)studioAnchor=studio.selection;if(studio.selection<studioTop||studio.selection>studioTop+8)studioTop=studio.selection>4?studio.selection-4:0;}
    return;
 }
 for(int i=0;i<Count;++i)if(commands[i].key==k&&commands[i].ctrl==ctrl){if(!studioLive||ctrl||studioEditorKey(k))studioAction(i);return;}
}
void App::studioTick(){
 if(studioAutosaveAt&&studio.dirty&&nowSeconds()>=studioAutosaveAt){if(!studioSave(true))studioAutosaveAt=nowSeconds()+15;}
 if(!studioPlay&&!studioRecord)return;auto now=nowSeconds();if(now<studioNext)return;
 const double interval=1.0/ciphernes_get_nominal_frame_rate(studio.bridge().core());
 // Preserve the native cadence through normal scheduler jitter. Execute and
 // present every row, never batch or skip guest frames. Rebase only after an
 // exceptional host stall to avoid a long burst.
 studioNext+=interval;
 if(now>studioNext+0.250)studioNext=now+interval;
 bool ok=studioRecord?studio.record({readPad(0),readPad(1)}):studio.step();
 if(!ok){studioPause();uiDirty=true;return;}if(studioRecord&&!studioAutosaveAt)studioAutosaveAt=now+3;
 if(!muted&&audioDevice&&sdl.GetQueuedAudioSize(audioDevice)<unsigned(audioSampleRate/4)*sizeof(int16_t))
    queueAudioForSpeed(studio.bridge().audio(),44100.0/double(std::max(1,audioSampleRate)));
 studio.selection=studioAnchor=studio.cursor;if(studio.cursor<studioTop||studio.cursor>studioTop+10)studioTop=studio.cursor>5?studio.cursor-5:0;
 if(!studioRecord&&studio.cursor==studio.doc().branch().track.size())studioPause();uiDirty=true;
}
void App::studioRenderViewport(const SDL_Rect& view){
 if(texture&&studio.bridge().pixels()){
    if(!studioTextureValid||studioTextureCursor!=studio.cursor){
       studioTextureValid=sdl.UpdateTexture(texture,nullptr,studio.bridge().pixels(),256*4)==0;
       studioTextureCursor=studio.cursor;frameTextureDirty=true;
    }
    sdl.RenderCopy(renderer,texture,nullptr,&view);
 }
}
bool App::studioRenderPlaying(int w,int h){
 // During continuous transport, the game is updated every executed row, but
 // there is no reason to rasterize hundreds of unchanged desktop labels at
 // console cadence. Cache chrome and timeline at 15 Hz; all interaction,
 // focus and window-size events invalidate immediately. The paused editor
 // and screenshots use the ordinary exact-current-row draw path.
 if(studioTargetUnavailable||mediaMode||activeMenu>=0||
    (toastUntil&&Sint32(toastUntil-sdl.GetTicks())>0))return false;
 using SetTarget=int(*)(SDL_Renderer*,SDL_Texture*);
 auto target=reinterpret_cast<SetTarget>(dlsym(sdl.library,"SDL_SetRenderTarget"));
 if(!target){studioTargetUnavailable=true;return false;}
 if(!studioChrome||studioChromeW!=rendererOutputW||studioChromeH!=rendererOutputH){
   if(studioChrome)sdl.DestroyTexture(studioChrome);
   studioChrome=sdl.CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,2,rendererOutputW,rendererOutputH);
   if(!studioChrome){studioTargetUnavailable=true;return false;}
   sdl.SetTextureBlendMode(studioChrome,0);studioChromeW=rendererOutputW;studioChromeH=rendererOutputH;studioChromeDirty=true;
 }
 auto now=nowSeconds();
 if(studioChromeDirty||now>=studioChromeAt){
   if(target(renderer,studioChrome)!=0){studioTargetUnavailable=true;return false;}
   if(sdl.RenderSetScale)sdl.RenderSetScale(renderer,renderUiScale,renderUiScale);
   studioDrawingChrome=true;
   // Studio chrome consists of opaque filled rectangles and separately
   // alpha-blended text textures. Avoid an unnecessary software alpha blend,
   // and leave the actual page to paint its own complete background.
   sdl.SetRenderDrawBlendMode(renderer,0);
   sdl.SetRenderDrawColor(renderer,16,16,16,255);sdl.RenderClear(renderer);
   drawOverlay(w,h);studioDrawingChrome=false;
   sdl.SetRenderDrawBlendMode(renderer,SDL_BLENDMODE_BLEND);
   if(target(renderer,nullptr)!=0)return false;
   if(sdl.RenderSetScale)sdl.RenderSetScale(renderer,renderUiScale,renderUiScale);
   studioChromeDirty=false;
   // Yield editor-only work when game transport is already behind.
   // Interaction still invalidates immediately; never skip a guest row.
   const double behind=now-studioNext;
   studioChromeAt=now+1.0/(behind>0.0?8.0:15.0);
 }
 sdl.RenderCopy(renderer,studioChrome,nullptr,nullptr);
 studio_ui::Layout layout(w,h);studioRenderViewport(layout.view);
 borderUi(sdl,renderer,layout.view,desktop::theme().border);return true;
}
void App::studioDraw(int w,int h){
 using namespace studio_ui;Layout l(w,h);const auto& t=desktop::theme();const auto& d=studio.doc();const auto& track=d.branch().track;
 auto text=[&](int x,int y,const std::string& s,int scale,desktop::Color c,int width){drawText(sdl,renderer,x,y,workspace_ui::clipped(s,width,scale),scale,c.r,c.g,c.b);};
 fillUi(sdl,renderer,{0,0,w,h-STATUS_BAR_H},t.surface);
 text(l.b.x,l.b.y,"TAS Studio",3,t.text,l.b.w);
 std::string status=studioRecord?"Recording":studioPlay?"Playing":studio.cursor==track.size()&&track.size()?"End":"Paused";
 text(l.b.x,l.b.y+32,status+"   Frame "+std::to_string(studio.cursor)+" / "+std::to_string(track.size())+"   "+(d.readOnly?"Read-only":studio.dirty?"Unsaved":"Editable"),1,t.accent,l.b.w);
 if(!studioDrawingChrome)studioRenderViewport(l.view);borderUi(sdl,renderer,l.view,t.border);
 fillUi(sdl,renderer,l.grid,t.field);text(l.grid.x+3,l.grid.y+16,"Frame",1,t.secondary,45);
 text(l.grid.x+52,l.grid.y+2,"P1",1,t.accent,38);text(l.grid.x+52+8*l.cell,l.grid.y+2,"P2",1,t.text,38);
 constexpr char bits[]="ABSTUDLRABSTUDLR!";
 auto glyph=[&](int x,int y,char c,desktop::Color col){char one[2]={c,0};drawText(sdl,renderer,x,y,one,1,col.r,col.g,col.b);};
 for(int c=0;c<17;++c)glyph(l.grid.x+52+c*l.cell,l.grid.y+16,bits[c],c<8?t.accent:t.text);
 for(int i=0;i<l.rows;++i){size_t p=studioTop+i;if(p>track.size())break;int y=l.grid.y+36+i*17;
    if(p==studio.selection)fillUi(sdl,renderer,{l.grid.x,y-2,l.grid.w,16},t.selected);
    text(l.grid.x+2,y,(studio.cursor==p?">":" ")+std::to_string(p),1,t.text,49);if(p==track.size())continue;
    auto r=track.at(p);for(int c=0;c<17;++c){const int x=l.grid.x+52+c*l.cell;
       char v=c==16?(r.commands&2?'P':r.commands&1?'R':'.'):((c<8?r.port1:r.port2)&(0x80>>(c%8)))?bits[c]:'.';
       glyph(x,y,v,v=='.'?t.secondary:t.text);if(p==studio.selection&&c==studioColumn)borderUi(sdl,renderer,{x-1,y-2,l.cell,15},t.accent);
    }
 }
 text(l.b.x,l.b.y+l.b.h-113,studioField.empty()?studioMessage:studioField+" "+studioText+"_",1,studioField.empty()?t.secondary:t.accent,l.b.w);
 for(int i=0;i<12;++i){auto r=l.button(i);const char* label=i==Play&&(studioPlay||studioRecord)?"Pause":i==Record&&studioRecord?"Stop":commands[i].text;
   drawButton(sdl,renderer,r,workspace_ui::clipped(label,r.w-8,1),pointInRect(mouseX,mouseY,r));}
}
void App::studioClick(int x,int y,int w,int h){
 using namespace studio_ui;Layout l(w,h);for(int i=0;i<12;++i)if(pointInRect(x,y,l.button(i))){studioAction(i);return;}
 if(!pointInRect(x,y,l.grid)||y<l.grid.y+34)return;auto p=studioTop+size_t((y-l.grid.y-34)/17);
 if(p>studio.doc().branch().track.size())return;
 studioPause();studio.selection=studioAnchor=p;studioColumn=std::clamp((x-l.grid.x-52)/l.cell,0,16);
 if(x>=l.grid.x+52&&p<studio.doc().branch().track.size()&&!studio.doc().readOnly)studioAction(Toggle);
 uiDirty=true;
}
