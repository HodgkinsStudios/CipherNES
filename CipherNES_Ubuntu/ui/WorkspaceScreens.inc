// Main shell; every action routes through the existing App command controller.
// Gameplay deliberately keeps its original unobstructed viewport and hotkeys.
namespace workspace_ui {
constexpr int rail=SIDEBAR_W;
inline SDL_Rect nav(int i){return {12,78+i*33,rail-24,30};}
inline SDL_Rect body(int w,int h){return {rail+28,MENU_BAR_H+24,w-rail-56,h-MENU_BAR_H-STATUS_BAR_H-48};}
inline SDL_Rect action(int w,int h,int i){auto b=body(w,h);return {b.x+i*138,b.y+82,130,36};}
inline int libraryShift(int){return 80;}
inline SDL_Rect libraryAction(int w,int h,int i){auto r=action(w,h,i);r.y+=libraryShift(w);return r;}
inline SDL_Rect preview(int w,int h){auto b=body(w,h);int width=std::min(570,b.w-260);return {b.x+b.w-width,b.y,width,116};}
inline SDL_Rect demoAction(int w,int h,int i){auto b=body(w,h);return {b.x+i*138,b.y+82,130,36};}
inline SDL_Rect search(int w,int h){auto b=body(w,h);return {b.x,b.y+132+libraryShift(w),b.w,38};}
inline SDL_Rect closeRom(int w,int h){auto r=action(w,h,1);return {r.x+186,r.y,130,36};}
inline SDL_Rect detailImport(int w,int h,int i){auto b=body(w,h);int cw=(b.w-24)/4;return {b.x+i*(cw+8),b.y+318,cw,36};}
inline SDL_Rect detailMedia(int w,int h){auto b=body(w,h);return {b.x,b.y+365,b.w,std::max(40,b.h-415)};}
inline int columns(int w){return std::clamp((body(w,650).w+12)/235,3,5);}
inline int rows(int w,int h,bool grid){auto b=body(w,h);return std::max(1,(b.h-228-libraryShift(w))/(grid?192:44));}
inline int pageSize(int w,int h,bool grid){return rows(w,h,grid)*(grid?columns(w):1);}
inline SDL_Rect entry(int w,int h,bool grid,int i){auto b=body(w,h);int cols=columns(w);int cw=grid?(b.w-(cols-1)*12)/cols:b.w;return {b.x+(grid?(i%cols)*(cw+12):0),b.y+184+libraryShift(w)+(grid?i/cols:i)*(grid?192:44),cw,grid?180:40};}
inline SDL_Rect pager(int w,int h,bool next){auto b=body(w,h);return {b.x+b.w-(next?92:192),b.y+b.h-38,92,34};}
inline SDL_Rect homeCard(int w,int h,int i){auto b=body(w,h);int cw=(b.w-24)/3;return {b.x+i*(cw+12),b.y+260,cw,170};}
inline SDL_Rect slot(int w,int h,int i){auto b=body(w,h);int cw=(b.w-24)/3,ch=std::min(170,(b.h-135)/2);return {b.x+(i%3)*(cw+12),b.y+82+(i/3)*(ch+12),cw,ch};}
inline SDL_Rect slotSave(int w,int h){auto b=body(w,h);return {b.x,b.y+b.h-38,160,34};}
inline SDL_Rect slotLoad(int w,int h){auto b=body(w,h);return {b.x+172,b.y+b.h-38,160,34};}
inline std::string clipped(std::string s,int max,int scale=2){
    const auto count=size_t(std::max(1,max/(scale==1?7:8)));
    if(s.size()<=count)return s;
    size_t cut=count>3?count-3:count;
    while(cut>0&&(static_cast<unsigned char>(s[cut])&0xc0)==0x80)--cut;
    return s.substr(0,cut)+"...";
}
inline std::string statePath(const std::string& base,int slot){return "SaveState/"+base+std::to_string(slot)+".nss";}
}
void App::migrateMusicLibrary(){
    auto oldEntries=library.entries,oldRecent=library.recent;bool changed=false;
    for(auto* list:{&library.entries,&library.recent}){
        auto& dest=list==&library.entries?musicLibrary.entries:musicLibrary.recent;
        for(auto it=list->begin();it!=list->end();){if(it->format!="NSF"){++it;continue;}
            if(std::none_of(dest.begin(),dest.end(),[&](const auto& e){return e.hash==it->hash;}))dest.push_back(*it);
            if(library.favourites.count(it->hash))musicLibrary.favourites.insert(it->hash);
            if(library.playSeconds.count(it->hash))musicLibrary.playSeconds[it->hash]=library.playSeconds[it->hash];
            for(auto& root:library.roots)if(std::find(musicLibrary.roots.begin(),musicLibrary.roots.end(),root)==musicLibrary.roots.end())musicLibrary.roots.push_back(root);
            it=list->erase(it);changed=true;
        }
    }
    if(changed){if(!musicLibrary.save()){library.entries=std::move(oldEntries);library.recent=std::move(oldRecent);return;}library.save();}
}
void App::refreshLibraryFilter(bool preserve){
    auto& library=viewLibrary();auto& entries=screenMode==SCREEN_NSF_LIBRARY&&musicRecentView?musicLibrary.recent:library.entries; auto& libraryGrid=screenMode==SCREEN_NSF_LIBRARY?musicGrid:demoWorkspaceView()?gbGrid:this->libraryGrid;auto& libraryFavourites=screenMode==SCREEN_NSF_LIBRARY?musicFavourites:demoWorkspaceView()?gbFavourites:this->libraryFavourites;
    lastLibraryPath.clear();std::string focusPath,detailPath;int oldPage=libraryPage;
    if(preserve&&libraryFocus>=0&&libraryFocus<int(libraryFiltered.size())&&libraryFiltered[libraryFocus]<entries.size())focusPath=desktop::libraryEntryKey(entries[libraryFiltered[libraryFocus]]);
    if(preserve&&selectedLibrary>=0&&selectedLibrary<int(entries.size()))detailPath=desktop::libraryEntryKey(entries[selectedLibrary]);
    libraryFiltered.clear();auto needle=desktop::folded(librarySearch);
    for(size_t i=0;i<entries.size();++i){
        const auto& e=entries[i];
        if(libraryFavourites&&!library.favourites.count(e.hash))continue;
        if(!collectionFilter.empty()){auto c=library.collections.find(e.hash);if(c==library.collections.end()||c->second!=collectionFilter)continue;}
        if(needle.empty()||desktop::folded(e.title).find(needle)!=std::string::npos||desktop::folded(e.artist).find(needle)!=std::string::npos||e.hash.find(needle)!=std::string::npos)libraryFiltered.push_back(i);
    }
    libraryPage=preserve?oldPage:0;libraryFocus=-1;selectedLibrary=-1;
    if(preserve){for(size_t i=0;i<libraryFiltered.size();++i)if(desktop::libraryEntryKey(entries[libraryFiltered[i]])==focusPath)libraryFocus=int(i);for(size_t i=0;i<entries.size();++i)if(desktop::libraryEntryKey(entries[i])==detailPath)selectedLibrary=int(i);int w=0,h=0;uiDimensions(w,h);int per=workspace_ui::pageSize(w,h,libraryGrid);libraryPage=libraryFocus>=0?libraryFocus/per:std::clamp(libraryPage,0,std::max(0,(int(libraryFiltered.size())-1)/per));}
    clearArtwork();
}
void App::leavePage(){
    if(screenMode==SCREEN_STUDIO){studioPause();if(studio.dirty)studioSave(true);studioLive=false;}
    if(screenMode==SCREEN_CONTROLLER){resetInputBindings();loadInputBindings();}
    microphoneCapture=false;capturePort=captureIndex=extCapture=arcadeCapture=-1;activeTextField=cheatEditMode=0;
    mouseCapture(false);releaseExtendedPiano();zapperHeld=zapperClick=false;extMotionX=extMotionY=extMousePulse=0;
    commitPlaytime();uiDirty=true;navFocus=homeFocus=-1;activeMenu=-1;sidebarGroup=-1;mediaMode=0;gbArchiveMembers.clear();gbArchivePending.clear();mediaPendingPath.clear();lastLibraryPath.clear();beginText(false);collectionEditing=false;confirmOverwrite=confirmClearHistory=false;
}
void App::openPage(int view){
    if(screenMode==view)return;
    if(pageOrigins.size()>=16)pageOrigins.erase(pageOrigins.begin());
    pageOrigins.push_back({screenMode,preferencesTab,preferenceFocus});
    leavePage();screenMode=view;resetAudioQueue(false);nextFrameAt=nowSeconds();
    if(view==SCREEN_SAVE_MANAGER)refreshSlots();
}
// Suppress the physical input that activated Return or Play until release.
// This affects host routing only; deterministic TAS input remains untouched.
void App::captureUiInput(){
    int count=0;auto* keys=sdl.GetKeyboardState(&count);resumeKeys.fill(0);
    if(keys)for(int i=0;i<std::min(count,int(resumeKeys.size()));++i)resumeKeys[i]=keys[i]!=0;
    resumeMouse=sdl.GetMouseState(nullptr,nullptr);resumeInputGuard=resumeMouse!=0||std::any_of(resumeKeys.begin(),resumeKeys.end(),[](auto v){return v!=0;});
}
void App::updateUiInputGuard(){
    for(size_t i=0;i<resumeKeys.size();++i)if(!keyboardState||i>=size_t(keyboardStateCount)||!keyboardState[i])resumeKeys[i]=0;
    resumeMouse&=sdl.GetMouseState(nullptr,nullptr);
    resumeInputGuard=resumeMouse!=0||std::any_of(resumeKeys.begin(),resumeKeys.end(),[](auto v){return v!=0;});
}
void App::returnToGame(){
    if(!romLoaded){navigateWorkspace(SCREEN_HOME);return;}
    leavePage();pageOrigins.clear();captureUiInput();screenMode=SCREEN_GAME;resetAudioQueue(!paused);nextFrameAt=nowSeconds();
}
void App::returnPage(){
    if(pageOrigins.empty()){if(screenMode==SCREEN_HOME&&romLoaded&&!kioskActive())returnToGame();else navigateWorkspace(SCREEN_HOME);return;}
    auto origin=pageOrigins.back();pageOrigins.pop_back();leavePage();
    screenMode=origin.screen==SCREEN_GAME&&!romLoaded?SCREEN_HOME:origin.screen;
    preferencesTab=origin.tab;preferenceFocus=origin.focus;if(screenMode==SCREEN_GAME)captureUiInput();
    resetAudioQueue(screenMode==SCREEN_GAME&&!paused);nextFrameAt=nowSeconds();
    if(screenMode==SCREEN_HOME)refreshGameGenie();
    if(screenMode==SCREEN_LIBRARY||screenMode==SCREEN_NSF_LIBRARY||screenMode==SCREEN_DEMOBOY)refreshLibraryFilter(true);
}
void App::navigateWorkspace(int view){
    if(view==SCREEN_LIBRARY_DETAIL||view==SCREEN_DEMOBOY_DETAIL){openPage(view);return;}
    if(view!=SCREEN_HOME&&view!=SCREEN_LIBRARY&&view!=SCREEN_NSF_LIBRARY&&view!=SCREEN_DEMOBOY){openPage(view);return;}
    if(view!=screenMode){librarySearch.clear();collectionFilter.clear();libraryFocus=selectedLibrary=-1;libraryPage=0;}leavePage();pageOrigins.clear();screenMode=view;clearArtwork();
    if(view==SCREEN_LIBRARY||view==SCREEN_NSF_LIBRARY||view==SCREEN_DEMOBOY)refreshLibraryFilter();else refreshGameGenie();
    resetAudioQueue(false);nextFrameAt=nowSeconds();
}
void App::openLibraryFolder(){
    auto& library=viewLibrary();
    if(library.scanning()){toast("A scan is already in progress");return;}
    nesui::NativeChooser chooser;
    auto result=chooser.choose("Add ROM directory",{},true);
    if(result.result==nesui::NativeChoice::Unavailable){toast("Install GTK3 for folder selection");return;}
    if(result.result==nesui::NativeChoice::Selected){
        if(library.addRoot(result.path)){library.start(libraryRecursive);toast("Scanning ROM directory");}
        else toast("Folder already covered or unavailable");
    }
}
void App::removeLibraryFolder(int index){
    auto& library=viewLibrary();
    std::string selected;
    if(libraryFocus>=0&&libraryFocus<int(libraryFiltered.size())&&libraryFiltered[libraryFocus]<library.entries.size())selected=library.entries[libraryFiltered[libraryFocus]].path;
    if(index>=0&&library.removeRoot(size_t(index))){
        refreshLibraryFilter();for(size_t i=0;i<libraryFiltered.size();++i)if(library.entries[libraryFiltered[i]].path==selected)libraryFocus=int(i);
        int w=0,h=0;uiDimensions(w,h);if(libraryFocus>=0)libraryPage=libraryFocus/workspace_ui::pageSize(w,h,libraryGrid);
        library.start(libraryRecursive);toast("Folder removed from library; files unchanged");
    }else toast("Folder removal failed");
}
void App::drawWorkspace(int w,int h){
    if(actionPage()){drawActionPage(w,h);return;}
    auto& library=viewLibrary();auto& entries=screenMode==SCREEN_NSF_LIBRARY&&musicRecentView?musicLibrary.recent:library.entries; auto& libraryGrid=screenMode==SCREEN_NSF_LIBRARY?musicGrid:demoWorkspaceView()?gbGrid:this->libraryGrid;auto& libraryFavourites=screenMode==SCREEN_NSF_LIBRARY?musicFavourites:demoWorkspaceView()?gbFavourites:this->libraryFavourites;
    using namespace workspace_ui;
    auto b=body(w,h);const auto& t=desktop::theme();
    fillUi(sdl,renderer,{0,MENU_BAR_H,w,h-MENU_BAR_H-STATUS_BAR_H},t.surface);
    auto text=[&](int x,int y,const std::string& v,int scale=2,bool muted=false){drawText(sdl,renderer,x,y,v,scale,muted?184:232,muted?210:239,muted?232:245);};
    auto button=[&](SDL_Rect r,const std::string& label,bool selected=false,bool enabled=true){if(!enabled){fillUi(sdl,renderer,r,t.field);borderUi(sdl,renderer,r,t.disabled);drawCenteredText(sdl,renderer,r.x+r.w/2,r.y+10,label,2,118,128,138);return;}fillUi(sdl,renderer,r,selected?t.accent:pointInRect(mouseX,mouseY,r)?t.hover:t.field);borderUi(sdl,renderer,r,selected?t.accent:t.border);if(selected){if(!desktop::textCache.draw(sdl,renderer,r.x+r.w/2,r.y+10,label,2,{255,255,255},255,true))drawBitmapText(sdl,renderer,r.x+(r.w-textWidth(label,2))/2,r.y+10,label,2,255,255,255);}else drawCenteredText(sdl,renderer,r.x+r.w/2,r.y+10,label,2,232,239,245);};
    auto card=[&](SDL_Rect r,const desktop::GameEntry& e,bool grid,bool focus){
        fillUi(sdl,renderer,r,focus?t.selected:pointInRect(mouseX,mouseY,r)?t.hover:t.panel);borderUi(sdl,renderer,r,focus?t.accent:t.border);
        bool fav=library.favourites.count(e.hash);
        if(grid){auto plate=SDL_Rect{r.x+10,r.y+10,r.w-20,r.h-76};fillUi(sdl,renderer,plate,t.field);
            // Original unobtrusive cartridge silhouette, not game cover artwork.
            auto image=libraryCover(e,sdl.GetTicks());
            bool shown=false;if(!image.empty()){auto& a=cachedArt(image);if(a.texture){drawMediaImage(image,plate);shown=true;}}
            if(!shown&&e.format=="NSF"){int cx=plate.x+plate.w/2,cy=plate.y+plate.h/2;for(int i=0;i<7;++i){int hh=12+(i*17%38);fillUi(sdl,renderer,{cx-37+i*12,cy-hh/2,7,hh},t.accent);}shown=true;}
            if(!shown){
            int cx=plate.x+plate.w/2,y=plate.y+(plate.h-39)/2;fillUi(sdl,renderer,{cx-28,y,56,39},t.border);fillUi(sdl,renderer,{cx-22,y+4,44,21},t.surface);fillUi(sdl,renderer,{cx-20,y+29,40,5},t.accent);}
            text(r.x+10,r.y+r.h-57,clipped(e.title,r.w-20));text(r.x+10,r.y+r.h-34,clipped(e.format=="NSF"?e.artist+" / "+std::to_string(e.tracks)+" tracks":e.format+(e.mapper>=0?" / Mapper"+std::to_string(e.mapper):""),r.w-48),1,true);
        }else{int inset=e.format=="NSF"?12:58;if(e.format!="NSF")drawMediaImage(libraryCover(e,sdl.GetTicks()),{r.x+4,r.y+3,46,r.h-6},64);text(r.x+inset,r.y+9,clipped(e.title,r.w*55/100-inset));text(r.x+r.w*58/100,r.y+10,clipped(e.format=="NSF"?e.artist+" / "+std::to_string(e.tracks)+" tracks":e.format+(e.mapper>=0?" / Mapper"+std::to_string(e.mapper):""),r.w*30/100),1,true);}
        auto star=SDL_Rect{r.x+r.w-34,r.y+r.h-30,26,24};fillUi(sdl,renderer,star,fav?t.selected:t.field);auto color=fav?t.accent:t.secondary; sdl.SetRenderDrawColor(renderer,color.r,color.g,color.b,255);
        int px[10],py[10];for(int i=0;i<10;++i){double a=-1.57079632679+i*0.62831853072,rad=i%2?4:10;px[i]=star.x+13+int(std::round(std::cos(a)*rad));py[i]=star.y+12+int(std::round(std::sin(a)*rad));}
        if(fav)for(int y=star.y+1;y<star.y+23;++y){std::vector<int> hits;for(int i=0;i<10;++i){int j=(i+1)%10;if((py[i]<=y&&py[j]>y)||(py[j]<=y&&py[i]>y))hits.push_back(px[i]+(y-py[i])*(px[j]-px[i])/(py[j]-py[i]));}std::sort(hits.begin(),hits.end());for(size_t i=1;i<hits.size();i+=2)sdl.RenderDrawLine(renderer,hits[i-1],y,hits[i],y);}
        for(int i=0;i<10;++i)sdl.RenderDrawLine(renderer,px[i],py[i],px[(i+1)%10],py[(i+1)%10]);
    };
    if(screenMode==SCREEN_HOME){
        text(b.x,b.y,"Home",4);
        text(b.x,b.y+48,"Open a cartridge, disk or music file.",2,true);
        button(action(w,h,0),"Load NES ROM",true);
        auto resume=action(w,h,1);resume.w=174;button(resume,isNsf()?"Return to NSF":"Return to ROM",false,romLoaded&&!kioskActive());button(closeRom(w,h),isNsf()?"Close NSF":"Close ROM",false,romLoaded&&!kioskActive());
        auto genie=SDL_Rect{b.x,b.y+129,24,24};drawCipherCheckbox(sdl,renderer,genie,"Launch ROM through Game Genie",gameGenieSelected(),ggRomAvailable);
        if(!ggRomAvailable)text(b.x+360,genie.y+7,"Import in Preferences > Firmware",1,true);
        if(homeFocus>=0&&homeFocus<4){auto focus=homeFocus==0?action(w,h,0):homeFocus==1?resume:homeFocus==2?closeRom(w,h):genie;borderUi(sdl,renderer,focus,t.accent);}
        button({b.x,b.y+165,194,34},"Open Vs. DualSystem");button({b.x+206,b.y+165,130,34},"Open NSF");button({b.x+348,b.y+165,100,34},"Quit");
        if(romLoaded&&ciphernes_is_fds(core)){button({b.x+460,b.y+165,112,34},"Eject disk");button({b.x+580,b.y+165,112,34},"Next side");}
        if(homeFocus>=4&&homeFocus<=8){SDL_Rect focus[]={ {b.x,b.y+165,194,34},{b.x+206,b.y+165,130,34},{b.x+348,b.y+165,100,34},{b.x+460,b.y+165,112,34},{b.x+580,b.y+165,112,34}};borderUi(sdl,renderer,focus[homeFocus-4],t.accent);}
        text(b.x,b.y+235,"Recently played",3);
        for(int i=0;i<3&&i<int(library.recent.size());++i)card(homeCard(w,h,i),library.recent[i],true,homeFocus==i+9);
        if(library.recent.empty())text(b.x,b.y+265,rememberHistory?"Games you open will appear here.":"Recent history disabled in Preferences.",2,true);
    }else if(screenMode==SCREEN_LIBRARY||screenMode==SCREEN_NSF_LIBRARY||screenMode==SCREEN_DEMOBOY){
        text(b.x,b.y,screenMode==SCREEN_NSF_LIBRARY?"NSF Library":screenMode==SCREEN_DEMOBOY?"Demo Boy II":"Game Library",4);
        if(screenMode==SCREEN_DEMOBOY){
            text(b.x,b.y+46,demoFirmwareInstalled()?"Experimental DMG / firmware "+demoFirmware.stableId:demoBoyUnavailableReason(),2,true);
            button(demoAction(w,h,0),"Open GB ROM",true,demoBoyAvailable());
            button(demoAction(w,h,1),"Return to GB",false,kioskActive());
            button(demoAction(w,h,2),"Close GB ROM",false,kioskActive());
            text(b.x,b.y+124,std::to_string(libraryFiltered.size())+(libraryFiltered.size()==1?" Game Boy game":" Game Boy games")+(library.scanning()?" / Scanning...":"")+(demoBoyAvailable()?"":" / "+std::string(demoBoyUnavailableReason())),1,true);
        }else text(b.x,b.y+46,std::to_string(libraryFiltered.size())+(screenMode==SCREEN_NSF_LIBRARY?" music files":libraryFiltered.size()==1?" game":" games")+(library.scanning()?"  / Scanning...":""),2,true);
        button(libraryAction(w,h,0),screenMode==SCREEN_NSF_LIBRARY?"All Music":"All Games",!libraryFavourites&&!(screenMode==SCREEN_NSF_LIBRARY&&musicRecentView));button(libraryAction(w,h,1),"Favourites",libraryFavourites&&!(screenMode==SCREEN_NSF_LIBRARY&&musicRecentView));button(libraryAction(w,h,2),"Grid view",libraryGrid);button(libraryAction(w,h,3),"List view",!libraryGrid);if(screenMode==SCREEN_NSF_LIBRARY)button(libraryAction(w,h,4),"Recent",musicRecentView);
        if(screenMode==SCREEN_LIBRARY&&libraryFocus>=0&&libraryFocus<int(libraryFiltered.size()))drawMediaStrip(desktop::mediaKey(entries[libraryFiltered[libraryFocus]]),preview(w,h),false);
        auto q=search(w,h);if((screenMode==SCREEN_LIBRARY||screenMode==SCREEN_DEMOBOY)&&!library.collections.empty()){q.w-=190;button({q.x+q.w+8,q.y,182,q.h},collectionFilter.empty()?"Collections: all":clipped(collectionFilter,160));}fillUi(sdl,renderer,q,t.field);borderUi(sdl,renderer,q,librarySearchActive?t.accent:t.border);
        text(q.x+12,q.y+11,librarySearch.empty()?(screenMode==SCREEN_NSF_LIBRARY?"Search title, artist or hash":"Search title or hash"):clipped(librarySearch,q.w-24),2,librarySearch.empty());
        int per=pageSize(w,h,libraryGrid),pages=std::max(1,(int(libraryFiltered.size())+per-1)/per);
        libraryPage=std::clamp(libraryPage,0,pages-1);
        for(int i=0;i<per&&libraryPage*per+i<int(libraryFiltered.size());++i){int index=libraryPage*per+i;card(entry(w,h,libraryGrid,i),entries[libraryFiltered[index]],libraryGrid,index==libraryFocus);}
        if(libraryFiltered.empty()){
            text(b.x,b.y+204+libraryShift(w),library.scanning()?"Indexing local files...":library.roots.empty()&&library.entries.empty()?(demoWorkspaceView()?"Open a GB ROM or add folders in Preferences > GB Library.":"No library folders configured."):libraryFavourites&&librarySearch.empty()?"No favourites yet.":"No matching files.",2,true);
            if(screenMode!=SCREEN_DEMOBOY&&library.roots.empty()&&!library.scanning())button({b.x,b.y+236+libraryShift(w),225,34},"Library preferences");
        }
        button(pager(w,h,false),"Previous",false,libraryPage>0);button(pager(w,h,true),"Next",false,libraryPage+1<pages);
        text(b.x,b.y+b.h-30,"Page "+std::to_string(libraryPage+1)+" / "+std::to_string(pages),1,true);
        if(screenMode==SCREEN_LIBRARY||screenMode==SCREEN_DEMOBOY){
        SDL_Rect manage{b.x+92,b.y+b.h-38,138,34};button(manage,"Game details",false,libraryFocus>=0&&libraryFocus<int(libraryFiltered.size()));
        if(libraryFocus>=0&&libraryFocus<int(libraryFiltered.size()))text(b.x+246,b.y+b.h-27,"Enter to play",1,true);}
    }else if(screenMode==SCREEN_LIBRARY_DETAIL||screenMode==SCREEN_DEMOBOY_DETAIL){
        text(b.x,b.y,screenMode==SCREEN_DEMOBOY_DETAIL?"Demo Boy II — game details":"Game details",4);
        if(selectedLibrary<0||selectedLibrary>=int(entries.size())){text(b.x,b.y+64,"Select a game in the library first.",2,true);return;}
        auto& e=entries[selectedLibrary];auto c=library.collections.find(e.hash);
        text(b.x,b.y+55,clipped(e.title,b.w),3);text(b.x,b.y+92,e.format+(e.mapper>=0?" / Mapper"+std::to_string(e.mapper):""));
        text(b.x,b.y+125,"SHA-256",1,true);text(b.x,b.y+146,e.hash,1);
        text(b.x,b.y+180,"Emulated play time: "+std::to_string(library.playSeconds.count(e.hash)?library.playSeconds.at(e.hash)/60:0)+" min",2,true);
        auto r=SDL_Rect{b.x,b.y+218,b.w,38};fillUi(sdl,renderer,r,t.field);borderUi(sdl,renderer,r,collectionEditing?t.accent:t.border);
        text(r.x+10,r.y+10,collectionEditing?collectionEdit:(c==library.collections.end()?"Collection: none (click to edit)":"Collection: "+c->second));
        button({b.x,b.y+272,150,36},"Play",true,!demoWorkspaceView()||demoBoyAvailable());button({b.x+162,b.y+272,150,36},"Favourite",library.favourites.count(e.hash));button({b.x+324,b.y+272,170,36},"Manage artwork");
        const char* imports[]={"Import game box","Import cartridge","Import title screen","Import screenshots"};for(int i=0;i<4;++i)button(detailImport(w,h,i),imports[i]);
        drawMediaStrip(desktop::mediaKey(e),detailMedia(w,h),true);
        text(b.x,b.y+b.h-25,e.format.rfind("GB:",0)==0?"Game Boy cartridge: not qualified for kiosk execution":std::string("Startup evidence: ")+desktop::compatibilityStatus(e.hash)+" (historical, exact hash).",1,true);
    }else if(screenMode==SCREEN_SAVE_MANAGER){
        text(b.x,b.y,"Save states",4);text(b.x,b.y+46,romLoaded?clipped(romBase,b.w-370):"No session",2,true);
        button({b.x+b.w-354,b.y+42,110,32},"Import");button({b.x+b.w-236,b.y+42,110,32},"Export");button({b.x+b.w-118,b.y+42,118,32},"Backup saves");
        for(int i=0;i<5;++i){auto r=slot(w,h,i);bool occupied=slotPresent[i];fillUi(sdl,renderer,r,stateSlot==i+1?t.selected:t.panel);borderUi(sdl,renderer,r,stateSlot==i+1?t.accent:t.border);text(r.x+10,r.y+9,"Slot "+std::to_string(i+1),2);
            if(slotTexture[i]){int ih=std::max(1,r.h-53),iw=std::min(r.w-20,ih*NES_W/NES_H);SDL_Rect image{r.x+(r.w-iw)/2,r.y+29,iw,ih};sdl.RenderCopy(renderer,slotTexture[i],nullptr,&image);}
            std::string status=occupied?"Saved state":"Empty";
            if(occupied&&!slotDates[i].empty())status=slotDates[i];if(occupied&&!fileExists(statePath(romBase,i+1)+".identity"))status="Legacy / "+status;text(r.x+10,r.y+r.h-19,status,1,true);}
        button(slotSave(w,h),confirmOverwrite?"Confirm overwrite":"Save selected",true);button(slotLoad(w,h),"Load selected");
        if(!recoveryPath().empty()&&fileExists(recoveryPath()))button({b.x+344,b.y+b.h-38,175,34},"Load recovery");else text(b.x+344,b.y+b.h-27,"Select a slot first.",1,true);
    }else if(screenMode==SCREEN_ROM_DETAILS){
        text(b.x,b.y,"ROM information",4);
        std::vector<std::pair<std::string,std::string>> lines={{"Title",romBase},{"Format",currentGame.format},{"Mapper",currentGame.mapper<0?"Not decoded":std::to_string(currentGame.mapper)},{"Submapper",currentGame.submapper<0?"Not specified":std::to_string(currentGame.submapper)},{"Payload size",std::to_string(currentGame.bytes)+" bytes"},{"SHA-256",currentGame.hash.empty()?"Unavailable":currentGame.hash},{"Timing",ciphernes_get_timing_region(core)==2?"Dendy":ciphernes_get_pal_timing(core)?"PAL":"NTSC"},{"Compatibility",ciphernes_get_compatibility_mode(core)?(ciphernes_active_compatibility_profile(core)?"Exact-image fix active":"Enabled / no matching fix"):"Strict / fixes disabled"},{"Presentation",profileActive?"Per-image override":"Global defaults"},{"Startup evidence",desktop::compatibilityStatus(currentGame.hash)}};
        for(size_t i=0;i<lines.size();++i){SDL_Rect r{b.x,b.y+60+int(i)*40,b.w,37};fillUi(sdl,renderer,r,i%2?t.surface:t.panel);text(r.x+10,r.y+10,lines[i].first,2,true);text(r.x+155,r.y+10,clipped(lines[i].second,r.w-165,i==5?1:2),i==5?1:2);}
        if(!isNsf()){button({b.x,b.y+b.h-38,205,34},profileActive?"Save profile":"Create profile",true);if(profileActive)button({b.x+217,b.y+b.h-38,185,34},"Use global defaults");}
    }else if(screenMode==SCREEN_INPUT_DIAGNOSTICS){
        text(b.x,b.y,"Input Test",4);text(b.x,b.y+47,"Live host input. Emulation stays suspended.",2,true);
        int n=0;const auto* keys=keyboardState?keyboardState:sdl.GetKeyboardState(&n);if(keyboardState)n=keyboardStateCount;
        int total=fourScore()?4:hasBasic()?5:4;inputTestSlot=std::clamp(inputTestSlot,0,total-1);
        int tw=(b.w-(total-1)*8)/total;
        for(int i=0;i<total;++i)button({b.x+i*(tw+8),b.y+79,tw,32},fourScore()?"Player "+std::to_string(i+1):i<2?"Port "+std::to_string(i+1):i<4?"Expansion "+std::to_string(i-1):"Family BASIC",inputTestSlot==i);
        int slot=inputTestSlot,host=fourScore()?slot:slot%2,k=!fourScore()&&slot<4?extChoice[slot]:0;
        int kind=fourScore()?0:slot>=2?100+k:selectedPortKind(slot);bool connected=fourScore()|| (slot>=2?k!=0:portConnected[slot]);
        SDL_Rect r{b.x,b.y+122,b.w,std::max(160,b.h-208)};fillUi(sdl,renderer,r,t.panel);borderUi(sdl,renderer,r,t.border);
        text(r.x+14,r.y+13,slot==4?"Family BASIC keyboard":input_ui::device(kind).name,3);
        text(r.x+14,r.y+42,slot==4?"Keyboard capture preview":connected?assignedControllerName(host):"No accessory connected",1,true);
        auto down=[&](int key,const PadBinding& pad,int port){return (keys&&key>0&&key<n&&keys[key])||padBindingDown(port,pad);};
        auto keyDown=[&](int key,const PadBinding& pad){return down(key,pad,host);};
        auto padDown=[&](int i,int port){return down(controllerKeys[port][i],controllerPadBindings[port][i],port);};
        auto extra=[&](int i){return keyDown(extKeys[slot][i],extPads[slot][i]);};
        auto indicator=[&](int index,const std::string& label,bool active,int cols=4,int height=36,int offset=70){
            int width=(r.w-24)/cols;SDL_Rect cell{r.x+12+(index%cols)*width,r.y+offset+(index/cols)*height,width-5,height-5};
            fillUi(sdl,renderer,cell,active?t.selected:t.field);borderUi(sdl,renderer,cell,active?t.success:t.border);text(cell.x+6,cell.y+7,clipped(label,cell.w-12,1),1,!active);
        };
        int mx=mouseX,my=mouseY;auto buttons=sdl.GetMouseState(nullptr,nullptr);
        if(fourScore()){const char* names[]={"Up","Down","Left","Right","A","B","Start","Select"};for(int i=0;i<8;++i)indicator(i,names[i],padDown(i,host),4,48);}
        else if(slot==4){for(int i=0;i<72;++i){int key=basicMap[i];indicator(i,scancodeName(SDL_Scancode(key)),keys&&key>0&&key<n&&keys[key],12,27);}}
        else if(!connected)text(r.x+14,r.y+79,"Connect a device in Input Configuration.",2,true);
        else if(slot<2&&portMat[slot])for(int i=0;i<12;++i)indicator(i,"Sensor "+std::to_string(i+1),keyDown(matKeys[slot][i],matPadBindings[slot][i]),4,44);
        else if(k==9){for(int i=0;i<6;++i)indicator(i,"Buzzer "+std::to_string(i+1),extra(i+4),3,58);}
        else if(k==10){for(int i=0;i<24;++i)indicator(i,scancodeName(SDL_Scancode(pianoKeys[i])),keys&&pianoKeys[i]<n&&keys[pianoKeys[i]],12,56);indicator(0,"Sustain (Space)",keys&&SDL_SCANCODE_SPACE<n&&keys[SDL_SCANCODE_SPACE],4,36,190);}
        else if(k>=11&&k<=13){
            int count=k>=12?2:1,low=extOptions[slot]==1?0:extOptions[slot]==2?164:196,high=extOptions[slot]==1?511:484;
            for(int i=0;i<count;++i){int port=count==2?i:host;SDL_Rect field{r.x+15,r.y+75+i*84,r.w-30,24};
                if(i==0&&extMouseSlot==slot&&pointInRect(mx,my,field))testPaddle[i]=low+(mx-field.x)*(high-low)/std::max(1,field.w-1);
                else testPaddle[i]=std::clamp(testPaddle[i]+(padDown(3,port)?6:0)-(padDown(2,port)?6:0),low,high);
                fillUi(sdl,renderer,field,t.field);borderUi(sdl,renderer,field,t.border);int marker=field.x+(field.w-10)*(testPaddle[i]-low)/std::max(1,high-low);
                fillUi(sdl,renderer,{marker,field.y+2,10,field.h-4},t.accent);
                text(field.x,field.y+30,"Paddle "+std::to_string(i+1)+" / "+std::to_string(testPaddle[i])+(padDown(4,port)||(i==0&&slot==extMouseSlot&&(buttons&1)&&pointInRect(mx,my,field))?" / Trigger held":""),1,true);
            }
        }else if((slot<2&&portZapper[slot])||isExtPointer(k)){
            bool zap=slot<2&&portZapper[slot],mouse=zap||slot==extMouseSlot;
            SDL_Rect field{r.x+12,r.y+70,r.w-24,90};fillUi(sdl,renderer,field,t.field);borderUi(sdl,renderer,field,t.border);
            bool inside=mouse&&pointInRect(mx,my,field);
            if(inside){int gx=(mx-field.x)*NES_W/field.w,gy=(my-field.y)*NES_H/field.h;if(zap)adjustZapperAim(gx,gy);int tx=field.x+gx*field.w/NES_W,ty=field.y+gy*field.h/NES_H;
                sdl.SetRenderDrawColor(renderer,t.accent.r,t.accent.g,t.accent.b,255);sdl.RenderDrawLine(renderer,tx-5,ty,tx+5,ty);sdl.RenderDrawLine(renderer,tx,ty-5,tx,ty+5);
                text(field.x+8,field.y+6,"X "+std::to_string(gx)+" / Y "+std::to_string(gy),1,true);
            }else text(field.x+8,field.y+30,mouse?"Move pointer into test area":"System mouse assigned to another connection",1,true);
            indicator(0,zap?"Trigger":"Left",(!zap&&padDown(4,host))||(inside&&(buttons&1)),4,34,170);
            if(!zap)indicator(1,"Right",padDown(5,host)||(inside&&(buttons&4)),4,34,170);
            if(k>=14)indicator(2,"Middle",extra(0)||(inside&&(buttons&2)),4,34,170);
            if(k==8)for(int i=0;i<4;++i)indicator(i,std::string("AXLR").substr(i,1),extra(i),4,34,207);
        }else{
            const char* names[]={"Up","Down","Left","Right","A","B","Start","Select"};
            for(int i=0;i<(consoleModel()==2&&slot==1?6:8);++i)indicator(i,k==1&&i==4?"B":k==1&&i==5?"Y":names[i],padDown(i,host),4,48);
            if(consoleModel()==2&&slot==1)indicator(8,"Microphone",microphoneDown(),4,48);
            if(k==1)for(int i=0;i<4;++i)indicator(8+i,std::string("AXLR").substr(i,1),extra(i),4,48);
        }
        if(slot<2&&portZapper[slot]){button({b.x,b.y+b.h-78,150,32},"Zapper X: "+std::to_string(zapperOffsetX));button({b.x+162,b.y+b.h-78,150,32},"Zapper Y: "+std::to_string(zapperOffsetY));button({b.x+324,b.y+b.h-78,150,32},"Reset offset");}
        if(inputTestTechnical){std::string raw="Host gamepads: "+std::to_string(controllers.size())+" | Mouse buttons: "+std::to_string(buttons)+" | Pointer: "+std::to_string(mx)+","+std::to_string(my);
            text(r.x+12,r.y+r.h-19,clipped(raw,r.w-24,1),1,true);}
        button({b.x,b.y+b.h-38,200,34},"Input Configuration",true);button({b.x+210,b.y+b.h-38,150,34},"Technical details",inputTestTechnical);button({b.x+b.w-140,b.y+b.h-38,140,34},"Return");
    }else if(screenMode==SCREEN_PERFORMANCE)drawPerformance(w,h);
}
void App::drawPerformance(int w,int h){
    using namespace workspace_ui;auto b=body(w,h);auto t=desktop::theme();
    drawText(sdl,renderer,b.x,b.y,"Performance monitor",4,232,239,245);
    drawText(sdl,renderer,b.x,b.y+48,"Latest gameplay measurements; paused while this screen is open.",2,184,210,232);
    double total=0,maximum=0;
    for(size_t i=0;i<costCount;++i){total+=frameCosts[i];maximum=std::max(maximum,frameCosts[i]);}
    char v[128];std::snprintf(v,sizeof(v),"%.2f ms",costCount?total/costCount:0);
    const std::string values[]={costCount?v:"No samples",std::to_string(int(actualSpeedMultiplier*100))+"%",std::to_string(missedDeadlines)};
    const char* labels[]={"Mean frame wall cost","Observed speed (last)","Missed pacing deadlines"};
    int cw=(b.w-24)/3;for(int i=0;i<3;++i){SDL_Rect r{b.x+i*(cw+12),b.y+83,cw,86};fillUi(sdl,renderer,r,t.panel);drawText(sdl,renderer,r.x+10,r.y+12,clipped(labels[i],cw-20),1,184,210,232);drawText(sdl,renderer,r.x+10,r.y+35,values[i],3,232,239,245);}
    SDL_Rect g{b.x,b.y+189,b.w,184};fillUi(sdl,renderer,g,t.panel);borderUi(sdl,renderer,g,t.border);
    double budget=1000.0/std::max(1.,ciphernes_get_nominal_frame_rate(core)),range=std::max(budget*1.25,maximum);
    auto lineY=[&](double v){return g.y+g.h-18-int((g.h-36)*v/range);};
    sdl.SetRenderDrawColor(renderer,t.accent.r,t.accent.g,t.accent.b,255);sdl.RenderDrawLine(renderer,g.x+12,lineY(budget),g.x+g.w-12,lineY(budget));
    if(costCount>1){sdl.SetRenderDrawColor(renderer,t.success.r,t.success.g,t.success.b,255);auto at=[&](size_t i){return frameCosts[(costIndex-costCount+i)%frameCosts.size()];};for(size_t i=1;i<costCount;++i)sdl.RenderDrawLine(renderer,g.x+12+int((g.w-24)*(i-1)/(costCount-1)),lineY(at(i-1)),g.x+12+int((g.w-24)*i/(costCount-1)),lineY(at(i)));}
    std::snprintf(v,sizeof(v),"Frame budget %.2f ms / Rewind %zu frames, %.1f MiB",budget,rewindHistory.size(),rewindHistory.usedBytes()/1048576.0);drawText(sdl,renderer,b.x,b.y+389,v,2,184,210,232);
    std::snprintf(v,sizeof(v),"Presentation %.1f FPS / Empty audio queue observations %llu",measuredPresentationFps,(unsigned long long)emptyQueueSamples);drawText(sdl,renderer,b.x,b.y+414,v,1,184,210,232);
    auto r=SDL_Rect{b.x,b.y+b.h-38,200,34};drawButton(sdl,renderer,r,perfOverlay?"Hide play overlay":"Show play overlay",pointInRect(mouseX,mouseY,r));
}
void App::workspaceClick(int x,int y,int w,int h){
    if(actionPage()&&actionPageClick(x,y,w,h))return;
    auto& library=viewLibrary();auto& entries=screenMode==SCREEN_NSF_LIBRARY&&musicRecentView?musicLibrary.recent:library.entries; auto& libraryGrid=screenMode==SCREEN_NSF_LIBRARY?musicGrid:demoWorkspaceView()?gbGrid:this->libraryGrid;auto& libraryFavourites=screenMode==SCREEN_NSF_LIBRARY?musicFavourites:demoWorkspaceView()?gbFavourites:this->libraryFavourites;
    using namespace workspace_ui;
    if(sidebarClick(x,y,w,h)){lastLibraryPath.clear();return;}
    auto launch=[&](const desktop::GameEntry& e,SDL_Rect r){
        if(x>=r.x+r.w-34&&y>=r.y+r.h-30){
            lastLibraryPath.clear();if(!library.favourites.erase(e.hash))library.favourites.insert(e.hash);library.save();if(libraryFavourites)refreshLibraryFilter();
        }else{if(desktop::isGameBoy(e)){launchLibraryEntry(e);return;}auto path=e.path;std::error_code ec;if(!std::filesystem::is_regular_file(path,ec)&&!e.hash.empty())for(const auto& candidate:entries)if(candidate.hash==e.hash&&std::filesystem::is_regular_file(candidate.path,ec)){path=candidate.path;break;}loadRom(path,screenMode==SCREEN_NSF_LIBRARY,screenMode!=SCREEN_NSF_LIBRARY);}
    };
    if(screenMode==SCREEN_HOME){
        if(pointInRect(x,y,action(w,h,0)))dispatchCommand(CMD_LOAD_ROM);
        else if(pointInRect(x,y,{action(w,h,1).x,action(w,h,1).y,174,36})){if(romLoaded&&!kioskActive())returnToGame();}
        else if(pointInRect(x,y,closeRom(w,h))){if(romLoaded&&!kioskActive())dispatchCommand(CMD_CLOSE_ROM);}
        else if(pointInRect(x,y,{body(w,h).x,body(w,h).y+129,350,24})){if(ggRomAvailable)dispatchCommand(CMD_BOOT_GG);}
        else if(pointInRect(x,y,{body(w,h).x,body(w,h).y+165,194,34}))dispatchCommand(CMD_OPEN_DUAL);
        else if(pointInRect(x,y,{body(w,h).x+206,body(w,h).y+165,130,34}))dispatchCommand(CMD_LOAD_NSF);
        else if(pointInRect(x,y,{body(w,h).x+348,body(w,h).y+165,100,34}))dispatchCommand(CMD_QUIT);
        else if(romLoaded&&ciphernes_is_fds(core)&&pointInRect(x,y,{body(w,h).x+460,body(w,h).y+165,112,34}))dispatchCommand(CMD_FDS_EJECT);
        else if(romLoaded&&ciphernes_is_fds(core)&&pointInRect(x,y,{body(w,h).x+580,body(w,h).y+165,112,34}))dispatchCommand(CMD_FDS_NEXT_SIDE);
        else for(int i=0;i<3&&i<int(library.recent.size());++i){auto r=homeCard(w,h,i);if(pointInRect(x,y,r)){launch(library.recent[i],r);return;}}
    }else if(screenMode==SCREEN_LIBRARY||screenMode==SCREEN_NSF_LIBRARY||screenMode==SCREEN_DEMOBOY){
        if(screenMode==SCREEN_DEMOBOY){
            const int commands[]={CMD_LOAD_GB,CMD_DEMOBOY_RETURN,CMD_DEMOBOY_CLOSE};
            for(int i=0;i<3;++i)if(pointInRect(x,y,demoAction(w,h,i))){dispatchCommand(commands[i]);return;}
        }
        if(screenMode==SCREEN_LIBRARY&&libraryFocus>=0&&libraryFocus<int(libraryFiltered.size())&&mediaStripClick(desktop::mediaKey(entries[libraryFiltered[libraryFocus]]),preview(w,h),x,y,false))return;
        if(screenMode==SCREEN_NSF_LIBRARY&&pointInRect(x,y,libraryAction(w,h,4))){musicRecentView=true;musicFavourites=false;refreshLibraryFilter();}
        else if(pointInRect(x,y,libraryAction(w,h,0))||pointInRect(x,y,libraryAction(w,h,1))){bool wasRecent=screenMode==SCREEN_NSF_LIBRARY&&musicRecentView;if(wasRecent)musicRecentView=false;bool fav=pointInRect(x,y,libraryAction(w,h,1));if(wasRecent||fav!=libraryFavourites){libraryFavourites=fav;refreshLibraryFilter(!wasRecent);saveInputBindings();}}
        else if(pointInRect(x,y,libraryAction(w,h,2))||pointInRect(x,y,libraryAction(w,h,3))){bool grid=pointInRect(x,y,libraryAction(w,h,2));if(grid!=libraryGrid){libraryGrid=grid;refreshLibraryFilter(true);saveInputBindings();}}
        else if(screenMode!=SCREEN_DEMOBOY&&library.roots.empty()&&!library.scanning()&&pointInRect(x,y,{body(w,h).x,body(w,h).y+236+libraryShift(w),225,34}))dispatchCommand(screenMode==SCREEN_NSF_LIBRARY?CMD_NSF_FOLDERS:CMD_LIBRARY_FOLDERS);
        else if((screenMode==SCREEN_LIBRARY||screenMode==SCREEN_DEMOBOY)&&!library.collections.empty()&&pointInRect(x,y,{search(w,h).x+search(w,h).w-182,search(w,h).y,182,38})){
                std::vector<std::string> names{""};for(auto& c:library.collections)if(!c.second.empty())names.push_back(c.second);
                std::sort(names.begin(),names.end());names.erase(std::unique(names.begin(),names.end()),names.end());
                auto at=std::find(names.begin(),names.end(),collectionFilter);collectionFilter=at==names.end()||++at==names.end()?"":*at;refreshLibraryFilter();
        }
        else if(pointInRect(x,y,search(w,h)))beginText(true);
        else{
            beginText(false);int per=pageSize(w,h,libraryGrid);
            auto b=body(w,h);
            if((screenMode==SCREEN_LIBRARY||screenMode==SCREEN_DEMOBOY)&&pointInRect(x,y,{b.x+92,b.y+b.h-38,138,34})){
                if(libraryFocus>=0&&libraryFocus<int(libraryFiltered.size())){selectedLibrary=int(libraryFiltered[libraryFocus]);navigateWorkspace(screenMode==SCREEN_DEMOBOY?SCREEN_DEMOBOY_DETAIL:SCREEN_LIBRARY_DETAIL);}else toast("Select a game first");
            }else if(pointInRect(x,y,pager(w,h,false))){libraryPage=std::max(0,libraryPage-1);clearArtwork();}
            else if(pointInRect(x,y,pager(w,h,true))){libraryPage=std::min(std::max(0,(int(libraryFiltered.size())-1)/per),libraryPage+1);clearArtwork();}
            else for(int i=0;i<per&&libraryPage*per+i<int(libraryFiltered.size());++i){auto r=entry(w,h,libraryGrid,i);if(pointInRect(x,y,r)){int index=libraryPage*per+i;auto& e=entries[libraryFiltered[index]];
                    if(x>=r.x+r.w-34&&y>=r.y+r.h-30)launch(e,r);
                    else if(screenMode==SCREEN_NSF_LIBRARY){launch(e,r);}else {auto now=sdl.GetTicks();if(libraryFocus==index&&lastLibraryPath==desktop::libraryEntryKey(e)&&Uint32(now-lastLibraryClick)<=450){lastLibraryPath.clear();launchLibraryEntry(e);}else{libraryFocus=index;selectedLibrary=int(libraryFiltered[index]);lastLibraryPath=desktop::libraryEntryKey(e);lastLibraryClick=now;}}return;}}
        }
    }else if((screenMode==SCREEN_LIBRARY_DETAIL||screenMode==SCREEN_DEMOBOY_DETAIL)&&selectedLibrary>=0&&selectedLibrary<int(entries.size())){
        auto b=body(w,h);auto& e=entries[selectedLibrary];
        if(pointInRect(x,y,{b.x,b.y+218,b.w,38})){collectionEdit=library.collections.count(e.hash)?library.collections.at(e.hash):"";collectionEditing=true;if(sdl.StartTextInput)sdl.StartTextInput();}
        else if(pointInRect(x,y,{b.x,b.y+272,150,36})){launchLibraryEntry(e);}
        else if(pointInRect(x,y,{b.x+162,b.y+272,150,36})){if(!library.favourites.erase(e.hash))library.favourites.insert(e.hash);library.save();}
        else if(pointInRect(x,y,{b.x+324,b.y+272,170,36})){mediaHash=desktop::mediaKey(e);mediaMode=3;mediaKind=0;mediaIndex=0;}
        else {for(int i=0;i<4;++i)if(pointInRect(x,y,detailImport(w,h,i))){importMedia(desktop::mediaKey(e),desktop::MediaKind(i));return;}mediaStripClick(desktop::mediaKey(e),detailMedia(w,h),x,y,true);}
    }else if(screenMode==SCREEN_SAVE_MANAGER&&romLoaded){
        auto b=body(w,h);
        if(pointInRect(x,y,{b.x+b.w-354,b.y+42,110,32})){saveDataAction(CMD_SAVE_IMPORT);return;}
        if(pointInRect(x,y,{b.x+b.w-236,b.y+42,110,32})){saveDataAction(CMD_SAVE_EXPORT);return;}
        if(pointInRect(x,y,{b.x+b.w-118,b.y+42,118,32})){saveDataAction(CMD_SAVE_BACKUP);return;}
        for(int i=0;i<5;++i)if(pointInRect(x,y,slot(w,h,i))){dispatchCommand(CMD_STATE_SLOT_1+i);confirmOverwrite=false;return;}
        if(pointInRect(x,y,slotSave(w,h))){if(slotPresent[stateSlot-1]&&!confirmOverwrite){confirmOverwrite=true;return;}saveState();confirmOverwrite=false;refreshSlots();}
        else if(pointInRect(x,y,slotLoad(w,h))){loadState();confirmOverwrite=false;}else if(pointInRect(x,y,{b.x+344,b.y+b.h-38,175,34}))dispatchCommand(CMD_LOAD_RECOVERY);
    }else if(screenMode==SCREEN_ROM_DETAILS&&romLoaded&&!isNsf()){auto b=body(w,h);if(pointInRect(x,y,{b.x,b.y+b.h-38,205,34}))dispatchCommand(CMD_PROFILE_SAVE);else if(pointInRect(x,y,{b.x+217,b.y+b.h-38,185,34}))dispatchCommand(CMD_PROFILE_CLEAR);
    }else if(screenMode==SCREEN_INPUT_DIAGNOSTICS){auto b=body(w,h);int total=fourScore()?4:hasBasic()?5:4,tw=(b.w-(total-1)*8)/total;
        for(int i=0;i<total;++i)if(pointInRect(x,y,{b.x+i*(tw+8),b.y+79,tw,32})){inputTestSlot=i;return;}
        if(inputTestSlot<2&&portZapper[inputTestSlot]&&pointInRect(x,y,{b.x,b.y+b.h-78,150,32})){zapperOffsetX=zapperOffsetX>=16?-16:zapperOffsetX+4;saveInputBindings();}
        else if(inputTestSlot<2&&portZapper[inputTestSlot]&&pointInRect(x,y,{b.x+162,b.y+b.h-78,150,32})){zapperOffsetY=zapperOffsetY>=16?-16:zapperOffsetY+4;saveInputBindings();}
        else if(inputTestSlot<2&&portZapper[inputTestSlot]&&pointInRect(x,y,{b.x+324,b.y+b.h-78,150,32})){zapperOffsetX=zapperOffsetY=0;saveInputBindings();}
        else if(pointInRect(x,y,{b.x,b.y+b.h-38,200,34})){if(!pageOrigins.empty()&&pageOrigins.back().screen==SCREEN_CONTROLLER)returnPage();else{dispatchCommand(!fourScore()&&inputTestSlot>=2&&inputTestSlot<4?CMD_EXTENDED_INPUTS:CMD_CONFIG_CONTROLLER_INPUT);if(fourScore())fourScorePlayer=inputTestSlot;else if(inputTestSlot<2)controllerTab=inputTestSlot;else if(inputTestSlot<4)extSelected=inputTestSlot;}}
        else if(pointInRect(x,y,{b.x+210,b.y+b.h-38,150,34}))inputTestTechnical=!inputTestTechnical;else if(pointInRect(x,y,{b.x+b.w-140,b.y+b.h-38,140,34}))returnPage();}
    else if(screenMode==SCREEN_PERFORMANCE){auto b=body(w,h);if(pointInRect(x,y,{b.x,b.y+b.h-38,200,34}))dispatchCommand(CMD_UI_PERF_OVERLAY);}
}
bool App::workspaceKey(const SDL_KeyboardEvent& ev){
    if(actionPage()&&actionPageKey(ev))return true;
    auto& library=viewLibrary();auto& entries=screenMode==SCREEN_NSF_LIBRARY&&musicRecentView?musicLibrary.recent:library.entries; auto& libraryGrid=screenMode==SCREEN_NSF_LIBRARY?musicGrid:demoWorkspaceView()?gbGrid:this->libraryGrid;auto& libraryFavourites=screenMode==SCREEN_NSF_LIBRARY?musicFavourites:demoWorkspaceView()?gbFavourites:this->libraryFavourites;
    using namespace workspace_ui;auto key=ev.keysym.scancode;bool ctrl=ev.keysym.mod&KMOD_CTRL;
    if(ctrl&&key==SDL_SCANCODE_O){dispatchCommand(demoWorkspaceView()?CMD_LOAD_GB:CMD_LOAD_ROM);return true;}
    if(ctrl&&key==SDL_SCANCODE_F1){openSidebar();return true;}
    if(collectionEditing){
        if(key==SDL_SCANCODE_ESCAPE){collectionEditing=false;if(sdl.StopTextInput)sdl.StopTextInput();}
        else if(key==SDL_SCANCODE_RETURN){if(selectedLibrary>=0&&selectedLibrary<int(entries.size())){auto hash=entries[selectedLibrary].hash;if(collectionEdit.empty())library.collections.erase(hash);else library.collections[hash]=collectionEdit;library.save();}collectionEditing=false;if(sdl.StopTextInput)sdl.StopTextInput();}
        else if(key==SDL_SCANCODE_BACKSPACE&&!collectionEdit.empty()){size_t cut=collectionEdit.size()-1;while(cut&&((unsigned char)collectionEdit[cut]&0xc0)==0x80)--cut;collectionEdit.resize(cut);}
        return true;
    }
    if(key==SDL_SCANCODE_ESCAPE){if(librarySearchActive){beginText(false);return true;}if(screenMode==SCREEN_HOME){if(romLoaded&&!kioskActive())returnToGame();}else if(screenMode==SCREEN_LIBRARY||screenMode==SCREEN_NSF_LIBRARY||screenMode==SCREEN_DEMOBOY)navigateWorkspace(SCREEN_HOME);else returnPage();return true;}
    if(screenMode==SCREEN_INPUT_DIAGNOSTICS&&key==SDL_SCANCODE_TAB){int n=fourScore()?4:hasBasic()?5:4;inputTestSlot=(inputTestSlot+n+((ev.keysym.mod&(KMOD_LSHIFT|KMOD_RSHIFT))?-1:1))%n;uiDirty=true;return true;}
    if(screenMode==SCREEN_LIBRARY||screenMode==SCREEN_NSF_LIBRARY||screenMode==SCREEN_DEMOBOY){
        if(ctrl&&(key==SDL_SCANCODE_1||key==SDL_SCANCODE_2||key==SDL_SCANCODE_G||key==SDL_SCANCODE_L)){if(key==SDL_SCANCODE_1||key==SDL_SCANCODE_2){if(screenMode==SCREEN_NSF_LIBRARY)musicRecentView=false;libraryFavourites=key==SDL_SCANCODE_2;}else libraryGrid=key==SDL_SCANCODE_G;refreshLibraryFilter(true);saveInputBindings();return true;}
        if(ctrl&&key==SDL_SCANCODE_F){beginText(true);return true;}
        if((screenMode==SCREEN_LIBRARY||screenMode==SCREEN_DEMOBOY)&&key==SDL_SCANCODE_F10&&(ev.keysym.mod&(KMOD_LSHIFT|KMOD_RSHIFT))&&libraryFocus>=0&&libraryFocus<int(libraryFiltered.size())){int w=0,h=0;uiDimensions(w,h);auto r=entry(w,h,libraryGrid,libraryFocus%pageSize(w,h,libraryGrid));libraryContext(r.x+12,r.y+12,w,h);return true;}
        if(librarySearchActive){
            if(key==SDL_SCANCODE_BACKSPACE&&!librarySearch.empty()){size_t cut=librarySearch.size()-1;while(cut&&((unsigned char)librarySearch[cut]&0xc0)==0x80)--cut;librarySearch.resize(cut);}
            else if(key==SDL_SCANCODE_RETURN)beginText(false);
            else if(!sdl.StartTextInput&&librarySearch.size()<128&&!ctrl){
                if(key>=SDL_SCANCODE_A&&key<=SDL_SCANCODE_Z)librarySearch+=char('a'+key-SDL_SCANCODE_A);
                else if(key>=SDL_SCANCODE_1&&key<=SDL_SCANCODE_9)librarySearch+=char('1'+key-SDL_SCANCODE_1);
                else if(key==SDL_SCANCODE_0)librarySearch+='0';else if(key==SDL_SCANCODE_SPACE)librarySearch+=' ';else if(key==SDL_SCANCODE_MINUS)librarySearch+='-';
            }
            refreshLibraryFilter();return true;
        }
        int w=0,h=0;uiDimensions(w,h);int per=pageSize(w,h,libraryGrid);
        if(!libraryFiltered.empty()&&(key==SDL_SCANCODE_UP||key==SDL_SCANCODE_DOWN||key==SDL_SCANCODE_TAB||key==SDL_SCANCODE_LEFT||key==SDL_SCANCODE_RIGHT)){
            int delta=key==SDL_SCANCODE_UP?-(libraryGrid?columns(w):1):key==SDL_SCANCODE_DOWN?(libraryGrid?columns(w):1):key==SDL_SCANCODE_LEFT?-1:1;
            libraryFocus=libraryFocus<0?libraryPage*per:std::clamp(libraryFocus+delta,0,int(libraryFiltered.size())-1);if(libraryPage!=libraryFocus/per)clearArtwork();libraryPage=libraryFocus/per;
        }else if(key==SDL_SCANCODE_RETURN&&libraryFocus>=0&&libraryFocus<int(libraryFiltered.size())){launchLibraryEntry(entries[libraryFiltered[libraryFocus]],screenMode==SCREEN_NSF_LIBRARY,screenMode!=SCREEN_NSF_LIBRARY);}
    }else if(screenMode==SCREEN_HOME){
        int count=9+std::min(3,int(library.recent.size()));
        auto enabled=[&](int i){return ((i!=1&&i!=2)||(romLoaded&&!kioskActive()))&&(i!=3||ggRomAvailable)&&((i!=7&&i!=8)||(romLoaded&&ciphernes_is_fds(core)));};
        if(key==SDL_SCANCODE_TAB||key==SDL_SCANCODE_LEFT||key==SDL_SCANCODE_RIGHT||key==SDL_SCANCODE_UP||key==SDL_SCANCODE_DOWN){int delta=key==SDL_SCANCODE_LEFT||key==SDL_SCANCODE_UP||(ev.keysym.mod&(KMOD_LSHIFT|KMOD_RSHIFT))?-1:1;if(homeFocus<0&&delta<0)homeFocus=0;for(int i=0;i<count;++i){homeFocus=(homeFocus+delta+count)%count;if(enabled(homeFocus))break;}}
        else if(key==SDL_SCANCODE_RETURN){if(homeFocus==0||(homeFocus<0&&!romLoaded))dispatchCommand(CMD_LOAD_ROM);else if((homeFocus==1||homeFocus<0)&&!kioskActive())returnToGame();else if(homeFocus>=2&&homeFocus<=8&&enabled(homeFocus)){const int commands[]={CMD_CLOSE_ROM,CMD_BOOT_GG,CMD_OPEN_DUAL,CMD_LOAD_NSF,CMD_QUIT,CMD_FDS_EJECT,CMD_FDS_NEXT_SIDE};dispatchCommand(commands[homeFocus-2]);}else if(homeFocus>=9&&homeFocus-9<int(library.recent.size())){auto path=library.recent[homeFocus-9].path;loadRom(path,false,true);}}

    }
    else if(screenMode==SCREEN_SAVE_MANAGER&&romLoaded){if(key>=SDL_SCANCODE_1&&key<=SDL_SCANCODE_5){dispatchCommand(CMD_STATE_SLOT_1+key-SDL_SCANCODE_1);confirmOverwrite=false;}else if(key==SDL_SCANCODE_F8)loadState();else if(key==SDL_SCANCODE_F5){int w=0,h=0;uiDimensions(w,h);auto r=slotSave(w,h);workspaceClick(r.x+4,r.y+4,w,h);}}
    return true;
}

