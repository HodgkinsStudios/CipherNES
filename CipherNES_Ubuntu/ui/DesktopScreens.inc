// Shared geometry and command definitions for preferences and shortcut views.
static SDL_Rect preferencesArea(int w,int h){int width=std::min(920,w-48);return {(w-width)/2,56,width,h-STATUS_BAR_H-80};}
static SDL_Rect preferencesNav(int w,int h,int i){auto a=preferencesArea(w,h);const int order[]={0,8,10,14,1,13,2,3,4,7,5,9,6,11,12};int pos=int(std::find(std::begin(order),std::end(order),i)-std::begin(order));const int step=std::clamp((a.h-60)/15,22,29);return {a.x+12,a.y+54+pos*step,150,step-2};}
static SDL_Rect preferencesRow(int w,int h,int i){auto a=preferencesArea(w,h);return {a.x+186,a.y+84+i*30,a.w-204,27};}
static SDL_Rect desktopReturn(int w,int h){auto a=preferencesArea(w,h);return {a.x+a.w-150,a.y+a.h-46,136,34};}
// The sidebar About and Preferences > About render exactly the same identity
// card. Their containing rectangles differ; the card scales to that space.
static SDL_Rect preferencesAboutBounds(int w,int h){
    const auto row=preferencesRow(w,h,0),back=desktopReturn(w,h);
    return {row.x,row.y-12,row.w,back.y-row.y-4};
}
static SDL_Rect infoAboutBounds(int w,int h){
    return {20,MENU_BAR_H+62,w-40,h-MENU_BAR_H-STATUS_BAR_H-130};
}
struct AboutCardLayout {
    SDL_Rect card,logo;
    int textX,textY,titleScale,detailScale,titleStep,rowStep;
};
static const char* const aboutLines[]={"HodgkinsStudios","NES / Famicom",ABOUT_VERSION,"Ubuntu / Linux - MIT"};
static AboutCardLayout aboutCardLayout(SDL_Rect bounds,bool compact=false){
    compact=compact||bounds.w<650||bounds.h<340;
    const int w=std::min(bounds.w,compact?620:820),h=std::min(bounds.h,compact?236:344);
    const SDL_Rect card={bounds.x+(bounds.w-w)/2,bounds.y+(bounds.h-h)/2,w,h};
    const int pad=compact?16:28,gap=compact?16:34;
    const int titleScale=w<350?2:compact?3:4,detailScale=w<350?1:compact?2:3;
    const int titleStep=compact?40:56,rowStep=compact?30:42;
    int copyWidth=textWidth("CipherNES",titleScale)+4;
    for(auto line:aboutLines)copyWidth=std::max(copyWidth,textWidth(line,detailScale)+4);
    const int logoSize=std::max(0,std::min({compact?156:256,h-2*pad,w-2*pad-gap-copyWidth}));
    const int groupWidth=logoSize+gap+copyWidth;
    const int x=card.x+(w-groupWidth)/2;
    const int copyHeight=titleStep+3*rowStep+desktop::fontSize(detailScale)+6;
    return {card,{x,card.y+(h-logoSize)/2,logoSize,logoSize},
            x+logoSize+gap,card.y+(h-copyHeight)/2,titleScale,detailScale,titleStep,rowStep};
}
static bool aboutLayoutFits(const AboutCardLayout& l,SDL_Rect bounds){
    auto contains=[](SDL_Rect a,SDL_Rect b){return b.w>0&&b.h>0&&b.x>=a.x&&b.y>=a.y&&b.x+b.w<=a.x+a.w&&b.y+b.h<=a.y+a.h;};
    if(!contains(bounds,l.card)||!contains(l.card,l.logo))return false;
    if(!contains(l.card,{l.textX,l.textY-3,textWidth("CipherNES",l.titleScale)+4,desktop::fontSize(l.titleScale)+6}))return false;
    for(int i=0;i<4;++i)if(!contains(l.card,{l.textX,l.textY+l.titleStep+i*l.rowStep-3,textWidth(aboutLines[i],l.detailScale)+4,desktop::fontSize(l.detailScale)+6}))return false;
    return l.logo.x+l.logo.w<l.textX;
}
void App::drawAboutCard(SDL_Rect available,bool compact){
    const auto l=aboutCardLayout(available,compact);
    const auto& t=desktop::theme();
    fillUi(sdl,renderer,l.card,t.panel);borderUi(sdl,renderer,l.card,t.border);
    if(logoTexture&&l.logo.w>0)sdl.RenderCopy(renderer,logoTexture,nullptr,&l.logo);
    drawText(sdl,renderer,l.textX,l.textY,"CipherNES",l.titleScale,t.text.r,t.text.g,t.text.b);
    for(int i=0;i<4;++i){
        const auto c=i==0?t.text:i==2?t.accent:t.secondary;
        drawText(sdl,renderer,l.textX,l.textY+l.titleStep+i*l.rowStep,aboutLines[i],l.detailScale,c.r,c.g,c.b);
    }
}
void App::drawInfoScreen(int w,int h){
    const auto& t=desktop::theme();
    fillUi(sdl,renderer,{0,MENU_BAR_H,w,h-MENU_BAR_H-STATUS_BAR_H},t.surface);
    drawText(sdl,renderer,24,MENU_BAR_H+18,"About CipherNES",3,t.text.r,t.text.g,t.text.b);
    drawAboutCard(infoAboutBounds(w,h));
    const SDL_Rect r={20,h-STATUS_BAR_H-50,w-40,34};
    drawButton(sdl,renderer,r,"Return",pointInRect(mouseX,mouseY,r));
}
// Diagnostic reports still go to disk; they do not occupy the idle Artwork
// pane. Only transient import progress and conflict guidance are displayed.
std::vector<std::string> App::artworkPreferenceStatus()const{
    if(!artPackBusy)return {};
    const int conflicts=artPackConflicts.load();
    if(conflicts>0&&artPackChoice==0)return {std::to_string(conflicts)+" existing images","Choose Skip, Replace or Cancel."};
    return {"Artwork import progress: "+std::to_string(artPackProgress.load())+"%"};
}
static int compatibilityPageSize(int w,int h,int count){
    const int space=desktopReturn(w,h).y-preferencesRow(w,h,1).y-23;
    return std::max(1,std::min(count,space/(space>=33*count?33:21)));
}
static SDL_Rect compatibilityPager(int w,int h,bool next){
    auto r=preferencesRow(w,h,1);return {r.x+r.w-(next?48:106),r.y,44,18};
}
std::vector<MenuItemDef> App::preferenceItems() const{
    std::vector<MenuItemDef> v;const auto& library=viewLibrary();
    switch(preferencesTab){
    case 0: v={{CMD_UI_SYSTEM,"System appearance"},{CMD_UI_LIGHT,"Light appearance"},{CMD_UI_DARK,"Dark appearance"},{CMD_UI_STATUS,"Show status bar"},{CMD_UI_PERF_OVERLAY,"Performance overlay"},{CMD_PAUSE_FOCUS,"Pause on focus loss"},{CMD_HIGH_CONTRAST,"High contrast"}};v.push_back({CMD_UI_SCALE,"Desktop scale"});v.back().text+=" ("+std::to_string(uiScalePercent)+"%)";v.back().enabled=sdl.RenderSetScale!=nullptr;break;
    case 1: v={{CMD_WINDOWED,"Windowed"},{CMD_FULLSCREEN,"Fullscreen"},{CMD_FULLSCREEN_STRETCHED,"Fullscreen (stretched)"},{CMD_UI_RGB,"RGB video (default)"},{CMD_UI_COMPOSITE,"Composite video (experimental)"}};for(auto& i:v)if(i.command>=CMD_UI_RGB)i.enabled=!romLoaded;
        v.push_back({CMD_SPRITE_LIMIT_REMOVAL,"Remove sprite limit (RGB)"});
        v.back().enabled=spriteLimitOptionAvailable();
        if(!v.back().enabled)v.back().text+=requestedCompositeVideo?" - composite":" - unavailable";
        v.push_back({CMD_PIXEL_INTEGER,"Integer scaling"});v.push_back({CMD_ASPECT_CORRECT,"4:3 aspect correction"});v.push_back({CMD_FILTER_NEAREST,"Nearest neighbour"});v.push_back({CMD_FILTER_LINEAR,"Bilinear filtering"});v.push_back({CMD_UI_VSYNC,"VSync (restart required)"});v.push_back({CMD_WINDOW_SCALE,"Cycle window size"});v.back().enabled=!fullscreen;break;
    case 2: v={{CMD_MUTE,"Mute"}};{auto apu=submenuItemsFor(5);v.insert(v.end(),apu.begin(),apu.end());}v.push_back({CMD_AUDIO_ALL_ON,"Enable all APU channels"});v.push_back({CMD_AUDIO_ALL_OFF,"Disable all APU channels"});if(isNsf()){for(auto& i:v)i.enabled=true;v.push_back({CMD_NSF_VOLUME_DOWN,"Music volume -5%"});v.push_back({CMD_NSF_VOLUME_UP,"Music volume +5%"});}else {auto down=MenuItemDef{CMD_VOLUME_DOWN,"Master volume -5%"};auto up=MenuItemDef{CMD_VOLUME_UP,"Master volume +5%"};down.text+=" ("+std::to_string(volumeNow())+"%)";v.push_back(down);v.push_back(up);v.push_back({CMD_AUDIO_DEVICE,"Output device"});v.back().text="Output: "+(preferredAudio.empty()?std::string("System default"):preferredAudio.substr(0,38));v.back().enabled=!romLoaded;v.push_back({CMD_AUDIO_LATENCY,"Cycle latency preset"});v.back().text+=" ("+std::to_string(latencySamples)+" requested / "+std::to_string(actualLatencySamples)+" actual)";v.back().enabled=!romLoaded;}break;
    case 3: v={{CMD_CONFIG_CONTROLLER_INPUT,"Input Configuration"},{CMD_INPUT_DIAGNOSTICS,"Input Test"},{CMD_SHORTCUTS,"Keyboard shortcuts"},{CMD_INPUT_DEADZONE,"Stick deadzone"}};v[0].enabled=!isNsf();v.back().text+=" ("+std::to_string(inputDeadzone*100/32767)+"%)";break;
    case 4: v={{CMD_UI_NTSC,"NTSC (default)"},{CMD_UI_PAL,"PAL (experimental)"},{CMD_UI_DENDY,"Dendy (experimental)"},{CMD_UI_MMC3_AUTO,"MMC3 IRQ profile: automatic"},{CMD_UI_MMC3_NEC,"MMC3 IRQ profile: NEC"},{CMD_UI_MMC3_SHARP,"MMC3 IRQ profile: Sharp"}};for(auto& i:v)i.enabled=!romLoaded;{auto speed=submenuItemsFor(8);v.insert(v.end(),speed.begin(),speed.end());}break;
    case 5: v={{CMD_RECORD_WITH_TOAST,"Include recording notification"},{CMD_RECORD_WITH_TIMER,"Include recording timer"},{CMD_CUSTOM_AVI,"Choose output folder..."},{CMD_DEFAULT_AVI,"Restore default output folder"}};if(isNsf())for(auto& i:v)i.enabled=false;break;
    case 6: v={{CMD_UI_COMPATIBILITY,"Compatibility Mode"}};break;
    case 7: v={{CMD_SAVE_MANAGER,"Save state manager..."},{CMD_CUSTOM_AVI,"Recording output folder..."},{CMD_NSF_WAV_FOLDER,"Music export folder..."},{CMD_REWIND_MEMORY,"Cycle rewind memory"}};v[0].enabled=romLoaded&&!isNsf();v.back().text+=" ("+std::to_string(rewindMemory)+" MiB)";v.push_back({CMD_AUTO_RECOVERY,"Save recovery state on clean close"});break;
    case 8: case 10: case 14: v={{CMD_LIBRARY_ADD,"Add ROM folder..."},{CMD_LIBRARY_RESCAN,"Rescan folders"},{CMD_LIBRARY_CANCEL,"Cancel scan"},{CMD_LIBRARY_RECURSIVE,"Include subfolders"},{CMD_LIBRARY_SCAN_STARTUP,"Scan changed files at startup"},{CMD_LIBRARY_HISTORY,"Remember recently played"},{CMD_TRACK_PLAYTIME,"Track playtime"},{CMD_LIBRARY_CLEAR_HISTORY,confirmClearHistory?"Confirm clear recent history":"Clear recent history..."},{CMD_ARTWORK_ROTATION,(rotationSeconds?"Screenshot rotation: "+std::to_string(rotationSeconds)+" sec":std::string("Screenshot rotation: off")).c_str()}};v[0].enabled=v[1].enabled=v[3].enabled=!library.scanning();v[2].enabled=library.scanning();if(preferencesTab==10||preferencesTab==14){v[0].text=preferencesTab==10?"Add NSF folder...":"Add GB ROM folder...";v.pop_back();}else{const char* names[]={"Game Box","Cartridge","Title Screen","Screenshots"};v.push_back({CMD_LIBRARY_IMAGE,(std::string("Library Image: ")+names[libraryImage]).c_str()});}break;
    case 11: v={{CMD_ART_PACK,"Import image ZIP (must contain Map.xml)"}};v[0].enabled=!artPackBusy&&!artPackReady;if(artPackBusy){if(artPackConflicts>0&&artPackChoice==0){v.push_back({CMD_ART_PACK_SKIP,"Skip existing artwork"});v.push_back({CMD_ART_PACK_REPLACE,"Replace existing artwork"});}v.push_back({CMD_ART_PACK_CANCEL,"Cancel artwork import"});}break;
    case 13: v={{CMD_CUSTOM_PALETTE_TOGGLE,"Use custom RGB palette"},{CMD_CUSTOM_PALETTE_IMPORT,"Import palette (.pal)..."}};v[0].enabled=!customPaletteBytes.empty()&&!requestedCompositeVideo;break;
    case 12: break; // Read-only embedded About card.
    case 9: v={{CMD_FDS_BIOS,"Import FDS BIOS..."},{CMD_IMPORT_GG,"Import Game Genie ROM..."},{CMD_BOOT_GG,"Launch ROM through Game Genie"},{CMD_FIRMWARE_VERIFY,"Refresh firmware status"},{CMD_DEMOBOY_IMPORT,"Import Demo Boy II firmware..."}};v[0].enabled=!isNsf();v[2].enabled=ggRomAvailable;{const char* times[]={"1 min","3 min","5 min","7 min","12 min","Reserved","Unlimited","Reserved"};v.push_back({CMD_DEMOBOY_TIMER,"Kiosk timer"});v.back().text+=std::string(": ")+times[demoDip&7];v.back().enabled=demoFirmwareInstalled();}break;
    }return v;
}
void App::drawDesktopScreen(int w,int h){
    auto& library=viewLibrary();
    const auto& t=desktop::theme();auto a=preferencesArea(w,h);
    fillUi(sdl,renderer,{0,MENU_BAR_H,w,h-MENU_BAR_H-STATUS_BAR_H},t.surface);
    fillUi(sdl,renderer,a,t.panel);borderUi(sdl,renderer,a,t.border);
    if(screenMode==SCREEN_SHORTCUTS){
        drawText(sdl,renderer,a.x+18,a.y+18,"Keyboard shortcuts",3,232,239,245);
        const char* keys[]={"Ctrl+O","Ctrl+F1 / Ctrl+H","Space","F2 / Shift+F2","Esc / F11","F5 / F8","F6","F9","F10 / F12","R / T",nullptr};
        const char* actions[]={"Open ROM","Open sidebar / suspend to Home","Pause / resume","Soft / hard reset","Display mode / fullscreen","Save / load state","Next save slot","Screenshot","Start / stop recording","Hold to rewind / fast-forward","Take over TAS (3-second countdown)"};
        for(size_t i=0;i<sizeof(keys)/sizeof(keys[0]);++i){SDL_Rect r{a.x+18,a.y+60+int(i)*38,a.w-36,34};if(i%2==0)fillUi(sdl,renderer,r,t.field);drawText(sdl,renderer,r.x+12,r.y+9,keys[i]?keys[i]:scancodeName(specialKeys[0][TAS_TAKEOVER_SPECIAL]),2,232,239,245);drawText(sdl,renderer,r.x+205,r.y+9,actions[i],2,184,210,232);}
    }else{
        const char* tabs[]={"General","Video","Audio","Input","Emulation","Recording","Compatibility","Save Data","NES Library","Firmware","NSF Library","Artwork","About","Palette","GB Library"};
        const char* descriptions[]={"Appearance and application chrome. Changes save automatically.","Display modes are immediate; video decoder changes require no loaded ROM.","Game audio controls. Music player has its own settings.","Choose a port and peripheral, or configure the bindings.","Region and IRQ profile are session-only, selected before loading a ROM.","AVI capture settings. Audio exports are in the music player.","Optional exact-image workarounds.","Manage save data and output paths.","Manage local ROM folders and history.","Installed firmware and import controls.","Manage local music folders and history.","Import local artwork packs.",""};
        drawText(sdl,renderer,a.x+16,a.y+16,"Preferences",3,232,239,245);
        SDL_Rect rail{a.x+8,a.y+50,160,a.h-64};fillUi(sdl,renderer,rail,t.surface);
        for(int i=0;i<15;++i){auto r=preferencesNav(w,h,i);if(i==preferencesTab||pointInRect(mouseX,mouseY,r))fillUi(sdl,renderer,r,i==preferencesTab?t.selected:t.hover);drawText(sdl,renderer,r.x+12,r.y+10,tabs[i],2,232,239,245);}
        drawText(sdl,renderer,a.x+186,a.y+16,tabs[preferencesTab],3,232,239,245);
        if(preferencesTab!=12)drawText(sdl,renderer,a.x+186,a.y+49,(profileActive&&(preferencesTab==1||preferencesTab==2))?"Presentation profile active for this exact image.":(preferencesTab==14?"Manage local Game Boy ROM folders.":preferencesTab==13?"Customize RGB colors without changing emulation.":descriptions[preferencesTab]),2,184,210,232);
        auto items=preferenceItems();for(size_t i=0;i<items.size();++i){if(kioskCommandUnavailable(items[i].command))items[i].enabled=false;auto r=preferencesRow(w,h,int(i));const auto& item=items[i];if(item.enabled&&(pointInRect(mouseX,mouseY,r)||preferenceFocus==int(i)))fillUi(sdl,renderer,r,preferenceFocus==int(i)?t.selected:t.hover);else if(i%2==0)fillUi(sdl,renderer,r,t.field);
            const bool checked=itemChecked(item);drawText(sdl,renderer,r.x+10,r.y+8,item.text,2,item.enabled?232:118,item.enabled?239:128,item.enabled?245:138);
            const bool action=item.command==CMD_DEMOBOY_IMPORT||item.command==CMD_DEMOBOY_TIMER||item.command==CMD_CUSTOM_PALETTE_IMPORT||item.command==CMD_CONFIG_CONTROLLER_INPUT||item.command==CMD_FDS_BIOS||item.command==CMD_IMPORT_GG||item.command==CMD_CUSTOM_AVI||item.command==CMD_VOLUME_UP||item.command==CMD_VOLUME_DOWN||item.command==CMD_AUDIO_DEVICE||item.command==CMD_AUDIO_LATENCY||item.command==CMD_LIBRARY_FOLDERS||item.command==CMD_SAVE_MANAGER||item.command==CMD_NSF_WAV_FOLDER||item.command==CMD_INPUT_DIAGNOSTICS||item.command==CMD_REWIND_MEMORY||item.command==CMD_WINDOW_SCALE||item.command==CMD_INPUT_DEADZONE||item.command==CMD_UI_SCALE||item.command==CMD_EXTENDED_INPUTS||item.command==CMD_LIBRARY_ADD||item.command==CMD_LIBRARY_RESCAN||item.command==CMD_LIBRARY_CANCEL||item.command==CMD_LIBRARY_CLEAR_HISTORY||item.command==CMD_FIRMWARE_VERIFY||item.command==CMD_ARTWORK_ROTATION||item.command==CMD_LIBRARY_IMAGE||item.command==CMD_ART_PACK_SKIP||item.command==CMD_ART_PACK||item.command==CMD_ART_PACK_REPLACE||item.command==CMD_ART_PACK_CANCEL||item.command==CMD_SHORTCUTS||item.command==CMD_NSF_VOLUME_DOWN||item.command==CMD_NSF_VOLUME_UP||item.command==CMD_AUDIO_ALL_ON||item.command==CMD_AUDIO_ALL_OFF;
            const bool radio=(item.command>=CMD_UI_SYSTEM&&item.command<=CMD_UI_MMC3_SHARP)||item.command==CMD_UI_PORT1||item.command==CMD_UI_PORT2||preferencesTab==3||preferencesTab==4||item.command==CMD_WINDOWED||item.command==CMD_FULLSCREEN||item.command==CMD_FULLSCREEN_STRETCHED||item.command==CMD_PIXEL_INTEGER||item.command==CMD_ASPECT_CORRECT||item.command==CMD_FILTER_NEAREST||item.command==CMD_FILTER_LINEAR;
            if(action){drawText(sdl,renderer,r.x+r.w-25,r.y+8,">",2,item.enabled?232:118,item.enabled?239:128,item.enabled?245:138);}
            else if(radio){const int cx=r.x+r.w-21,cy=r.y+16;auto c=item.enabled?t.secondary:t.disabled;sdl.SetRenderDrawColor(renderer,c.r,c.g,c.b,255);for(int y=-8;y<=8;++y){int x=int(std::sqrt(64-y*y));sdl.RenderDrawLine(renderer,cx-x,cy+y,cx-x,cy+y);sdl.RenderDrawLine(renderer,cx+x,cy+y,cx+x,cy+y);}if(checked){c=t.accent;sdl.SetRenderDrawColor(renderer,c.r,c.g,c.b,255);for(int y=-4;y<=4;++y){int x=int(std::sqrt(16-y*y));sdl.RenderDrawLine(renderer,cx-x,cy+y,cx+x,cy+y);}}}
            else {SDL_Rect tick{r.x+r.w-30,r.y+7,18,18};borderUi(sdl,renderer,tick,item.enabled?t.border:t.disabled);if(checked){fillUi(sdl,renderer,tick,item.enabled?t.accent:t.disabled);sdl.SetRenderDrawColor(renderer,255,255,255,255);sdl.RenderDrawLine(renderer,tick.x+4,tick.y+9,tick.x+8,tick.y+13);sdl.RenderDrawLine(renderer,tick.x+8,tick.y+13,tick.x+14,tick.y+4);}}
        }
        if(preferencesTab==13){
            auto r=preferencesRow(w,h,2);
            const std::string status=customPaletteBytes.empty()?"No palette imported (built-in colors)":
                requestedCompositeVideo?"Custom RGB suspended in composite mode":
                useCustomPalette?"Custom RGB selected":"Built-in RGB selected";
            drawText(sdl,renderer,r.x+10,r.y+8,status,2,t.secondary.r,t.secondary.g,t.secondary.b);
            r=preferencesRow(w,h,3);
            if(!customPaletteBytes.empty()){
                drawText(sdl,renderer,r.x+10,r.y+4,customPaletteBytes.size()==192?"64 colors - base bank":"512 colors - base bank preview",2,t.secondary.r,t.secondary.g,t.secondary.b);
                const int cell=std::min(28,(r.w-20)/16);
                for(unsigned i=0;i<64;++i){
                    SDL_Rect tile{r.x+10+int(i%16)*cell,r.y+28+int(i/16)*cell,cell-1,cell-1};
                    sdl.SetRenderDrawColor(renderer,customPaletteBytes[i*3],customPaletteBytes[i*3+1],customPaletteBytes[i*3+2],255);
                    sdl.RenderFillRect(renderer,&tile);
                }
            } else drawText(sdl,renderer,r.x+10,r.y+4,"192-byte or 1536-byte raw RGB palette.",2,t.secondary.r,t.secondary.g,t.secondary.b);
            auto note=preferencesRow(w,h,8);
            drawText(sdl,renderer,note.x+10,note.y+4,"Home-console RGB only; next complete frame.",1,t.secondary.r,t.secondary.g,t.secondary.b);
        }
        if(preferencesTab==8||preferencesTab==10||preferencesTab==14){
            auto r=preferencesRow(w,h,int(preferenceItems().size()));int y=r.y+4;const int bottom=desktopReturn(w,h).y-34;
            int per=std::max(1,(bottom-y-26)/31),pages=std::max(1,(int(library.roots.size())+per-1)/per);if(preferenceFocus>=int(items.size()))folderPage=(preferenceFocus-int(items.size()))/per;folderPage=std::clamp(folderPage,0,pages-1);
            drawText(sdl,renderer,r.x+8,y,library.scanning()?"Scanning: "+std::to_string(library.scannedFiles())+" files":"Folders ("+std::to_string(library.roots.size())+")",2,184,210,232);
            if(pages>1){drawButton(sdl,renderer,{r.x+r.w-100,y-3,44,24},"<",false);drawButton(sdl,renderer,{r.x+r.w-48,y-3,44,24},">",false);}
            for(int i=0;i<per&&folderPage*per+i<int(library.roots.size());++i){
                auto& path=library.roots[folderPage*per+i];std::error_code ec;bool available=std::filesystem::is_directory(path,ec);
                SDL_Rect rr{r.x,y+26+i*31,r.w,28};fillUi(sdl,renderer,rr,preferenceFocus==int(items.size())+folderPage*per+i?t.selected:t.field);
                auto label=(available?"":"[Unavailable] ")+path;size_t max=size_t(std::max(1,(rr.w-95)/7));if(label.size()>max)label="..."+label.substr(label.size()-max+3);
                drawText(sdl,renderer,rr.x+6,rr.y+8,label,1,available?232:255,available?239:180,available?245:120);
                auto remove=SDL_Rect{rr.x+rr.w-84,rr.y+1,80,25};if(!library.scanning())drawButton(sdl,renderer,remove,"Remove",false);
            }
        }
        if(preferencesTab==11){
            const auto row=preferencesRow(w,h,5);
            const auto lines=artworkPreferenceStatus();
            for(size_t i=0;i<lines.size();++i)drawText(sdl,renderer,row.x,row.y+int(i)*24,lines[i],2,t.secondary.r,t.secondary.g,t.secondary.b);
        }
        if(preferencesTab==12)drawAboutCard(preferencesAboutBounds(w,h),true);
        if(preferencesTab==9){
            auto row=preferencesRow(w,h,7);std::error_code ec;auto path=std::filesystem::path("bios/disksys.rom");bool exists=std::filesystem::exists(path,ec);auto size=exists?std::filesystem::file_size(path,ec):0;std::ifstream f(path,std::ios::binary);
            std::string bios=ec?"Unable to inspect":!exists?"Not imported":!f?"Unreadable":size!=8192?"Invalid size":"Present (8192 bytes; size checked)";
            std::string gg=ggRomAvailable?"SHA-256 verified":fileExists(ggInstalledPath)?"Invalid or unreadable":"Not imported";
            drawText(sdl,renderer,row.x+10,row.y,"FDS BIOS: "+bios,2,184,210,232);
            drawText(sdl,renderer,row.x+10,row.y+34,"Game Genie: "+gg,2,184,210,232);
            drawText(sdl,renderer,row.x+10,row.y+65,std::string("MiloGB: ")+ciphernes_demoboy::embeddedCoreVersion(),1,184,210,232);
            drawText(sdl,renderer,row.x+10,row.y+81,demoFirmwareInstalled()?std::string("Demo Boy II: ")+demoFirmware.stableId+" — open sidebar workspace":demoBoyUnavailableReason(),1,184,210,232);
        }
        if(preferencesTab==6){
            auto row=preferencesRow(w,h,int(items.size())); int y=row.y+4;
            drawText(sdl,renderer,row.x+10,y,"Supported ROMs:",2,184,210,232); y+=19;
            const int n=ciphernes_compatibility_entry_count();
            const bool compact=(desktopReturn(w,h).y-y < 33*n);
            const int titleSize=compact?1:2, titleStep=compact?10:18, detailStep=compact?11:15;
            const int per=compatibilityPageSize(w,h,n),pages=(n+per-1)/per;
            compatibilityPage=std::clamp(compatibilityPage,0,pages-1);
            if(pages>1){
                const auto back=compatibilityPager(w,h,false),next=compatibilityPager(w,h,true);
                drawButton(sdl,renderer,back,"<",pointInRect(mouseX,mouseY,back));drawButton(sdl,renderer,next,">",pointInRect(mouseX,mouseY,next));
                drawText(sdl,renderer,row.x+155,row.y+5,std::to_string(compatibilityPage+1)+"/"+std::to_string(pages),1,184,210,232);
            }
            for(int i=compatibilityPage*per;i<std::min(n,(compatibilityPage+1)*per);++i){
                drawText(sdl,renderer,row.x+10,y,ciphernes_compatibility_entry_title(i),titleSize,232,239,245); y+=titleStep;
                drawText(sdl,renderer,row.x+16,y,ciphernes_compatibility_entry_description(i),1,184,210,232); y+=detailStep;
            }
        }
    }
    auto r=desktopReturn(w,h);drawButton(sdl,renderer,r,"Return",pointInRect(mouseX,mouseY,r));
}
void App::returnFromPreferences(){returnPage();}
void App::desktopScreenClick(int x,int y,int w,int h){
    auto& library=viewLibrary();
    if(pointInRect(x,y,desktopReturn(w,h))){returnPage();return;}
    if(screenMode!=SCREEN_PREFERENCES)return;
    if(preferencesTab==8||preferencesTab==10||preferencesTab==14){
        auto r=preferencesRow(w,h,int(preferenceItems().size()));int yy=r.y+4,per=std::max(1,(desktopReturn(w,h).y-34-yy-26)/31),pages=std::max(1,(int(library.roots.size())+per-1)/per);
        if(pointInRect(x,y,{r.x+r.w-100,yy-3,44,24})){folderPage=std::max(0,folderPage-1);preferenceFocus=-1;return;}
        if(pointInRect(x,y,{r.x+r.w-48,yy-3,44,24})){folderPage=std::min(pages-1,folderPage+1);preferenceFocus=-1;return;}
        if(!library.scanning())for(int i=0;i<per&&folderPage*per+i<int(library.roots.size());++i)if(pointInRect(x,y,{r.x+r.w-84,yy+27+i*31,80,25})){removeLibraryFolder(folderPage*per+i);return;}
    }
    if(preferencesTab==6){
        const int n=ciphernes_compatibility_entry_count(),per=compatibilityPageSize(w,h,n),pages=(n+per-1)/per;
        if(pages>1)for(int direction:{-1,1})if(pointInRect(x,y,compatibilityPager(w,h,direction==1))){compatibilityPage=(compatibilityPage+direction+pages)%pages;return;}
    }
    for(int i=0;i<15;++i)if(pointInRect(x,y,preferencesNav(w,h,i))){preferencesTab=i;preferenceFocus=-1;confirmClearHistory=false;if(i==9)refreshGameGenie();return;}
    auto items=preferenceItems();for(size_t i=0;i<items.size();++i)if(pointInRect(x,y,preferencesRow(w,h,int(i)))){if(items[i].enabled){preferenceFocus=int(i);dispatchCommand(items[i].command);}return;}
}
