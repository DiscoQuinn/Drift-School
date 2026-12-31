#pragma once
#include <SDL.h>
#include <atomic>
#include <vector>
#include <cmath>
#include <algorithm>
static SDL_AudioDeviceID schoolHornDevice=0;
static std::atomic<bool> schoolHornHeld{false};
// Reuse the school effects device. Only the audio thread owns cursor and
// pitch. Swap the immutable mono sample under SDL's device lock.
namespace schoolRideSound {
static std::vector<float> engine;
static std::atomic<float> pitch{1},gain{0};
static void load(){
    if(!schoolHornDevice || !engine.empty())return;
    SDL_AudioSpec wav={};Uint8* bytes=nullptr;Uint32 size=0;
    auto path=std::string(GfDataDir())+"cars/models/sc-kanagawa-z35gts/350z.wav";
    if(!SDL_LoadWAV(path.c_str(),&wav,&bytes,&size))return;
    if(wav.format==AUDIO_S16SYS && wav.channels==1 && wav.freq==44100 && size>=4){
        std::vector<float> samples(size/2);
        auto pcm=reinterpret_cast<const Sint16*>(bytes);
        for(size_t i=0;i<samples.size();i++)samples[i]=pcm[i]/32768.f;
        SDL_LockAudioDevice(schoolHornDevice);engine.swap(samples);SDL_UnlockAudioDevice(schoolHornDevice);
    }
    SDL_FreeWAV(bytes);
}
static void update(double rpm,double gas){
    pitch=float(std::max(.08,rpm*.77/6000.)*44100./48000.);
    gain=rpm>0?float(.14+.23*std::max(0.,std::min(1.,gas))):0.f;
}
static float sample(){
    static double pos=0,rate=1,level=0;
    if(engine.empty())return 0;
    level+=.003*(gain.load()-level);
    if(level<.00001){rate=pitch.load();return 0;}
    rate+=.004*(pitch.load()-rate);
    size_t i=size_t(pos),j=(i+1)%engine.size();
    float value=float(level*(engine[i]+(engine[j]-engine[i])*(pos-i)));
    pos+=rate;if(pos>=engine.size())pos-=engine.size();
    return value;
}
}
static void schoolHornAudio(void*,Uint8* bytes,int len){
    float* samples=reinterpret_cast<float*>(bytes);static double phase=0,envelope=0;
    for(int i=0;i<len/static_cast<int>(sizeof(float));++i){
        double target=schoolHornHeld.load()?1:0;envelope+=(target-envelope)*.004;
        samples[i]=schoolRideSound::sample()+static_cast<float>(.12*envelope*(std::sin(phase*350)+.8*std::sin(phase*440)+.2*std::sin(phase*700)));
        phase+=6.283185307179586/48000;if(phase>6.283185307179586)phase-=6.283185307179586;
    }
}
struct SchoolActionBinding {int key,button;bool raw;};
static constexpr int schoolShortcutCount = 6;
enum SchoolPadAction { PadHandbrake = 6, PadShiftUp, PadShiftDown, PadClutch, PadLookBack, schoolActionCount };
static void schoolPauseOpen(void*);
static void schoolResetSpawn(void*);
static void schoolSaveSpawn(void*);
static SchoolActionBinding schoolActions[schoolActionCount]={{SDL_SCANCODE_H,SDL_CONTROLLER_BUTTON_LEFTSTICK,false},{SDL_SCANCODE_F12,SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,false},{SDL_SCANCODE_INSERT,SDL_CONTROLLER_BUTTON_DPAD_UP,false},{SDL_SCANCODE_ESCAPE,SDL_CONTROLLER_BUTTON_START,false},{SDL_SCANCODE_BACKSPACE,SDL_CONTROLLER_BUTTON_DPAD_DOWN,false},{SDL_SCANCODE_HOME,SDL_CONTROLLER_BUTTON_BACK,false},
    {SDL_SCANCODE_UNKNOWN,SDL_CONTROLLER_BUTTON_A,false},
    {SDL_SCANCODE_UNKNOWN,SDL_CONTROLLER_BUTTON_B,false},
    {SDL_SCANCODE_UNKNOWN,SDL_CONTROLLER_BUTTON_X,false},
    {SDL_SCANCODE_UNKNOWN,SDL_CONTROLLER_BUTTON_LEFTSHOULDER,false},
    {SDL_SCANCODE_UNKNOWN,SDL_CONTROLLER_BUTTON_Y,false}};