void App::clearSlots(){for(auto& t:slotTexture)if(t){sdl.DestroyTexture(t);t=nullptr;}slotPresent.fill(false);slotDates.fill("");}
void App::refreshSlots(){
    clearSlots();if(!romLoaded)return;
    for(int i=0;i<5;++i){
        auto path=workspace_ui::statePath(romBase,i+1);std::error_code ec;auto sz=std::filesystem::file_size(path,ec);
        if(ec||sz<10||sz>64ull*1024*1024)continue;
        slotPresent[i]=true;
        auto stamp=std::filesystem::last_write_time(path,ec);
        if(!ec){auto wall=std::chrono::time_point_cast<std::chrono::system_clock::duration>(stamp-std::filesystem::file_time_type::clock::now()+std::chrono::system_clock::now());auto tt=std::chrono::system_clock::to_time_t(wall);char buf[32];if(auto* tm=std::localtime(&tt)){std::strftime(buf,sizeof(buf),"%Y-%m-%d %H:%M",tm);slotDates[i]=buf;}}
        auto bytes=readBinary(path);if(bytes.size()<10)continue;
        uint64_t ss=readU32BE(bytes.data()+2),rs=readU32BE(bytes.data()+6);
        if(ss+rs+10>bytes.size()||rs<24)continue;
        size_t meta=bytes.size()-rs;
        if(std::memcmp(bytes.data()+meta,"CNSSM02!",8))continue;
        uint64_t name=readU32LE(bytes.data()+meta+8),image=readU32LE(bytes.data()+meta+12);
        if(name+image+24>rs||name!=romBase.size()||std::memcmp(bytes.data()+meta+24,romBase.data(),name))continue;
        auto first=bytes.begin()+meta+24+name;std::vector<uint8_t> encoded(first,first+image),decoded;
        if(!ciphernes_rewind::unpack(encoded,decoded,NES_W*NES_H*4))continue;
        auto* texture=sdl.CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,NES_W,NES_H);
        if(texture&&sdl.UpdateTexture(texture,nullptr,decoded.data(),NES_W*4)==0)slotTexture[i]=texture;
        else if(texture)sdl.DestroyTexture(texture);
    }
}

