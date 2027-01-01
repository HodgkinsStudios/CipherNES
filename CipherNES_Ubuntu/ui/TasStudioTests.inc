// Actual SDL desktop route; only invoked by explicit isolated-runtime test commands.
int App::studioPreview(const std::string& rom,const std::string& movie,size_t cursor,const std::string& output){
 if(!loadRom(rom)||!studioOpen(movie,false)||!studio.seek(cursor))return 1;
 studio.selection=studio.cursor;studioTop=cursor>5?cursor-5:0;studioAnchor=studio.selection;toastUntil=0;studioMessage="Imported source | read-only | playback paused";
 render(false);int w=0,h=0;sdl.GetRendererOutputSize(renderer,&w,&h);std::vector<uint32_t> p(size_t(w)*h);
 return sdl.RenderReadPixels(renderer,nullptr,SDL_PIXELFORMAT_ARGB8888,p.data(),w*4)==0&&writePng(output,p.data(),w,h)?0:2;
}
int App::runStudioSelfTest(const std::string& rom,const std::string& screenshot){using namespace studio_ui;
 unsigned n=0,pass=0;auto check=[&](bool ok,std::string name){++n;pass+=ok;std::cout<<(ok?"PASS ":"FAIL ")<<name<<"\n";return ok;};
 if(!check(loadRom(rom),"load generated ROM"))return 1;auto original=captureState(false);muted=true;
 auto key=[&](int k,bool ctrl=false,bool shift=false){SDL_KeyboardEvent e{};e.keysym.scancode=k;e.keysym.mod=(ctrl?KMOD_CTRL:0)|(shift?KMOD_LSHIFT:0);handleKey(e);};
 dispatchCommand(CMD_STUDIO_NEW);if(!check(screenMode==SCREEN_STUDIO&&studio.mode!=tas::Mode::Closed&&studio.cursor==0,"New Project opens suspended before row zero"))return 1;
 Uint8 keys[512]{};keyboardState=keys;keyboardStateCount=512;matFocus=true;resumeInputGuard=false;keys[controllerKeys[0][4]]=1;
 check(readPad(0)==0,"input grid isolates mapped controller key");key(SDL_SCANCODE_I);check(studio.doc().branch().track.size()==1&&studio.cursor==0,"keyboard insert selects but does not run");
 key(SDL_SCANCODE_T);check(studio.doc().branch().track.at(0).port1==128,"toggle A in input grid");key(SDL_SCANCODE_F7);check(studio.cursor==1&&studio.mode==tas::Mode::Finished,"advance and remain at EOF");
 key(SDL_SCANCODE_F6);check(studio.cursor==0,"back to origin");key(SDL_SCANCODE_F4);check(studioRecord&&studioLive&&readPad(0)==128,"record mode reads mapped pad");
 studioNext=0;studioTick();key(SDL_SCANCODE_F4);
 check(!studioLive&&!studioRecord&&studio.cursor==1&&studio.doc().branch().track.at(0).port1==128,"stop recording returns input focus to grid without creating a branch");
 keys[controllerKeys[0][4]]=0;
 auto attach=reinterpret_cast<int(*)(int,int,int,int)>(dlsym(sdl.library,"SDL_JoystickAttachVirtual"));
 auto detach=reinterpret_cast<int(*)(int)>(dlsym(sdl.library,"SDL_JoystickDetachVirtual"));
 auto set=reinterpret_cast<int(*)(SDL_Joystick*,int,Uint8)>(dlsym(sdl.library,"SDL_JoystickSetVirtualButton"));
 auto update=reinterpret_cast<void(*)()>(dlsym(sdl.library,"SDL_JoystickUpdate"));
 int virtualId=attach&&detach&&set&&update?attach(0,2,12,1):-1;bool deviceOk=false;
 if(virtualId>=0){openControllers();for(auto& d:controllers)if(!d.mapped&&d.buttons>=12&&d.joystick){
   portDeviceChoice[0]=d.persistentId;controllerPadBindings[0][4]={PAD_BIND_JOYSTICK_BUTTON,5,0};
   set(d.joystick,5,1);update();studioLive=false;bool isolated=readPad(0)==0;studioLive=true;deviceOk=isolated&&(readPad(0)&128);
   set(d.joystick,5,0);update();deviceOk=deviceOk&&!(readPad(0)&128);break;}closeControllers();detach(virtualId);openControllers();portDeviceChoice[0]="AUTO";}
 check(deviceOk,"SDL virtual gamepad active only in authoring focus; release neutral");
 studioLive=false;key(SDL_SCANCODE_G,true);check(studioField=="Go to frame"&&readPad(0)==0,"Go to field cannot send game input");studioText="0";key(SDL_SCANCODE_RETURN);
 check(studio.cursor==0,"typed Go to frame seeks exactly");key(SDL_SCANCODE_I);key(SDL_SCANCODE_Z,true);key(SDL_SCANCODE_Y,true);
 check(studio.doc().branch().track.size()==2,"undo and redo a basic row edit");
 key(SDL_SCANCODE_M,true);key(SDL_SCANCODE_J,true);key(SDL_SCANCODE_K,true);key(SDL_SCANCODE_Q,true);
 check(studioField.empty()&&studio.doc().branches.size()==1&&studio.doc().branch().markers.empty(),"removed shortcuts do not enter advanced tools");
 key(SDL_SCANCODE_S,true);auto path=studioPath;check(!studio.dirty&&fileExists(path),"save native project");
 key(SDL_SCANCODE_E,true);auto exported=std::filesystem::path(path).replace_extension(".cnmovie").string();check(fileExists(exported),"flat replay exported");
 auto originalPath=studioPath;key(SDL_SCANCODE_I);studioPath="missing-dir/missing.cntas";key(SDL_SCANCODE_S,true);check(studio.dirty&&studio.doc().branch().track.size()==3,"failed save preserves complete edited take");studioPath=originalPath;
 check(studioSave(true),"autosave after write failure");check(studioOpen(studioLatestRecovery(),false)&&studio.doc().branch().track.size()==3,"recover autosave");
 int w=0,h=0;uiDimensions(w,h);Layout l(w,h);auto r=l.button(2);handleMouseDown(r.x+r.w/2,r.y+r.h/2);check(studio.cursor==1,"SDL viewport toolbar click steps actual core");
 auto before=studio.bridge().capture();check(!studioOpen((std::filesystem::path(rom).parent_path()/"bad.fm2").string(),false)&&studio.bridge().capture().state==before.state,"failed import does not replace project");
 auto push=reinterpret_cast<int(*)(SDL_Event*)>(dlsym(sdl.library,"SDL_PushEvent"));auto dup=reinterpret_cast<char*(*)(const char*)>(dlsym(sdl.library,"SDL_strdup"));
 bool dropped=false;if(push&&dup){SDL_Event ev{};ev.type=SDL_DROPFILE;ev.drop.file=dup(exported.c_str());if(push(&ev)==1){handleEvents();dropped=studio.doc().readOnly&&studio.doc().branches.size()==1;}}
 check(dropped,"actual SDL drop opens flattened movie as read-only");studioAction(Play);for(int i=0;i<5;++i){studioNext=0;studioTick();}
 check(!studioPlay&&studio.cursor==studio.doc().branch().track.size()&&studio.mode==tas::Mode::Finished,"live playback pauses on exact final image");
 check(captureState(false)==original,"original live game state remained untouched");
 check(studioOpen(path,false)&&studio.doc().branches.size()==1,"reopen editable project");
 // Construct a real M6 project with a non-first selected track and markers.
 tas::MovieDocument old=studio.doc();old.branches.push_back(old.branch());old.selected=1;
 old.branch().name="Alternate";old.branch().markers[1]="Keep";old.branch().track.replace(0,1,{{0x40,0}});
 const std::string legacy="TAS/older.cntas";std::string err;tas::Bytes originalBytes,after;
 check(tas::saveMovie(legacy,old,false,err)&&tas::readFile(legacy,originalBytes,tas::MaxNativeBytes,err),"write marked two-track earlier project");
 check(studioOpen(legacy,false)&&studio.doc().readOnly&&studio.doc().branch().track.at(0).port1==0x40,"open selected legacy track read-only");
 key(SDL_SCANCODE_S,true);key(SDL_SCANCODE_I);check(studio.doc().branch().track.size()==2&&!studio.dirty,"edit and overwrite blocked before explicit copy");
 key(SDL_SCANCODE_B,true);key(SDL_SCANCODE_ESCAPE);check(studio.doc().readOnly,"cancel conversion without changing document");
 key(SDL_SCANCODE_B,true);key(SDL_SCANCODE_RETURN);
 check(!studio.doc().readOnly&&studio.doc().branches.size()==1&&studio.doc().branch().markers.empty()&&studioPath!=legacy,"confirmed copy separates the active timeline from older project");
 key(SDL_SCANCODE_S,true);check(tas::readFile(legacy,after,tas::MaxNativeBytes,err)&&after==originalBytes&&fileExists(studioPath),"original older project byte-for-byte unchanged after save");
 check(studioOpen(exported,false)&&studio.doc().readOnly,"imported flat replay is read-only");
 key(SDL_SCANCODE_B,true);check(!studio.doc().readOnly&&studio.doc().branches.size()==1,"explicit Edit copy unlocks flat replay without a hidden fork");
 // A converted CI is a bound native movie. Quick Replay must not replace
 // its chosen power-on origin or adapt an explicit disconnected port.
 auto nativeCi=studio.doc();nativeCi.origin.source="CI";nativeCi.origin.initialState.clear();nativeCi.origin.initialImage.clear();
 std::string ce;check(tas::saveMovie("TAS/ci-provenance.cnmovie",nativeCi,true,ce)&&studioOpen("TAS/ci-provenance.cnmovie",true)&&studio.doc().origin.initialState.empty(),"native CI provenance preserves its explicit power-on origin in Quick Replay");
 studioPause();tas::MovieDocument onePort;onePort.origin=nativeCi.origin;onePort.origin.connected=1;onePort.branch().track.replace(0,0,{{0x80,0,0}});check(tas::saveMovie("TAS/ci-wiring.cnmovie",onePort,true,ce)&&!studioOpen("TAS/ci-wiring.cnmovie",true),"native CI provenance cannot override its recorded port layout");
 check(studioOpen(path,false),"return to edited document after CI-origin checks");
 int width=0,height=0;sdl.GetRendererOutputSize(renderer,&width,&height);toastUntil=0;render(false);std::vector<uint32_t> rgba(size_t(width)*height);
 check(sdl.RenderReadPixels(renderer,nullptr,SDL_PIXELFORMAT_ARGB8888,rgba.data(),width*4)==0&&writePng(screenshot,rgba.data(),width,height),"genuine SDL capture");
 key(SDL_SCANCODE_ESCAPE);check(screenMode!=SCREEN_STUDIO,"leave Studio without mutating normal play");
 keyboardState=nullptr;keyboardStateCount=0;std::cout<<"TAS STUDIO DESKTOP "<<pass<<"/"<<n<<"\n";return pass==n?0:1;
}

