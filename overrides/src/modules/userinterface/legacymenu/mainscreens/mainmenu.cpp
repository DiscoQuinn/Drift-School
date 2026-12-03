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
#include <string>
#include <vector>
#include <tgfclient.h>
#include <raceman.h>
#include <racemanagers.h>
#include <tracks.h>
#include <cars.h>
#include <drivers.h>
#include <race.h>
#include <playerconfig.h>
#include "legacymenu.h"
#include "racescreens.h"
#include "mainmenu.h"
#include "optionsmenu.h"
#include "exitmenu.h"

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
static void quit(void*) { GfuiScreenActivate(ExitMenuInit(MenuHandle)); }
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
static void leaveSkills(void*) { GfuiScreenActivate(MenuHandle); }
static void openSkills(void*)
{
    static void* screen = nullptr;
    if (screen) GfuiScreenRelease(screen);
    screen = GfuiScreenCreate(bg);
    label(screen,"SKILLS TREE",40,425,GFUI_FONT_BIG_C);
    label(screen,"Practice either skill. The link suggests what to try next.",40,380,GFUI_FONT_MEDIUM_C);
    const std::string progress = std::string(GfLocalDir())+"telemetry/coach-";
    const auto passed = [&](const std::string& name) {
        return GfFileExists((progress+name+"-passed.csv").c_str());
    };
    label(screen,"DONUTS",55,316);
    label(screen,"------------------ related practice ------------------",220,314,GFUI_FONT_SMALL_C);
    label(screen,"FIGURE EIGHT",435,316);
    int checks = 0;
    for (int gear=1; gear<=3; ++gear) {
        const std::string prefix = "donut-"+std::to_string(gear);
        const bool cw = passed(prefix+"-cw"), ccw = passed(prefix+"-ccw");
        checks += int(cw)+int(ccw);
        const std::string left = std::string(cw?"[x] ":"[ ] ")+"Gear "+std::to_string(gear)+" CW";
        const std::string right = std::string(ccw?"[x] ":"[ ] ")+"Gear "+std::to_string(gear)+" CCW";
        label(screen,left.c_str(),55,257-36*gear,GFUI_FONT_MEDIUM_C);
        label(screen,right.c_str(),205,257-36*gear,GFUI_FONT_MEDIUM_C);
    }
    const std::string donut = checks == 6 ? "Donut badge earned" :
        "Donut badge: "+std::to_string(checks)+" of 6 checked";
    label(screen,donut.c_str(),55,260,GFUI_FONT_MEDIUM_C);
    const bool eight = passed("figure-eight-1");
    label(screen,eight?"Figure Eight badge earned":"Figure Eight badge pending",435,260,GFUI_FONT_MEDIUM_C);
    for (int gear=1; gear<=3; ++gear) {
        const bool linked = passed("figure-eight-"+std::to_string(gear));
        const std::string check = std::string(linked?"[x] ":"[ ] ")+"Gear "+std::to_string(gear)+" loops";
        label(screen,check.c_str(),435,257-36*gear,GFUI_FONT_MEDIUM_C);
    }
    button(screen,"Back",40,35,130,nullptr,leaveSkills);
    GfuiMenuDefaultKeysAdd(screen);
    GfuiAddKey(screen,GFUIK_ESCAPE,"Back",nullptr,leaveSkills,nullptr);
    GfuiScreenActivate(screen);
}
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
    auto humans=GfDrivers::self()->getDriversWithTypeAndCategory("human");
    if(humans.empty()) {status("Create a player under Settings > Controls once.");return;}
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
    // Track metadata needs an initialized loader before lesson discovery.
    LmRaceEngine().reset();
    MenuHandle=GfuiScreenCreate(bg,nullptr,SchoolMainMenuNavigation);
    RmRaceSelectMenuHandle=MenuHandle;
    label(MenuHandle,"DRIFT SCHOOL",40,420,GFUI_FONT_BIG_C);
    label(MenuHandle,"Car",40,350);
    int cars=GfuiComboboxCreate(MenuHandle,GFUI_FONT_LARGE_C,40,305,560,24,24,"",80,text,text,nullptr,nullptr,nullptr,nullptr,nullptr);
    GfuiComboboxAddText(MenuHandle,cars,"ZEE - rear-wheel drive");
    label(MenuHandle,"Lesson",40,250);
    lessonCombo=GfuiComboboxCreate(MenuHandle,GFUI_FONT_LARGE_C,40,205,560,24,24,"",90,text,text,nullptr,nullptr,nullptr,nullptr,nullptr);
    // Only these two venues are available in this build, including with older profiles.
    for(const auto& venue : {SchoolLesson{"school-skidpad","Skid Pad","school-skidpad","","free-practice"},
                             SchoolLesson{"summer-olsen","Summer Olsen","summer-olsen-school","","free-practice"}}) {
        if(auto track=GfTracks::self()->getTrack(venue.track)) {
            lessons.push_back(venue);
            lessons.back().category=track->getCategoryId();
        }
    }
    for(const auto& l:lessons)GfuiComboboxAddText(MenuHandle,lessonCombo,l.title.c_str());
    if (GfTracks::self()->getTrack("school-skidpad")) {
        static char donut[] = "donut", eight[] = "figure-eight", manji[] = "manji";
        static char left[] = "corner-left", right[] = "corner-right";
        button(MenuHandle,"Donut",40,162,102,donut,drive);
        button(MenuHandle,"Figure 8",154,162,102,eight,drive);
        button(MenuHandle,"Manji",268,162,102,manji,drive);
        button(MenuHandle,"Corner L",382,162,102,left,drive);
        button(MenuHandle,"Corner R",496,162,104,right,drive);
    }
    button(MenuHandle,"DRIVE",40,115,260,nullptr,drive);
    button(MenuHandle,"Settings",340,115,260,nullptr,settings);
    button(MenuHandle,"Skills Tree",40,25,180,nullptr,openSkills);
    button(MenuHandle,"Quit",480,25,120,nullptr,quit);
    statusLabel=GfuiLabelCreate(MenuHandle,"Choose a lesson and drive.",GFUI_FONT_MEDIUM_C,40,70,560,GFUI_ALIGN_HL,160,text);
    GfuiMenuDefaultKeysAdd(MenuHandle);
    GfuiAddKey(MenuHandle,GFUIK_ESCAPE,"Quit",nullptr,quit,nullptr);
    return MenuHandle;
}
int MainMenuRun() {GfuiScreenActivate(MenuHandle);return 0;}