struct SchoolPad {SDL_GameController* controller;SDL_Joystick* joystick;int device;};
static std::vector<SchoolPad> schoolPads;
static bool schoolActionPrevious[schoolActionCount]={},schoolActionLoaded=false;
static Uint32 schoolPadRefresh=0,schoolActionNoticeUntil=0;
static std::string schoolActionNotice;
static void* schoolBindingsScreen=nullptr;
static int schoolBindingLabels[schoolActionCount],schoolBindingStatus=-1,schoolBindingCapture=-1;
static bool schoolBindingArmed=false;
static bool schoolCameraHeld=false;
static void* schoolDrivingKeysScreen=nullptr;
static int schoolDrivingKeyButtons[9], schoolDrivingKeyCapture=-1;
static bool schoolDrivingKeyArmed=false;
static int schoolDrivingKeys[]={SDL_SCANCODE_LEFT,SDL_SCANCODE_RIGHT,SDL_SCANCODE_UP,SDL_SCANCODE_DOWN,SDL_SCANCODE_SPACE,SDL_SCANCODE_X,SDL_SCANCODE_Z,SDL_SCANCODE_LSHIFT,SDL_SCANCODE_V};
static const char* schoolDrivingNames[]={"Steer left","Steer right","Throttle","Brake","Handbrake","Shift up","Shift down","Clutch","Reset camera"};

static void schoolSetLiveInput(unsigned slot,double value) {
    const double old=GfSchoolSetting(slot);
    if(old!=value)GfSchoolSettingAdjust(slot,value-old);
}
struct SchoolAxisBinding {
    std::string guid;
    int axis=-1, rest=0, end=0;
};
static SchoolAxisBinding schoolAxes[4];
static const char* schoolAxisNames[]={"Steer left","Steer right","Throttle","Brake"};
static int schoolAxisCapture=-1;
static std::vector<SchoolAxisBinding> schoolAxisRest;
static SchoolAxisBinding schoolAxisPeak;
static std::string schoolPadGuid(const SchoolPad& pad){
    char guid[33]={};
    SDL_JoystickGetGUIDString(SDL_JoystickGetGUID(pad.joystick),guid,sizeof(guid));
    return guid;
}
static double schoolAxisValue(const SchoolAxisBinding& binding,bool& found){
    if(binding.axis<0 || binding.rest==binding.end)return 0;
    for(const auto& pad:schoolPads){
        if(!SDL_JoystickGetAttached(pad.joystick) || binding.axis>=SDL_JoystickNumAxes(pad.joystick)
            || binding.guid!=schoolPadGuid(pad))continue;
        found=true;
        const int value=SDL_JoystickGetAxis(pad.joystick,binding.axis);
        return std::max(0.0,std::min(1.0,static_cast<double>(value-binding.rest)/(binding.end-binding.rest)));
    }
    return 0;
}
static bool schoolActionDown(int action);
// Three layers can supply a request. Keep the keyboard active while reading the
// first mapped pad, then let calibrated axes replace their individual channels.
// The axis mask tells the driver which requests were supplied, even at zero.
static void schoolPollDriving() {
    SDL_JoystickUpdate();
    int count=0;
    const auto* keys=SDL_GetKeyboardState(&count);
    const bool focused=SDL_GetKeyboardFocus()!=nullptr;
    for(int i=0;i<9;++i) {
        const int k=schoolDrivingKeys[i];
        schoolSetLiveInput(i<7?22+i:30+i-7,focused && k>0 && k<count && keys[k] &&
            !GfSchoolControlReserved(true,SDL_GetKeyFromScancode(static_cast<SDL_Scancode>(k))));
    }
    double steer=0,throttle=0,brake=0;
    bool mapped=false,reset=false;
    if(focused) for(const auto& entry:schoolPads) {
        auto* pad=entry.controller;
        if(!pad || !SDL_GameControllerGetAttached(pad))continue;
        steer=-std::max(-1.0,SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_LEFTX)/32767.0);
        if(std::fabs(steer)<.08)steer=0;
        throttle=std::max(0.0,SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_TRIGGERRIGHT)/32767.0);
        brake=std::max(0.0,SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_TRIGGERLEFT)/32767.0);
        mapped=true;
        reset=SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_RIGHTSTICK);
        break;
    }
    int axisMask=mapped?7:0;
    if(focused){
        bool steeringBound=false, throttleBound=false, brakeBound=false;
        const double left=schoolAxisValue(schoolAxes[0],steeringBound);
        const double right=schoolAxisValue(schoolAxes[1],steeringBound);
        const double throttleAxis=schoolAxisValue(schoolAxes[2],throttleBound);
        const double brakeAxis=schoolAxisValue(schoolAxes[3],brakeBound);
        if(steeringBound){steer=left-right;axisMask|=1;}
        if(throttleBound){throttle=throttleAxis;axisMask|=2;}
        if(brakeBound){brake=brakeAxis;axisMask|=4;}
    }
    schoolSetLiveInput(16,steer);schoolSetLiveInput(17,throttle);schoolSetLiveInput(18,brake);
    schoolSetLiveInput(19,focused && schoolActionDown(PadHandbrake));
    schoolSetLiveInput(20,focused && schoolActionDown(PadShiftUp));
    schoolSetLiveInput(21,focused && schoolActionDown(PadShiftDown));
    schoolSetLiveInput(30,GfSchoolSetting(30)>0.5 || (focused && schoolActionDown(PadClutch)));
    schoolSetLiveInput(32,axisMask);
    schoolSetLiveInput(33,focused && schoolActionDown(PadLookBack));
    reset=reset || GfSchoolSetting(31)>0.5;
    if(reset && !schoolCameraHeld)schoolSetLiveInput(29,1);
    schoolCameraHeld=reset;
}
static const char* schoolActionNames[]={"Horn","Coach cycle","Event marker","Pause menu","Reset car","Save reset point",
    "Handbrake","Shift up","Shift down","Clutch","Look back"};
