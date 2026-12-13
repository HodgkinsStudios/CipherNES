#include "../CipherNES_Core/vs_dual_timeline.h"
#include "vs_dual_input.h"
// Included in main_ubuntu.cpp after App and SDL helpers. This modal cabinet
// intentionally owns no single-machine core state; closing it resumes the
// previous desktop session. Exact pair identity is checked before entry.
namespace dual_desktop {
constexpr auto& keys=dual_input::defaults;
constexpr uint8_t bits[8]={PAD_UP,PAD_DOWN,PAD_LEFT,PAD_RIGHT,PAD_A,PAD_B,PAD_START,PAD_SELECT};
constexpr SDL_Scancode cabinetKeys[2][3]={{SDL_SCANCODE_F3,SDL_SCANCODE_F4,SDL_SCANCODE_F7},{SDL_SCANCODE_F9,SDL_SCANCODE_F10,SDL_SCANCODE_F11}};
struct DevicePoll {
    SDLApi& sdl;const HostController& device;
    bool mapped()const{return device.mapped&&device.gamepad;}
    bool button(int b)const{return mapped()&&sdl.GameControllerGetButton(device.gamepad,b);}
    int axis(int a)const{return mapped()?sdl.GameControllerGetAxis(device.gamepad,a):0;}
    bool rawButton(int b)const{return device.joystick&&b>=0&&b<device.buttons&&sdl.JoystickGetButton(device.joystick,b);}
    int rawAxis(int a)const{return device.joystick&&a>=0&&a<device.axes?sdl.JoystickGetAxis(device.joystick,a):0;}
    int hat(int h)const{return device.joystick&&h>=0&&h<device.hats?sdl.JoystickGetHat(device.joystick,h):0;}
};
inline uint8_t pad(const Uint8* k,int n,const dual_input::Port& port,SDLApi& sdl,const HostController* g){
    uint8_t p=0;for(unsigned i=0;i<8;++i)if((k&&port.keys[i]>0&&port.keys[i]<n&&k[port.keys[i]])||(g&&dual_input::down(DevicePoll{sdl,*g},port.pads[i])))p|=bits[i];
    if((p&(PAD_LEFT|PAD_RIGHT))==(PAD_LEFT|PAD_RIGHT))p&=~(PAD_LEFT|PAD_RIGHT);
    if((p&(PAD_UP|PAD_DOWN))==(PAD_UP|PAD_DOWN))p&=~(PAD_UP|PAD_DOWN);return p;
}
inline bool saveMapping(const std::filesystem::path& path,const dual_input::Config& c){auto bytes=c.encode();if(bytes.empty())return false;std::error_code ec;std::filesystem::create_directories(path.parent_path(),ec);if(ec)return false;auto tmp=path;tmp+=".tmp";std::ofstream out(tmp,std::ios::binary|std::ios::trunc);out<<bytes;out.close();if(!out){std::filesystem::remove(tmp,ec);return false;}std::filesystem::rename(tmp,path,ec);if(ec){std::filesystem::remove(tmp,ec);return false;}return true;}
inline bool readRam(const std::filesystem::path& path,VsDualLink::Ram& ram){
    std::ifstream in(path,std::ios::binary);if(!in)return false;VsDualLink::Ram candidate{};
    if(!in.read(reinterpret_cast<char*>(candidate.data()),candidate.size())||in.peek()!=std::char_traits<char>::eof())return false;ram=candidate;return true;
}
inline bool writeRam(const std::filesystem::path& path,const VsDualLink::Ram& ram){
    std::error_code ec;std::filesystem::create_directories(path.parent_path(),ec);if(ec)return false;
    auto tmp=path;tmp+=".tmp";{std::ofstream out(tmp,std::ios::binary|std::ios::trunc);out.write(reinterpret_cast<const char*>(ram.data()),ram.size());out.close();if(!out){std::filesystem::remove(tmp,ec);return false;}}
    std::filesystem::rename(tmp,path,ec);if(ec){std::filesystem::remove(tmp,ec);return false;}return true;
}
}
void App::openDualDesktop(){
    // Do not suspend an in-flight recording or seek. Preserve the old session.
    if(tasMode!=TAS_IDLE||avi.isOpen()||nsfWav.active()||nsfExport.active()||nsfSeekActive){toast("STOP RECORDING / SEEK BEFORE OPENING DUALSYSTEM");return;}
    resetAudioQueue(false);nesui::NativeChooser chooser;
    auto a=chooser.choose("Open combined or first Vs. DualSystem ROM",{},false,{"*.nes","*.NES"});
    if(a.result==nesui::NativeChoice::Selected){
        if(VsDualMachine::openCombinedFile(a.path.string())){int rc=runDualDesktop(a.path.string(),{});toast(rc==0?"DUALSYSTEM CLOSED":"DUALSYSTEM FAILED - CHECK COMBINED DATA");}
        else {auto match=vs_dual_autodetect::find(a.path);if(match.partner.empty()){
                auto b=chooser.choose("Open matching second Vs. DualSystem ROM",a.path.parent_path(),false,{"*.nes","*.NES"});
                if(b.result==nesui::NativeChoice::Selected)match.partner=b.path;
            }
            if(!match.partner.empty()){int rc=runDualDesktop(a.path.string(),match.partner.string());toast(rc==0?"DUALSYSTEM CLOSED":"DUALSYSTEM FAILED - CHECK VERIFIED PAIR / DATA");}}
    }
    nextFrameAt=nowSeconds();resetAudioQueue(!paused);
}
int App::runDualDesktop(const std::string& first,const std::string& second,int testFrames){
    using namespace dual_desktop;
    auto m=second.empty()?VsDualMachine::openCombinedFile(first):VsDualMachine::openVerifiedPair(first,second);if(!m){std::cerr<<"Unsupported combined image or mismatched Vs. DualSystem ROM pair\n";return 3;}
    const auto hash0=m->bus(0).cartridge->vsImageSha256();const auto hash1=m->bus(1).cartridge->vsImageSha256();
    const auto* pair=vs_dual_profiles::match(hash0,hash1);if(!pair&&!m->isCombined())return 3;
    const std::string cabinetName=pair?pair->set:"NES2 COMBINED";
    const auto dir=std::filesystem::path("Arcade")/"DualSystem"/(hash0+"_"+hash1);
    const auto ramPath=dir/"motherboard.ram";std::error_code ec;const bool ramExists=std::filesystem::exists(ramPath,ec);if(ec)return 4;
    if(ramExists){VsDualLink::Ram ram{};if(!readRam(ramPath,ram)){std::cerr<<"Invalid shared RAM file; refusing overwrite\n";return 4;}m->restorePersistentRam(ram);}
    std::array<vs_arcade::Settings,2> settings;std::array<vs_arcade::PulseBank,2> pulses;
    const auto statePath=dir/"paired.vds";
    auto settingPath=[&](unsigned side){return dir/(side?"secondary.cfg":"primary.cfg");};
    for(unsigned s=0;s<2;++s){const bool exists=std::filesystem::exists(settingPath(s),ec);if(ec||(exists&&!settings[s].load(settingPath(s))))return 4;}
    SDL_Texture* screens[2]={sdl.CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,256,240),sdl.CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,256,240)};
    if(!screens[0]||!screens[1]){for(auto* t:screens)if(t)sdl.DestroyTexture(t);return 4;}
    arcadeCancel();resetAudioQueue(false);m->setAudioRate(audioSampleRate);bool quit=false,focus=true,halt=false,showDips=false,sound=!muted;int result=0,frames=0;double deadline=nowSeconds();
    std::string stateStatus;
    vs_dual_timeline::History history;vs_dual_timeline::Movie movie;bool recording=false,playing=false;size_t playback=0;
    const auto moviePath=dir/"paired.vdt";
    auto writeMovie=[&]{auto bytes=movie.encode();if(bytes.empty())return false;std::error_code e;std::filesystem::create_directories(dir,e);if(e)return false;auto tmp=moviePath;tmp+=".tmp";std::ofstream out(tmp,std::ios::binary|std::ios::trunc);out.write(reinterpret_cast<const char*>(bytes.data()),bytes.size());out.close();if(!out){std::filesystem::remove(tmp,e);return false;}std::filesystem::rename(tmp,moviePath,e);if(e){std::filesystem::remove(tmp,e);return false;}return true;};
    dual_input::Config mapping,editing,scriptDefaults;const auto mappingPath=std::filesystem::path("Arcade")/"DualSystem"/"input.cfg";
    bool mappingOpen=false;unsigned mapPort=0,mapAction=0;int capture=0;std::string mapStatus;
    if(!testFrames&&std::filesystem::exists(mappingPath,ec)){auto sz=std::filesystem::file_size(mappingPath,ec);if(ec||sz>16384){stateStatus="INVALID PAIR INPUT CONFIG / DEFAULTS";}else{std::ifstream f(mappingPath,std::ios::binary);std::string raw((std::istreambuf_iterator<char>(f)),{});if(!dual_input::Config::decode(raw,mapping))stateStatus="INVALID PAIR INPUT CONFIG / DEFAULTS";}}
    std::vector<std::string> deviceIds;std::array<int,4> assigned{};
    auto scan=[&]{deviceIds.clear();for(auto& c:controllers)deviceIds.push_back(c.persistentId);assigned=mapping.assign(deviceIds);};scan();
    auto device=[&](unsigned p)->const HostController*{return assigned[p]>=0&&size_t(assigned[p])<controllers.size()?&controllers[assigned[p]]:nullptr;};
    auto cancel=[&]{for(auto& p:pulses)p.cancel();if(audioDevice)sdl.ClearQueuedAudio(audioDevice);};
    auto draw=[&](bool present=true){
        int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);if(w<1||h<1)return false;
        sdl.SetRenderDrawColor(renderer,18,22,29,255);sdl.RenderClear(renderer);
        drawBitmapText(sdl,renderer,18,12,std::string("CIPHERNES / VS. DUALSYSTEM / ")+cabinetName,2,232,238,246);
        drawBitmapText(sdl,renderer,18,37,"ESC RETURN  TAB INPUT  F1 DIPS  F2 RESET  SPACE PAUSE  M MUTE  F5 SAVE  F6 LOAD",1,180,194,211);
        if(mappingOpen){const char* names[]={"UP","DOWN","LEFT","RIGHT","A","B","START","SELECT"};auto& p=editing.ports[mapPort];auto a=editing.assign(deviceIds);drawBitmapText(sdl,renderer,18,66,"INPUT REMAP / PORT "+std::to_string(mapPort+1)+" / "+(a[mapPort]>=0?controllers[a[mapPort]].name:p.device),2,230,238,245);
            drawBitmapText(sdl,renderer,18,94,"LEFT/RIGHT PORT  UP/DOWN ACTION  K KEY  P PAD  D DEVICE  U UNASSIGN",1,180,194,211);
            drawBitmapText(sdl,renderer,18,110,"F5 SAVE  F2 DEFAULTS  ESC DISCARD / CANCEL CAPTURE",1,180,194,211);
            for(unsigned i=0;i<8;++i){auto b=p.pads[i];std::string keyName=scancodeName(static_cast<SDL_Scancode>(p.keys[i]));if(p.keys[i]&&keyName=="Unassigned")keyName="KEY "+std::to_string(p.keys[i]);std::string line=std::string(names[i])+" / "+keyName+" / "+padBindingName(PadBinding(b.kind,b.control,b.direction));drawBitmapText(sdl,renderer,18,138+int(i)*23,(i==mapAction?"> ":"  ")+line,2,i==mapAction?255:180,i==mapAction?220:194,211);}
            drawBitmapText(sdl,renderer,18,h-24,mapStatus.empty()?"EDITING PORT "+std::to_string(mapPort+1):mapStatus,1,230,238,245);if(present)sdl.RenderPresent(renderer);return true;}
        const int half=w/2;const int availableH=std::max(1,h-210);const double scale=std::min((half-24)/256.0,availableH/240.0);
        const int sw=std::max(1,int(256*scale)),sh=std::max(1,int(240*scale));
        for(unsigned s=0;s<2;++s){int x=int(s)*half+(half-sw)/2;SDL_Rect dst{x,70,sw,sh};
            if(sdl.UpdateTexture(screens[s],nullptr,m->framebuffer(s),256*4)!=0||sdl.RenderCopy(renderer,screens[s],nullptr,&dst)!=0)return false;
            const int col=int(s)*half+18,y=h-132;
            drawBitmapText(sdl,renderer,col,y,s?"SECONDARY / P3 + P4":"PRIMARY / P1 + P2",2,231,237,246);
            drawBitmapText(sdl,renderer,col,y+24,s?"F9 COIN1  F10 COIN2  F11 SERVICE":"F3 COIN1  F4 COIN2  F7 SERVICE",1,180,194,211);
            drawBitmapText(sdl,renderer,col,y+42,"COINS "+std::to_string(settings[s].coins[0])+" / "+std::to_string(settings[s].coins[1])+"   DIP "+std::to_string(settings[s].dips),1,180,194,211);
            drawBitmapText(sdl,renderer,col,y+60,"TAB INPUT / P"+std::to_string(s*2+1)+" "+(device(s*2)?device(s*2)->name:"KEYBOARD")+" / P"+std::to_string(s*2+2)+" "+(device(s*2+1)?device(s*2+1)->name:"KEYBOARD"),1,180,194,211);
            if(showDips){for(int i=0;i<8;++i){SDL_Rect r{col+int(i)*(half-36)/8,y-32,std::max(18,(half-36)/8-4),25};const bool on=settings[s].dips&(1u<<i);sdl.SetRenderDrawColor(renderer,on?42:56,on?130:64,on?83:78,255);sdl.RenderFillRect(renderer,&r);drawBitmapText(sdl,renderer,r.x+4,r.y+8,std::to_string(i+1)+(on?" ON":" OFF"),1,255,255,255);}}
        }
        drawBitmapText(sdl,renderer,18,h-24,showDips?"DIP SETTINGS / CLICK SWITCHES / F1 CLOSE":halt||!focus?"PAUSED":"FOUR INDEPENDENT PORTS / TAB INPUT REMAP",1,180,194,211);
        if(recording||playing)drawBitmapText(sdl,renderer,18,h-42,recording?"RECORDING PAIR / "+std::to_string(movie.frames.size()):"REPLAYING PAIR / "+std::to_string(playback)+" / "+std::to_string(movie.frames.size()),1,231,237,246);
        drawBitmapText(sdl,renderer,18,52,stateStatus.empty()?"F8 RECORD  F12 REPLAY  BACKSPACE REWIND":stateStatus,1,231,237,246);
        if(present)sdl.RenderPresent(renderer);return true;
    };
    auto step=[&](const Uint8* k,int n,bool scripted){
        vs_dual_timeline::Input input{};
        if(recording&&movie.frames.size()>=vs_dual_timeline::maxFrames){halt=true;return true;}
        if(playing){if(playback>=movie.frames.size())return false;input=movie.frames[playback];}
        else for(unsigned side=0;side<2;++side){auto& i=input[side];i.port1=pad(k,n,(scripted?scriptDefaults:mapping).ports[side*2],sdl,scripted?nullptr:device(side*2));i.port2=pad(k,n,(scripted?scriptDefaults:mapping).ports[side*2+1],sdl,scripted?nullptr:device(side*2+1));
            auto contact=pulses[side].next(60.0988);for(unsigned n=0;n<2;++n)if((contact.started&(1u<<n))&&settings[side].coins[n]!=UINT64_MAX)++settings[side].coins[n];
            i.dips=settings[side].dips;i.coin_contacts=contact.coins;i.service=contact.service!=0;}
        if(!vs_dual_timeline::step(*m,input))return false;
        int16_t a[4096],b[4096],mix[8192];int na=m->takeAudio(0,a,4096),nb=m->takeAudio(1,b,4096);if(na!=nb||na<0)return false;
        if(audioDevice&&sound&&!scripted&&na){for(int i=0;i<na;++i){if(audioChannels==2){mix[2*i]=a[i];mix[2*i+1]=b[i];}else mix[i]=int16_t((int(a[i])+int(b[i]))/2);}if(sdl.GetQueuedAudioSize(audioDevice)>Uint32(audioSampleRate*audioChannels/4))sdl.ClearQueuedAudio(audioDevice);sdl.QueueAudio(audioDevice,mix,na*audioChannels*sizeof(int16_t));}
        if(recording){if(!movie.append(input))return false;if(movie.frames.size()==vs_dual_timeline::maxFrames){halt=true;if(writeMovie()){recording=false;history.clear();stateStatus="PAIR MOVIE LIMIT / SAVED";}else stateStatus="PAIR MOVIE LIMIT / F8 RETRY SAVE";}}
        if(playing){if(++playback==movie.frames.size()){playing=false;halt=true;stateStatus="PAIR REPLAY FINISHED";std::cout<<stateStatus<<std::endl;}}
        else if(!scripted&&!halt)history.capture(*m,recording?movie.frames.size():0);
        return true;
    };
    sdl.SetWindowTitle(window,(std::string("CipherNES - Vs. DualSystem - ")+cabinetName).c_str());
    while(!quit){SDL_Event ev;while(sdl.PollEvent(&ev)){
        if(ev.type==SDL_QUIT||(ev.type==SDL_WINDOWEVENT&&ev.window.windowID==mainWindowId&&ev.window.event==SDL_WINDOWEVENT_CLOSE)){running=false;quit=true;break;}
        if(ev.type==SDL_WINDOWEVENT&&ev.window.windowID==mainWindowId){if(ev.window.event==SDL_WINDOWEVENT_FOCUS_LOST){focus=false;cancel();}if(ev.window.event==SDL_WINDOWEVENT_FOCUS_GAINED){focus=true;deadline=nowSeconds();}}
        if(ev.type==SDL_CONTROLLERDEVICEADDED||ev.type==SDL_CONTROLLERDEVICEREMOVED||ev.type==SDL_CONTROLLERDEVICEREMAPPED||ev.type==SDL_JOYDEVICEADDED||ev.type==SDL_JOYDEVICEREMOVED){openControllers();scan();}
        if(ev.type==SDL_DROPFILE&&ev.drop.file)sdl.Free(ev.drop.file);
        if(testFrames)continue;
        if(mappingOpen&&focus){
            auto bindPad=[&](dual_input::Binding b,SDL_JoystickID id,bool raw){int n=controllerIndexForInstance(id);if(n<0||!dual_input::validBinding(b)||(raw&&controllers[n].mapped))return;editing.choose(mapPort,controllers[n].persistentId);editing.ports[mapPort].pads[mapAction]=b;capture=0;mapStatus="PAD BOUND";};
            if(capture==2){if(ev.type==SDL_CONTROLLERBUTTONDOWN)bindPad({2,ev.cbutton.button,0},ev.cbutton.which,false);
                else if(ev.type==SDL_CONTROLLERAXISMOTION&&std::abs(int(ev.caxis.value))>16000)bindPad({3,ev.caxis.axis,ev.caxis.value<0?-1:1},ev.caxis.which,false);
                else if(ev.type==SDL_JOYBUTTONDOWN)bindPad({4,ev.jbutton.button,0},ev.jbutton.which,true);
                else if(ev.type==SDL_JOYAXISMOTION&&std::abs(int(ev.jaxis.value))>16000)bindPad({5,ev.jaxis.axis,ev.jaxis.value<0?-1:1},ev.jaxis.which,true);
                else if(ev.type==SDL_JOYHATMOTION&&ev.jhat.value){int mask=ev.jhat.value;int d=mask&-mask;bindPad({6,ev.jhat.hat,d},ev.jhat.which,true);}}
            if(ev.type==SDL_KEYDOWN&&!ev.key.repeat){auto key=ev.key.keysym.scancode;
                if(key==SDL_SCANCODE_ESCAPE){if(capture){capture=0;mapStatus="CAPTURE CANCELED";}else{mappingOpen=false;stateStatus="PAIR INPUT CHANGES DISCARDED";deadline=nowSeconds();}}
                else if(capture==1){if(dual_input::validKey(key)&&key!=0){editing.ports[mapPort].keys[mapAction]=key;capture=0;mapStatus="KEY BOUND";}else mapStatus="RESERVED KEY / TRY ANOTHER";}
                else if(!capture){if(key==SDL_SCANCODE_LEFT)mapPort=(mapPort+3)%4;else if(key==SDL_SCANCODE_RIGHT)mapPort=(mapPort+1)%4;else if(key==SDL_SCANCODE_UP)mapAction=(mapAction+7)%8;else if(key==SDL_SCANCODE_DOWN)mapAction=(mapAction+1)%8;
                    else if(key==SDL_SCANCODE_K){capture=1;mapStatus="PRESS KEY / ESC CANCEL";}else if(key==SDL_SCANCODE_P){capture=2;mapStatus="PRESS GAMEPAD OR RAW CONTROL / ESC CANCEL";}
                    else if(key==SDL_SCANCODE_U){editing.ports[mapPort].keys[mapAction]=0;editing.ports[mapPort].pads[mapAction]={};mapStatus="BINDINGS CLEARED";}
                    else if(key==SDL_SCANCODE_D){std::vector<std::string> choices{"AUTO","NONE"};choices.insert(choices.end(),deviceIds.begin(),deviceIds.end());auto it=std::find(choices.begin(),choices.end(),editing.ports[mapPort].device);editing.choose(mapPort,choices[it==choices.end()?0:(size_t(it-choices.begin())+1)%choices.size()]);mapStatus="DEVICE CHANGED";}
                    else if(key==SDL_SCANCODE_F2){editing=dual_input::Config{};mapStatus="DEFAULTS / F5 SAVE";}
                    else if(key==SDL_SCANCODE_F5){if(saveMapping(mappingPath,editing)){mapping=editing;scan();mappingOpen=false;stateStatus="PAIR INPUT SAVED";deadline=nowSeconds();std::cout<<stateStatus<<std::endl;}else mapStatus="INPUT SAVE FAILED";}
                }
            }continue;
        }
        if(ev.type==SDL_KEYDOWN&&!ev.key.repeat&&focus){const auto key=ev.key.keysym.scancode;
            if(key==SDL_SCANCODE_ESCAPE){if(showDips)showDips=false;else if(recording){if(movie.frames.empty()||writeMovie()){recording=false;quit=true;}else stateStatus="PAIR MOVIE SAVE FAILED - F8 RETRY";}else quit=true;}
            else if(key==SDL_SCANCODE_TAB){if(recording||playing)stateStatus="STOP PAIR MOVIE FIRST";else{mappingOpen=true;editing=mapping;mapPort=mapAction=0;capture=0;mapStatus.clear();showDips=false;cancel();}}
            else if(key==SDL_SCANCODE_F1){showDips=!showDips;cancel();}
            else if(key==SDL_SCANCODE_SPACE){halt=!halt;cancel();}
            else if(key==SDL_SCANCODE_F2){if(!recording&&!playing){m->reset((ev.key.keysym.mod&KMOD_LSHIFT)!=0);history.clear();cancel();}else stateStatus="STOP PAIR MOVIE FIRST";}
            else if(key==SDL_SCANCODE_M){sound=!sound;cancel();}
            else if(key==SDL_SCANCODE_F8){
                if(playing)stateStatus="STOP REPLAY FIRST";
                else if(recording){if(movie.frames.empty()){recording=false;history.clear();stateStatus="EMPTY RECORDING DISCARDED";}else if(writeMovie()){recording=false;history.clear();stateStatus="PAIR MOVIE SAVED";}else stateStatus="PAIR MOVIE SAVE FAILED - F8 RETRY";}
                else if(movie.start(*m,uint32_t(audioSampleRate))){recording=true;history.clear();history.capture(*m,0);stateStatus="PAIR MOVIE RECORDING";}else stateStatus="RUN ONE FRAME BEFORE RECORDING";
                std::cout<<stateStatus<<std::endl;
            }
            else if(key==SDL_SCANCODE_F12){
                if(recording)stateStatus="STOP RECORDING FIRST";
                else if(playing){playing=false;halt=true;history.clear();cancel();stateStatus="PAIR REPLAY STOPPED";}
                else {stateStatus="PAIR MOVIE LOAD FAILED - SESSION UNCHANGED";std::error_code e;auto n=std::filesystem::file_size(moviePath,e);
                    if(!e&&n<=vs_dual_timeline::maxMovie&&n>=162){std::vector<uint8_t> bytes(n);std::ifstream in(moviePath,std::ios::binary);vs_dual_timeline::Movie next;
                        if(in.read(reinterpret_cast<char*>(bytes.data()),bytes.size())&&in.peek()==std::char_traits<char>::eof()&&vs_dual_timeline::Movie::decode(bytes,next)){
                            if(auto restored=next.restore(*m,uint32_t(audioSampleRate))){m=std::move(restored);movie=std::move(next);playing=true;playback=0;halt=false;showDips=false;history.clear();cancel();deadline=nowSeconds();stateStatus="PAIR REPLAY STARTED";}}}}
                std::cout<<stateStatus<<std::endl;
            }
            else if(key==SDL_SCANCODE_BACKSPACE){
                if(playing)stateStatus="STOP REPLAY FIRST";
                else {size_t cursor=0;if(history.back(m,cursor)){if(recording&&cursor<=movie.frames.size())movie.frames.resize(cursor);cancel();halt=true;stateStatus="PAIR REWOUND / SPACE RESUME";}else stateStatus="NO PAIR REWIND HISTORY";}
                std::cout<<stateStatus<<std::endl;
            }
            else if(key==SDL_SCANCODE_F5){
                auto state=m->savePairedState();std::error_code err;
                stateStatus="PAIR STATE NOT SAVED";
                if(!state.empty()){
                    std::filesystem::create_directories(dir,err);auto tmp=statePath;tmp+=".tmp";
                    if(!err){
                        std::ofstream out(tmp,std::ios::binary|std::ios::trunc);
                        out.write(reinterpret_cast<const char*>(state.data()),state.size());out.close();
                        if(out)std::filesystem::rename(tmp,statePath,err);else err=std::make_error_code(std::errc::io_error);
                        if(err)std::filesystem::remove(tmp,err);else stateStatus="PAIR STATE SAVED";
                    }
                }
                std::cout<<stateStatus<<std::endl;
            }
            else if(key==SDL_SCANCODE_F6){
                if(recording||playing){stateStatus="STOP PAIR MOVIE FIRST";continue;}
                stateStatus="PAIR STATE LOAD FAILED - SESSION UNCHANGED";
                std::error_code err;auto size=std::filesystem::file_size(statePath,err);
                if(!err&&size<=2*1024*1024&&size>=72){std::vector<uint8_t> bytes(size);std::ifstream in(statePath,std::ios::binary);
                    if(in.read(reinterpret_cast<char*>(bytes.data()),bytes.size())&&in.peek()==std::char_traits<char>::eof()){
                        if(auto restored=m->restorePairedState(bytes)){m=std::move(restored);history.clear();cancel();deadline=nowSeconds();stateStatus="PAIR STATE LOADED";}}}
                std::cout<<stateStatus<<std::endl;
            }
            else if(!showDips&&!playing)for(unsigned s=0;s<2;++s)for(int i=0;i<3;++i)if(key==cabinetKeys[s][i])pulses[s].request(i);
        }
        if(ev.type==SDL_MOUSEBUTTONDOWN&&showDips&&focus&&!playing){int w=0,h=0,x=ev.button.x,y=ev.button.y;sdl.GetRendererOutputSize(renderer,&w,&h);mouseToOutput(x,y);const int half=w/2;
            for(unsigned s=0;s<2;++s)for(int i=0;i<8;++i){SDL_Rect r{int(s)*half+18+i*(half-36)/8,h-164,std::max(18,(half-36)/8-4),25};if(pointInRect(x,y,r))settings[s].dips^=uint8_t(1u<<i);}}
    }
        if(quit)break;
        if(testFrames){ // Deterministic original pair smoke test through the desktop step/render path.
            const int f=frames+1;Uint8 k[512]={};
            if(f==241||f==271)for(auto& p:pulses)p.request(0);
            if(f>=301&&f<=305)k[keys[1][7]]=1;
            if(f>=401&&f<=405)k[keys[3][7]]=1;
            if(f>=451&&f<=455){k[keys[0][4]]=1;k[keys[2][4]]=1;}
            if(!step(k,512,true)){result=5;break;}++frames;
            if(frames==60||frames==240||frames==300||frames==450||frames==600||frames==900||frames==testFrames){
                if(!draw(false)){result=5;break;}
                int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);std::vector<uint32_t> pixels(size_t(w)*h);
                if(sdl.RenderReadPixels(renderer,nullptr,SDL_PIXELFORMAT_ARGB8888,pixels.data(),w*4)!=0||!writePng("dual_"+std::to_string(frames)+".png",pixels.data(),w,h)){result=5;break;}
                for(unsigned s=0;s<2;++s){const auto* raw=m->framebuffer(s);std::ofstream out("dual_"+std::to_string(frames)+"_"+std::to_string(s)+".raw",std::ios::binary);out.write(reinterpret_cast<const char*>(raw),256*240*4);if(!out)result=5;}
                sdl.RenderPresent(renderer);
            }
            if(result||frames>=testFrames)quit=true;
        }else{
            if(!halt&&!showDips&&!mappingOpen&&focus){int n=0;const auto* k=sdl.GetKeyboardState(&n);if(!step(k,n,false)){result=5;break;}++frames;}
            if(!draw()){result=5;break;}deadline=std::max(deadline+1.0/60.0988,nowSeconds()-0.03);idleUntil(deadline);
        }
    }
    if(recording&&!movie.frames.empty()&&!writeMovie()){std::cerr<<"PAIR MOVIE SAVE FAILED ON EXIT\n";result=6;}
    cancel();if(!result){if(!writeRam(ramPath,m->persistentRam()))result=6;for(unsigned s=0;s<2;++s)if(!settings[s].save(settingPath(s)))result=6;}
    if(testFrames)std::cout<<"DUAL DESKTOP "<<cabinetName<<" frames="<<frames<<" coins="<<settings[0].coins[0]<<"/"<<settings[1].coins[0]<<" exit="<<result<<"\n";
    for(auto* t:screens)sdl.DestroyTexture(t);openControllers();keyboardState=nullptr;keyboardStateCount=0;frameTextureDirty=true;nextFrameAt=nowSeconds();updateTitle();resetAudioQueue(!paused);return result;
}

