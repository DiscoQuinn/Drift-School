#pragma once
#include <deque>
#include <displayconfig.h>
#include <graphconfig.h>
#include <advancedgraphconfig.h>
#include <openglconfig.h>
#include <soundconfig.h>
#include <playerconfig.h>

std::string SchoolWorkshopSkin();
bool SchoolDriftLivery();
bool SchoolSetDriftLivery(bool selected);

namespace settings {
enum Page { Controls, Graphics, Tuning, Audio, Tools, AdvancedTuning, AdvancedGraphics, Diagnostics, Yaw, Count };
struct Help { void* screen; int id; const char* text; };
struct Row { int id, setting; const char* name; Page page; };
static void* screen[Count]={};
static int help[Count]={}, footer[Count]={}, v23Row=-1, v23Buttons[2]={}, padLabels[9]={};
static Page current=Controls;
static std::deque<Help> hints;
static std::vector<Row> values;
static void* returnScreen=nullptr;
static bool inRace=false;
static int liveryRow;
static int actionKeys[schoolActionCount], actionPads[schoolActionCount], modeRow, lockRow, diffRow, motionRow, overlayRow, snapRow;
static int assistRows[11];
static float bg[]={.035f,.05f,.07f,1.f};
static float heading[]={.71f,.86f,1.f,1.f};
static const char* pageNames[]={"Controls","Graphics","Tuning","Audio","Tools"};
static const char* assistNames[]={"Physics ESP","Physics TCS","Physics ABS","Driver ESP","Speed steering","Analog curve","Digital pedal ramp","Shift throttle","Steer rate cap","Yaw cap","Sticking"};
static const double step[]={.1,5,1,10,10,.1,5,1,5,1,1,1,50,1,1};
static void open(Page page);
static void feedback(Page page,const char* message){GfuiLabelSetText(screen[page],help[page],message);}
static void focus(void* data){const auto* h=static_cast<Help*>(data);GfuiLabelSetText(h->screen,h->id,h->text);}
static void blur(void* data){const auto* h=static_cast<Help*>(data);GfuiLabelSetText(h->screen,h->id,"");}
static int label(Page page,const char* title,int x,int y,int width=575,const float* color=nullptr) {
    return GfuiLabelCreate(screen[page],title,GFUI_FONT_SMALL_C,x,y,width,GFUI_ALIGN_HL,160,color);
}
static int yawTicks[21];
static int button(Page page,const char* title,int x,int y,int width,tfuiCallback cb,void* data,const char* tip) {
    hints.push_back({screen[page],help[page],tip});
    return GfuiButtonCreate(screen[page],title,GFUI_FONT_SMALL_C,x,y,width,GFUI_ALIGN_HL,GFUI_MOUSE_UP,data,cb,&hints.back(),focus,blur);
}
static bool stopped() {
    if(!inRace)return true;
    const auto* car=schoolLogPlayer();
    return car && fabs(car->_speed_x)<=.35 && fabs(car->_speed_y)<=.35;
}
static void displayRows() {
    char text[120];
    const int selectedYaw=static_cast<int>((GfSchoolSetting(12)+125)/250);
    for(int i=0;i<21;++i)GfuiButtonSetText(screen[Yaw],yawTicks[i],i==selectedYaw?"|":"-");
    const bool trimActive=GfSchoolSetting(11)==0;
    GfuiVisibilitySet(screen[AdvancedTuning],v23Row,trimActive?GFUI_VISIBLE:GFUI_INVISIBLE);
    for(int id:v23Buttons)GfuiVisibilitySet(screen[AdvancedTuning],id,trimActive?GFUI_VISIBLE:GFUI_INVISIBLE);
    for(const auto& row:values){
        const auto value=GfSchoolSetting(row.setting);
        if(row.setting==7) {
            const char* modes[]={"Normal","Fixed temp","Bypass"};
            snprintf(text,sizeof(text),"%s   %s",row.name,modes[static_cast<int>(value)]);
        } else if(row.setting==12 && value==0)
            snprintf(text,sizeof(text),"%s   1137 (original)",row.name);
        else if(row.setting==0 || row.setting==5)snprintf(text,sizeof(text),"%s   %.1f",row.name,value);
        else snprintf(text,sizeof(text),"%s   %.0f",row.name,value);
        GfuiLabelSetText(screen[row.page],row.id,text);
    }
    const char* modes[]={"V23 Original","New Continuous","Direct"};
    snprintf(text,sizeof(text),"Steering mode   %s",modes[static_cast<int>(GfSchoolSetting(11))]);
    GfuiButtonSetText(screen[Tuning],modeRow,text);
    const char* locks[]={"Stock","Stock+","Pro"};
    snprintf(text,sizeof(text),"Steering lock   %s",locks[static_cast<int>(GfSchoolSetting(15))]);
    GfuiButtonSetText(screen[Tuning],lockRow,text);
    const char* diffs[]={"Open","LSD (original)","Locked"};
    snprintf(text,sizeof(text),"Rear differential   %s",diffs[static_cast<int>(GfSchoolSetting(9))]);
    GfuiButtonSetText(screen[Tuning],diffRow,text);
    const std::string customSkin=SchoolWorkshopSkin();
    GfuiButtonSetText(screen[Tuning],liveryRow,!customSkin.empty()?"Livery   Workshop Skin":
                     SchoolDriftLivery()?"Livery   Drift School":"Livery   Stock Grey");
    GfuiButtonSetText(screen[Graphics],motionRow,GfSchoolAssistDisabled(1u<<12)?"Motion panel   Off":"Motion panel   On");
    GfuiButtonSetText(screen[Graphics],overlayRow,GfSchoolAssistDisabled(1u<<13)?"G / yaw overlay   On":"G / yaw overlay   Off");
    GfuiButtonSetText(screen[AdvancedTuning],snapRow,GfSchoolAssistDisabled(1u<<14)?"Wheel-speed snap   Bypass":"Wheel-speed snap   Original");
    for(unsigned k=0;k<11;++k){
        const bool virtualMode=(GfSchoolAssistMask()&(1u<<11))!=0;
        snprintf(text,sizeof(text),"%s   %s",assistNames[k],
            virtualMode && (k==4||k==5||k==8)?"Virtual mode":
            (GfSchoolAssistDisabled(1u<<k)?"Bypass":"Car/input"));
        GfuiButtonSetText(screen[AdvancedTuning],assistRows[k],text);
    }
}
static void adjust(void* data){
    const auto n=reinterpret_cast<size_t>(data);
    const unsigned setting=static_cast<unsigned>(n/2);
    if(setting>=12 && !stopped()){feedback(current,"Stop the car to change yaw inertia or tire pressure.");return;}
    const double delta=(n%2?1:-1)*step[setting];
    GfSchoolSettingAdjust(setting,setting==12 && GfSchoolSetting(12)==0?1137+delta:delta);
    displayRows();
}
static void yawPreset(void* data){
    if(!stopped()){feedback(Yaw,"Stop the car to change yaw inertia.");return;}
    GfSchoolSettingAdjust(12,static_cast<double>(reinterpret_cast<size_t>(data))-GfSchoolSetting(12));
    displayRows();
}
static void cycle(void* data){
    const auto setting=static_cast<unsigned>(reinterpret_cast<size_t>(data));
    if(!stopped()){feedback(Tuning,"Stop the car before changing this setting.");return;}
    GfSchoolSettingAdjust(setting,GfSchoolSetting(setting)>=2?-2:1);
    if(setting==11 && !(GfSchoolAssistMask()&(1u<<11)))GfSchoolAssistToggle(1u<<11);
    displayRows();
}
static void toggle(void* data){
    GfSchoolAssistToggle(1u<<static_cast<unsigned>(reinterpret_cast<size_t>(data)));
    displayRows();
}
static void row(Page page,int y,int setting,const char* name,const char* tip) {
    values.push_back({label(page,"",30,y,420),setting,name,page});
    for(int op=0;op<2;++op)button(page,op?"+":"-",490+op*62,y-5,45,adjust,reinterpret_cast<void*>(static_cast<size_t>(2*setting+op)),tip);
}
static void tab(void* data){open(static_cast<Page>(reinterpret_cast<size_t>(data)));}
static void* asData(Page page){return reinterpret_cast<void*>(static_cast<size_t>(page));}
static void back(void*){
    if(current==AdvancedTuning || current==Yaw)open(Tuning);
    else if(current==AdvancedGraphics)open(Graphics);
    else if(current==Diagnostics)open(Tools);
    else schoolClosePanel(nullptr);
}
static void changeLivery(void*){
    if(!SchoolSetDriftLivery(!SchoolDriftLivery())){
        feedback(Tuning,"Could not save the livery preference.");return;
    }
    displayRows();
    feedback(Tuning,"Livery applies when you start your next drive.");
}
static void native(void* value){
    if(inRace){feedback(value==reinterpret_cast<void*>(6)?Audio:Graphics,"Change device, display or renderer settings from the main menu.");return;}
    switch(reinterpret_cast<size_t>(value)){
        case 0: GfuiScreenActivate(PlayerConfigMenuInit(screen[Controls]));break;
        case 1: GfuiScreenActivate(DisplayMenuInit(screen[Graphics]));break;
        case 2: GfuiScreenActivate(GraphMenuInit(screen[Graphics]));break;
        case 3: GfuiScreenActivate(AdvancedGraphMenuInit(screen[AdvancedGraphics]));break;
        case 4: GfuiScreenActivate(OpenGLMenuInit(screen[AdvancedGraphics]));break;
        case 6: GfuiScreenActivate(SoundMenuInit(screen[Audio]));break;
    }
}
static void nativeControls(void*) {
    if(inRace){feedback(Controls,"Controller calibration is available in Controls from the main menu.");return;}
    native(nullptr);
}
static void onLog(void* code){
    switch(reinterpret_cast<size_t>(code)){
        case 0:if(inRace)schoolLogToggle(nullptr);else feedback(Tools,"Start a drive before recording.");break;
        case 1:schoolReplaySaved(nullptr);break;
        case 2:schoolLogOpenFolder(nullptr);break;
        case 3:if(inRace)schoolLogCenter(reinterpret_cast<void*>(1));break;
        case 4:if(inRace)schoolLogCenter(nullptr);break;
        case 5:if(inRace)schoolLogRadius(nullptr);break;
    }
}
static void rig(void*){
    if(!inRace){feedback(Diagnostics,"Start a drive before running the tire rig.");return;}
    GfSchoolSettingAdjust(10,1);
    schoolClosePanel(nullptr);
}
static void refreshActionCells(){
    for(int i=0;i<schoolActionCount;++i){
        const auto& b=schoolActions[i];
        GfuiButtonSetText(screen[Controls],actionKeys[i],SDL_GetScancodeName(static_cast<SDL_Scancode>(b.key)));
        const char* name=SDL_GameControllerGetStringForButton(static_cast<SDL_GameControllerButton>(b.button));
        std::string pad=b.raw?"Button "+std::to_string(b.button):(name?name:"Unassigned");
        GfuiButtonSetText(screen[Controls],actionPads[i],pad.c_str());
    }
}
static void controlsIdle(unsigned,void*){
    const int old=schoolBindingCapture;
    schoolMenuNavigate(old>=0 || schoolDrivingKeyCapture>=0);
    schoolBindingsIdle(0,nullptr);
    schoolDrivingKeysIdle(0,nullptr);
    if(old>=0 && schoolBindingCapture<0)refreshActionCells();
}
static void refreshControllerCells(){
    static const char* names[]={"left steer","right steer","throttle","brake","ebrake cmd","up shift","down shift","clutch"};
    static const char* defaultPads[]={"Left stick","Left stick","Right trigger","Left trigger","A","D-pad right","D-pad left","Unassigned","R3"};
    void* pref=GfParmReadFileLocal("drivers/human/preferences.xml",GFPARM_RMODE_STD);
    for(int i=0;i<9;++i){
        const char* value=pref && i<8?GfParmGetStr(pref,"Preferences/Drivers/1",names[i],""):"";
        const std::string mapping=value;
        const bool device=mapping.compare(0,4,"AXIS")==0||mapping.compare(0,3,"BTN")==0;
        GfuiLabelSetText(screen[Controls],padLabels[i],device?value:defaultPads[i]);
    }
    if(pref)GfParmReleaseHandle(pref);
}
static void open(Page page){
    current=page;
    const bool sub=page>=AdvancedTuning;
    GfuiButtonSetText(screen[page],footer[page],sub?"Back":(inRace && returnScreen==rmScreenHandle?"Resume driving":"Back"));
    schoolBindingCapture=schoolDrivingKeyCapture=-1;
    displayRows();
    GfuiScreenActivate(screen[page]);
    if(page==Tools)schoolLogRefresh();
    schoolMenuNavigate(true);
    if(page==Controls){
        schoolRefreshDrivingKeys();refreshActionCells();refreshControllerCells();
        GfuiApp().eventLoop().setRecomputeCB(controlsIdle,nullptr);
        GfuiApp().eventLoop().setRedisplayCB(schoolBindingsDraw);
    } else GfuiApp().eventLoop().setRecomputeCB(schoolMenuIdle,nullptr);
}
static void create(){
    if(screen[Controls])return;
    for(unsigned k=0;k<Count;++k){
        Page page=static_cast<Page>(k);
        screen[k]=GfuiScreenCreate(bg);
        help[k]=label(page,"",28,72,584,heading);
        label(page,k<5?pageNames[k]:k==AdvancedTuning?"Advanced tuning":k==AdvancedGraphics?"Advanced graphics":k==Yaw?"Yaw inertia":"Diagnostics",28,432,560,heading);
        for(unsigned t=0;t<5;++t){
            auto id=button(page,pageNames[t],28+t*117,394,108,tab,asData(static_cast<Page>(t)),pageNames[t]);
            if(t==k)GfuiEnable(screen[k],id,GFUI_DISABLE);
        }
        footer[k]=button(page,"Back",28,27,160,back,nullptr,"Return to the previous screen.");
        GfuiMenuDefaultKeysAdd(screen[k]);
        GfuiAddKey(screen[k],GFUIK_ESCAPE,"Back",nullptr,back,nullptr);
    }
    schoolDrivingKeysScreen=schoolBindingsScreen=screen[Controls];
    schoolBindingStatus=label(Controls,"",28,54,590,heading);
    label(Controls,"Action",30,366,155,heading);
    label(Controls,"Keyboard",219,366,165,heading);
    label(Controls,"Controller / wheel",410,366,180,heading);
    for(size_t k=0;k<9;++k){
        int y=341-static_cast<int>(k)*18;
        label(Controls,schoolDrivingNames[k],30,y,175);
        schoolDrivingKeyButtons[k]=button(Controls,"",219,y-3,165,schoolDrivingKeyBegin,reinterpret_cast<void*>(k),"Click, release the controls, then press the desired keyboard key.");
        padLabels[k]=label(Controls,"",410,y,180);
    }
    for(size_t k=0;k<schoolActionCount;++k){
        int y=179-static_cast<int>(k)*18;
        label(Controls,schoolActionNames[k],30,y,175);
        actionKeys[k]=button(Controls,"",219,y-3,165,schoolBindingBegin,reinterpret_cast<void*>(2*k),"Assign a keyboard shortcut.");
        actionPads[k]=button(Controls,"",410,y-3,165,schoolBindingBegin,reinterpret_cast<void*>(2*k+1),"Assign a controller shortcut.");
        schoolBindingLabels[k]=label(Controls,"",0,0,1);
        GfuiVisibilitySet(screen[Controls],schoolBindingLabels[k],GFUI_INVISIBLE);
    }
    button(Controls,"Controller / wheel setup",401,27,210,nativeControls,nullptr,"Configure and calibrate custom device bindings from the main menu.");
    motionRow=button(Graphics,"",30,340,285,toggle,reinterpret_cast<void*>(12),"Show or hide the motion panel while driving.");
    overlayRow=button(Graphics,"",30,302,285,toggle,reinterpret_cast<void*>(13),"Show or hide the G-force and yaw overlay.");
    row(Graphics,263,6,"Yaw plot range (m)","Set the distance scale on the yaw plot.");
    button(Graphics,"Display and window mode",30,217,300,native,reinterpret_cast<void*>(1),"Set resolution and window mode from main-menu Settings.");
    button(Graphics,"Graphics quality",30,177,300,native,reinterpret_cast<void*>(2),"Change rendering quality from the main menu.");
    button(Graphics,"Advanced graphics",30,137,300,tab,asData(AdvancedGraphics),"Renderer settings and OpenGL options.");
    button(AdvancedGraphics,"Advanced renderer settings",30,334,300,native,reinterpret_cast<void*>(3),"Open renderer options from the main menu.");
    button(AdvancedGraphics,"OpenGL settings",30,290,300,native,reinterpret_cast<void*>(4),"Open graphics driver options from the main menu.");
    button(Audio,"Sound and volume",30,335,300,native,reinterpret_cast<void*>(6),"Open sound and volume settings from the main menu.");
    modeRow=button(Tuning,"",30,344,280,cycle,reinterpret_cast<void*>(11),"Choose the steering-assist model. Stop the car to change it.");
    lockRow=button(Tuning,"",345,344,255,cycle,reinterpret_cast<void*>(15),"Choose Stock, Stock+ or Pro steering geometry while stopped.");
    row(Tuning,315,0,"Road follow gain","How strongly the front wheels follow their direction of travel.");
    row(Tuning,292,1,"Alignment response (ms)","Delay in the road-follow response. Zero removes the filter delay.");
    row(Tuning,269,3,"Player IN (deg/s)","How quickly your steering input can add wheel angle.");
    row(Tuning,246,4,"Player OUT (deg/s)","How quickly your steering input unwinds when you release it.");
    row(Tuning,223,5,"Handbrake strength","How strongly the handbrake acts on the rear wheels.");
    button(Tuning,"Yaw inertia",30,194,230,tab,asData(Yaw),"Adjust how strongly the car resists changes in yaw speed.");
    row(Yaw,330,12,"Yaw inertia (kg m2)","Fine adjustment in 50 kg m2 steps. Stop to tune.");
    for(int i=0;i<21;++i)
        yawTicks[i]=button(Yaw,"-",30+i*27,280,25,yawPreset,reinterpret_cast<void*>(static_cast<size_t>(i*250)),"Set yaw inertia in 250 kg m2 steps.");
    label(Yaw,"0 = Original",30,248,160);
    label(Yaw,"5000 kg m2",480,248,125);
    button(Yaw,"Original (1137)",30,204,170,yawPreset,nullptr,"Use the original ZEE yaw inertia.");
    button(Yaw,"Default (2750)",220,204,170,yawPreset,reinterpret_cast<void*>(2750),"Use the Drift School default yaw inertia.");
    row(Tuning,177,13,"Front cold pressure (psi)","Front axle tire pressure. Set while stopped.");
    row(Tuning,154,14,"Rear cold pressure (psi)","Rear axle tire pressure. Set while stopped.");
    diffRow=button(Tuning,"",30,115,315,cycle,reinterpret_cast<void*>(9),"Change rear differential behavior while stopped.");
    liveryRow=button(Tuning,"",370,194,230,changeLivery,nullptr,"Choose the ZEE livery for your next drive.");
    button(Tuning,"Advanced tuning",370,115,230,tab,asData(AdvancedTuning),"Temperature grip and experimental assist options.");
    row(AdvancedTuning,352,7,"Temperature grip","Use live temperature, fixed reference temperature, or bypass thermal grip.");
    row(AdvancedTuning,326,8,"Fixed grip temperature (C)","Temperature used by the grip calculation in Fixed Temp mode.");
    v23Row=label(AdvancedTuning,"",30,116,420);
    values.push_back({v23Row,2,"V23 slide trim (deg)",AdvancedTuning});
    for(int op=0;op<2;++op)
        v23Buttons[op]=button(AdvancedTuning,op?"+":"-",490+op*62,111,45,adjust,reinterpret_cast<void*>(static_cast<size_t>(4+op)),"Adjust driver trim while using the V23 Original steering mode.");
    for(unsigned k=0;k<11;++k)
        assistRows[k]=button(AdvancedTuning,"",30+(k/6)*300,289-(k%6)*26,280,toggle,reinterpret_cast<void*>(static_cast<size_t>(k)),"Toggle this assistance or diagnostic physics override.");
    snapRow=button(AdvancedTuning,"",330,154,280,toggle,reinterpret_cast<void*>(14),"Bypass the wheel-speed snap experiment.");
    schoolLogScreen=screen[Tools];
    schoolLogStatus=label(Tools,"",30,359,575);
    schoolLogReference=label(Tools,"",30,336,575);
    schoolLogButton=button(Tools,"Start recording",30,275,265,onLog,nullptr,"Start or stop saving driving telemetry.");
    button(Tools,"Replay saved log",330,275,265,onLog,reinterpret_cast<void*>(1),"Open a saved driving session in the replay viewer.");
    button(Tools,"Open logs folder",30,237,265,onLog,reinterpret_cast<void*>(2),"Open the folder containing saved telemetry.");
    button(Tools,"Use skidpad centre",330,237,265,onLog,reinterpret_cast<void*>(3),"Use the built-in skidpad centre while stopped.");
    button(Tools,"Centre at parked car",30,199,265,onLog,reinterpret_cast<void*>(4),"Use the parked car as the recording reference point.");
    button(Tools,"Cycle target radius",330,199,265,onLog,reinterpret_cast<void*>(5),"Change the reference circle radius used in recordings.");
    button(Tools,"Car Workshop",30,151,265,schoolOpenWorkshop,nullptr,"Open the standalone car and profile editor.");
    button(Tools,"Profile folder",330,151,265,schoolOpenWorkshopFolder,nullptr,"Open your local settings and car profiles.");
    button(Tools,"Diagnostics",30,113,265,tab,asData(Diagnostics),"Open the controlled tire test.");
    button(Diagnostics,"Run tire rig and save CSV",30,330,325,rig,nullptr,"Run the controlled single-tire test in a driving session.");
}
}
static void*& schoolSettingsReturn=settings::returnScreen;
static void schoolReleaseSettings() {
    for(auto& page:settings::screen)if(page){GfuiScreenRelease(page);page=nullptr;}
    settings::hints.clear();settings::values.clear();
    schoolLogScreen=schoolDrivingKeysScreen=schoolBindingsScreen=nullptr;
}
void SchoolOpenMainSettings(void* returnScreen) {
    settings::returnScreen=returnScreen;
    settings::inRace=false;
    schoolActionsInit();
    settings::create();
    settings::open(settings::Controls);
}
static void schoolTogglePanel(void*) {
    settings::returnScreen=rmScreenHandle;
    settings::inRace=true;
    schoolHornHeld=false;
    schoolPanelOpen=true;
    LmRaceEngine().stop();
    if(LegacyMenu::self().soundEngine())LegacyMenu::self().soundEngine()->mute(true);
    settings::create();
    settings::open(settings::Tuning);
    GfuiMouseShow();
}