static int schoolRawButton(const SchoolPad& pad,int action){
    const auto& binding=schoolActions[action];if(binding.raw)return binding.button;
    if(!pad.controller)return -1;
    auto b=SDL_GameControllerGetBindForButton(pad.controller,static_cast<SDL_GameControllerButton>(binding.button));
    return b.bindType==SDL_CONTROLLER_BINDTYPE_BUTTON?b.value.button:-1;
}
static void schoolReserveActions(){
    int keys[schoolActionCount];std::vector<int> buttons;
    for(const auto& p:schoolPads)if(p.controller){
        const int count=std::min(SDL_JoystickNumButtons(p.joystick),GFCTRL_JOY_MAX_BUTTONS);
        for(int button=0;button<count;++button)
            buttons.push_back(p.device*GFCTRL_JOY_MAX_BUTTONS+button);
    }
    for(int a=0;a<schoolActionCount;++a){keys[a]=SDL_GetKeyFromScancode(static_cast<SDL_Scancode>(schoolActions[a].key));for(const auto& p:schoolPads){int b=schoolRawButton(p,a);if(b>=0&&b<GFCTRL_JOY_MAX_BUTTONS)buttons.push_back(p.device*GFCTRL_JOY_MAX_BUTTONS+b);}}
    GfSchoolReserveControls(keys,schoolActionCount,buttons.data(),static_cast<unsigned>(buttons.size()));
}
static void schoolPadsUpdate(){
    Uint32 now=SDL_GetTicks();if(now-schoolPadRefresh<500&&schoolPadRefresh)return;schoolPadRefresh=now;
    bool valid=schoolPads.size()==static_cast<unsigned>(SDL_NumJoysticks());for(const auto& p:schoolPads)valid=valid&&SDL_JoystickGetAttached(p.joystick);
    if(valid)return;
    for(auto& p:schoolPads){if(p.controller)SDL_GameControllerClose(p.controller);else SDL_JoystickClose(p.joystick);}schoolPads.clear();
    for(int i=0;i<SDL_NumJoysticks();++i){SDL_GameController* c=SDL_IsGameController(i)?SDL_GameControllerOpen(i):nullptr;SDL_Joystick* j=c?SDL_GameControllerGetJoystick(c):SDL_JoystickOpen(i);if(j)schoolPads.push_back({c,j,i});}
    schoolReserveActions();
}
// During a parked choice, reserve only the pad controls used to navigate.
// Leave keyboard driving, analog inputs and non-controller wheel buttons live.
static bool bayNavigation=false,baySelect=false;
static bool schoolActionDown(int a){
    const auto& b=schoolActions[a];int count=0;const Uint8* keys=SDL_GetKeyboardState(&count);
    bool down=b.key>0&&b.key<count&&keys[b.key];
    for (const auto& p : schoolPads) {
        if(bayNavigation && p.controller){
            int button=b.button;
            if(b.raw){
                for(int key=0;key<SDL_CONTROLLER_BUTTON_MAX;key++){
                    auto bind=SDL_GameControllerGetBindForButton(p.controller,static_cast<SDL_GameControllerButton>(key));
                    if(bind.bindType==SDL_CONTROLLER_BINDTYPE_BUTTON && bind.value.button==b.button){button=key;break;}
                }
            }
            if((button>=SDL_CONTROLLER_BUTTON_DPAD_UP && button<=SDL_CONTROLLER_BUTTON_DPAD_RIGHT) ||
               (baySelect && button==SDL_CONTROLLER_BUTTON_A))continue;
        }
        if (!b.raw && p.controller) {
            down = down || SDL_GameControllerGetButton(p.controller,
                static_cast<SDL_GameControllerButton>(b.button));
        } else {
            const int n = schoolRawButton(p,a);
            if (n >= 0 && n < SDL_JoystickNumButtons(p.joystick))
                down = down || SDL_JoystickGetButton(p.joystick,n);
        }
    }
    return down;
}
#include "school_bindings_store.h"

