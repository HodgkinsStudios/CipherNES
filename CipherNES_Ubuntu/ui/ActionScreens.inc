// Direct, keyboard-accessible command pages. Existing handlers own every operation.
std::vector<MenuItemDef> App::pageActions()const{
    std::vector<MenuItemDef> v;
    auto append=[&](std::vector<MenuItemDef> a){v.insert(v.end(),a.begin(),a.end());};
    bool game=romLoaded&&!isNsf(), idle=game&&tasMode==TAS_IDLE;
    switch(screenMode){
    case SCREEN_SYSTEM:
        v={{CMD_SOFT_RESET,"Soft Reset"},{CMD_HARD_RESET,"Hard Reset"},{CMD_FRAME_STEP,"Advance one frame"},{CMD_ROM_DETAILS,"ROM information"}};
        v[0].enabled=v[1].enabled=idle&&!avi.isOpen()&&!virtualSwapActive()&&!clockSelected();v[2].enabled=idle&&!ggMenuActive()&&!avi.isOpen();v[3].enabled=game;
        v.push_back({CMD_CONSOLE_NES001,"NES-001 controller I/O"});
        v.push_back({CMD_CONSOLE_NES101,"NES-101 controller I/O"});
        v.push_back({CMD_CONSOLE_HVC001,"HVC-001 Famicom controller I/O"});
        for(int i=4;i<7;++i)v[i].enabled=!romLoaded&&!isNsf()&&hardwareSelectionAllowed(i-4,fourScore());
        v.push_back({CMD_VIRTUAL_SWAP,"Virtual cartridge replacement (advanced)"});v.back().enabled=virtualSwapCanOpen();
        v.push_back({CMD_CLOCK_ALIGN_PAGE,"NTSC CPU/PPU clock alignment"});
        break;
    case SCREEN_CLOCK_ALIGNMENT:
        v={{CMD_CLOCK_LEGACY,"Legacy deterministic (default)"},{CMD_CLOCK_P0,"Measured position 0"},{CMD_CLOCK_P1,"Measured position 1"},{CMD_CLOCK_P2,"Measured position 2"},{CMD_CLOCK_P3,"Measured position 3"}};
        for(int i=0;i<5;++i)v[i].enabled=!romLoaded&&!isNsf()&&clockAlignmentAllowed(i);
        break;
    case SCREEN_SPEED:
        v={{CMD_SPEED_100,"100%"},{CMD_SPEED_50,"50%"},{CMD_SPEED_25,"25%"},{CMD_SPEED_RESET,"Reset speed"},{CMD_SPEED_CUSTOM,"Custom speed (experimental)"}};
        for(auto& a:v)a.enabled=idle&&!avi.isOpen();break;
    case SCREEN_CAPTURE:
        v={{CMD_SCREENSHOT,"Screenshot (F9)"},{CMD_SCREENSHOT_RAW,"Raw framebuffer screenshot"},{CMD_SCREENSHOT_DISPLAY,"Displayed viewport screenshot"}};
        append(submenuItemsFor(11));
        v[0].text+=" / "+scancodeName(specialKeys[0][3]);v[3].text+=" / "+scancodeName(specialKeys[0][4]);v[4].text+=" / "+scancodeName(specialKeys[0][5]);for(int i=0;i<3;++i)v[i].enabled=game&&!ggMenuActive();
        v[0].enabled=romLoaded&&!ggMenuActive();v[3].enabled=game&&!avi.isOpen();v[4].enabled=avi.isOpen();break;
    case SCREEN_AUDIO:
        v={{CMD_MUTE,"Mute"},{CMD_AUDIO_ALL_ON,"Enable all APU channels"},{CMD_AUDIO_ALL_OFF,"Disable all APU channels"}};
        append(submenuItems(5));v.push_back({isNsf()?CMD_NSF_VOLUME_DOWN:CMD_VOLUME_DOWN,"Volume -5%"});v.push_back({isNsf()?CMD_NSF_VOLUME_UP:CMD_VOLUME_UP,"Volume +5%"});break;
    case SCREEN_TAPE: append(submenuItemsFor(10));break;
    case SCREEN_TAS:
        v={{CMD_STUDIO_NEW,"New timeline"},{CMD_STUDIO_OPEN,"Open project or movie"},{CMD_STUDIO_RESUME,"Resume Studio"},{CMD_STUDIO_RECOVER,"Recover autosave"}};
        v[0].enabled=v[1].enabled=studioBlocked().empty();v[2].enabled=studio.mode!=tas::Mode::Closed;
        v[3].enabled=v[0].enabled&&!studioLatestRecovery().empty();break;
    case SCREEN_INPUT_SETUP:
        v={{CMD_CONFIG_CONTROLLER_INPUT,"Input Configuration"},{CMD_SHORTCUTS,"Keyboard shortcuts"},{CMD_INPUT_DIAGNOSTICS,"Input Test"}};
        v[0].enabled=!isNsf();append(submenuItemsFor(9));break;
    case SCREEN_CHEAT_SETUP:
        v={{CMD_CONFIG_CHEATS,"Manage Game Genie cheats"},{CMD_GAME_GENIE,"Encoder / decoder"},{CMD_ENABLE_CHEATS,"Enable cheats"},{CMD_BOOT_GG,"Launch ROM through Game Genie"}};
        v[0].enabled=v[2].enabled=game&&!ggMenuActive();v[3].enabled=ggRomAvailable;break;
    default:break;
    }for(auto& item:v)if(clockCommandUnavailable(item.command)||kioskCommandUnavailable(item.command))item.enabled=false;return v;
}
namespace workspace_ui{
inline SDL_Rect pageAction(int w,int h,int i){auto b=body(w,h);int cw=(b.w-16)/2;return {b.x+(i%2)*(cw+16),b.y+110+(i/2)*62,cw,50};}
inline SDL_Rect actionReturn(int w,int h){auto b=body(w,h);return {b.x+b.w-140,b.y+b.h-38,140,34};}
}
void App::drawActionPage(int w,int h){
    if(screenMode==SCREEN_STUDIO){studioDraw(w,h);return;}
    using namespace workspace_ui;auto b=body(w,h);auto& t=desktop::theme();
    fillUi(sdl,renderer,{0,0,w,h-STATUS_BAR_H},t.surface);
    const char* title=screenMode==SCREEN_CLOCK_ALIGNMENT?"Clock alignment":screenMode==SCREEN_SYSTEM?"System":screenMode==SCREEN_SPEED?"Speed":screenMode==SCREEN_CAPTURE?"Screenshot / Record":screenMode==SCREEN_AUDIO?"Audio":screenMode==SCREEN_TAPE?"Data Recorder":screenMode==SCREEN_TAS?"TAS":screenMode==SCREEN_INPUT_SETUP?"Input Configuration":"Cheats";
    drawText(sdl,renderer,b.x,b.y,title,4,t.text.r,t.text.g,t.text.b);
    std::string status=romLoaded?romBase:"No ROM loaded";
    if(screenMode==SCREEN_SYSTEM&&kioskActive())status+=" | Demo Boy II / DMG (experimental)";
    else if(screenMode==SCREEN_SYSTEM){status+=" | "+std::string(consoleModel()==0?"NES-001":consoleModel()==1?"NES-101":"HVC-001")+" I/O";if(virtualSwapActive())status+=" | Virtual replacement: cold reload required for states / TAS";else if(!romLoaded)status+=" (cold-load selection)";}
    if(screenMode==SCREEN_CLOCK_ALIGNMENT)status=std::string(ciphernes_ntsc_clock_alignment_name(clockAlignment()))+(clockActive()?" | active experimental NTSC":" | next cold boot");
    if(screenMode==SCREEN_SPEED)status="Speed: "+std::to_string(speedPercent)+"%";
    if(screenMode==SCREEN_AUDIO)status="Volume: "+std::to_string(isNsf()?nsfVolume:volumeNow())+"%";
    if(screenMode==SCREEN_CAPTURE)status=avi.isOpen()?"AVI recording active":"Capture images or record video";
    if(screenMode==SCREEN_TAPE)status=hasBasic()?"Cassette position: "+std::to_string(ciphernes_tape_position(core))+" / "+std::to_string(ciphernes_tape_length(core)):"Connect Family BASIC keyboard in Input Configuration.";
    if(screenMode==SCREEN_TAS)status=tasMode==TAS_IDLE?"Idle":tasMode==TAS_PLAYBACK?"Playing input recording":"Recording inputs / countdown";
    drawText(sdl,renderer,b.x,b.y+56,clipped(status,b.w),2,t.secondary.r,t.secondary.g,t.secondary.b);
    auto actions=pageActions();for(int i=0;i<int(actions.size());++i){
        auto a=actions[i];auto r=pageAction(w,h,i);bool checked=menuChecked(a.command);
        bool selected=pageActionFocus==i||pointInRect(mouseX,mouseY,r);fillUi(sdl,renderer,r,!a.enabled?t.field:checked?t.selected:selected?t.hover:t.panel);borderUi(sdl,renderer,r,selected&&a.enabled?t.accent:t.border);
        auto c=a.enabled?t.text:t.disabled;drawText(sdl,renderer,r.x+14,r.y+17,clipped(a.text,r.w-48),2,c.r,c.g,c.b);
        if(checked)drawText(sdl,renderer,r.x+r.w-32,r.y+17,"[X]",1,t.accent.r,t.accent.g,t.accent.b);
    }
    if(screenMode==SCREEN_SYSTEM&&romLoaded&&!isNsf()&&!virtualSwapActive()&&b.h>=475){
        const auto msg=std::string("Virtual replacement: ")+ciphernes_virtual_swap_status_text(ciphernes_virtual_swap_status(core));
        drawText(sdl,renderer,b.x,b.y+420,clipped(msg,b.w,1),1,t.secondary.r,t.secondary.g,t.secondary.b);
    }
    if(screenMode==SCREEN_CLOCK_ALIGNMENT){
        drawText(sdl,renderer,b.x,b.y+302,clipped("Experimental: strict NTSC NROM/CNROM; NES-001 standard or absent pads.",b.w,1),1,t.secondary.r,t.secondary.g,t.secondary.b);
        drawText(sdl,renderer,b.x,b.y+318,clipped("Cold selection only. States, rewind, movies, cheats, resets and recording require Legacy.",b.w,1),1,t.secondary.r,t.secondary.g,t.secondary.b);
        if(ciphernes_ntsc_clock_fault(core))drawText(sdl,renderer,b.x,b.y+334,"Clock forecast stopped. Close ROM and cold reload.",1,t.secondary.r,t.secondary.g,t.secondary.b);
    }
    if(speedEdit&&screenMode==SCREEN_SPEED){auto r=SDL_Rect{b.x,b.y+300,b.w,48};fillUi(sdl,renderer,r,t.field);borderUi(sdl,renderer,r,t.accent);drawText(sdl,renderer,r.x+12,r.y+14,"Speed 10-400%: "+speedEntry+"  (Enter / Esc)",2,t.text.r,t.text.g,t.text.b);}
    drawButton(sdl,renderer,actionReturn(w,h),"Return",false);
}
bool App::actionPageClick(int x,int y,int w,int h){
    if(screenMode==SCREEN_STUDIO){studioClick(x,y,w,h);return true;}
    using namespace workspace_ui;auto a=pageActions();if(pointInRect(x,y,actionReturn(w,h))){speedEdit=false;returnPage();return true;}
    for(int i=0;i<int(a.size());++i)if(pointInRect(x,y,pageAction(w,h,i))){speedEdit=false;pageActionFocus=i;if(a[i].enabled){dispatchCommand(a[i].command);if(a[i].command==CMD_BASIC_KEYS||a[i].command==CMD_BASIC_REMAP||a[i].command==CMD_TAPE_PANEL||a[i].command==CMD_TAPE_PLAY||a[i].command==CMD_TAPE_RECORD||a[i].command==CMD_RECORD||(a[i].command==CMD_TAS_VIEW_RECORDED_INPUTS&&tasMode==TAS_PLAYBACK))returnToGame();}return true;}return true;
}
bool App::actionPageKey(const SDL_KeyboardEvent& ev){
    auto k=ev.keysym.scancode;
    if(speedEdit&&screenMode==SCREEN_SPEED){
        if(k==SDL_SCANCODE_ESCAPE){speedEdit=false;return true;}
        if(k==SDL_SCANCODE_BACKSPACE&&!speedEntry.empty())speedEntry.pop_back();
        else if(speedEntry.size()<3&&k>=SDL_SCANCODE_1&&k<=SDL_SCANCODE_9)speedEntry+=char('1'+k-SDL_SCANCODE_1);
        else if(speedEntry.size()<3&&k==SDL_SCANCODE_0)speedEntry+='0';
        else if(k==SDL_SCANCODE_RETURN){int n=std::atoi(speedEntry.c_str());if(n>=10&&n<=400){speedPercent=n;speedEdit=false;nextFrameAt=nowSeconds();resetAudioQueue(false);updateTitle();}else toast("Value outside supported range");}return true;
    }
    auto a=pageActions();if(k==SDL_SCANCODE_ESCAPE){returnPage();return true;}
    if(!a.empty()&&(k==SDL_SCANCODE_TAB||k==SDL_SCANCODE_LEFT||k==SDL_SCANCODE_RIGHT||k==SDL_SCANCODE_UP||k==SDL_SCANCODE_DOWN)){int d=k==SDL_SCANCODE_LEFT?-1:k==SDL_SCANCODE_UP?-2:k==SDL_SCANCODE_DOWN?2:1;pageActionFocus=(pageActionFocus+d+int(a.size()))%int(a.size());}
    if(k==SDL_SCANCODE_RETURN&&pageActionFocus>=0&&pageActionFocus<int(a.size())&&a[pageActionFocus].enabled){int w=0,h=0;uiDimensions(w,h);auto r=workspace_ui::pageAction(w,h,pageActionFocus);actionPageClick(r.x+1,r.y+1,w,h);}return true;
}
int App::selectedPortKind(int p)const{
    if(!portConnected[p]&&disconnectedChoice[p]>=0)return disconnectedChoice[p];
    return extChoice[p]?100+extChoice[p]:portMat[p]?1+portMat[p]:portZapper[p]?1:0;
}
void App::setPortKind(int p,int kind){
    if(clockSelected()&&(kind!=0||clockActive())){toast("Clock alignment requires cold standard/absent pads; select Legacy for accessories");return;}
    if(fourScore()||(consoleModel()==2&&kind!=0&&kind!=4&&kind!=5)){toast("Device incompatible with current controller hardware");return;}
    if(isNsf()||hasArcade()||ggMenuActive()||tasMode!=TAS_IDLE){toast("Port change unavailable during this session");return;}
    if(kind>=100){chooseExtended(p,kind-100);}
    else if(kind>=2){const int old=extChoice[p],options=extOptions[p];if(old)chooseExtended(p,0);selectMat(p,kind-1);if(old&&portMat[p]!=kind-1){chooseExtended(p,old);extOptions[p]=options;syncExtendedOptions(p);}}
    else selectPortDevice(p,kind==1);
    if(portConnected[p])disconnectedChoice[p]=-1;saveInputBindings();
}
void App::cyclePortKind(int p,int d){
    if(!portConnected[p]){toast("Reconnect port before choosing device");return;}
    std::vector<int> choices={0,1,2,3};if(p==1){choices.push_back(4);choices.push_back(5);}
    for(int k:extChoices(p))if(k)choices.push_back(100+k);
    auto at=std::find(choices.begin(),choices.end(),selectedPortKind(p));
    size_t i=at==choices.end()?0:size_t(at-choices.begin());setPortKind(p,choices[(i+choices.size()+d)%choices.size()]);
}
void App::togglePortDisconnect(int p){
    if(clockActive()){toast("Close ROM before changing clock-profile pad topology");return;}
    if(isNsf()||hasArcade()||ggMenuActive()||tasMode!=TAS_IDLE){toast("Port change unavailable during this session");return;}
    if(fourScore()||consoleModel()==2){toast("Hardwired or adapter controller cannot be disconnected");return;}
    if(portConnected[p]){disconnectedChoice[p]=selectedPortKind(p);disconnectedOptions[p]=extOptions[p];dispatchCommand(CMD_PORT1_NONE+p);saveInputBindings();}
    else{int k=disconnectedChoice[p]<0?0:disconnectedChoice[p];int option=disconnectedOptions[p];setPortKind(p,k);if(extChoice[p]){extOptions[p]=option;syncExtendedOptions(p);saveInputBindings();}}
}
