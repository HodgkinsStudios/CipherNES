// Direct destinations: no command drawer or separate legacy menu.
namespace sidebar_ui {
// Existing destination IDs remain stable, with the new workspace visually
// grouped beside the libraries. Scroll positions and keyboard focus are visual.
inline int destAt(int v){return v==3?18:v>3?v-1:v;}
inline int visualOf(int d){return d==18?3:d>=3?d+1:d;}
inline SDL_Rect visualNav(int v){return {12,76+v*28,SIDEBAR_W-24,27};}
inline SDL_Rect nav(int d){return visualNav(visualOf(d));}
inline SDL_Rect menuButton(int w){return {w-182,8,82,32};}
inline SDL_Rect homeButton(int w){return {w-92,8,84,32};}
inline int visibleRows(int h){return std::max(1,(h-108)/28);}
inline SDL_Rect row(int w,int h,int n){return {SIDEBAR_W+8,94+n*32,std::min(400,w-SIDEBAR_W-20),29};}
struct Destination{const char* label;int view,command;};
inline constexpr Destination destinations[]={
    {"Home",SCREEN_HOME,CMD_HOME},{"Game Library",SCREEN_LIBRARY,CMD_LIBRARY},{"NSF Library",SCREEN_NSF_LIBRARY,CMD_NSF_LIBRARY},
    {"NSF Player",SCREEN_GAME,CMD_NSF_PLAYER},{"System",SCREEN_SYSTEM,0},{"Speed",SCREEN_SPEED,0},
    {"Save States",SCREEN_SAVE_MANAGER,CMD_SAVE_MANAGER},{"Screenshot / Record",SCREEN_CAPTURE,0},{"Audio",SCREEN_AUDIO,0},
    {"Input Configuration",SCREEN_CONTROLLER,CMD_CONFIG_CONTROLLER_INPUT},{"Cheats",SCREEN_CHEATS,CMD_CONFIG_CHEATS},{"Data Recorder",SCREEN_TAPE,0},{"TAS",SCREEN_TAS,0},
    {"Arcade",SCREEN_ARCADE,CMD_ARCADE_SETTINGS},{"Performance",SCREEN_PERFORMANCE,CMD_PERFORMANCE},{"Input Test",SCREEN_INPUT_DIAGNOSTICS,CMD_INPUT_DIAGNOSTICS},
    {"Preferences",SCREEN_PREFERENCES,CMD_PREFERENCES},{"About",SCREEN_INFO,CMD_INFO},{"Demo Boy II",SCREEN_DEMOBOY,CMD_DEMOBOY_WORKSPACE}
};
inline constexpr int count=sizeof(destinations)/sizeof(destinations[0]);
}
std::vector<MenuItemDef> App::sidebarActions()const{
    // Retained as a command inventory for regression checks, never rendered.
    std::vector<MenuItemDef> result;
    if(sidebarGroup<0||sidebarGroup>=int(menus.size()))return result;
    for(const auto& a:menus[sidebarGroup].items){if(a.separator)continue;if(a.submenu){auto v=submenuItemsFor(a.submenu);result.insert(result.end(),v.begin(),v.end());}else result.push_back(a);}
    return result;
}
void App::openSidebar(){
    activeMenu=0;navFocus=-1;uiDirty=true;
    mouseCapture(false);releaseExtendedPiano();zapperHeld=zapperClick=false;extMotionX=extMotionY=extMousePulse=0;
    nsfTimingEdit=nsfTimingDrag=0;nsfVolumeDragging=false;resetAudioQueue(false);
}
void App::closeSidebar(){
    activeMenu=-1;sidebarGroup=sidebarActionFocus=navFocus=-1;uiDirty=true;
    if(screenMode==SCREEN_GAME){captureUiInput();resetAudioQueue(!paused);nextFrameAt=nowSeconds();}
}
void App::sidebarSelect(int i){
    using namespace sidebar_ui;if(i<0||i>=count)return;
    const auto& d=destinations[i];
    if(i==18){refreshDemoFirmware();if(!demoFirmwareInstalled()&&!kioskActive()){toast(demoBoyUnavailableReason());return;}}
    if((i==3&&!isNsf())||(i==4&&isNsf())||((i==5||i==6)&&(!romLoaded||isNsf()))||(i==6&&(ggMenuActive()||virtualSwapActive()))||(i==13&&!hasArcade()))return;
    if(kioskActive()&&(i==6||i==10||i==11||i==12)){toast("Unavailable in a paired Demo Boy II session");return;}
    if(clockCommandUnavailable(d.command)){toast(romLoaded?"Close ROM and select Legacy for this action":"Select Legacy in System for this action");return;}
    closeSidebar();pageActionFocus=-1;speedEdit=false;
    if(d.command)dispatchCommand(d.command);else openPage(d.view);
}
bool App::sidebarClick(int x,int y,int w,int h){
    using namespace sidebar_ui;
    if(fullscreen&&screenMode==SCREEN_GAME&&fullscreenControlsVisible(w)){
        if(pointInRect(x,y,menuButton(w))){if(activeMenu>=0)closeSidebar();else openSidebar();return true;}
        if(pointInRect(x,y,homeButton(w))){closeSidebar();navigateWorkspace(SCREEN_HOME);return true;}
    }
    if(sidebarVisible()&&x>=0&&x<SIDEBAR_W){
        int per=visibleRows(h);sidebarScroll=std::clamp(sidebarScroll,0,std::max(0,count-per));
        for(int i=0;i<per&&i+sidebarScroll<count;++i)if(pointInRect(x,y,visualNav(i))){sidebarSelect(destAt(i+sidebarScroll));return true;}
        if(y>=h-32&&count>per){sidebarScroll=std::clamp(sidebarScroll+(x<SIDEBAR_W/2?-per:per),0,std::max(0,count-per));uiDirty=true;}
        return true;
    }
    if(activeMenu>=0){closeSidebar();return true;}return false;
}
bool App::sidebarKey(const SDL_KeyboardEvent& ev){
    using namespace sidebar_ui;auto k=ev.keysym.scancode;bool ctrl=ev.keysym.mod&KMOD_CTRL;
    if(ctrl&&k==SDL_SCANCODE_H){closeSidebar();navigateWorkspace(SCREEN_HOME);return true;}
    if(ctrl&&(k==SDL_SCANCODE_F1||k==SDL_SCANCODE_TAB)){if(activeMenu>=0)closeSidebar();else{openSidebar();navFocus=0;}return true;}
    if(activeMenu<0)return false;
    if(k==SDL_SCANCODE_ESCAPE){closeSidebar();return true;}
    if(k==SDL_SCANCODE_UP||k==SDL_SCANCODE_DOWN||k==SDL_SCANCODE_TAB||k==SDL_SCANCODE_LEFT||k==SDL_SCANCODE_RIGHT){
        navFocus=(navFocus+(k==SDL_SCANCODE_UP||k==SDL_SCANCODE_LEFT?-1:1)+count)%count;int w=0,h=0;uiDimensions(w,h);sidebarScroll=std::clamp(sidebarScroll,std::max(0,navFocus-visibleRows(h)+1),navFocus);
    }else if(k==SDL_SCANCODE_RETURN)sidebarSelect(destAt(navFocus));
    uiDirty=true;return true;
}
void App::drawSidebar(int w,int h,bool controls){
    using namespace sidebar_ui;const auto& t=desktop::theme();
    auto label=[&](int x,int y,const std::string& v,desktop::Color c,int size=2){drawText(sdl,renderer,x,y,v,size,c.r,c.g,c.b);};
    if(sidebarVisible()){
        fillUi(sdl,renderer,{0,0,SIDEBAR_W,h},t.panel);fillUi(sdl,renderer,{SIDEBAR_W-1,0,1,h},t.border);
        if(logoTexture){SDL_Rect r{14,13,46,46};sdl.RenderCopy(renderer,logoTexture,nullptr,&r);}
        label(69,19,"CipherNES",t.text);label(69,41,kioskActive()?"Demo Boy II / DMG":"NES / Famicom",t.secondary,1);
        int per=visibleRows(h);sidebarScroll=std::clamp(sidebarScroll,0,std::max(0,count-per));
        for(int n=0;n<per&&n+sidebarScroll<count;++n){
            int visual=n+sidebarScroll,i=destAt(visual);auto r=visualNav(n);auto& d=destinations[i];
            bool enabled=!((i==3&&!isNsf())||(i==4&&isNsf())||((i==5||i==6)&&(!romLoaded||isNsf()))||(i==6&&(ggMenuActive()||virtualSwapActive()))||(i==13&&!hasArcade()));
            enabled=enabled&&(i!=18||demoFirmwareInstalled()||kioskActive())&&!clockCommandUnavailable(d.command)&&!(kioskActive()&&(i==6||i==10||i==11||i==12));
            bool selected=screenMode==d.view&&(i!=3||isNsf());selected|=i==4&&screenMode==SCREEN_CLOCK_ALIGNMENT;selected|=i==1&&screenMode==SCREEN_LIBRARY_DETAIL;selected|=i==18&&(demoWorkspaceView()||(screenMode==SCREEN_GAME&&kioskActive()));selected|=i==9&&(screenMode==SCREEN_INPUT_SETUP);selected|=i==10&&(screenMode==SCREEN_CHEATS||screenMode==SCREEN_GAME_GENIE);
            if(selected||pointInRect(mouseX,mouseY,r))fillUi(sdl,renderer,r,selected?t.selected:t.hover);
            if(selected)fillUi(sdl,renderer,{r.x,r.y,3,r.h},t.accent);
            if(navFocus==visual&&activeMenu>=0)borderUi(sdl,renderer,r,t.accent);
            label(r.x+10,r.y+6,d.label,enabled?t.text:t.disabled,2);
            if(i==18&&!enabled)label(r.x+r.w-47,r.y+8,"Import",t.disabled,1);
        }
        if(count>per){label(19,h-25,"< Previous",t.secondary,1);label(125,h-25,"Next >",t.secondary,1);}
        else label(19,h-25,romLoaded?(paused||screenMode!=SCREEN_GAME||activeMenu>=0?"Session suspended":"Session running"):"No ROM loaded",t.secondary,1);
    }
    if(controls&&fullscreen&&screenMode==SCREEN_GAME&&fullscreenControlsVisible(w)){
        for(auto r:{menuButton(w),homeButton(w)}){fillUi(sdl,renderer,r,t.panel);borderUi(sdl,renderer,r,t.border);}
        label(w-170,15,activeMenu>=0?"Resume":"Menu",t.text);label(w-80,15,"Home",t.text);
    }
}