static void schoolActionsInit(){
    SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER|SDL_INIT_AUDIO);
    if (!schoolActionLoaded) schoolLoadBindings();
    schoolPadRefresh=0;
    schoolPadsUpdate();
    schoolReserveActions();
    for(int action=0; action<schoolActionCount; ++action)
        schoolActionPrevious[action]=schoolActionDown(action);
    SDL_AudioSpec wanted={};wanted.freq=48000;wanted.format=AUDIO_F32SYS;wanted.channels=1;wanted.samples=512;wanted.callback=schoolHornAudio;
    if(!schoolHornDevice){schoolHornDevice=SDL_OpenAudioDevice(nullptr,0,&wanted,nullptr,0);if(schoolHornDevice)SDL_PauseAudioDevice(schoolHornDevice,0);else GfLogWarning("School horn audio unavailable: %s\n",SDL_GetError());}
}
static void schoolActionsStop(){
    for(unsigned i=16;i<34;++i)schoolSetLiveInput(i,0);
    schoolCameraHeld=false;
    schoolHornHeld=false;if(schoolHornDevice){SDL_CloseAudioDevice(schoolHornDevice);schoolHornDevice=0;}
    for(auto& p:schoolPads){if(p.controller)SDL_GameControllerClose(p.controller);else SDL_JoystickClose(p.joystick);}schoolPads.clear();GfSchoolReserveControls(nullptr,0,nullptr,0);
}
static void schoolNotice(const std::string& text){schoolActionNotice=text;schoolActionNoticeUntil=SDL_GetTicks()+3500;}
static void schoolActionsTick(){
    schoolPadsUpdate();
    schoolPollDriving();
    for(int a=0;a<schoolShortcutCount;++a){bool down=schoolActionDown(a);if(a==0)schoolHornHeld=down;
        if(down&&!schoolActionPrevious[a]){
            schoolActionPrevious[a]=true;
            if(a==3){schoolPauseOpen(nullptr);return;}
            if(a==4){schoolResetSpawn(nullptr);return;}
            if(a==5)schoolSaveSpawn(nullptr);
            if(a==1){schoolLogToggle(nullptr);schoolNotice(schoolLog.active()?"Recording started":schoolLog.status);}
            if(a==2 && !schoolCameraHeld){const auto* s=LmRaceEngine().outData()->s;unsigned marker=s?GfSchoolTraceMarker(s->currentTime):0;schoolNotice(marker?"Event marker "+std::to_string(marker):"Start recording before marking an event");}
        }schoolActionPrevious[a]=down;
    }
}
static void schoolBindingsRefresh(){
    for(int a=0;a<schoolActionCount;++a){const auto& b=schoolActions[a];const char* logical=b.button==SDL_CONTROLLER_BUTTON_LEFTSTICK?"L3":b.button==SDL_CONTROLLER_BUTTON_RIGHTSTICK?"R3":b.button==SDL_CONTROLLER_BUTTON_RIGHTSHOULDER?"RB":SDL_GameControllerGetStringForButton(static_cast<SDL_GameControllerButton>(b.button));
        std::string text=std::string(SDL_GetScancodeName(static_cast<SDL_Scancode>(b.key)))+" / "+(b.raw?"button "+std::to_string(b.button):logical?logical:"unmapped");GfuiLabelSetText(schoolBindingsScreen,schoolBindingLabels[a],text.c_str());}
}
static void schoolBindingBegin(void* code){schoolAxisCapture=schoolDrivingKeyCapture=-1;schoolBindingCapture=static_cast<int>(reinterpret_cast<size_t>(code));schoolBindingArmed=false;GfuiLabelSetText(schoolBindingsScreen,schoolBindingStatus,schoolBindingCapture%2?"Release buttons, then press the desired controller button":"Release keys, then press the desired keyboard key");}
static void schoolBindingsReturn(void*){schoolBindingCapture=-1;schoolHornHeld=false;for(int a=0;a<schoolActionCount;++a)schoolActionPrevious[a]=schoolActionDown(a);GfuiScreenActivate(schoolLogScreen);}
static void schoolMenuNavigate(bool capture = false)
{
    static bool previous[4] = {};
    const SDL_GameControllerButton buttons[] = {SDL_CONTROLLER_BUTTON_DPAD_UP,
        SDL_CONTROLLER_BUTTON_DPAD_DOWN, SDL_CONTROLLER_BUTTON_A, SDL_CONTROLLER_BUTTON_B};
    const SDL_Keycode keys[] = {SDLK_UP,SDLK_DOWN,SDLK_RETURN,SDLK_ESCAPE};
    SDL_JoystickUpdate();
    schoolPadsUpdate();
    for (unsigned i=0; i<4; ++i) {
        bool held = false;
        for (const auto& pad : schoolPads)
            if (pad.controller && SDL_GameControllerGetButton(pad.controller,buttons[i])) held = true;
        const bool pressed = held && !previous[i];
        previous[i] = held;
        if (!pressed || capture) continue;
        SDL_Event event = {};
        event.type = SDL_KEYDOWN;
        event.key.state = SDL_PRESSED;
        event.key.keysym.sym = keys[i];
        event.key.keysym.scancode = SDL_GetScancodeFromKey(keys[i]);
        SDL_PushEvent(&event);
        event.type = SDL_KEYUP;
        event.key.state = SDL_RELEASED;
        SDL_PushEvent(&event);
    }
}
static void schoolMenuIdle(unsigned,void*)
{
    schoolMenuNavigate();
    GfuiApp().eventLoop().postRedisplay();
}
void SchoolMainMenuNavigation(void*)
{
    SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER);
    schoolMenuNavigate(true);
    GfuiApp().eventLoop().setRecomputeCB(schoolMenuIdle,nullptr);
}
static void schoolBindingsDraw(){GfuiRedraw();GfuiSwapBuffers();}
static void schoolAxisBegin(void* code){
    schoolBindingCapture=schoolDrivingKeyCapture=-1;
    schoolAxisCapture=static_cast<int>(reinterpret_cast<size_t>(code));
    schoolAxisRest.clear();
    schoolAxisPeak={};
    SDL_JoystickUpdate();
    schoolPadsUpdate();
    for(const auto& pad:schoolPads)
        for(int i=0;i<SDL_JoystickNumAxes(pad.joystick);++i){
            const int value=SDL_JoystickGetAxis(pad.joystick,i);
            schoolAxisRest.push_back({schoolPadGuid(pad),i,value,value});
        }
    if(schoolAxisRest.empty())schoolAxisCapture=-1;
    GfuiLabelSetText(schoolBindingsScreen,schoolBindingStatus,schoolAxisRest.empty()?
        "Connect a controller or wheel first.":"Move the selected control to full travel, then release it.");
}
static bool schoolCaptureAxis(){
    if(schoolAxisCapture<0)return false;
    for(const auto& pad:schoolPads){
        const auto guid=schoolPadGuid(pad);
        for(const auto& axis:schoolAxisRest){
            if(axis.guid!=guid || axis.axis>=SDL_JoystickNumAxes(pad.joystick))continue;
            const int current=SDL_JoystickGetAxis(pad.joystick,axis.axis);
            if(std::abs(current-axis.rest)>std::max(6500,std::abs(schoolAxisPeak.end-schoolAxisPeak.rest))){
                schoolAxisPeak=axis;
                schoolAxisPeak.end=current;
            }
            if(schoolAxisPeak.guid!=guid || schoolAxisPeak.axis!=axis.axis ||
                std::abs(current-axis.rest)>2300)continue;
            void* prefs=GfParmReadFileLocal("config/school-controls.xml",GFPARM_RMODE_CREAT);
            if(prefs){
                const std::string path=std::string("axes/")+schoolAxisNames[schoolAxisCapture];
                GfParmSetStr(prefs,path.c_str(),"device",guid.c_str());
                GfParmSetNum(prefs,path.c_str(),"axis",nullptr,axis.axis);
                GfParmSetNum(prefs,path.c_str(),"rest",nullptr,axis.rest);
                GfParmSetNum(prefs,path.c_str(),"end",nullptr,schoolAxisPeak.end);
            }
            const bool saved=prefs && GfParmWriteFileLocal("config/school-controls.xml",prefs,"Drift School controls")==0;
            if(prefs)GfParmReleaseHandle(prefs);
            if(saved)schoolAxes[schoolAxisCapture]=schoolAxisPeak;
            schoolAxisCapture=-1;
            GfuiLabelSetText(schoolBindingsScreen,schoolBindingStatus,saved?"Axis saved.":"Could not save the axis.");
            return true;
        }
    }
    return false;
}
static void schoolBindingsIdle(unsigned,void*){
    SDL_JoystickUpdate();
    schoolPadsUpdate();
    if (schoolBindingCapture >= 0) {
        const bool controller = schoolBindingCapture % 2 != 0;
        const int action = schoolBindingCapture / 2;
        auto& binding = schoolActions[action];
        const SchoolPad* selectedPad = nullptr;
        int value = -1;
        bool raw = false;
        if (controller) {
            for (const auto& pad : schoolPads) {
                if (pad.controller) {
                    for (int b = 0; b < SDL_CONTROLLER_BUTTON_MAX; ++b) {
                        if (!SDL_GameControllerGetButton(pad.controller, static_cast<SDL_GameControllerButton>(b))) continue;
                        value = b;
                        break;
                    }
                }
                if (value < 0) {
                    for (int b = 0; b < SDL_JoystickNumButtons(pad.joystick); ++b) {
                        if (!SDL_JoystickGetButton(pad.joystick,b)) continue;
                        value = b;
                        raw = true;
                        break;
                    }
                }
                if (value >= 0) { selectedPad = &pad; break; }
            }
        } else {
            int count = 0;
            const auto* keys = SDL_GetKeyboardState(&count);
            for (int k = 1; k < count; ++k) if (keys[k]) { value = k; break; }
        }
        if (value < 0) {
            schoolBindingArmed = true;
        } else if (schoolBindingArmed) {
            schoolBindingArmed = false;
            bool conflict = false;
            if (controller) {
                int physical = raw ? value : -1;
                if (!raw) {
                    const auto native = SDL_GameControllerGetBindForButton(selectedPad->controller,
                        static_cast<SDL_GameControllerButton>(value));
                    if (native.bindType == SDL_CONTROLLER_BINDTYPE_BUTTON) physical = native.value.button;
                }
                for (int j = 0; j < schoolActionCount; ++j) {
                    if (j == action) continue;
                    const auto& other = schoolActions[j];
                    if ((!raw && !other.raw && other.button == value) ||
                        (physical >= 0 && schoolRawButton(*selectedPad,j) == physical))
                        conflict = true;
                }
                if (!conflict) { binding.button = value; binding.raw = raw; }
            } else {
                conflict = (value >= SDL_SCANCODE_F1 && value <= SDL_SCANCODE_F11) ||
                           value == SDL_SCANCODE_ESCAPE || value == SDL_SCANCODE_P;
                for (int j = 0; j < schoolActionCount; ++j)
                    if (j != action && schoolActions[j].key == value) conflict = true;
                if (!conflict) binding.key = value;
            }
            if (conflict) {
                GfuiLabelSetText(schoolBindingsScreen,schoolBindingStatus,
                    "Already assigned or reserved. Release it and choose another input.");
            } else {
                schoolActionSave();
                schoolBindingCapture = -1;
                GfuiLabelSetText(schoolBindingsScreen,schoolBindingStatus,"Binding saved.");
            }
        }
    }
    GfuiApp().eventLoop().postRedisplay();
}

