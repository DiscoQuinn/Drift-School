#pragma once
#include <SDL.h>
#include <atomic>
#include <vector>
#include <cmath>
#include <algorithm>
static SDL_AudioDeviceID schoolHornDevice=0;
static std::atomic<bool> schoolHornHeld{false};
static void schoolHornAudio(void*,Uint8* bytes,int len){
    float* samples=reinterpret_cast<float*>(bytes);static double phase=0,envelope=0;
    for(int i=0;i<len/static_cast<int>(sizeof(float));++i){
        double target=schoolHornHeld.load()?1:0;envelope+=(target-envelope)*.004;
        samples[i]=static_cast<float>(.12*envelope*(std::sin(phase*350)+.8*std::sin(phase*440)+.2*std::sin(phase*700)));
        phase+=6.283185307179586/48000;if(phase>6.283185307179586)phase-=6.283185307179586;
    }
}
struct SchoolActionBinding {int key,button;bool raw;};
static SchoolActionBinding schoolActions[3]={{SDL_SCANCODE_H,SDL_CONTROLLER_BUTTON_LEFTSTICK,false},{SDL_SCANCODE_F12,SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,false},{SDL_SCANCODE_INSERT,SDL_CONTROLLER_BUTTON_RIGHTSTICK,false}};
struct SchoolPad {SDL_GameController* controller;SDL_Joystick* joystick;int device;};
static std::vector<SchoolPad> schoolPads;
static bool schoolActionPrevious[3]={},schoolActionLoaded=false;
static Uint32 schoolPadRefresh=0,schoolActionNoticeUntil=0;
static std::string schoolActionNotice;
static void* schoolBindingsScreen=nullptr;
static int schoolBindingLabels[3],schoolBindingStatus=-1,schoolBindingCapture=-1;
static bool schoolBindingArmed=false;
static const char* schoolActionNames[]={"Horn","Record start / stop","Event marker"};
static int schoolRawButton(const SchoolPad& pad,int action){
    const auto& binding=schoolActions[action];if(binding.raw)return binding.button;
    if(!pad.controller)return -1;
    auto b=SDL_GameControllerGetBindForButton(pad.controller,static_cast<SDL_GameControllerButton>(binding.button));
    return b.bindType==SDL_CONTROLLER_BINDTYPE_BUTTON?b.value.button:-1;
}
static void schoolReserveActions(){
    int keys[3];std::vector<int> buttons;
    for(int a=0;a<3;++a){keys[a]=SDL_GetKeyFromScancode(static_cast<SDL_Scancode>(schoolActions[a].key));for(const auto& p:schoolPads){int b=schoolRawButton(p,a);if(b>=0&&b<GFCTRL_JOY_MAX_BUTTONS)buttons.push_back(p.device*GFCTRL_JOY_MAX_BUTTONS+b);}}
    GfSchoolReserveControls(keys,3,buttons.data(),static_cast<unsigned>(buttons.size()));
}
static void schoolPadsUpdate(){
    Uint32 now=SDL_GetTicks();if(now-schoolPadRefresh<500&&schoolPadRefresh)return;schoolPadRefresh=now;
    bool valid=schoolPads.size()==static_cast<unsigned>(SDL_NumJoysticks());for(const auto& p:schoolPads)valid=valid&&SDL_JoystickGetAttached(p.joystick);
    if(valid)return;
    for(auto& p:schoolPads){if(p.controller)SDL_GameControllerClose(p.controller);else SDL_JoystickClose(p.joystick);}schoolPads.clear();
    for(int i=0;i<SDL_NumJoysticks();++i){SDL_GameController* c=SDL_IsGameController(i)?SDL_GameControllerOpen(i):nullptr;SDL_Joystick* j=c?SDL_GameControllerGetJoystick(c):SDL_JoystickOpen(i);if(j)schoolPads.push_back({c,j,i});}
    schoolReserveActions();
}
static bool schoolActionDown(int a){
    const auto& b=schoolActions[a];int count=0;const Uint8* keys=SDL_GetKeyboardState(&count);
    bool down=b.key>0&&b.key<count&&keys[b.key];
    for(const auto& p:schoolPads){int n=schoolRawButton(p,a);if(n>=0&&n<SDL_JoystickNumButtons(p.joystick))down=down||SDL_JoystickGetButton(p.joystick,n);}
    return down;
}
static void schoolActionSave(){
    void* config=GfParmReadFileLocal("config/school-controls.xml",GFPARM_RMODE_CREAT);
    for(int a=0;a<3;++a){std::string path="actions/"+std::to_string(a);GfParmSetNum(config,path.c_str(),"key",nullptr,schoolActions[a].key);GfParmSetNum(config,path.c_str(),"button",nullptr,schoolActions[a].button);GfParmSetNum(config,path.c_str(),"raw",nullptr,schoolActions[a].raw);}
    GfParmWriteFileLocal("config/school-controls.xml",config,"Drift School controls");GfParmReleaseHandle(config);schoolReserveActions();
}
static void schoolActionsInit(){
    SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER|SDL_INIT_AUDIO);
    if(!schoolActionLoaded){void* config=GfParmReadFileLocal("config/school-controls.xml",GFPARM_RMODE_CREAT);for(int a=0;a<3;++a){std::string path="actions/"+std::to_string(a);auto& b=schoolActions[a];b.key=static_cast<int>(GfParmGetNum(config,path.c_str(),"key",nullptr,b.key));b.button=static_cast<int>(GfParmGetNum(config,path.c_str(),"button",nullptr,b.button));b.raw=GfParmGetNum(config,path.c_str(),"raw",nullptr,0)!=0;}GfParmReleaseHandle(config);schoolActionLoaded=true;}
    schoolPadRefresh=0;schoolPadsUpdate();schoolReserveActions();for(int a=0;a<3;++a)schoolActionPrevious[a]=schoolActionDown(a);
    SDL_AudioSpec wanted={};wanted.freq=48000;wanted.format=AUDIO_F32SYS;wanted.channels=1;wanted.samples=512;wanted.callback=schoolHornAudio;
    if(!schoolHornDevice){schoolHornDevice=SDL_OpenAudioDevice(nullptr,0,&wanted,nullptr,0);if(schoolHornDevice)SDL_PauseAudioDevice(schoolHornDevice,0);else GfLogWarning("School horn audio unavailable: %s\n",SDL_GetError());}
}
static void schoolActionsStop(){
    schoolHornHeld=false;if(schoolHornDevice){SDL_CloseAudioDevice(schoolHornDevice);schoolHornDevice=0;}
    for(auto& p:schoolPads){if(p.controller)SDL_GameControllerClose(p.controller);else SDL_JoystickClose(p.joystick);}schoolPads.clear();GfSchoolReserveControls(nullptr,0,nullptr,0);
}
static void schoolNotice(const std::string& text){schoolActionNotice=text;schoolActionNoticeUntil=SDL_GetTicks()+3500;}
static void schoolActionsTick(){
    schoolPadsUpdate();
    for(int a=0;a<3;++a){bool down=schoolActionDown(a);if(a==0)schoolHornHeld=down;
        if(down&&!schoolActionPrevious[a]){
            if(a==1){schoolLogToggle(nullptr);schoolNotice(schoolLog.active()?"Recording started":schoolLog.status);}
            if(a==2){const auto* s=LmRaceEngine().outData()->s;unsigned marker=s?GfSchoolTraceMarker(s->currentTime):0;schoolNotice(marker?"Event marker "+std::to_string(marker):"Start recording before marking an event");}
        }schoolActionPrevious[a]=down;
    }
}
static void schoolBindingsRefresh(){
    for(int a=0;a<3;++a){const auto& b=schoolActions[a];const char* logical=b.button==SDL_CONTROLLER_BUTTON_LEFTSTICK?"L3":b.button==SDL_CONTROLLER_BUTTON_RIGHTSTICK?"R3":b.button==SDL_CONTROLLER_BUTTON_RIGHTSHOULDER?"RB":SDL_GameControllerGetStringForButton(static_cast<SDL_GameControllerButton>(b.button));
        std::string text=std::string(schoolActionNames[a])+": "+SDL_GetScancodeName(static_cast<SDL_Scancode>(b.key))+" / "+(b.raw?"button "+std::to_string(b.button):logical?logical:"unmapped");GfuiLabelSetText(schoolBindingsScreen,schoolBindingLabels[a],text.c_str());}
}
static void schoolBindingBegin(void* code){schoolBindingCapture=static_cast<int>(reinterpret_cast<size_t>(code));schoolBindingArmed=false;GfuiLabelSetText(schoolBindingsScreen,schoolBindingStatus,schoolBindingCapture%2?"Release buttons, then press the desired controller button":"Release keys, then press the desired keyboard key");}
static void schoolBindingsReturn(void*){schoolBindingCapture=-1;schoolHornHeld=false;for(int a=0;a<3;++a)schoolActionPrevious[a]=schoolActionDown(a);GfuiScreenActivate(schoolLogScreen);}
static void schoolBindingsDraw(){GfuiRedraw();GfuiSwapBuffers();}
static void schoolBindingsIdle(unsigned,void*){
    SDL_JoystickUpdate(); // legacy controls disable joystick events; capture must poll while physics is paused
    schoolPadsUpdate();int key=-1,button=-1,count=0;const Uint8* keys=SDL_GetKeyboardState(&count);
    if(schoolBindingCapture>=0){for(int k=1;k<count;++k)if(keys[k]){key=k;break;}for(const auto& p:schoolPads)for(int b=0;b<SDL_JoystickNumButtons(p.joystick);++b)if(SDL_JoystickGetButton(p.joystick,b)){button=b;break;}
        bool pressed=schoolBindingCapture%2?button>=0:key>=0;
        if(!pressed)schoolBindingArmed=true;
        else if(schoolBindingArmed){int a=schoolBindingCapture/2;auto& b=schoolActions[a];bool duplicate=false;
            if(schoolBindingCapture%2){for(int j=0;j<3;++j)if(j!=a)for(const auto& p:schoolPads)if(schoolRawButton(p,j)==button)duplicate=true;if(!duplicate){b.button=button;b.raw=true;}}
            else {bool reserved=(key>=SDL_SCANCODE_F1&&key<=SDL_SCANCODE_F11)||key==SDL_SCANCODE_ESCAPE||key==SDL_SCANCODE_P;
                for(int j=0;j<3;++j)if(j!=a&&schoolActions[j].key==key)duplicate=true;duplicate=duplicate||reserved;
                if(!duplicate)b.key=key;}
            if(duplicate)GfuiLabelSetText(schoolBindingsScreen,schoolBindingStatus,"Already assigned/reserved. Release and choose another.");
            else{schoolActionSave();schoolBindingsRefresh();GfuiLabelSetText(schoolBindingsScreen,schoolBindingStatus,"Saved. These inputs take priority over driving assignments.");schoolBindingCapture=-1;}
            schoolBindingArmed=false;
        }
    }
    GfuiApp().eventLoop().postRedisplay();
}
static void schoolBindingsOpen(void*){
    schoolHornHeld=false;GfuiScreenActivate(schoolBindingsScreen);schoolBindingsRefresh();GfuiApp().eventLoop().setRecomputeCB(schoolBindingsIdle,nullptr);GfuiApp().eventLoop().setRedisplayCB(schoolBindingsDraw);
}
