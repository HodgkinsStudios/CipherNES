// Shared geometry and command definitions for preferences and shortcut views.
static SDL_Rect preferencesArea(int w,int h){int width=std::min(920,w-48);return {(w-width)/2,56,width,h-STATUS_BAR_H-80};}
static SDL_Rect preferencesNav(int w,int h,int i){auto a=preferencesArea(w,h);return {a.x+12,a.y+54+i*40,150,36};}
static SDL_Rect preferencesRow(int w,int h,int i){auto a=preferencesArea(w,h);return {a.x+186,a.y+84+i*36,a.w-204,32};}
static SDL_Rect desktopReturn(int w,int h){auto a=preferencesArea(w,h);return {a.x+a.w-150,a.y+a.h-46,136,34};}
std::vector<MenuItemDef> App::preferenceItems() const{
    std::vector<MenuItemDef> v;
    switch(preferencesTab){
    case 0: v={{CMD_UI_SYSTEM,"System appearance"},{CMD_UI_LIGHT,"Light appearance"},{CMD_UI_DARK,"Dark appearance"},{CMD_UI_STATUS,"Show status bar"}};break;
    case 1: v={{CMD_WINDOWED,"Windowed"},{CMD_FULLSCREEN,"Fullscreen"},{CMD_FULLSCREEN_STRETCHED,"Fullscreen (stretched)"},{CMD_UI_RGB,"RGB video (default)"},{CMD_UI_COMPOSITE,"Composite video (experimental)"}};for(auto& i:v)if(i.command>=CMD_UI_RGB)i.enabled=!romLoaded;break;
    case 2: v={{CMD_MUTE,"Mute"}};{auto apu=submenuItemsFor(5);v.insert(v.end(),apu.begin(),apu.end());}if(isNsf())for(auto& i:v)i.enabled=false;break;
    case 3: v={{CMD_CONFIG_CONTROLLER_INPUT,"Configure bindings..."},{CMD_UI_PORT1,"Port 1"},{CMD_UI_PORT2,"Port 2"}};{auto devices=submenuItemsFor(preferencesPort?3:2);v.insert(v.end(),devices.begin(),devices.end());}if(isNsf())v[0].enabled=false;break;
    case 4: v={{CMD_UI_NTSC,"NTSC (default)"},{CMD_UI_PAL,"PAL (experimental)"},{CMD_UI_DENDY,"Dendy (experimental)"},{CMD_UI_MMC3_AUTO,"MMC3 IRQ profile: automatic"},{CMD_UI_MMC3_NEC,"MMC3 IRQ profile: NEC"},{CMD_UI_MMC3_SHARP,"MMC3 IRQ profile: Sharp"}};for(auto& i:v)i.enabled=!romLoaded;{auto speed=submenuItemsFor(8);v.insert(v.end(),speed.begin(),speed.end());}break;
    case 5: v={{CMD_RECORD_WITH_TOAST,"Include recording notification"},{CMD_RECORD_WITH_TIMER,"Include recording timer"},{CMD_CUSTOM_AVI,"Choose output folder..."},{CMD_DEFAULT_AVI,"Restore default output folder"}};if(isNsf())for(auto& i:v)i.enabled=false;break;
    case 6: v={{CMD_FDS_BIOS,"Import FDS BIOS..."},{CMD_IMPORT_GG,"Import Game Genie ROM..."},{CMD_BOOT_GG,"Boot through Game Genie"}};v[0].enabled=!isNsf();v[2].enabled=ggRomAvailable;break;
    }return v;
}
void App::drawDesktopScreen(int w,int h){
    const auto& t=desktop::theme();auto a=preferencesArea(w,h);
    if(romLoaded){sdl.SetRenderDrawColor(renderer,0,0,0,150);SDL_Rect shade{0,MENU_BAR_H,w,h-MENU_BAR_H-STATUS_BAR_H};sdl.RenderFillRect(renderer,&shade);}else fillUi(sdl,renderer,{0,MENU_BAR_H,w,h-MENU_BAR_H-STATUS_BAR_H},t.surface);
    fillUi(sdl,renderer,a,t.panel);borderUi(sdl,renderer,a,t.border);
    if(screenMode==SCREEN_SHORTCUTS){
        drawText(sdl,renderer,a.x+18,a.y+18,"Keyboard shortcuts",3,232,239,245);
        const char* keys[]={"Ctrl+O","Ctrl+F1","Space","F2 / Shift+F2","Esc / F11","F5 / F8","F6","F9","F10 / F12","R / T"};
        const char* actions[]={"Open ROM","Keyboard menu navigation","Pause / resume","Soft / hard reset","Display mode / fullscreen","Save / load state","Next save slot","Screenshot","Start / stop recording","Hold to rewind / fast-forward"};
        for(int i=0;i<10;++i){SDL_Rect r{a.x+18,a.y+60+i*38,a.w-36,34};if(i%2==0)fillUi(sdl,renderer,r,t.field);drawText(sdl,renderer,r.x+12,r.y+9,keys[i],2,232,239,245);drawText(sdl,renderer,r.x+205,r.y+9,actions[i],2,184,210,232);}
    }else{
        const char* tabs[]={"General","Video","Audio","Input","Emulation","Recording","Advanced"};
        const char* descriptions[]={"Appearance and application chrome. Changes save automatically.","Display modes are immediate; video decoder changes require no loaded ROM.","Game audio controls. Music player has its own settings.","Choose a port and peripheral, or configure the bindings.","Region and IRQ profile are session-only, selected before loading a ROM.","AVI capture settings. Audio exports are in the music player.","Import user-supplied firmware; no firmware is bundled."};
        drawText(sdl,renderer,a.x+16,a.y+16,"Preferences",3,232,239,245);
        SDL_Rect rail{a.x+8,a.y+50,160,a.h-64};fillUi(sdl,renderer,rail,t.surface);
        for(int i=0;i<7;++i){auto r=preferencesNav(w,h,i);if(i==preferencesTab||pointInRect(mouseX,mouseY,r))fillUi(sdl,renderer,r,i==preferencesTab?t.selected:t.hover);drawText(sdl,renderer,r.x+12,r.y+10,tabs[i],2,232,239,245);}
        drawText(sdl,renderer,a.x+186,a.y+16,tabs[preferencesTab],3,232,239,245);
        drawText(sdl,renderer,a.x+186,a.y+49,descriptions[preferencesTab],2,184,210,232);
        auto items=preferenceItems();for(size_t i=0;i<items.size();++i){auto r=preferencesRow(w,h,int(i));const auto& item=items[i];if(item.enabled&&(pointInRect(mouseX,mouseY,r)||preferenceFocus==int(i)))fillUi(sdl,renderer,r,preferenceFocus==int(i)?t.selected:t.hover);else if(i%2==0)fillUi(sdl,renderer,r,t.field);
            const bool checked=itemChecked(item);drawText(sdl,renderer,r.x+10,r.y+8,item.text,2,item.enabled?232:118,item.enabled?239:128,item.enabled?245:138);
            const bool action=item.command==CMD_CONFIG_CONTROLLER_INPUT||item.command==CMD_FDS_BIOS||item.command==CMD_IMPORT_GG||item.command==CMD_CUSTOM_AVI;
            const bool radio=(item.command>=CMD_UI_SYSTEM&&item.command<=CMD_UI_MMC3_SHARP)||item.command==CMD_UI_PORT1||item.command==CMD_UI_PORT2||preferencesTab==3||preferencesTab==4||item.command==CMD_WINDOWED||item.command==CMD_FULLSCREEN||item.command==CMD_FULLSCREEN_STRETCHED;
            if(action){drawText(sdl,renderer,r.x+r.w-25,r.y+8,">",2,item.enabled?232:118,item.enabled?239:128,item.enabled?245:138);}
            else if(radio){const int cx=r.x+r.w-21,cy=r.y+16;auto c=item.enabled?t.secondary:t.disabled;sdl.SetRenderDrawColor(renderer,c.r,c.g,c.b,255);for(int y=-8;y<=8;++y){int x=int(std::sqrt(64-y*y));sdl.RenderDrawLine(renderer,cx-x,cy+y,cx-x,cy+y);sdl.RenderDrawLine(renderer,cx+x,cy+y,cx+x,cy+y);}if(checked){c=t.accent;sdl.SetRenderDrawColor(renderer,c.r,c.g,c.b,255);for(int y=-4;y<=4;++y){int x=int(std::sqrt(16-y*y));sdl.RenderDrawLine(renderer,cx-x,cy+y,cx+x,cy+y);}}}
            else {SDL_Rect tick{r.x+r.w-30,r.y+7,18,18};borderUi(sdl,renderer,tick,item.enabled?t.border:t.disabled);if(checked){fillUi(sdl,renderer,tick,item.enabled?t.accent:t.disabled);sdl.SetRenderDrawColor(renderer,255,255,255,255);sdl.RenderDrawLine(renderer,tick.x+4,tick.y+9,tick.x+8,tick.y+13);sdl.RenderDrawLine(renderer,tick.x+8,tick.y+13,tick.x+14,tick.y+4);}}
        }
    }
    auto r=desktopReturn(w,h);drawButton(sdl,renderer,r,"Close",pointInRect(mouseX,mouseY,r));
}
void App::desktopScreenClick(int x,int y,int w,int h){
    if(pointInRect(x,y,desktopReturn(w,h))){screenMode=SCREEN_GAME;return;}
    if(screenMode!=SCREEN_PREFERENCES)return;
    for(int i=0;i<7;++i)if(pointInRect(x,y,preferencesNav(w,h,i))){preferencesTab=i;preferenceFocus=-1;return;}
    auto items=preferenceItems();for(size_t i=0;i<items.size();++i)if(pointInRect(x,y,preferencesRow(w,h,int(i)))){if(items[i].enabled){preferenceFocus=int(i);dispatchCommand(items[i].command);}return;}
}
