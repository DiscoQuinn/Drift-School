#include <cstdlib>
/***************************************************************************

    file                 : mainmenu.cpp
    created              : Sat Mar 18 23:42:38 CET 2000
    copyright            : (C) 2000 by Eric Espie
    email                : torcs@free.fr

 ***************************************************************************/

/***************************************************************************
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/


// Drift-school fork: a small in-game front end, independent of the race setup menus.
#include <cmath>
#include <fstream>
#include <SDL.h>
#include <string>
#include <vector>
#include <tgfclient.h>
#include <school_scores.h>
#include <school_eye_progress.h>
#include <raceman.h>
#include <racemanagers.h>
#include <tracks.h>
#include <cars.h>
#include <drivers.h>
#include <race.h>
#include "legacymenu.h"
#include "racescreens.h"
#include "mainmenu.h"

void SchoolMainMenuNavigation(void*);
static void* MenuHandle = nullptr;
static int lessonCombo = -1, statusLabel = -1;
struct SchoolLesson { std::string id, title, track, category, scenario; };
static std::vector<SchoolLesson> lessons;
static float bg[] = {0.035f, 0.05f, 0.07f, 1.f};
static float text[] = {0.93f, 0.96f, 1.f, 1.f};
static void status(const char* s) { GfuiLabelSetText(MenuHandle, statusLabel, s); }
static void label(void* screen, const char* s, int x, int y, int font=GFUI_FONT_LARGE_C) {
    GfuiLabelCreate(screen,s,font,x,y,580,GFUI_ALIGN_HL,160,text);
}
static void button(void* screen,const char* s,int x,int y,int width,void* data,tfuiCallback fn) {
    GfuiButtonCreate(screen,s,GFUI_FONT_LARGE_C,x,y,width,GFUI_ALIGN_HC,GFUI_MOUSE_UP,data,fn,nullptr,nullptr,nullptr);
}
void SchoolOpenMainSettings(void* returnScreen);
static void settings(void*) { SchoolOpenMainSettings(MenuHandle); }
static void returnToMenu(void*) { GfuiScreenActivate(MenuHandle); }
static void quitGame(void*) {
    LmRaceEngine().abortRace();
    LegacyMenu::self().quit();
}
static void quit(void*) {
    static void* confirm=GfuiScreenCreate(bg,nullptr,SchoolMainMenuNavigation);
    static bool ready=false;
    if(!ready){
        const std::string bgPath=std::string(GfDataDir())+"data/img/school-secondary.png";
        if(GfFileExists(bgPath.c_str()))GfuiStaticImageCreate(confirm,0,0,640,480,bgPath.c_str(),true);
        label(confirm,"LEAVE SCHOOL?",40,352,GFUI_FONT_BIG_C);
        button(confirm,"Back to school",40,196,260,nullptr,returnToMenu);
        button(confirm,"Quit",390,196,210,nullptr,quitGame);
        GfuiMenuDefaultKeysAdd(confirm);
        GfuiAddKey(confirm,GFUIK_ESCAPE,"Back",nullptr,returnToMenu,nullptr);
        ready=true;
    }
    GfuiScreenActivate(confirm);
}
static bool welcomeSeen=false;
static bool hideWelcome(){
    void* prefs=GfParmReadFileLocal("config/drift-school-welcome.xml",GFPARM_RMODE_STD);
    const bool hidden=prefs && GfParmGetNum(prefs,"Welcome","hide",nullptr,0)!=0;
    if(prefs)GfParmReleaseHandle(prefs);
    return hidden;
}
static void closeWelcome(void* remember){
    welcomeSeen=true;
    if(remember){
        void* prefs=GfParmReadFileLocal("config/drift-school-welcome.xml",GFPARM_RMODE_CREAT);
        if(prefs){
            GfParmSetNum(prefs,"Welcome","hide",nullptr,1);
            GfParmWriteFileLocal("config/drift-school-welcome.xml",prefs,"Drift School welcome");
            GfParmReleaseHandle(prefs);
        }
    }
    GfuiScreenActivate(MenuHandle);
}
static void openWelcome(void*){
    static void* welcome=GfuiScreenCreate(bg,nullptr,SchoolMainMenuNavigation);
    static bool ready=false;
    if(!ready){
        const std::string gridPath=std::string(GfDataDir())+"data/img/school-secondary.png";
        if(GfFileExists(gridPath.c_str())) GfuiStaticImageCreate(welcome,0,0,640,480,gridPath.c_str(),true);
        label(welcome,"LEARNING TO DRIFT",40,437,GFUI_FONT_LARGE_C);
        label(welcome,"Start at Four parts. Drive over a colour and stop for a hint.",40,393,GFUI_FONT_SMALL_C);
        label(welcome,"Then try a donut. Look ahead along the painted ring.",40,371,GFUI_FONT_SMALL_C);
        const std::string diagram=std::string(GfDataDir())+"data/img/drift-school-controller.png";
        if(GfFileExists(diagram.c_str()))GfuiStaticImageCreate(welcome,40,145,560,205,diagram.c_str(),false);
        label(welcome,"Use the Coach binding on screen. Pause for Eye Lead Time.",40,117,GFUI_FONT_SMALL_C);
        label(welcome,"Tap again to review. Tap a third time to clear and free drive.",40,94,GFUI_FONT_SMALL_C);
        button(welcome,"Back to school",185,27,270,nullptr,closeWelcome);
        GfuiMenuDefaultKeysAdd(welcome);
        GfuiAddKey(welcome,GFUIK_ESCAPE,"Continue",nullptr,closeWelcome,nullptr);
        ready=true;
    }
    GfuiScreenActivate(welcome);
}
std::string SchoolWorkshopSkin(){
    void* prefs=GfParmReadFileLocal("config/drift-school-livery.xml",GFPARM_RMODE_STD);
    if(!prefs)return {};
    const std::string key=GfParmGetStr(prefs,"Appearance","workshop skin","");
    GfParmReleaseHandle(prefs);
    if(key.empty() || key.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-")!=std::string::npos)
        return {};
    const std::string path=std::string(GfDataDir())+
        "cars/models/sc-kanagawa-z35gts/sc-kanagawa-z35gts-"+key+".png";
    return GfFileExists(path.c_str())?key:std::string();
}
bool SchoolDriftLivery(){
    void* prefs=GfParmReadFileLocal("config/drift-school-livery.xml",GFPARM_RMODE_STD);
    if(!prefs)return false;
    const bool selected=GfParmGetNum(prefs,"Appearance","drift school",nullptr,0)!=0;
    GfParmReleaseHandle(prefs);
    return selected;
}
bool SchoolSetDriftLivery(bool selected){
    void* prefs=GfParmReadFileLocal("config/drift-school-livery.xml",GFPARM_RMODE_CREAT);
    if(!prefs)return false;
    GfParmSetStr(prefs,"Appearance","workshop skin","");
    GfParmSetNum(prefs,"Appearance","drift school",nullptr,selected?1:0);
    const bool saved=GfParmWriteFileLocal("config/drift-school-livery.xml",prefs,"Drift School Livery")==0;
    GfParmReleaseHandle(prefs);
    return saved;
}
static void art(void* screen,const char* file,int x=0,int y=0,int w=640,int h=480){
    std::string path=std::string(GfDataDir())+"data/img/"+file;
    if(GfFileExists(path.c_str()))GfuiStaticImageCreate(screen,x,y,w,h,path.c_str(),true);
}
static void leaveSkills(void*) { GfuiScreenActivate(MenuHandle); }
static void details(void*)
{
    static void* screen = nullptr;
    if (screen) GfuiScreenRelease(screen);
    screen = GfuiScreenCreate(bg);
    art(screen,"school-secondary.png");
    label(screen,"ALL SCORES",40,437,GFUI_FONT_LARGE_C);
    label(screen,"Silver at 8/10   /   Gold after five passes in a row",40,380,GFUI_FONT_SMALL_C);
    void* scores = GfParmReadFileLocal("config/school-scores.xml",GFPARM_RMODE_STD);
    const auto badge = [&](const std::string& key) {
        const auto score = schoolScores::read(scores,key);
        return score.gold ? std::string("GOLD") :
               score.silver ? "Silver "+std::to_string(score.streak)+"/5" : std::string("--");
    };
    label(screen,"Practice",45,329,GFUI_FONT_MEDIUM_C);
    label(screen,"First gear",225,329,GFUI_FONT_SMALL_C);
    label(screen,"Second gear",350,329,GFUI_FONT_SMALL_C);
    label(screen,"Third gear",480,329,GFUI_FONT_SMALL_C);
    const char* names[] = {"Donut CW","Donut CCW","Figure Eight","Full Corner L","Full Corner R"};
    for (int row=0; row<5; ++row) {
        const int y = 294-40*row;
        label(screen,names[row],45,y,GFUI_FONT_MEDIUM_C);
        for (int gear=1; gear<=3; ++gear) {
            const std::string g = std::to_string(gear);
            const std::string key = row < 2 ? "donut-"+g+(row==0?"-cw":"-ccw") :
                row == 2 ? "figure-eight-"+g : "corner-"+g+(row==3?"-left":"-right");
            const auto result=badge(key);
            static float gold[]={1,.85f,.12f,1},silver[]={.32f,.88f,1,1},empty[]={.55f,.61f,.68f,1};
            GfuiLabelCreate(screen,result.c_str(),GFUI_FONT_SMALL_C,225+125*(gear-1),y,121,
                GFUI_ALIGN_HL,24,result=="GOLD"?gold:result=="--"?empty:silver);
        }
    }
    label(screen,"Manji",45,94,GFUI_FONT_MEDIUM_C);
    label(screen,badge("manji").c_str(),350,94,GFUI_FONT_SMALL_C);
    const int levels=schoolEye::completed(scores);
    const std::string eye=levels==3?"Eye Lead Time   /   GOLD - Badge":"Eye Lead Time   /   "+std::to_string(levels)+" of 3";
    label(screen,eye.c_str(),225,43,GFUI_FONT_SMALL_C);
    if (scores) GfParmReleaseHandle(scores);
    button(screen,"Back",40,35,130,nullptr,leaveSkills);
    GfuiMenuDefaultKeysAdd(screen);
    GfuiAddKey(screen,GFUIK_ESCAPE,"Back",nullptr,leaveSkills,nullptr);
    GfuiScreenActivate(screen);
}
static bool ensureDefaultSchoolDriver()
{
    const std::string root = GfLocalDir();
    GfDirCreate((root+"drivers").c_str());
    GfDirCreate((root+"drivers/human").c_str());
    const char* file = "drivers/human/human.xml";
    void* hp = GfParmReadFileLocal(file,GFPARM_RMODE_CREAT);
    if (!hp) return false;
    if (GfParmGetEltNb(hp,"Robots/index") > 0) {
        GfParmReleaseHandle(hp);
        return true;
    }
    const char* driver = "Robots/index/1";
    GfParmSetStr(hp,driver,"name","Player");
    GfParmSetStr(hp,driver,"short name","Player");
    GfParmSetStr(hp,driver,"code name","PLA");
    GfParmSetStr(hp,driver,"car name","sc-kanagawa-z35gts");
    GfParmSetStr(hp,driver,"type","human");
    GfParmSetStr(hp,driver,"skill level","pro");
    GfParmSetNum(hp,driver,"race number",nullptr,20);
    const bool saved = GfParmWriteFileLocal(file,hp,"human") == 0;
    GfParmReleaseHandle(hp);
    return saved;
}
static void openSkills(void*){
    static void* screen=nullptr;
    if(screen)GfuiScreenRelease(screen);
    screen=GfuiScreenCreate(bg);
    art(screen,"school-tree.png");
    void* file=GfParmReadFileLocal("config/school-scores.xml",GFPARM_RMODE_STD);
    int streak[4]={};
    auto includeScore=[&](int idx,const std::string& key){
        auto p=schoolScores::read(file,key);
        streak[idx]=std::max(streak[idx],p.gold?5:p.streak);
    };
    for(int g=1;g<=3;g++){
        std::string n=std::to_string(g);
        includeScore(0,"donut-"+n+"-cw");includeScore(0,"donut-"+n+"-ccw");
        includeScore(1,"figure-eight-"+n);
        includeScore(2,"corner-"+n+"-left");includeScore(2,"corner-"+n+"-right");
    }
    includeScore(3,"manji");
    if(file)GfParmReleaseHandle(file);
    // Match GameTree's top-left layout. The renderer uses bottom-left coordinates.
    const auto marks=[&](int cx,int top,int count,int earned){
        for(int j=0;j<count;++j){
            const int x=cx-(count-1)*11-8+j*22;
            art(screen,j<earned?"school-check.png":"school-slot.png",x,480-top-16,16,16);
        }
    };
    marks(104,265,5,streak[0]);
    marks(298,265,5,streak[1]);
    marks(520,196,5,streak[2]);
    marks(520,345,5,streak[3]);
    const int levels=schoolEye::progress();
    marks(465,385,3,levels);
    const std::string vision=levels==3?"GOLD":std::to_string(levels)+" / 3";
    GfuiLabelCreate(screen,vision.c_str(),GFUI_FONT_SMALL_C,525,81,85,GFUI_ALIGN_HL,16,text);
    button(screen,"Back",25,13,129,nullptr,leaveSkills);
    button(screen,"All scores",423,13,192,nullptr,details);
    GfuiMenuDefaultKeysAdd(screen);
    GfuiAddKey(screen,GFUIK_ESCAPE,"Back",nullptr,leaveSkills,nullptr);
    GfuiScreenActivate(screen);
}
static char introStart[]="intro-approach";
static void drive(void* start) {
    unsigned pos=GfuiComboboxGetPosition(MenuHandle,lessonCombo);
    if (start) {
        pos = 0;
        while (pos < lessons.size() && lessons[pos].track != "school-skidpad") ++pos;
    }
    if(pos>=lessons.size()) {status("No usable lesson/track is installed.");return;}
    const auto& lesson=lessons[pos];
    auto car=GfCars::self()->getCar("sc-kanagawa-z35gts");
    if(!car) {status("Install the ZEE car data before driving.");return;}
    if (!ensureDefaultSchoolDriver()) {
        status("Could not initialize the local player. Check that the settings folder is writable.");
        return;
    }
    auto humans=GfDrivers::self()->getDriversWithTypeAndCategory("human");
    if (humans.empty()) {
        GfDrivers::self()->reload();
        humans=GfDrivers::self()->getDriversWithTypeAndCategory("human");
    }
    if(humans.empty()) {status("Player module unavailable. Extract the complete Windows ZIP.");return;}
    GfDriver* player=humans.front();
    player->setCar(car);
    // Persist the car for the human driver's subsequent initialization.
    void* hp=GfParmReadFileLocal("drivers/human/human.xml",GFPARM_RMODE_STD);
    if(!hp) {status("Player configuration could not be loaded.");return;}
    std::string driverPath="Robots/index/"+std::to_string(player->getInterfaceIndex());
    GfParmSetStr(hp,driverPath.c_str(),"car name","sc-kanagawa-z35gts");
    GfParmSetStr(hp,driverPath.c_str(),"skill level","pro");
    GfParmWriteFileLocal("drivers/human/human.xml",hp,"human");GfParmReleaseHandle(hp);
    auto manager=GfRaceManagers::self()->getRaceManager("practice");
    if(!manager) {status("Practice template is missing from the game data.");return;}
    void* h=manager->getDescriptorHandle();
    GfParmListClean(h,"Drivers");
    GfParmSetNum(h,"Drivers","maximum number",nullptr,1);
    GfParmSetStr(h,"Drivers/1","module",player->getModuleName().c_str());
    GfParmSetNum(h,"Drivers/1","idx",nullptr,player->getInterfaceIndex());
    GfParmSetStr(h,"Drivers/1","driver name",player->getName().c_str());
    const bool useDriftLivery=SchoolDriftLivery();
    std::string skinName=SchoolWorkshopSkin();
    if(skinName.empty() && useDriftLivery)skinName="drift-school";
    GfDriverSkin selectedSkin(skinName);
    selectedSkin.setTargets(skinName.empty()?0:RM_CAR_SKIN_TARGET_WHOLE_LIVERY);
    player->setSkin(selectedSkin);
    GfParmSetStr(h,"Drivers/1",RM_ATTR_SKINNAME,selectedSkin.getName().c_str());
    GfParmSetNum(h,"Drivers/1",RM_ATTR_SKINTARGETS,nullptr,selectedSkin.getTargets());
    GfParmSetStr(h,"Drivers","focused module",player->getModuleName().c_str());
    GfParmSetStr(h,"Tracks/1","name",lesson.track.c_str());
    GfParmSetStr(h,"Tracks/1","category",lesson.category.c_str());
    GfParmSetNum(h,"Practice","laps",nullptr,999);
    GfParmSetNum(h,"Practice","distance",nullptr,0);
    GfParmSetNum(h,"Practice","sessiontime",nullptr,0);
    GfParmSetStr(h,"Practice","display starting grid","no");
    GfParmSetStr(h,"Practice","display results","no");
    GfParmSetStr(h,"Practice","restart","yes");
    // Keep lesson identity independent of the track for future scenario tools.
    GfParmSetStr(h,"Drift School","lesson",lesson.id.c_str());
    GfParmSetStr(h,"Drift School","scenario",lesson.scenario.c_str());
    GfParmSetNum(h,"Drift School","custom start",nullptr,0);
    GfParmSetStr(h,"Drift School","start",start ? static_cast<const char*>(start) : "");
    GfParmWriteFile(manager->getDescriptorFileName(),h,"Practice");
    // Refresh cached session/track metadata after altering the descriptor.
    manager->reset(h,false);
    LmRaceEngine().reset();LmRaceEngine().selectRaceman(manager);
    LmRaceEngine().configureRace(false);LmRaceEngine().startNewRace();
}
void* MainMenuInit(bool) {
    if(MenuHandle)return MenuHandle;
    ensureDefaultSchoolDriver();
    // Track metadata needs an initialized loader before lesson discovery.
    LmRaceEngine().reset();
    MenuHandle=GfuiScreenCreate(bg,nullptr,SchoolMainMenuNavigation);
    art(MenuHandle,"school-home.png");
    RmRaceSelectMenuHandle=MenuHandle;
    // The only available car is fixed by drive(). Show it as information.
    label(MenuHandle,"Drift School",284,430,GFUI_FONT_BIG_C);
    label(MenuHandle,"ZEE    /    Rear-wheel drive",285,406,GFUI_FONT_MEDIUM_C);
    // Only these two venues are available in this build, including with older profiles.
    for(const auto& venue : {SchoolLesson{"school-skidpad","Skid Pad","school-skidpad","","free-practice"},
                             SchoolLesson{"summer-olsen","Summer Olsen","summer-olsen-school","","free-practice"}}) {
        if(auto track=GfTracks::self()->getTrack(venue.track)) {
            lessons.push_back(venue);
            lessons.back().category=track->getCategoryId();
        }
    }
    if (GfTracks::self()->getTrack("school-skidpad")) {
        // Match the six chapter tabs in Art.Generate. Both corner directions
        // teach the same skill and have the same-sized selection target.
        static char donut[]="donut", eight[]="figure-eight", manji[]="manji";
        static char left[]="corner-left", right[]="corner-right";
        const struct {const char* title;char* start;} rows[]={
            {"00    Four parts of a drift",introStart},
            {"01    Donuts",donut},
            {"02    Figure 8s",eight},
            {"03    Full Corner left",left},
            {"03    Full Corner right",right},
            {"04    Manji",manji}
        };
        for(int i=0;i<6;i++)
            GfuiButtonCreate(MenuHandle,rows[i].title,GFUI_FONT_LARGE_C,285,362-40*i,239,
                GFUI_ALIGN_HL,GFUI_MOUSE_UP,rows[i].start,drive,nullptr,nullptr,nullptr);
    }

    // Course selection applies only to free driving. Every lesson uses Skid Pad.
    label(MenuHandle,"Free drive course",286,127,GFUI_FONT_SMALL_C);
    lessonCombo=GfuiComboboxCreate(MenuHandle,GFUI_FONT_MEDIUM_C,285,94,194,24,24,"",90,text,text,nullptr,nullptr,nullptr,nullptr,nullptr);
    for(const auto& l:lessons)GfuiComboboxAddText(MenuHandle,lessonCombo,l.title.c_str());
    button(MenuHandle,"Free drive",495,94,123,nullptr,drive);
    statusLabel=GfuiLabelCreate(MenuHandle,"",GFUI_FONT_SMALL_C,22,58,596,GFUI_ALIGN_HL,160,text);
    button(MenuHandle,"Skills Tree",23,17,151,nullptr,openSkills);
    button(MenuHandle,"Settings",285,17,113,nullptr,settings);
    button(MenuHandle,"Guide",411,17,98,nullptr,openWelcome);
    button(MenuHandle,"Quit",522,17,96,nullptr,quit);
    GfuiMenuDefaultKeysAdd(MenuHandle);
    GfuiAddKey(MenuHandle,GFUIK_ESCAPE,"Quit",nullptr,quit,nullptr);
    return MenuHandle;
}
int MainMenuRun() {
    static bool applied=false;
    if(!applied){
        int maximize=1;
        std::ifstream pref((std::string(GfLocalDir())+"config/maximize-window.txt").c_str());
        if (!(pref >> maximize)) {
            // Keep an explicit V37 opt-out from desktop sizing.
            std::ifstream old((std::string(GfLocalDir())+"config/desktop-window.txt").c_str());
            if (!(old >> maximize)) maximize=1;
        }
        SDL_Window* w=GfScrGetMainWindow();
        if(w){
            if (maximize) {
                SDL_SetWindowFullscreen(w, 0);
                SDL_SetWindowBordered(w, SDL_TRUE);
                SDL_SetWindowResizable(w, SDL_TRUE);
                SDL_MaximizeWindow(w);
            }
            applied=true;
        }
    }
    GfuiScreenActivate(MenuHandle);
    static bool firstMenu=true;
    if(firstMenu){
        firstMenu=false;
        const char* request=std::getenv("SCHOOL_DRIVE_INTRO");
        if(request && request[0]=='1') {
            // Enter through the running event loop like a menu selection.
            // Let window creation and the menu activation finish first.
            GfuiApp().eventLoop().setRecomputeCB([](unsigned,void*){
                GfuiApp().eventLoop().setRecomputeCB(nullptr,nullptr);
                if(GfuiScreenIsActive(MenuHandle))drive(introStart);
            },nullptr);
        }
    }
    return 0;
}
