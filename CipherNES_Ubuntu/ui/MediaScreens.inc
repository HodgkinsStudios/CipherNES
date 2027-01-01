std::string App::libraryCover(const desktop::GameEntry& e,uint32_t ticks){
    if(e.format=="NSF")return {};
    using namespace desktop;
    static const MediaKind order[4][4]={{Box,desktop::Cartridge,Title,Screenshot},{desktop::Cartridge,Box,Title,Screenshot},{Title,Box,desktop::Cartridge,Screenshot},{Screenshot,Title,Box,desktop::Cartridge}};
    auto key=mediaKey(e);auto it=libraryImagePaths.find(key);
    if(it==libraryImagePaths.end()){
        std::vector<std::string> paths;for(auto k:order[libraryImage]){paths=mediaFiles(key,k);if(!paths.empty())break;}
        if(libraryImagePaths.size()>=2048)libraryImagePaths.clear();
        it=libraryImagePaths.emplace(key,std::move(paths)).first;
    }
    auto& paths=it->second;if(paths.empty())return {};
    return paths[rotationSeconds>0&&libraryImage==3?ticks/(1000u*rotationSeconds)%paths.size():0];
}
// Local media preview, import confirmation and viewer. No network retrieval.
desktop::ArtTexture& App::cachedArt(const std::string& path,int size){
    std::string key=path+"#"+std::to_string(size);auto it=artwork.find(key);
    if(it==artwork.end()){
        auto a=desktop::decodeArt(sdl,renderer,path,size);size_t bytes=a.texture?size_t(a.w)*a.h*4:0;
        while(!artwork.empty()&&(artBytes+bytes>64ull*1024*1024||artwork.size()>=256)){
            auto least=std::min_element(artUse.begin(),artUse.end(),[](auto& x,auto& y){return x.second<y.second;});if(least==artUse.end())break;
            auto old=artwork.find(least->first);if(old!=artwork.end()){if(old->second.texture){artBytes-=std::min(artBytes,size_t(old->second.w)*old->second.h*4);sdl.DestroyTexture(old->second.texture);}artwork.erase(old);}artUse.erase(least);}
        it=artwork.emplace(key,a).first;artBytes+=bytes;
    }
    artUse[key]=++artTick;return it->second;
}
void App::drawMediaImage(const std::string& path,SDL_Rect plate,int size){
    if(path.empty()||plate.w<1||plate.h<1)return;auto& a=cachedArt(path,size);if(!a.texture||a.w<1||a.h<1)return;
    double scale=std::min(double(plate.w)/a.w,double(plate.h)/a.h);int w=std::max(1,int(a.w*scale)),h=std::max(1,int(a.h*scale));
    SDL_Rect dest{plate.x+(plate.w-w)/2,plate.y+(plate.h-h)/2,w,h};sdl.RenderCopy(renderer,a.texture,nullptr,&dest);
}
namespace media_ui {
struct Item {desktop::MediaKind k;int index;SDL_Rect rect;std::string path;};
inline std::vector<Item> strip(const std::string& hash,SDL_Rect r,bool box,int rotation,uint32_t ticks){
    using namespace desktop;std::vector<Item> items;const int count=box?7:6,gap=8,side=std::max(1,std::min(r.h,(r.w-(count-1)*gap)/count));
    int x=r.x+r.w-(side*count+(count-1)*gap);int y=r.y+(r.h-side)/2;
    auto cell=[&](int at){return SDL_Rect{x+at*(side+gap),y,side,side};};
    auto add=[&](MediaKind k,int at){auto f=mediaFiles(hash,k);if(!f.empty())items.push_back({k,0,cell(at),f[0]});};
    int start=0;if(box){add(Box,0);start=1;}
    auto title=mediaFiles(hash,Title),cart=mediaFiles(hash,desktop::Cartridge);
    if(!cart.empty())items.push_back({desktop::Cartridge,0,cell(start+(title.empty()?1:0)),cart[0]});
    if(!title.empty())items.push_back({Title,0,cell(start+1),title[0]});
    auto screenshots=mediaFiles(hash,Screenshot);
    int n=int(screenshots.size()),offset=n>4&&rotation>0?int(ticks/(1000u*rotation)%n):0;
    for(int i=0;i<std::min(n,4);++i){int at=(offset+i)%n;items.push_back({Screenshot,at,cell(start+2+i),screenshots[at]});}
    return items;
}
inline SDL_Rect popup(int x,int y,int w,int h){return {std::clamp(x,SIDEBAR_W,std::max(SIDEBAR_W,w-254)),std::clamp(y,8,std::max(8,h-266)),246,258};}
inline SDL_Rect dialog(int w,int h){int dw=std::min(w-40,860),dh=std::min(h-40,560);return {(w-dw)/2,(h-dh)/2,dw,dh};}
inline SDL_Rect modalButton(SDL_Rect d,int i,int count){int gap=8,cw=(d.w-28-(count-1)*gap)/count;return {d.x+14+i*(cw+gap),d.y+d.h-48,cw,34};}
}
void App::drawMediaStrip(const std::string& hash,SDL_Rect rect,bool box){
    for(auto& m:media_ui::strip(hash,rect,box,rotationSeconds,sdl.GetTicks()))drawMediaImage(m.path,m.rect);
}
bool App::mediaStripClick(const std::string& hash,SDL_Rect rect,int x,int y,bool box){
    for(auto& m:media_ui::strip(hash,rect,box,rotationSeconds,sdl.GetTicks()))if(pointInRect(x,y,m.rect)){mediaHash=hash;mediaKind=m.k;mediaIndex=m.index;mediaMode=3;uiDirty=true;return true;}return false;
}
bool App::importMediaPath(const std::string& hash,desktop::MediaKind k,const std::string& path,bool overwrite){
    if(artPackBusy){toast("Wait for artwork pack import to finish");return false;}
    if(!desktop::validMediaKey(hash))return false;
    auto check=desktop::decodeArt(sdl,renderer,path);if(!check.texture){toast("Unsupported, damaged or oversized image");return false;}sdl.DestroyTexture(check.texture);
    std::error_code ec;auto size=std::filesystem::file_size(path,ec);if(ec||size>32ull*1024*1024)return false;
    if(!desktop::putMedia(hash,k,readBinary(path),overwrite)){toast("Artwork import failed");return false;}
    clearArtwork();uiDirty=true;toast(std::string(desktop::mediaName(k))+" imported");return true;
}
void App::importMedia(const std::string& hash,desktop::MediaKind k){
    if(artPackBusy){toast("Wait for artwork pack import to finish");return;}
    if(!desktop::validMediaKey(hash))return;mediaMode=0;
    nesui::NativeChooser chooser;std::string label=std::string("Import ")+desktop::mediaName(k);
    auto selection=chooser.choose(label.c_str(),{},false,{"*.png","*.PNG","*.jpg","*.JPG","*.jpeg","*.JPEG","*.webp","*.WEBP"},k==desktop::Screenshot);
    if(selection.result==nesui::NativeChoice::Unavailable){toast("Install GTK3 to select local artwork");return;}
    if(selection.result!=nesui::NativeChoice::Selected)return;
    if(k!=desktop::Screenshot&&!desktop::mediaFiles(hash,k).empty()){
        mediaHash=hash;mediaKind=k;mediaPendingPath=selection.path.string();mediaMode=2;mediaFocus=0;uiDirty=true;return;
    }
    auto paths=selection.paths;if(paths.empty())paths.push_back(selection.path);
    int done=0;for(auto& path:paths)done+=importMediaPath(hash,k,path.string(),false);
    if(paths.size()>1)toast(std::to_string(done)+" / "+std::to_string(paths.size())+" images imported");
}
void App::libraryContext(int x,int y,int w,int h){
    if(mediaMode){mediaMode=0;return;}using namespace workspace_ui;const bool grid=demoWorkspaceView()?gbGrid:libraryGrid;
    int per=pageSize(w,h,grid);
    for(int i=0;i<per&&libraryPage*per+i<int(libraryFiltered.size());++i)if(pointInRect(x,y,entry(w,h,grid,i))){
        libraryFocus=libraryPage*per+i;selectedLibrary=int(libraryFiltered[libraryFocus]);mediaHash=desktop::mediaKey(viewLibrary().entries[selectedLibrary]);mediaMode=1;mediaFocus=0;mediaCtxX=x;mediaCtxY=y;lastLibraryPath.clear();beginText(false);uiDirty=true;return;}
}
void App::drawMediaDialog(int w,int h){
    const auto& t=desktop::theme();auto label=[&](int x,int y,const std::string& v,int scale=2){drawText(sdl,renderer,x,y,v,scale,t.text.r,t.text.g,t.text.b);};
    auto button=[&](SDL_Rect r,const std::string& v,bool danger=false,bool enabled=true){fillUi(sdl,renderer,r,danger?t.selected:pointInRect(mouseX,mouseY,r)?t.hover:t.field);borderUi(sdl,renderer,r,danger?t.accent:t.border);auto color=enabled?t.text:t.disabled;drawCenteredText(sdl,renderer,r.x+r.w/2,r.y+9,v,1,color.r,color.g,color.b);};
    if(mediaMode==1){auto p=media_ui::popup(mediaCtxX,mediaCtxY,w,h);fillUi(sdl,renderer,p,t.panel);borderUi(sdl,renderer,p,t.border);const char* labels[]={"Import game box image","Import cartridge image","Import title screen image","Import screenshots","Game details","Manage artwork","Toggle favourite"};for(int i=0;i<7;++i){SDL_Rect r{p.x+6,p.y+6+i*35,p.w-12,32};if(pointInRect(mouseX,mouseY,r)||mediaFocus==i)fillUi(sdl,renderer,r,t.hover);label(r.x+9,r.y+9,labels[i],1);}return;}
    sdl.SetRenderDrawColor(renderer,0,0,0,160);SDL_Rect shade{0,0,w,h};sdl.RenderFillRect(renderer,&shade);auto d=media_ui::dialog(w,h);fillUi(sdl,renderer,d,t.panel);borderUi(sdl,renderer,d,t.border);
    if(mediaMode==6){
        label(d.x+20,d.y+18,"Select Game Boy cartridge",3);
        label(d.x+20,d.y+53,"ZIP contains "+std::to_string(gbArchiveMembers.size())+" eligible distinct games",1);
        int rows=std::max(1,(d.h-126)/40),start=(mediaFocus/rows)*rows;
        for(int i=0;i<rows&&start+i<int(gbArchiveMembers.size());++i){
            const auto& m=gbArchiveMembers[start+i];SDL_Rect r{d.x+14,d.y+76+i*40,d.w-28,36};
            fillUi(sdl,renderer,r,start+i==mediaFocus?t.selected:t.field);borderUi(sdl,renderer,r,start+i==mediaFocus?t.accent:t.border);
            label(r.x+7,r.y+3,input_ui::clip(m.name,r.w-20),1);
            label(r.x+7,r.y+18,m.hash.substr(0,16)+" / "+std::to_string(m.bytes/1024)+" KiB",1);
        }
        button(media_ui::modalButton(d,0,4),"Previous");button(media_ui::modalButton(d,1,4),"Next");button(media_ui::modalButton(d,2,4),"Cancel");button(media_ui::modalButton(d,3,4),"Open selected",true);return;
    }
    if(mediaMode==5){
        label(d.x+20,d.y+22,"Confirm virtual cartridge replacement",3);
        label(d.x+20,d.y+65,"Target: "+input_ui::clip(mediaSwapName,d.w-40),2);
        label(d.x+20,d.y+94,"SHA-256: "+mediaSwapHash.substr(0,24)+"...",1);
        label(d.x+20,d.y+132,"Stable-power virtual operation only.",2);
        label(d.x+20,d.y+164,"May finish the current RAM instruction.",2);
        label(d.x+20,d.y+196,"States, rewind and TAS require a cold ROM reload.",1);
        button(media_ui::modalButton(d,0,2),"Cancel");button(media_ui::modalButton(d,1,2),"Replace virtually",true);
        borderUi(sdl,renderer,media_ui::modalButton(d,mediaFocus==1?1:0,2),t.accent);return;
    }
    if(mediaMode==2||mediaMode==4){label(d.x+20,d.y+22,mediaMode==2?"Replace existing image?":"Remove this imported image?",3);label(d.x+20,d.y+70,std::string(desktop::mediaName(desktop::MediaKind(mediaKind))),2);label(d.x+20,d.y+105,"The original file on disk will not be changed.",2);
        button(media_ui::modalButton(d,0,2),"Cancel");button(media_ui::modalButton(d,1,2),mediaMode==2?"Replace":"Remove",true);borderUi(sdl,renderer,media_ui::modalButton(d,mediaFocus==1?1:0,2),t.accent);return;}
    auto kind=desktop::MediaKind(mediaKind);auto files=desktop::mediaFiles(mediaHash,kind);mediaIndex=std::clamp(mediaIndex,0,std::max(0,int(files.size())-1));
    label(d.x+18,d.y+15,std::string(desktop::mediaName(kind))+"  "+(files.empty()?"No image":std::to_string(mediaIndex+1)+" / "+std::to_string(files.size())),3);
    for(int i=0;i<4;++i){int cw=(d.w-28)/4;auto r=SDL_Rect{d.x+14+i*cw,d.y+50,cw-4,32};button(r,desktop::mediaName(desktop::MediaKind(i)),i==mediaKind);if(mediaFocus==i)borderUi(sdl,renderer,r,t.accent);}
    if(!files.empty())drawMediaImage(files[mediaIndex],{d.x+18,d.y+90,d.w-36,d.h-146},1024);
    else label(d.x+24,d.y+112,"No imported artwork in this category.",2);
    const char* labels[]={"Previous","Next","Move left","Move right","Remove","Close"};for(int i=0;i<6;++i){auto r=media_ui::modalButton(d,i,6);bool enabled=i==5||(i<2?files.size()>1:i==4?!files.empty():mediaKind==desktop::Screenshot&&(i==2?mediaIndex>0:mediaIndex+1<int(files.size())));button(r,labels[i],i==4&&enabled,enabled);if(mediaFocus==i+4)borderUi(sdl,renderer,r,t.accent);}
}
bool App::mediaDialogClick(int x,int y,int w,int h){
    if(!mediaMode)return false;uiDirty=true;
    if(mediaMode==1){auto r=media_ui::popup(mediaCtxX,mediaCtxY,w,h);int item=pointInRect(x,y,r)?(y-r.y-6)/35:-1;mediaMode=0;
        if(item>=0&&item<4)importMedia(mediaHash,desktop::MediaKind(item));
        else if(item==4&&selectedLibrary>=0)navigateWorkspace(demoWorkspaceView()?SCREEN_DEMOBOY_DETAIL:SCREEN_LIBRARY_DETAIL);
        else if(item==5){mediaMode=3;mediaKind=0;mediaIndex=0;}
        else if(item==6){auto& index=viewLibrary();if(selectedLibrary>=0&&selectedLibrary<int(index.entries.size())){auto hash=index.entries[selectedLibrary].hash;if(!index.favourites.erase(hash))index.favourites.insert(hash);index.save();if(demoWorkspaceView()?gbFavourites:libraryFavourites)refreshLibraryFilter(true);}}
        return true;}
    auto d=media_ui::dialog(w,h);
    if(mediaMode==6){
        int rows=std::max(1,(d.h-126)/40),start=(mediaFocus/rows)*rows;
        for(int i=0;i<rows&&start+i<int(gbArchiveMembers.size());++i)if(pointInRect(x,y,{d.x+14,d.y+76+i*40,d.w-28,36})){mediaFocus=start+i;return true;}
        if(pointInRect(x,y,media_ui::modalButton(d,0,4)))mediaFocus=std::max(0,mediaFocus-rows);
        else if(pointInRect(x,y,media_ui::modalButton(d,1,4)))mediaFocus=std::min(int(gbArchiveMembers.size())-1,mediaFocus+rows);
        else if(pointInRect(x,y,media_ui::modalButton(d,2,4)))finishGbArchive(false);
        else if(pointInRect(x,y,media_ui::modalButton(d,3,4)))finishGbArchive(true);
        return true;
    }
    if(mediaMode==5){
        if(pointInRect(x,y,media_ui::modalButton(d,0,2))){mediaMode=0;mediaPendingPath.clear();mediaSwapName.clear();mediaSwapHash.clear();}
        else if(pointInRect(x,y,media_ui::modalButton(d,1,2)))confirmVirtualSwap();
        return true;
    }
    if(mediaMode==2||mediaMode==4){
        if(pointInRect(x,y,media_ui::modalButton(d,0,2))){mediaMode=mediaMode==4?3:0;mediaPendingPath.clear();}
        else if(pointInRect(x,y,media_ui::modalButton(d,1,2))){if(mediaMode==2){importMediaPath(mediaHash,desktop::MediaKind(mediaKind),mediaPendingPath,true);mediaPendingPath.clear();mediaMode=0;}else{if(!artPackBusy&&desktop::removeMedia(mediaHash,desktop::MediaKind(mediaKind),mediaIndex)){clearArtwork();toast("Artwork removed");}else toast("Artwork removal failed");mediaMode=3;mediaFocus=0;}}
        return true;}
    for(int i=0;i<4;++i){int cw=(d.w-28)/4;if(pointInRect(x,y,{d.x+14+i*cw,d.y+50,cw-4,32})){mediaKind=i;mediaIndex=0;return true;}}
    auto files=desktop::mediaFiles(mediaHash,desktop::MediaKind(mediaKind));int n=int(files.size());
    for(int i=0;i<6;++i)if(pointInRect(x,y,media_ui::modalButton(d,i,6))){
        if(i==5)mediaMode=0;else if(n){if(i==0||i==1)mediaIndex=(mediaIndex+(i==0?n-1:1))%n;else if(i==4){mediaMode=4;mediaFocus=0;}
            else if(mediaKind==desktop::Screenshot){int at=mediaIndex+(i==2?-1:1);if(at>=0&&at<n){std::swap(files[at],files[mediaIndex]);if(desktop::saveMediaOrder(mediaHash,files))mediaIndex=at;else toast("Could not save screenshot order");}}}return true;}
    if(!pointInRect(x,y,d))mediaMode=0;return true;
}
bool App::mediaDialogKey(const SDL_KeyboardEvent& e){
    if(!mediaMode)return false;auto k=e.keysym.scancode;uiDirty=true;
    if(mediaMode==6){
        if(k==SDL_SCANCODE_ESCAPE)finishGbArchive(false);
        else if(k==SDL_SCANCODE_RETURN)finishGbArchive(true);
        else if(k==SDL_SCANCODE_UP||k==SDL_SCANCODE_DOWN||k==SDL_SCANCODE_TAB)mediaFocus=std::clamp(mediaFocus+(k==SDL_SCANCODE_UP?-1:1),0,int(gbArchiveMembers.size())-1);
        return true;
    }
    if(k==SDL_SCANCODE_ESCAPE){mediaMode=mediaMode==4?3:0;mediaPendingPath.clear();mediaSwapName.clear();mediaSwapHash.clear();return true;}
    if(mediaMode==1){if(k==SDL_SCANCODE_DOWN||k==SDL_SCANCODE_UP||k==SDL_SCANCODE_TAB)mediaFocus=(mediaFocus+(k==SDL_SCANCODE_UP?6:1))%7;
        else if(k==SDL_SCANCODE_RETURN){int w=0,h=0;uiDimensions(w,h);auto r=media_ui::popup(mediaCtxX,mediaCtxY,w,h);mediaDialogClick(r.x+12,r.y+15+mediaFocus*35,w,h);}return true;}
    if(mediaMode==2||mediaMode==4||mediaMode==5){if(k==SDL_SCANCODE_TAB||k==SDL_SCANCODE_LEFT||k==SDL_SCANCODE_RIGHT)mediaFocus=1-(mediaFocus==1?1:0);
        else if(k==SDL_SCANCODE_RETURN){int w=0,h=0;uiDimensions(w,h);auto r=media_ui::modalButton(media_ui::dialog(w,h),mediaFocus==1?1:0,2);mediaDialogClick(r.x+5,r.y+5,w,h);}return true;}
    if(mediaMode==3){
        if(k==SDL_SCANCODE_TAB){mediaFocus=(mediaFocus+((e.keysym.mod&(KMOD_LSHIFT|KMOD_RSHIFT))?9:1))%10;return true;}
        if(k==SDL_SCANCODE_RETURN){int w=0,h=0;uiDimensions(w,h);auto d=media_ui::dialog(w,h);if(mediaFocus<4){int cw=(d.w-28)/4;mediaDialogClick(d.x+14+mediaFocus*cw+4,d.y+55,w,h);}else{auto r=media_ui::modalButton(d,mediaFocus-4,6);mediaDialogClick(r.x+4,r.y+4,w,h);}return true;}
        auto files=desktop::mediaFiles(mediaHash,desktop::MediaKind(mediaKind));int n=int(files.size());if(n&&(k==SDL_SCANCODE_LEFT||k==SDL_SCANCODE_RIGHT))mediaIndex=(mediaIndex+(k==SDL_SCANCODE_LEFT?n-1:1))%n;if(k==SDL_SCANCODE_DELETE&&n){mediaMode=4;mediaFocus=0;}}
    return true;
}