static void schoolBindingsOpen(void*){
    schoolHornHeld=false;GfuiScreenActivate(schoolBindingsScreen);schoolBindingsRefresh();GfuiApp().eventLoop().setRecomputeCB(schoolBindingsIdle,nullptr);GfuiApp().eventLoop().setRedisplayCB(schoolBindingsDraw);
}

static void schoolRefreshDrivingKeys() {
    for(int i=0;i<9;++i) {
        const std::string label=std::string(i==schoolDrivingKeyCapture?"press a key":SDL_GetScancodeName(static_cast<SDL_Scancode>(schoolDrivingKeys[i])));
        GfuiButtonSetText(schoolDrivingKeysScreen,schoolDrivingKeyButtons[i],label.c_str());
    }
}
static void schoolDrivingKeyBegin(void* value) {
    schoolAxisCapture=schoolBindingCapture=-1;
    schoolDrivingKeyCapture=static_cast<int>(reinterpret_cast<size_t>(value));
    schoolDrivingKeyArmed=false;
    schoolRefreshDrivingKeys();
}
static void schoolDrivingKeysIdle(unsigned,void*) {
    if(schoolDrivingKeyCapture>=0) {
        int count=0,key=0;
        const auto* keys=SDL_GetKeyboardState(&count);
        for(int i=1;i<count;++i)if(keys[i]){key=i;break;}
        if(!key)schoolDrivingKeyArmed=true;
        else if(schoolDrivingKeyArmed && key!=SDL_SCANCODE_ESCAPE && key!=SDL_SCANCODE_P &&
                !(key>=SDL_SCANCODE_F1 && key<=SDL_SCANCODE_F11) &&
                !GfSchoolControlReserved(true,SDL_GetKeyFromScancode(static_cast<SDL_Scancode>(key)))) {
            bool duplicate=false;
            for(int i=0;i<9;++i)if(i!=schoolDrivingKeyCapture && schoolDrivingKeys[i]==key)duplicate=true;
            if(!duplicate){
                schoolDrivingKeys[schoolDrivingKeyCapture]=key;
                void* config=GfParmReadFileLocal("config/school-controls.xml",GFPARM_RMODE_CREAT);
                for(int i=0;i<9;++i)GfParmSetNum(config,"driving keys",schoolDrivingNames[i],nullptr,schoolDrivingKeys[i]);
                GfParmWriteFileLocal("config/school-controls.xml",config,"Drift School controls");
                GfParmReleaseHandle(config);
                schoolDrivingKeyCapture=-1;
                schoolRefreshDrivingKeys();
            }
            schoolDrivingKeyArmed=false;
        }
    }
    GfuiApp().eventLoop().postRedisplay();
}
static void schoolDrivingKeysOpen(void*) {
    schoolDrivingKeyCapture=-1;
    GfuiScreenActivate(schoolDrivingKeysScreen);
    schoolRefreshDrivingKeys();
    GfuiApp().eventLoop().setRecomputeCB(schoolDrivingKeysIdle,nullptr);
    GfuiApp().eventLoop().setRedisplayCB(schoolBindingsDraw);
}
static void schoolDrivingKeysReturn(void*) {
    schoolDrivingKeyCapture=-1;
    GfuiApp().eventLoop().setRecomputeCB(nullptr,nullptr);
    GfuiScreenActivate(schoolLogScreen);
}
