// Context-sensitive cabinet setup. Raw DIP positions have no guessed meanings.
static const char* const arcadeNames[]={"Coin 1","Coin 2","Service"};
static SDL_Rect arcadeArea(int w,int h){return {(w-std::min(w-32,800))/2,44,std::min(w-32,800),h-80};}
static SDL_Rect arcadeDip(int w,int h,int i){auto a=arcadeArea(w,h);int width=(a.w-52)/8;return {a.x+18+i*width,a.y+95,width-8,70};}
static SDL_Rect arcadeBinding(int w,int h,int i,bool pad){auto a=arcadeArea(w,h);int width=(a.w-210)/2;return {a.x+180+(pad?width:0),a.y+215+i*38,width-8,32};}
static SDL_Rect arcadePulseButton(int w,int h,int i){auto a=arcadeArea(w,h);int cw=(a.w-52)/3;return {a.x+18+i*(cw+8),a.y+450,cw,34};}
static SDL_Rect arcadeButton(int w,int h,int i){auto a=arcadeArea(w,h);int width=(a.w-40)/4;return {a.x+16+i*width,a.y+a.h-42,width-8,34};}

bool App::arcadeSave(){return vs_arcade::validHash(arcadeHash)&&arcadeSettings.save(std::filesystem::path("Arcade")/(arcadeHash+".cfg"));}
void App::arcadeCancel(){arcadePulses.cancel();if(hasArcade())ciphernes_set_vs_cabinet_inputs(core,arcadeSettings.dips,0,0);}
void App::syncArcade(){
    arcadePulses.cancel();arcadeCapture=-1;arcadeHash.clear();arcadeSettings={};
    if(const char* h=ciphernes_get_vs_cabinet_sha256(core)){arcadeHash=h;if(vs_arcade::validHash(arcadeHash))arcadeSettings.load(std::filesystem::path("Arcade")/(arcadeHash+".cfg"));ciphernes_set_vs_cabinet_inputs(core,arcadeSettings.dips,0,0);}
    else if(screenMode==SCREEN_ARCADE)returnPage();
    activeMenu=-1;sidebarGroup=-1;buildMenus();
}
bool App::arcadeKeyAllowed(int i,SDL_Scancode key) const{
    if(key==SDL_SCANCODE_UNKNOWN)return true;
    if(scancodeName(key)=="Unassigned"||key==SDL_SCANCODE_F1||key==SDL_SCANCODE_F2||key==SDL_SCANCODE_F5||key==SDL_SCANCODE_F6||key==SDL_SCANCODE_F8||key==SDL_SCANCODE_F9||key==SDL_SCANCODE_F10||key==SDL_SCANCODE_F11||key==SDL_SCANCODE_F12||key==SDL_SCANCODE_SPACE||key==SDL_SCANCODE_M||key==SDL_SCANCODE_MINUS||key==SDL_SCANCODE_EQUALS||(key>=SDL_SCANCODE_1&&key<=SDL_SCANCODE_5))return false;
    for(int j=0;j<3;++j)if(j!=i&&arcadeKeys[j]==key)return false;
    for(int p=0;p<2;++p){for(auto k:controllerKeys[p])if(k==key)return false;for(auto k:specialKeys[p])if(k==key)return false;if(portMat[p])for(auto k:matKeys[p])if(k==key)return false;}
    return true;
}
bool App::arcadePadAllowed(int i,const PadBinding& b) const{
    if(b.kind==PAD_BIND_NONE)return true;
    if(b.control<0||b.control>255||(b.kind!=PAD_BIND_GAMEPAD_BUTTON&&b.kind!=PAD_BIND_JOYSTICK_BUTTON))return false;
    if(b.kind==PAD_BIND_GAMEPAD_BUTTON&&b.control>SDL_CONTROLLER_BUTTON_TOUCHPAD)return false;
    auto collision=[&](const PadBinding& a){return (a.kind==b.kind&&a.control==b.control)||((a.kind==PAD_BIND_GAMEPAD_BUTTON||a.kind==PAD_BIND_JOYSTICK_BUTTON)&&a.control==b.control)||(a.kind==PAD_BIND_STANDARD_DIRECTION&&b.kind==PAD_BIND_GAMEPAD_BUTTON&&b.control>=SDL_CONTROLLER_BUTTON_DPAD_UP&&b.control<=SDL_CONTROLLER_BUTTON_DPAD_RIGHT);};
    for(int j=0;j<3;++j)if(j!=i&&collision(arcadePads[j]))return false;
    for(int p=0;p<2;++p){for(auto a:controllerPadBindings[p])if(collision(a))return false;for(auto a:specialPadBindings[p])if(collision(a))return false;if(portMat[p])for(auto a:matPadBindings[p])if(collision(a))return false;}
    return true;
}
void App::arcadeRequest(int i){if(!hasArcade()||!matFocus||tasMode!=TAS_IDLE)return;if(arcadePulses.request(i))toast(paused?"ARCADE PULSE QUEUED - RESUME TO APPLY":std::string(arcadeNames[i])+" PULSE QUEUED");else toast("ARCADE PULSE QUEUE FULL");}
void App::arcadePoll(){
    if(!hasArcade())return;
    bool enabled=!resumeInputGuard&&matFocus&&!paused&&screenMode==SCREEN_GAME&&activeMenu<0&&tasMode==TAS_IDLE;
    int count=keyboardStateCount;const Uint8* keys=keyboardState;if(!keys)keys=sdl.GetKeyboardState(&count);
    for(int i=0;i<3;++i){auto k=arcadeKeys[i];bool down=keys&&k>0&&k<count&&arcadeKeyAllowed(i,k)&&keys[k];const auto& b=arcadePads[i];if(b.kind!=PAD_BIND_NONE&&arcadePadAllowed(i,b))down=down||padBindingDown(0,b)||padBindingDown(1,b);arcadePulses.observe(i,down,enabled);}
}
void App::arcadeFrame(){
    if(!hasArcade())return;
    if(!matFocus){arcadeCancel();return;}
    auto f=arcadePulses.next(ciphernes_get_nominal_frame_rate(core));
    if(!ciphernes_set_vs_cabinet_inputs(core,arcadeSettings.dips,f.coins,f.service)){arcadeCancel();return;}
    bool dirty=false;for(int i=0;i<2;++i)if(f.started&(1u<<i)){if(arcadeSettings.coins[i]!=UINT64_MAX)++arcadeSettings.coins[i];dirty=true;}
    if(dirty&&!arcadeSave())toast("ARCADE COUNTER SAVE FAILED");
}
void App::drawArcade(int w,int h){
    auto a=arcadeArea(w,h);const auto& t=desktop::theme();fillUi(sdl,renderer,{0,MENU_BAR_H,w,h-MENU_BAR_H-STATUS_BAR_H},t.surface);fillUi(sdl,renderer,a,t.panel);borderUi(sdl,renderer,a,t.border);
    drawText(sdl,renderer,a.x+18,a.y+14,"Vs. System cabinet",3,232,239,245);
    drawText(sdl,renderer,a.x+18,a.y+49,"Raw DIP positions - game-specific meanings vary",2,184,210,232);
    drawText(sdl,renderer,a.x+18,a.y+72,"Settings are saved separately for this ROM hash.",2,184,210,232);
    for(int i=0;i<8;++i){auto r=arcadeDip(w,h,i);bool on=(arcadeSettings.dips>>i)&1;fillUi(sdl,renderer,r,on?t.selected:t.field);borderUi(sdl,renderer,r,t.border);drawText(sdl,renderer,r.x+8,r.y+8,"SW "+std::to_string(i+1),2,232,239,245);drawText(sdl,renderer,r.x+8,r.y+42,on?"ON":"OFF",2,232,239,245);}
    drawText(sdl,renderer,a.x+18,a.y+184,"Remap inputs",2,232,239,245);drawText(sdl,renderer,a.x+180,a.y+192,"Keyboard",2,184,210,232);drawText(sdl,renderer,a.x+180+(a.w-210)/2,a.y+192,"Gamepad button",2,184,210,232);
    for(int i=0;i<3;++i){auto k=arcadeBinding(w,h,i,false),b=arcadeBinding(w,h,i,true);drawText(sdl,renderer,a.x+18,k.y+8,arcadeNames[i],2,232,239,245);drawButton(sdl,renderer,k,arcadeCapture==i&&!arcadeCapturePad?"Press key...":scancodeName(arcadeKeys[i]),pointInRect(mouseX,mouseY,k));drawButton(sdl,renderer,b,arcadeCapture==i&&arcadeCapturePad?"Press button...":padBindingName(arcadePads[i]),pointInRect(mouseX,mouseY,b));}
    drawText(sdl,renderer,a.x+18,a.y+340,"Click a binding; Backspace clears key, right column Clear Pad.",1,184,210,232);
    drawText(sdl,renderer,a.x+18,a.y+362,"Inserted coin pulses (host counters, not game credits)",2,232,239,245);
    drawText(sdl,renderer,a.x+18,a.y+391,"Coin 1: "+std::to_string(arcadeSettings.coins[0])+"    Coin 2: "+std::to_string(arcadeSettings.coins[1]),2,232,239,245);
    drawText(sdl,renderer,a.x+18,a.y+420,"TAS and rewind disabled for cabinet sessions.",2,184,210,232);
    for(int i=0;i<3;++i){auto r=arcadePulseButton(w,h,i);drawButton(sdl,renderer,r,std::string(i<2?"Insert ":"")+arcadeNames[i]+" ("+scancodeName(arcadeKeys[i])+")",false);}
    const char* labels[]={"DIPs off","Clear Pad","Reset counts","Close"};for(int i=0;i<4;++i){auto r=arcadeButton(w,h,i);drawButton(sdl,renderer,r,labels[i],pointInRect(mouseX,mouseY,r));}
}
void App::arcadeClick(int x,int y,int w,int h){
    if(!hasArcade()){returnPage();return;}
    for(int i=0;i<3;++i)if(pointInRect(x,y,arcadePulseButton(w,h,i))){arcadeRequest(i);return;}
    for(int i=0;i<8;++i)if(pointInRect(x,y,arcadeDip(w,h,i))){arcadeSettings.dips^=uint8_t(1u<<i);arcadeCancel();toast(arcadeSave()?"DIP SETTINGS SAVED":"DIP SAVE FAILED");return;}
    for(int i=0;i<3;++i)for(int p=0;p<2;++p)if(pointInRect(x,y,arcadeBinding(w,h,i,p))){arcadeCapture=i;arcadeCapturePad=p;return;}
    for(int i=0;i<4;++i)if(pointInRect(x,y,arcadeButton(w,h,i))){if(i==0){arcadeSettings.dips=0;arcadeCancel();toast(arcadeSave()?"DIP SETTINGS SAVED":"DIP SAVE FAILED");}else if(i==1){if(arcadeCapture>=0&&arcadeCapturePad){arcadePads[arcadeCapture]=PadBinding();arcadeCapture=-1;toast(saveInputBindings()?"ARCADE BINDING CLEARED":"SAVE FAILED");}else toast("SELECT A GAMEPAD BINDING FIRST");}else if(i==2){arcadeSettings.coins={};toast(arcadeSave()?"COUNTERS RESET":"COUNTER SAVE FAILED");}else{arcadeCapture=-1;returnPage();}return;}
}
