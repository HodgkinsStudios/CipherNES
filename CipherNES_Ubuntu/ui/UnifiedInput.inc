// Shared input configuration layout. All edits use the existing host bindings
// and peripheral attachment paths; no console protocol is implemented here.
namespace input_ui {
inline std::string clip(std::string s,int width,int scale=2){int n=std::max(4,width/(scale==1?7:8));if(int(s.size())>n)s=s.substr(0,n-3)+"...";return s;}
struct Device {int id;const char* name;const char* category;const char* help;};
static constexpr Device devices[]={
 {0,"NES Controller","Standard","Standard eight-button controller for NES games."},
 {1,"Zapper","Light gun","Aim with the mouse and click to fire."},
 {2,"Power Pad A","Floor mat","Twelve pressure sensors, side A."},
 {3,"Power Pad B","Floor mat","Twelve pressure sensors, side B."},
 {4,"Family Trainer A","Floor mat","Expansion floor mat, side A."},
 {5,"Family Trainer B","Floor mat","Expansion floor mat, side B."},
 {100,"No accessory","Standard","Leave this expansion connection unused."},
 {101,"SNES Controller","Controller","Twelve buttons, including shoulder buttons."},
 {102,"SNES Mouse","Mouse","Two-button relative mouse."},
 {103,"Hyper Click Mouse","Mouse","Alternative mouse with high/low sensitivity."},
 {104,"Subor Mouse","Mouse","Mouse for compatible Subor software."},
 {105,"Macro Winners Mouse","Mouse","Short-report mouse on front port 2."},
 {106,"Mega Book Mouse","Mouse","Extended-report mouse on front port 2."},
 {107,"Yuxing Serial Mouse","Mouse","Serial mouse for compatible Yuxing software."},
 {108,"Hori Track","Trackball","Trackball movement, speed and handedness."},
 {109,"Party Tap","Multiplayer","Six independently mapped quiz buzzers."},
 {110,"Miracle Piano","Musical","Virtual piano or Linux raw MIDI device."},
 {111,"Vaus","Paddle","Rotary paddle using mouse X or directions."},
 {112,"Vaus Pair","Paddle","Two independently controlled Famicom paddles."},
 {113,"Vaus Prototype Pair","Experimental","Prototype paddle wiring; experimental."},
 {114,"PS/2 Mouse L90","Mouse","Three-button mouse; left rotated axes."},
 {115,"PS/2 Mouse R90 (BBK)","Mouse","Three-button mouse; right rotated axes."},
 {116,"PS/2 Mouse X Inverted","Mouse","Three-button mouse; inverted horizontal axis."}
};
inline const Device& device(int id){for(auto& d:devices)if(d.id==id)return d;return devices[0];}
inline std::vector<int> choices(int slot){
 std::vector<int> v;if(slot<2){v={0,1,2,3};if(slot==1){v.push_back(4);v.push_back(5);}}
 for(int k:extChoices(slot))if(k||slot>=2)v.push_back(100+k);return v;
}
}
// Signal ownership is derived from current desktop attachments. Core conflict
// checks remain authoritative. The user explicitly approves every removal.
std::vector<int> App::inputConflicts(int slot,int id)const{
 std::vector<int> v;auto add=[&](int at){if(at!=slot&&std::find(v.begin(),v.end(),at)==v.end())v.push_back(at);};
 int k=id>=100?id-100:0;bool paddle=k>=11&&k<=13;
 if(slot==1&&((id>=1&&id<=5)||k==11)){
  if(hasBasic())add(4);
  if(id>=4&&id<=5){for(int at:{2,3})if(extChoice[at])add(at);}
  else if(extChoice[3]==9||extChoice[3]==12||extChoice[3]==13)add(3);
 }
 if(slot>=2&&k){
  if(hasBasic())add(4);if(portMat[1]>=3)add(1);
  for(int at:{2,3})if(at!=slot&&extChoice[at]&&(paddle||(extChoice[at]>=11&&extChoice[at]<=13)))add(at);
  if((k==9||k==12||k==13)&&(portZapper[1]||portMat[1]||extChoice[1]==11))add(1);
 }
 return v;
}
void App::inputSelectDevice(int slot,int id,bool approved){
 if(fourScore()||(consoleModel()==2&&slot<2&&id!=0&&id!=4&&id!=5)||(consoleModel()==1&&slot>=2&&id!=100)){toast("Device unavailable with selected controller hardware");return;}
 auto conflicts=inputConflicts(slot,id);
 if(!conflicts.empty()&&!approved){inputPendingSlot=slot;inputPendingKind=id;inputFocus=-1;return;}
 if(approved){
  // BASIC may have a dirty cassette; respect failed save/cancel before other removals.
  if(std::find(conflicts.begin(),conflicts.end(),4)!=conflicts.end()){basicCommand(CMD_BASIC_OFF);if(hasBasic()){toast("Family BASIC remains connected");return;}}
  for(int at:conflicts)if(at<2){if(portConnected[at])togglePortDisconnect(at);}else if(at<4)chooseExtended(at,0);
 }
 if(slot<2){if(!portConnected[slot]&&id==selectedPortKind(slot))togglePortDisconnect(slot);else setPortKind(slot,id);}else chooseExtended(slot,id-100);
 inputPendingSlot=-1;inputPicker=false;inputBindingPage=0;inputFocus=-1;inputHintConfirm=false;capturePort=captureIndex=extCapture=-1;microphoneCapture=false;
}
std::vector<App::InputControl> App::inputControls(int w,int h,bool paint){
 using namespace input_ui;
 std::vector<InputControl> controls;const auto& t=desktop::theme();
 const int x=20,wide=w-40,half=(wide-10)/2,foot=h-STATUS_BAR_H-42;
 auto text=[&](int xx,int yy,const std::string& v,int scale=2,bool muted=false){
  if(paint){auto c=muted?t.secondary:t.text;drawText(sdl,renderer,xx,yy,v,scale,c.r,c.g,c.b);}
 };
 auto panel=[&](SDL_Rect r){if(paint){fillUi(sdl,renderer,r,t.panel);borderUi(sdl,renderer,r,t.border);}};
 auto btn=[&](int id,SDL_Rect r,std::string label,std::function<void()> f,bool selected=false,bool enabled=true){
  if(paint){auto c=enabled?t.text:t.disabled;fillUi(sdl,renderer,r,selected?t.selected:enabled&&pointInRect(mouseX,mouseY,r)?t.hover:t.field);
    borderUi(sdl,renderer,r,selected||inputFocus==int(controls.size())?t.accent:t.border);
    drawCenteredText(sdl,renderer,r.x+r.w/2,r.y+(r.h-14)/2,input_ui::clip(label,r.w-10),2,c.r,c.g,c.b);}
  controls.push_back({id,r,enabled,std::move(f)});
 };
 auto resetNav=[this]{microphoneCapture=false;inputBindingPage=0;inputPicker=false;inputPendingSlot=-1;inputHintConfirm=false;inputFocus=-1;capturePort=captureIndex=extCapture=-1;};
 if(paint)fillUi(sdl,renderer,{0,0,w,h-STATUS_BAR_H},t.surface);
 text(x,12,"Input Configuration",3);
 bool locked=isNsf()||hasArcade()||ggMenuActive()||tasMode!=TAS_IDLE;
 int tabw=(wide-24)/4;
 btn(10,{x,48,tabw,32},"Controllers",[=]{inputExpansion=false;extSelected=controllerTab;resetNav();},!inputExpansion);
 btn(11,{x+tabw+8,48,tabw,32},"Expansion",[=]{inputExpansion=true;extSelected=2;resetNav();},inputExpansion);
 btn(12,{x+2*(tabw+8),48,tabw,32},"Input Test",[this]{inputTestSlot=fourScore()?fourScorePlayer:extSelected;saveInputBindings();dispatchCommand(CMD_INPUT_DIAGNOSTICS);});
 btn(13,{x+3*(tabw+8),48,tabw,32},"Shortcuts",[this]{saveInputBindings();dispatchCommand(CMD_SHORTCUTS);});
 if(fourScore()){
  text(x,94,"Four Score: four logical pads / two front ports",2);
  const int pw=(wide-24)/4;
  for(int i=0;i<4;++i)btn(200+i,{x+i*(pw+8),120,pw,32},"Player "+std::to_string(i+1),[=]{fourScorePlayer=i;inputExpansion=false;resetNav();},fourScorePlayer==i);
  btn(38,{x,158,wide,32},"Disconnect Four Score",[this]{toggleFourScore();},false,!locked&&!avi.isOpen());
  text(x,197,"Expansion accessories unavailable while Four Score is connected.",1,true);
  const int player=fourScorePlayer;
  btn(33,{x,220,wide,30},"Host: "+assignedControllerName(player),[=]{cycleControllerForPort(player);saveInputBindings();});
  int yy=258,per=std::max(1,(foot-yy-48)/29),pages=(8+per-1)/per;
  inputBindingPage=std::clamp(inputBindingPage,0,pages-1);
  const char* labels[]={"Up","Down","Left","Right","A","B","Start","Select"};
  int kx=x+wide*36/100,kw=wide*30/100,px=kx+kw+6,gw=w-x-px;
  text(x,yy,"Action",1,true);text(kx,yy,"Keyboard",1,true);text(px,yy,"Gamepad",1,true);yy+=16;
  for(int i=inputBindingPage*per;i<std::min(8,(inputBindingPage+1)*per);++i){
    int row=yy+(i-inputBindingPage*per)*29;text(x,row+6,labels[i],2);
    for(int b=0;b<2;++b){bool active=capturePort==player&&captureIndex==i&&capturePad==bool(b);
      std::string label=active?(b?"Press gamepad":"Press key"):b?desktopPadName(controllerPadBindings[player][i]):desktopKeyName(controllerKeys[player][i]);
      if(!active&&bindingConflict(player,i,b))label+=" *";
      btn(100+i*2+b,{b?px:kx,row,b?gw:kw,26},label,[=]{microphoneCapture=false;extCapture=-1;capturePort=player;captureIndex=i;capturePad=b!=0;},active);
    }
  }
  btn(60,{x,foot-30,94,26},"Previous",[this]{--inputBindingPage;},false,inputBindingPage>0);
  btn(61,{x+102,foot-30,94,26},"Next",[this]{++inputBindingPage;},false,inputBindingPage+1<pages);
  text(x+208,foot-24,"Bindings "+std::to_string(inputBindingPage+1)+" / "+std::to_string(pages),1,true);
  int fw=(wide-32)/5;
  btn(70,{x,foot,fw,34},"Reset mappings",[this]{if(inputResetConfirm){resetInputBindings();inputResetConfirm=false;saveInputBindings();}else{inputResetConfirm=true;toast("Select Reset mappings again to reset all bindings");}});
  btn(71,{x+fw+8,foot,fw,34},"Unassign",[this]{if(capturePort>=0&&captureIndex>=0&&captureIndex<8){if(capturePad)controllerPadBindings[capturePort][captureIndex]=PadBinding();else controllerKeys[capturePort][captureIndex]=SDL_SCANCODE_UNKNOWN;capturePort=captureIndex=-1;}},false,capturePort>=0);
  btn(72,{x+2*(fw+8),foot,fw,34},"Save",[this]{toast(saveInputBindings()?"Bindings saved":"Save failed");});
  btn(74,{x+3*(fw+8),foot,fw,34},"Save & Return",[this]{if(saveInputBindings())returnPage();else toast("Save failed");});
  btn(73,{x+4*(fw+8),foot,fw,34},"Return",[this]{returnPage();});return controls;
 }
 int slot=inputExpansion?std::clamp(extSelected,2,3):controllerTab;extSelected=slot;
 int host=slot%2,kind=slot<2?selectedPortKind(slot):100+extChoice[slot];
 int k=kind>=100?kind-100:0;
 bool connected=slot<2?portConnected[slot]:k!=0;
 auto select=[this,slot](int id){inputSelectDevice(slot,id);};
 if(inputPendingSlot>=0){
  auto conflicting=inputConflicts(inputPendingSlot,inputPendingKind);
  text(x,100,"Accessory conflict",3);
  text(x,136,"The selected accessory shares signals with:",2,true);
  for(int i=0;i<int(conflicting.size());++i){int at=conflicting[i];std::string name=at==4?"Family BASIC keyboard":at<2?"Port "+std::to_string(at+1)+" / "+device(selectedPortKind(at)).name:"Expansion "+std::to_string(at-1)+" / "+device(100+extChoice[at]).name;text(x+10,173+i*30,name);}
  btn(81,{x,foot,half,34},"Disconnect and continue",[this]{inputSelectDevice(inputPendingSlot,inputPendingKind,true);},false,!locked);
  btn(82,{x+half+10,foot,half,34},"Cancel",[this]{inputPendingSlot=-1;inputFocus=-1;});return controls;
 }
 if(inputPicker){
  auto v=choices(slot);int per=std::max(2,2*((foot-150)/62)),pages=(int(v.size())+per-1)/per;inputPickerPage=std::clamp(inputPickerPage,0,pages-1);
  text(x,96,"Choose an accessory",3);text(x,122,"Only devices compatible with this connection are shown.",1,true);
  for(int i=0;i<per&&inputPickerPage*per+i<int(v.size());++i){
    int id=v[inputPickerPage*per+i];auto d=device(id);int xx=x+(i%2)*(half+10),yy=145+(i/2)*62;
    btn(1000+id,{xx,yy,half,35},d.name,[=]{select(id);},kind==id,!locked);
    text(xx+4,yy+37,input_ui::clip(std::string(d.category)+" | "+d.help,half-8,1),1,true);
  }
  btn(40,{x,foot,105,34},"Previous",[this]{--inputPickerPage;},false,inputPickerPage>0);
  btn(41,{x+113,foot,105,34},"Next",[this]{++inputPickerPage;},false,inputPickerPage+1<pages);
  text(x+230,foot+10,std::to_string(inputPickerPage+1)+" / "+std::to_string(pages),1,true);
  btn(42,{w-150,foot,130,34},"Cancel",[=]{resetNav();});return controls;
 }
 for(int i=0;i<2;++i){
  int at=(inputExpansion?2:0)+i,xx=x+i*(half+10);int id=at<2?selectedPortKind(at):100+extChoice[at];bool on=at<2?portConnected[at]:extChoice[at]!=0;
  panel({xx,94,half,98});
  btn(20+i,{xx+6,100,half-12,30},(inputExpansion?"Expansion ":"Port ")+std::to_string(i+1),[=]{if(inputExpansion)extSelected=at;else controllerTab=at;resetNav();},slot==at);
  text(xx+10,136,device(id).name,2);text(xx+10,160,on?(at<2?assignedControllerName(at):"Accessory connected"):"Disconnected / unused",1,true);
 }
 text(x,201,input_ui::clip(std::string(device(kind).help),wide,1),1,true);
 if(!inputTechnical&&!locked&&k==8&&slot<2)text(x,216,"Experimental front-port prototype.",1,true);
 if(locked&&!inputTechnical)text(x,216,"Device changes unavailable in this session.",1,true);
 int bw=(wide-24)/4;
 btn(35,{x,234,24,32},"<",[=]{auto v=choices(slot);auto it=std::find(v.begin(),v.end(),kind);int i=it==v.end()?0:int(it-v.begin());select(v[(i+int(v.size())-1)%v.size()]);},false,!locked&&(slot>=2||connected)&&!(consoleModel()==2&&slot<2)&&!(consoleModel()==1&&slot>=2));
 btn(30,{x+29,234,bw-58,32},"Change",[this]{inputPicker=true;inputPickerPage=0;inputFocus=-1;},false,!locked&&(slot>=2||connected)&&!(consoleModel()==2&&slot<2)&&!(consoleModel()==1&&slot>=2));
 btn(36,{x+bw-24,234,24,32},">",[=]{auto v=choices(slot);auto it=std::find(v.begin(),v.end(),kind);int i=it==v.end()?0:int(it-v.begin());select(v[(i+1)%v.size()]);},false,!locked&&(slot>=2||connected)&&!(consoleModel()==2&&slot<2)&&!(consoleModel()==1&&slot>=2));
 btn(31,{x+bw+8,234,bw,32},slot<2?(connected?"Disconnect":"Reconnect"):"Remove accessory",[=]{if(slot<2&&!connected){inputSelectDevice(slot,kind);return;}if(slot<2)togglePortDisconnect(slot);else chooseExtended(slot,0);resetNav();},false,!locked&&(slot<2||connected)&&!(consoleModel()==2&&slot<2));
 btn(32,{x+2*(bw+8),234,bw,32},"Device tools",[this]{saveInputBindings();dispatchCommand(CMD_BASIC_CONFIG);});
 btn(37,{x+3*(bw+8),234,bw,32},"Technical details",[this]{inputTechnical=!inputTechnical;},inputTechnical);
 if(inputTechnical){const char* signals[]={"Front port 1: $4016 D0","Front port 2: $4017 D0","Expansion 1: $4016 D1","Expansion 2: $4017 data"};text(x,216,std::string(signals[slot])+" | Device ID "+std::to_string(kind),1,true);}
 if(connected&&k!=10){
  btn(33,{x,273,half,29},"Host: "+assignedControllerName(host),[=]{cycleControllerForPort(host);saveInputBindings();});
 }
 auto hint=romLoaded?extendedHint(ciphernes_default_input_device(core)):std::vector<std::pair<int,int>>{};
 std::string hintLabel=hint.empty()?"No supported NES 2.0 hint":hint.size()==2?"Hint: two SNES controllers":std::string("Hint: ")+device(100+hint[0].second).name;
 btn(34,{x+half+10,273,half,29},inputHintConfirm?"Confirm input recommendation":hintLabel,[=]{
  if(!inputHintConfirm){inputHintConfirm=true;toast("Activate again to apply the ROM input recommendation");return;}
  inputHintConfirm=false;for(auto [at,dev]:hint){inputExpansion=at>=2;if(at<2)controllerTab=at;extSelected=at;inputSelectDevice(at,100+dev);if(inputPendingSlot>=0)break;}
 },false,!locked&&!hint.empty());

 struct Row{std::string name;int index;bool ext;};
 std::vector<Row> rows;
 auto addPad=[&](int i,std::string n){rows.push_back({std::move(n),i,false});};
 auto addExt=[&](int i,std::string n){rows.push_back({std::move(n),i,true});};
 int oy=310;
 if(!inputExpansion){
  if(consoleModel()!=2){
   btn(38,{x,oy,wide,28},"Connect Four Score (four pads)",[this]{toggleFourScore();},false,!locked&&!avi.isOpen()&&hardwareSelectionAllowed(consoleModel(),true));oy+=32;
  }else if(slot==1){
   btn(39,{x,oy,wide,28},microphoneCapture?"Press microphone key":"Microphone: "+desktopKeyName(microphoneKey),[this]{capturePort=captureIndex=extCapture=-1;microphoneCapture=true;},microphoneCapture,!locked);oy+=31;
   text(x,oy,"Famicom pad 2 has no Start/Select buttons.",1,true);oy+=17;
  }
 }
 auto option=[&](int id,std::string label,std::function<void()> f){btn(id,{x,oy,wide,27},label,std::move(f));oy+=31;};
 if(connected){
  if(kind>=2&&kind<=5){for(int i=0;i<12;++i)addPad(MAT_BINDING_BASE+i,"Sensor "+std::to_string(i+1));}
  else if(kind==1){option(50,"Aim calibration and trigger test",[this]{dispatchCommand(CMD_INPUT_DIAGNOSTICS);});text(x,oy,"Mouse aims; left click fires.",1,true);oy+=18;}
  else if(k==10){
   option(50,"Piano octave: C"+std::to_string(pianoOctave),[this]{releaseExtendedPiano();pianoOctave=pianoOctave==7?2:pianoOctave+1;saveInputBindings();});
   option(51,"MIDI: "+(pianoHost.endpoint.empty()?std::string("Internal tone monitor"):pianoHost.endpoint),[this]{auto v=MiracleHost::endpoints();auto it=std::find(v.begin(),v.end(),pianoHost.endpoint);if(!v.empty()&&!pianoHost.openPort(v[it==v.end()?0:(size_t(it-v.begin())+1)%v.size()]))toast("MIDI device unavailable");});
   text(x,oy,"Z S X D C V G B H N J M / Q 2 W 3 E R 5 T 6 Y 7 U",1,true);oy+=19;text(x,oy,"Space: sustain   Alt+1-8: panel controls",1,true);oy+=19;
  }else if(k==9){for(int i=0;i<6;++i)addExt(4+i,"Buzzer "+std::to_string(i+1));}
  else if(isExtPointer(k)||k>=11){
   int ow=(wide-16)/3;
   btn(50,{x,oy,ow,28},extMouseSlot==slot?"System mouse: assigned":"Assign system mouse",[=]{extMouseSlot=slot;saveInputBindings();},extMouseSlot==slot);
   if(isExtPointer(k)){
    btn(51,{x+ow+8,oy,ow,28},"Pointer speed: "+std::to_string(extMouseScale),[this]{extMouseScale=extMouseScale%4+1;saveInputBindings();});
    btn(52,{x+2*(ow+8),oy,ow,28},extMouseRelative?"Capture: On":"Capture: Off",[this]{extMouseRelative=!extMouseRelative;saveInputBindings();},extMouseRelative);
   }
   oy+=33;
   if(k==3||k==4||k==8||(k>=11&&k<=13)){
    std::string opt=k==3?(extOptions[slot]&1?"Hyper Click: Low":"Hyper Click: High"):k==4?(extOptions[slot]&1?"Subor: E always":"Subor: E by movement"):k==8?std::string("Hori: ")+(extOptions[slot]&1?"Low / ":"High / ")+(extOptions[slot]&2?"Right":"Left"):std::string("Vaus: ")+(extOptions[slot]==1?"Full raw range":extOptions[slot]==2?"Wide calibration":"Typical calibration");
    option(53,opt,[=]{extOptions[slot]=(extOptions[slot]+1)%(k==8?4:k>=11?3:2);syncExtendedOptions(slot);saveInputBindings();});
   }
   if(k>=11&&k<=13){addPad(2,"Rotate left");addPad(3,"Rotate right");addPad(4,"Trigger");if(k>=12){text(x,oy,"Second paddle uses Player 2 bindings in Controllers.",1,true);oy+=17;}}
   else{for(int i=0;i<4;++i)addPad(i,std::array<const char*,4>{"Up","Down","Left","Right"}[i]);addPad(4,"Left button");addPad(5,"Right button");if(k>=14)addExt(0,"Middle button");if(k==8)for(int i=0;i<4;++i)addExt(i,std::array<const char*,4>{"A","X","L","R"}[i]);}
  }else if(kind==0||k==1){
   const char* labels[]={"Up","Down","Left","Right","A","B","Start","Select"};
   for(int i=0;i<(consoleModel()==2&&slot==1?6:8);++i)addPad(i,k==1&&i==4?"B":k==1&&i==5?"Y":labels[i]);if(k==1)for(int i=0;i<4;++i)addExt(i,std::array<const char*,4>{"A","X","L","R"}[i]);
  }
 }
 if(slot<2&&connected&&!portMat[slot]&&!portZapper[slot]){
   const char* names[]={"Save state","Load state","Change slot","Screenshot","Start AVI","Stop AVI","Rewind","Fast-forward","Take over TAS"};
   for(int i=0;i<SPECIAL_ACTION_COUNT;++i)addPad(8+i,names[i]);
 }
 if(!rows.empty()){
  int per=std::max(1,(foot-oy-45)/29),pages=(int(rows.size())+per-1)/per;inputBindingPage=std::clamp(inputBindingPage,0,pages-1);
  int kx=x+wide*36/100,kw=wide*30/100,px=kx+kw+6,pw=w-x-px;
  text(x,oy,"Action",1,true);text(kx,oy,"Keyboard",1,true);text(px,oy,"Gamepad",1,true);oy+=16;
  for(int i=0;i<per&&inputBindingPage*per+i<int(rows.size());++i){auto r=rows[inputBindingPage*per+i];int idx=r.index;int yy=oy+i*29;
   int key=r.ext?extKeys[slot][idx]:idx>=MAT_BINDING_BASE?matKeys[host][idx-MAT_BINDING_BASE]:idx<8?controllerKeys[host][idx]:specialKeys[host][idx-8];
   PadBinding pad=r.ext?extPads[slot][idx]:idx>=MAT_BINDING_BASE?matPadBindings[host][idx-MAT_BINDING_BASE]:idx<8?controllerPadBindings[host][idx]:specialPadBindings[host][idx-8];
   text(x+4,yy+7,r.name,2);
   for(int b=0;b<2;++b){bool active=r.ext?extCapture==idx&&extCapturePad==bool(b):capturePort==host&&captureIndex==idx&&capturePad==bool(b);
    std::string label=active?(b?"Press gamepad":"Press key"):b?desktopPadName(pad):desktopKeyName(SDL_Scancode(key));if(!active&&!r.ext&&bindingConflict(host,idx,b))label+=" *";
    btn((r.ext?300:100)+idx*2+b,{b?px:kx,yy,b?pw:kw,26},label,[=]{microphoneCapture=false;capturePort=captureIndex=extCapture=-1;if(r.ext){extSelected=slot;extCapture=idx;extCapturePad=b!=0;}else{capturePort=host;captureIndex=idx;capturePad=b!=0;}},active);
   }
  }
  btn(60,{x,foot-30,94,26},"Previous",[this]{--inputBindingPage;},false,inputBindingPage>0);
  btn(61,{x+102,foot-30,94,26},"Next",[this]{++inputBindingPage;},false,inputBindingPage+1<pages);
  text(x+208,foot-24,"Bindings "+std::to_string(inputBindingPage+1)+" / "+std::to_string(pages),1,true);
 }else if(!connected)text(x,oy,"Select or reconnect a device to configure it.",2,true);
 int fw=(wide-32)/5;
 btn(70,{x,foot,fw,34},"Reset mappings",[this]{if(inputResetConfirm){resetInputBindings();resetExtendedBindings();inputResetConfirm=false;saveInputBindings();}else{inputResetConfirm=true;toast("Select Reset mappings again to reset all bindings");}});
 btn(71,{x+fw+8,foot,fw,34},"Unassign",[this]{if(microphoneCapture){microphoneKey=SDL_SCANCODE_UNKNOWN;microphoneCapture=false;}else if(extCapture>=0){if(extCapturePad)extPads[extSelected][extCapture]=PadBinding();else extKeys[extSelected][extCapture]=0;extCapture=-1;}else if(capturePort>=0){int p=capturePort,i=captureIndex;if(capturePad){if(i>=MAT_BINDING_BASE)matPadBindings[p][i-MAT_BINDING_BASE]=PadBinding();else if(i<8)controllerPadBindings[p][i]=PadBinding();else specialPadBindings[p][i-8]=PadBinding();}else{if(i>=MAT_BINDING_BASE)matKeys[p][i-MAT_BINDING_BASE]=0;else if(i<8)controllerKeys[p][i]=SDL_SCANCODE_UNKNOWN;else specialKeys[p][i-8]=SDL_SCANCODE_UNKNOWN;}capturePort=captureIndex=-1;}saveInputBindings();},false,capturePort>=0||extCapture>=0||microphoneCapture);
 btn(72,{x+2*(fw+8),foot,fw,34},"Save",[this]{toast(saveInputBindings()?"Bindings saved":"Save failed");});
 btn(74,{x+3*(fw+8),foot,fw,34},"Save & Return",[this]{if(saveInputBindings())returnPage();else toast("Save failed");});
 btn(73,{x+4*(fw+8),foot,fw,34},"Return",[this]{returnPage();});
 return controls;
}
void App::drawControllerScreen(int w,int h){inputControls(w,h,true);}
void App::inputClick(int x,int y,int w,int h,bool back){
 auto controls=inputControls(w,h,false);
 for(int i=0;i<int(controls.size());++i)if(pointInRect(x,y,controls[i].r)){
  auto c=controls[i];if(!c.enabled)return;
  if(c.id!=70)inputResetConfirm=false;if(c.id!=34)inputHintConfirm=false;
  inputFocus=i;if(back){if(c.id==30){int slot=inputExpansion?extSelected:controllerTab;auto v=input_ui::choices(slot);int kind=slot<2?selectedPortKind(slot):100+extChoice[slot];auto it=std::find(v.begin(),v.end(),kind);int i=it==v.end()?0:int(it-v.begin());inputSelectDevice(slot,v[(i+int(v.size())-1)%v.size()]);}}else c.action();uiDirty=true;return;
 }
}
bool App::inputKey(const SDL_KeyboardEvent& e){
 auto k=e.keysym.scancode;
 if(k==SDL_SCANCODE_ESCAPE){if(inputPendingSlot>=0){inputPendingSlot=-1;inputFocus=-1;}else if(inputPicker){inputPicker=false;inputFocus=-1;}else returnPage();return true;}
 int w=0,h=0;uiDimensions(w,h);w-=reservedSidebar();auto v=inputControls(w,h,false);
 if(k==SDL_SCANCODE_TAB||k==SDL_SCANCODE_UP||k==SDL_SCANCODE_DOWN||k==SDL_SCANCODE_LEFT||k==SDL_SCANCODE_RIGHT){
  int d=(k==SDL_SCANCODE_UP||k==SDL_SCANCODE_LEFT||(k==SDL_SCANCODE_TAB&&(e.keysym.mod&(KMOD_LSHIFT|KMOD_RSHIFT))))?-1:1;
  if(inputFocus<0&&d<0)inputFocus=0;for(size_t i=0;i<v.size();++i){inputFocus=(inputFocus+d+int(v.size()))%int(v.size());if(v[inputFocus].enabled)break;}uiDirty=true;
 }else if(k==SDL_SCANCODE_RETURN&&inputFocus>=0&&inputFocus<int(v.size())&&v[inputFocus].enabled){auto c=v[inputFocus];if(c.id!=70)inputResetConfirm=false;if(c.id!=34)inputHintConfirm=false;c.action();uiDirty=true;}
 return true;
}
SDL_Rect App::inputControlRect(int w,int h,int id){for(auto& c:inputControls(w,h,false))if(c.id==id)return c.r;return {-100,-100,0,0};}