void App::beginText(bool on){librarySearchActive=on;if(on){if(sdl.StartTextInput)sdl.StartTextInput();}else if(sdl.StopTextInput)sdl.StopTextInput();}
void App::clearArtwork(){libraryImagePaths.clear();for(auto& a:artwork)if(a.second.texture)sdl.DestroyTexture(a.second.texture);artwork.clear();artUse.clear();artBytes=0;}
void App::commitPlaytime(){
    if(pendingPlaySeconds>=1&&!currentGame.hash.empty()){
        auto& index=currentGame.format=="NSF"?musicLibrary:currentGame.format.rfind("GB:",0)==0?gbLibrary:library;index.playSeconds[currentGame.hash]+=uint64_t(pendingPlaySeconds);index.save();
    }
    pendingPlaySeconds-=std::floor(pendingPlaySeconds);
}
void App::importArtwork(){auto& index=viewLibrary();if(selectedLibrary>=0&&selectedLibrary<int(index.entries.size()))importMedia(desktop::mediaKey(index.entries[selectedLibrary]),desktop::Box);}
#include "MediaScreens.inc"
void App::activatePresentationProfile(){
    auto& index=desktop::isGameBoy(currentGame)?gbLibrary:library;auto p=index.profiles.find(currentGame.hash);profileActive=romLoaded&&!isNsf()&&p!=index.profiles.end();
    if(profileActive)activeProfile=p->second;applyVideoFilter();
}
void App::persistPresentation(){
    if(profileActive){auto& index=desktop::isGameBoy(currentGame)?gbLibrary:library;index.profiles[currentGame.hash]=activeProfile;if(!index.save())toast("Could not save presentation profile");}
    else if(!saveInputBindings())toast("Could not save presentation settings");
}
void App::applyVideoFilter(){
    if(sdl.SetTextureScaleMode&&texture)sdl.SetTextureScaleMode(texture,filterNow()?1:0);
    else if(filterNow()){if(profileActive)activeProfile.linear=false;else linearFilter=false;toast("Linear filtering unavailable on this SDL runtime");}
}
void App::pickAudioDevice(bool cycle){
    if(romLoaded){toast("Close the ROM before changing audio output");return;}
    if(!sdl.GetNumAudioDevices||!sdl.GetAudioDeviceName){toast("Device selection unavailable");return;}
    std::vector<std::string> names{""};int n=sdl.GetNumAudioDevices(0);
    for(int i=0;i<n;++i)if(auto* name=sdl.GetAudioDeviceName(i,0))names.emplace_back(name);
    auto current=std::find(names.begin(),names.end(),preferredAudio);auto next=cycle?(current==names.end()||++current==names.end()?names.front():*current):preferredAudio;
    SDL_AudioSpec want{},got{};want.freq=audioSampleRate;want.format=SDL_AUDIO_S16SYS;want.channels=1;want.samples=latencySamples;
    // Some backends allow only one open playback device. Close, try the
    // requested configuration, then restore the original if opening fails.
    if(audioDevice)sdl.CloseAudioDevice(audioDevice);actualLatencySamples=0;
    audioDevice=sdl.OpenAudioDevice(next.empty()?nullptr:next.c_str(),0,&want,&got,SDL_AUDIO_ALLOW_FREQUENCY_CHANGE|SDL_AUDIO_ALLOW_SAMPLES_CHANGE);
    if(audioDevice){preferredAudio=next;audioSampleRate=got.freq;actualLatencySamples=got.samples;ciphernes_set_audio_sample_rate(core,audioSampleRate);sdl.PauseAudioDevice(audioDevice,0);toast("Audio: "+(next.empty()?"System default":next));}
    else {audioDevice=sdl.OpenAudioDevice(nullptr,0,&want,&got,SDL_AUDIO_ALLOW_FREQUENCY_CHANGE|SDL_AUDIO_ALLOW_SAMPLES_CHANGE);preferredAudio.clear();if(audioDevice){audioSampleRate=got.freq;actualLatencySamples=got.samples;ciphernes_set_audio_sample_rate(core,audioSampleRate);sdl.PauseAudioDevice(audioDevice,0);}toast("Requested output unavailable; tried default");}
    saveInputBindings();
}
// Sidecar keeps the historical NSS envelope and paths unchanged. An absent
// sidecar is an explicitly legacy/unidentified file; a present mismatch is
// never silently ignored. Checksums detect corruption, not malicious authors.
bool App::saveStateIdentity(const std::string& path,const std::vector<unsigned char>& data){
    if(currentGame.hash.size()!=64)return false;
    std::string record="CIPHERNES_STATE_ID_1\n"+currentGame.hash+"\n"+ciphernes_image::sha256(data.data(),data.size())+"\n";
    auto dest=path+".identity";std::vector<unsigned char> bytes(record.begin(),record.end());
    return writeBinary(dest+".tmp",bytes)&&std::rename((dest+".tmp").c_str(),dest.c_str())==0;
}
int App::checkStateIdentity(const std::string& path,const std::vector<unsigned char>& data)const{
    const auto identity=path+".identity";if(!fileExists(identity))return 0;
    std::error_code ec;auto size=std::filesystem::file_size(identity,ec);if(ec||size>256)return -1;
    std::ifstream f(identity);std::string marker,hash,digest;
    if(!(f>>marker>>hash>>digest)||marker!="CIPHERNES_STATE_ID_1"||hash!=currentGame.hash||
       digest!=ciphernes_image::sha256(data.data(),data.size()))return -1;
    return 1;
}
bool App::importStateFile(const std::string& source){
    if(!romLoaded||isNsf())return false;
    auto path=workspace_ui::statePath(romBase,stateSlot);
    if(fileExists(path)||fileExists(path+".identity")){toast("Select an empty slot before importing");return false;}
    std::error_code ec;auto sz=std::filesystem::file_size(source,ec);
    if(ec||sz<10||sz>64ull*1024*1024){toast("Invalid state file size");return false;}
    auto b=readBinary(source);const std::string marker="SAVE_STATE_NSS_CIPHERNES_JACOB_HODGKINS";
    if(b.size()<10+marker.size()||b[0]!=0||b[1]!=1||std::memcmp(b.data()+10,marker.data(),marker.size())||uint64_t(readU32BE(b.data()+2))+readU32BE(b.data()+6)+10+marker.size()!=b.size()){toast("Invalid CipherNES state envelope");return false;}
    auto check=checkStateIdentity(source,b);
    if(check<0){toast("State image or checksum mismatch");return false;}
    // Legacy files remain unidentified; never attach a guessed identity.
    if(!writeBinary(path+".tmp",b)||std::rename((path+".tmp").c_str(),path.c_str())!=0){toast("State import failed");return false;}
    if(check==1&&!saveStateIdentity(path,b)){std::remove(path.c_str());toast("State identity import failed");return false;}
    refreshSlots();toast(check==1?"State imported and identity verified":"Legacy state imported: verify original ROM before loading");return true;
}
bool App::exportStateFile(const std::string& directory){
    auto path=workspace_ui::statePath(romBase,stateSlot);
    if(!fileExists(path)){toast("No state in this slot");return false;}
    std::error_code ec;auto dst=std::filesystem::path(directory)/std::filesystem::path(path).filename();
    if(std::filesystem::exists(dst,ec)||std::filesystem::exists(dst.string()+".identity",ec)){toast("Export failed (no overwrite)");return false;}
    bool hasIdentity=fileExists(path+".identity");
    if(hasIdentity&&checkStateIdentity(path,readBinary(path))<0){toast("State identity mismatch");return false;}
    if(!std::filesystem::copy_file(path,dst,std::filesystem::copy_options::none,ec)){toast("State export failed");return false;}
    if(hasIdentity&&!std::filesystem::copy_file(path+".identity",dst.string()+".identity",std::filesystem::copy_options::none,ec)){
        std::filesystem::remove(dst,ec);toast("Identity export failed");return false;
    }
    toast(hasIdentity?"State and image identity exported":"Legacy state exported without identity");return true;
}
void App::saveDataAction(int cmd){
    if(!romLoaded||isNsf())return;nesui::NativeChooser chooser;
    auto path=workspace_ui::statePath(romBase,stateSlot);
    if(cmd==CMD_SAVE_IMPORT){
        if(fileExists(path)){toast("Select an empty slot before importing");return;}
        auto pick=chooser.choose("Import CipherNES state",{},false,{"*.nss"});
        if(pick.result==nesui::NativeChoice::Selected)importStateFile(pick.path.string());
    }else{
        if(cmd==CMD_SAVE_EXPORT&&!fileExists(path)){toast("No state in this slot");return;}
        auto pick=chooser.choose(cmd==CMD_SAVE_EXPORT?"Export state to folder":"Backup battery saves to folder",{},true);
        if(pick.result!=nesui::NativeChoice::Selected)return;
        if(cmd==CMD_SAVE_EXPORT){exportStateFile(pick.path.string());return;}
        // Persist live battery RAM through the existing save path first.
        if(captureState(true).empty()){toast("Could not flush current battery save");return;}
        std::error_code ec;
        auto base=pick.path/("CipherNES-Saves-"+std::to_string(std::time(nullptr)));
        if(!std::filesystem::create_directory(base,ec)){toast("Backup directory unavailable");return;}
        int copied=0;for(std::filesystem::directory_iterator it("Saves",ec),end;!ec&&it!=end;it.increment(ec)){
            if(it->is_regular_file(ec)&&!it->is_symlink(ec)){std::filesystem::copy_file(it->path(),base/it->path().filename(),std::filesystem::copy_options::none,ec);if(!ec)++copied;}
        }
        toast(ec?"Partial backup - inspect destination":std::to_string(copied)+" battery save files backed up");
    }
}