int App::runDualInputSelfTest(){
    auto attach=reinterpret_cast<int(*)(int,int,int,int)>(dlsym(sdl.library,"SDL_JoystickAttachVirtual"));
    auto detach=reinterpret_cast<int(*)(int)>(dlsym(sdl.library,"SDL_JoystickDetachVirtual"));
    auto button=reinterpret_cast<int(*)(SDL_Joystick*,int,Uint8)>(dlsym(sdl.library,"SDL_JoystickSetVirtualButton"));
    auto axis=reinterpret_cast<int(*)(SDL_Joystick*,int,Sint16)>(dlsym(sdl.library,"SDL_JoystickSetVirtualAxis"));
    auto hat=reinterpret_cast<int(*)(SDL_Joystick*,int,Uint8)>(dlsym(sdl.library,"SDL_JoystickSetVirtualHat"));
    auto update=reinterpret_cast<void(*)()>(dlsym(sdl.library,"SDL_JoystickUpdate"));
    if(!attach||!detach||!button||!axis||!hat||!update)return 2;
    std::array<int,4> indexes{{-1,-1,-1,-1}};int result=0;for(auto& i:indexes){i=attach(0,4,12,1);if(i<0){result=3;break;}}
    if(!result){openControllers();SDL_Event e;while(sdl.PollEvent(&e)){};std::vector<HostController*> raw;for(auto& d:controllers)if(!d.mapped&&d.axes==4&&d.buttons==12&&d.hats==1)raw.push_back(&d);
        if(raw.size()<4)result=4;else{raw.erase(raw.begin(),raw.end()-4);dual_input::Config c;Uint8 keys[512]={};
            auto read=[&](unsigned p){return dual_desktop::pad(keys,512,c.ports[p],sdl,raw[p]);};
            for(unsigned p=0;p<4&&!result;++p){if(button(raw[p]->joystick,0,1)!=0||axis(raw[p]->joystick,1,-25000)!=0||hat(raw[p]->joystick,0,SDL_HAT_RIGHT)!=0){result=5;break;}update();while(sdl.PollEvent(&e)){};
                for(unsigned q=0;q<4;++q){auto v=read(q),want=q==p?uint8_t(PAD_A|PAD_UP|PAD_RIGHT):uint8_t(0);if(v!=want){std::cerr<<"port "<<p<<" read "<<q<<" got "<<int(v)<<" want "<<int(want)<<"\n";result=6;}}
                c.ports[p].pads[4]={4,3,0};if(button(raw[p]->joystick,3,1)!=0)result=5;update();if(!(read(p)&PAD_A)){std::cerr<<"remapped raw button did not register port "<<p<<"\n";result=6;}
                button(raw[p]->joystick,0,0);button(raw[p]->joystick,3,0);axis(raw[p]->joystick,1,0);hat(raw[p]->joystick,0,0);update();if(read(p))result=6;}
        }}
    closeControllers();for(int p=3;p>=0;--p)if(indexes[p]>=0)detach(indexes[p]);openControllers();
    std::cout<<(result?"FAIL":"PASS")<<" four real SDL virtual raw joystick paths / isolated ports / remapped raw buttons / axes / hats / detach\n";return result;
}
