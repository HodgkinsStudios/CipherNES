// Extended controller configuration and host mapping. Console packet timing lives in core.
static bool isExtPointer(int k){return (k>=2&&k<=8)||(k>=14&&k<=16);}
static const int pianoKeys[]={SDL_SCANCODE_Z,SDL_SCANCODE_S,SDL_SCANCODE_X,SDL_SCANCODE_D,SDL_SCANCODE_C,SDL_SCANCODE_V,SDL_SCANCODE_G,SDL_SCANCODE_B,SDL_SCANCODE_H,SDL_SCANCODE_N,SDL_SCANCODE_J,SDL_SCANCODE_M,SDL_SCANCODE_Q,SDL_SCANCODE_2,SDL_SCANCODE_W,SDL_SCANCODE_3,SDL_SCANCODE_E,SDL_SCANCODE_R,SDL_SCANCODE_5,SDL_SCANCODE_T,SDL_SCANCODE_6,SDL_SCANCODE_Y,SDL_SCANCODE_7,SDL_SCANCODE_U};
static std::vector<int> extChoices(int slot){
    std::vector<int> a{0,1,2,3};
    if(slot<2){a.push_back(4);a.push_back(7);a.push_back(8);if(slot==1){a.push_back(5);a.push_back(6);a.push_back(14);a.push_back(15);a.push_back(16);}else a.push_back(10);a.push_back(11);}
    if(slot==3){for(int k:{8,9,11,12,13})a.push_back(k);}return a;
}
bool App::extendedKeyDown(int slot,int i) const {
    if(resumeInputGuard||!matFocus||screenMode!=SCREEN_GAME||activeMenu>=0)return false;
    int n=0;const auto* keys=keyboardState;if(keys)n=keyboardStateCount;else keys=sdl.GetKeyboardState(&n);const int key=extKeys[slot][i];
    return (keys&&key>0&&key<n&&keys[key])||padBindingDown(slot%2,extPads[slot][i]);
}
uint8_t App::readExtendedPad(int port)const {
    if(resumeInputGuard||!matFocus||screenMode!=SCREEN_GAME||activeMenu>=0)return 0;
    int n=keyboardStateCount;const auto* keys=keyboardState;if(!keys)keys=sdl.GetKeyboardState(&n);
    uint8_t r=0;const uint8_t bits[]={PAD_UP,PAD_DOWN,PAD_LEFT,PAD_RIGHT,PAD_A,PAD_B,PAD_START,PAD_SELECT};
    for(int i=0;i<8;++i){int k=controllerKeys[port][i];if((keys&&k>0&&k<n&&keys[k])||padBindingDown(port,controllerPadBindings[port][i]))r|=bits[i];}
    if((r&PAD_LEFT)&&(r&PAD_RIGHT))r&=~(PAD_LEFT|PAD_RIGHT);if((r&PAD_UP)&&(r&PAD_DOWN))r&=~(PAD_UP|PAD_DOWN);return r;
}
void App::mouseCapture(bool on){
    if(extMouseGrabbed==on)return;
    auto rel=reinterpret_cast<int(*)(int)>(dlsym(sdl.library,"SDL_SetRelativeMouseMode"));
    if(rel&&rel(on?1:0)==0)extMouseGrabbed=on;
}
void App::syncExtendedOptions(int s){
    if(extChoice[s]==3||extChoice[s]==4||extChoice[s]==8)ciphernes_set_pointer_options(core,s,extOptions[s]&1,!(extOptions[s]&2),s<2&&extChoice[s]==8?2:1);
}
void App::resetExtendedBindings(){
    constexpr int ks[]={SDL_SCANCODE_A,SDL_SCANCODE_S,SDL_SCANCODE_D,SDL_SCANCODE_F,SDL_SCANCODE_1,SDL_SCANCODE_2,SDL_SCANCODE_3,SDL_SCANCODE_4,SDL_SCANCODE_5,SDL_SCANCODE_6};
    constexpr int bs[]={SDL_CONTROLLER_BUTTON_X,SDL_CONTROLLER_BUTTON_Y,SDL_CONTROLLER_BUTTON_LEFTSHOULDER,SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,SDL_CONTROLLER_BUTTON_A,SDL_CONTROLLER_BUTTON_B,SDL_CONTROLLER_BUTTON_X,SDL_CONTROLLER_BUTTON_Y,SDL_CONTROLLER_BUTTON_LEFTSHOULDER,SDL_CONTROLLER_BUTTON_RIGHTSHOULDER};
    for(int s=0;s<4;++s)for(int i=0;i<10;++i){extKeys[s][i]=ks[i];extPads[s][i]=PadBinding(PAD_BIND_GAMEPAD_BUTTON,bs[i],0);}
}
void App::flushPianoOutput(){
    uint8_t out[256];int got=0;
    while((got=int(ciphernes_piano_read_midi(core,out,sizeof out)))>0)for(int i=0;i<got;++i)pianoHost.byte(out[i]);
    pianoHost.writePending();
}
void App::releaseExtendedPiano(){
    for(int i=0;i<8;++i)if(pianoPanel[i]&&ciphernes_piano_panel_button(core,i,0))pianoPanel[i]=false;
    if(pianoSustain&&ciphernes_piano_control(core,64,0)){pianoSustain=false;pianoHost.message(0xb0,64,0);}
    for(int i=0;i<24;++i)if(pianoDown[i]){if(ciphernes_piano_note(core,(pianoOctave+1)*12+i,0)){pianoDown[i]=false;pianoHost.note((pianoOctave+1)*12+i,0);}}
}
void App::detachExtended(int slot){
    mouseCapture(false);if(slot==0){releaseExtendedPiano();pianoHost.closePort();pendingPianoInput.clear();}
    ciphernes_set_extended_input_device(core,slot,0);
    if(slot<2)ciphernes_set_vaus_connected(core,slot,0);
    if(slot==3){ciphernes_set_vaus_chain_mode(core,0);ciphernes_set_vaus_connected(core,2,0);}
}
bool App::attachExtended(int slot,int choice){
    if(choice<=10||choice>=14)return ciphernes_set_extended_input_device(core,slot,choice)!=0;
    if(slot<2)return choice==11&&ciphernes_set_vaus_connected(core,slot,1);
    if(slot!=3)return false;
    return choice==11?ciphernes_set_vaus_connected(core,2,1):ciphernes_set_vaus_chain_mode(core,choice-11);
}
void App::chooseExtended(int slot,int choice){
    if(clockSelected()&&choice){toast("Select Legacy for extended input devices");return;}
    if(tasMode!=TAS_IDLE||hasArcade()||isNsf()||ggMenuActive()){toast("PERIPHERAL SELECTION UNAVAILABLE");return;}
    if(choice&&(fourScore()||(slot<2&&consoleModel()==2)||(slot>=2&&consoleModel()==1))){toast("Device incompatible with selected controller hardware");return;}
    auto options=extChoices(slot);if(std::find(options.begin(),options.end(),choice)==options.end())return;
    const int old=extChoice[slot];if(old==choice)return;
    const int mat=slot<2?portMat[slot]:0;const bool gun=slot<2&&portZapper[slot];
    detachExtended(slot);
    if(slot<2&&choice){ciphernes_set_zapper_connected(core,slot,0);ciphernes_set_power_pad_connected(core,slot,0);if(slot==1&&mat>=3)ciphernes_set_power_pad_connected(core,2,0);}
    if(!attachExtended(slot,choice)){
        attachExtended(slot,old);syncExtendedOptions(slot);if(slot<2){if(gun)ciphernes_set_zapper_connected(core,slot,1);if(mat)ciphernes_set_power_pad_connected(core,mat>=3?2:slot,1);}
        toast("DEVICE CONFLICT - DISCONNECT OTHER PERIPHERAL");return;
    }
    extChoice[slot]=choice;extOptions[slot]=0;syncExtendedOptions(slot);if((isExtPointer(choice)||choice>=11)&&!(isExtPointer(extChoice[extMouseSlot])||extChoice[extMouseSlot]>=11))extMouseSlot=slot;if(slot<2&&choice){portMat[slot]=0;portZapper[slot]=false;portConnected[slot]=true;ciphernes_set_standard_pad_connected(core,slot,1);}
    if(choice==9||choice==10)extMotionX=extMotionY=0;
    clearRewindHistory();saveInputBindings();updateTasMenuState();
}
void App::syncExtended(){
    for(int s=0;s<4;++s)extChoice[s]=std::max(0,ciphernes_get_extended_input_device(core,s));
    for(int s=0;s<2;++s){if(ciphernes_get_vaus_connected(core,s))extChoice[s]=11;if(extChoice[s]){portMat[s]=0;portZapper[s]=false;portConnected[s]=true;}}
    if(ciphernes_get_vaus_connected(core,2))extChoice[3]=11+ciphernes_get_vaus_chain_mode(core);if(extChoice[3]==9||extChoice[3]==12||extChoice[3]==13){portMat[1]=0;portZapper[1]=false;}
    for(int s=0;s<4;++s){int low=0,left=1;if(ciphernes_get_pointer_options(core,s,&low,&left,nullptr))extOptions[s]=low|(!left?2:0);}
    pianoDown={};pianoPanel={};pianoSustain=false;pianoHost.silence();pendingPianoInput.clear();extMotionX=extMotionY=0;
}
void App::applyExtended(){
    if(hasArcade()||isNsf()||ggMenuActive())return;
    for(int s=0;s<4;++s)if(extChoice[s]){auto a=extChoices(s);if(std::find(a.begin(),a.end(),extChoice[s])==a.end()||!attachExtended(s,extChoice[s])){extChoice[s]=0;toast("SAVED INPUT DEVICE CONFLICTS WITH ROM");}else syncExtendedOptions(s);}
}
void App::updateExtended(){
    if(!hasExtended()){mouseCapture(false);return;}
    const bool active=!resumeInputGuard&&matFocus&&screenMode==SCREEN_GAME&&activeMenu<0;
    mouseCapture(active&&extMouseRelative&&isExtPointer(extChoice[extMouseSlot]));
    const bool mouseActive=active&&(extMouseGrabbed||!pointerOverMenu(mouseX,mouseY));
    const auto mouse=mouseActive?sdl.GetMouseState(nullptr,nullptr):0;
    int dx=mouseActive?extMotionX:0,dy=mouseActive?extMotionY:0;extMotionX=extMotionY=0;
    if(!mouseActive)extMousePulse=0;
    for(int s=0;s<4;++s){
        int k=extChoice[s];if(!k)continue;
        uint8_t p=active?readExtendedPad(s%2):0;
        uint16_t snes=uint16_t((p&PAD_A?0x8000:0)|(p&PAD_B?0x4000:0)|(p&PAD_SELECT?0x2000:0)|(p&PAD_START?0x1000:0)|(p&PAD_UP?0x0800:0)|(p&PAD_DOWN?0x0400:0)|(p&PAD_LEFT?0x0200:0)|(p&PAD_RIGHT?0x0100:0));
        for(int i=0;i<4;++i)if(extendedKeyDown(s,i))snes|=uint16_t(0x80>>i);
        if(k==1||k==8)ciphernes_set_extended_pad(core,s,snes);
        if(isExtPointer(k)){
            const bool host=s==extMouseSlot&&active;
            int x=host?dx*extMouseScale:0,y=host?dy*extMouseScale:0;
            x+=(p&PAD_RIGHT?3:0)-(p&PAD_LEFT?3:0);y+=(p&PAD_DOWN?3:0)-(p&PAD_UP?3:0);
            int b=(p&PAD_A?1:0)|(p&PAD_B?2:0);
            if(host&&mouseActive&&zapperInside)b|=((mouse&1)?1:0)|((mouse&4)?2:0)|extMousePulse;if(k>=14){if((host&&(mouse&2))||extendedKeyDown(s,0))b|=4;}else b&=3;
            ciphernes_add_pointer_motion(core,s,x,y,b);
        }else if(k>=11){
            const int count=k>=12?2:1;const int low=extOptions[s]==1?0:extOptions[s]==2?164:196,high=extOptions[s]==1?511:484;
            for(int i=0;i<count;++i){
                int pos=s<2?s:2+i;uint8_t pp=active?readExtendedPad(count==2?i:s%2):0;
                if(s==extMouseSlot&&i==0&&mouseActive&&zapperInside){int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);auto v=gameViewport(w,h);if(v.w>1)extPaddle[pos]=std::clamp(low+(mouseX-v.x)*(high-low)/(v.w-1),low,high);}
                else extPaddle[pos]=std::clamp(extPaddle[pos]+(pp&PAD_RIGHT?6:0)-(pp&PAD_LEFT?6:0),low,high);
                ciphernes_set_vaus_input(core,pos,extPaddle[pos],(pp&PAD_A)||(s==extMouseSlot&&!i&&mouseActive&&zapperInside&&((mouse&1)||(extMousePulse&1))));
            }
        }else if(k==9){uint8_t b=0;for(int i=0;i<6;++i)if(extendedKeyDown(s,4+i))b|=1u<<i;ciphernes_set_party_tap(core,b);}
        else if(k==10){
            int n=keyboardStateCount;const auto* keys=keyboardState;if(!keys)keys=sdl.GetKeyboardState(&n);
            const bool alt=active&&keys&&n>230&&(keys[226]||keys[230]);for(int i=0;i<8;++i){bool b=alt&&keys[SDL_SCANCODE_1+i];if(b!=pianoPanel[i]&&ciphernes_piano_panel_button(core,i,b))pianoPanel[i]=b;}
            bool sustain=active&&keys&&SDL_SCANCODE_SPACE<n&&keys[SDL_SCANCODE_SPACE];if(sustain!=pianoSustain&&ciphernes_piano_control(core,64,sustain?127:0)){pianoSustain=sustain;pianoHost.message(0xb0,64,sustain?127:0);}
            for(int i=0;i<24;++i){bool b=active&&!alt&&pianoKeys[i]<n&&keys&&keys[pianoKeys[i]];if(b!=pianoDown[i]&&ciphernes_piano_note(core,(pianoOctave+1)*12+i,b?90:0)){pianoDown[i]=b;pianoHost.note((pianoOctave+1)*12+i,b?90:0);}}
            uint8_t out[256];int got=0;
            if(active&&pendingPianoInput.size()<3840){got=pianoHost.readInput(out,sizeof out);for(int i=0;i<got;++i)pendingPianoInput.push_back(out[i]);}
            while(!pendingPianoInput.empty()){uint8_t b=pendingPianoInput.front();if(!ciphernes_piano_write_midi(core,&b,1))break;pendingPianoInput.pop_front();}
            flushPianoOutput();
        }
    }
    extMousePulse=0;
}
static std::vector<std::pair<int,int>> extendedHint(int id){
    int slot=1,k=0;
    switch(id){case 0x0f:k=11;break;case 0x10:slot=3;k=11;break;case 0x11:slot=3;k=12;break;
        case 0x16:slot=3;k=9;break;case 0x19:slot=0;k=10;break;case 0x27:k=5;break;case 0x28:slot=0;k=4;break;
        case 0x29:slot=0;k=2;break;case 0x2b:return {{0,1},{1,1}};
        case 0x36:k=4;break;case 0x40:case 0x41:k=14;break;case 0x46:k=15;break;case 0x4d:k=16;break;case 0x43:case 0x44:slot=0;k=7;break;case 0x48:k=2;break;case 0x4a:slot=3;k=13;break;
        case 0x4f:k=6;break;case 0x50:slot=3;k=8;break;default:return {};}
    return {{slot,k}};
}
void App::applyExtendedHint(){
    auto hint=extendedHint(ciphernes_default_input_device(core));
    if(hint.empty()){toast("No supported extended input hint");return;}
    for(auto [slot,k]:hint){extSelected=slot;chooseExtended(slot,k);}
}
void App::cycleExtended(int slot,int delta){
    auto choices=extChoices(slot);auto it=std::find(choices.begin(),choices.end(),extChoice[slot]);int n=it==choices.end()?0:int(it-choices.begin());
    extCapture=-1;chooseExtended(slot,choices[(n+int(choices.size())+delta)%choices.size()]);uiDirty=true;
}
