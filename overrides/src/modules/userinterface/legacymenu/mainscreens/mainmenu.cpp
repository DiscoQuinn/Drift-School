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
#include "school_workshop_ui.h"

static void* MenuHandle = nullptr;
static void* SettingsHandle = nullptr;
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
static void options(void*) { GfuiScreenActivate(OptionsMenuInit(SettingsHandle)); }
static void controls(void*) { GfuiScreenActivate(PlayerConfigMenuInit(SettingsHandle)); }
static void settings(void*) {
    if(!SettingsHandle) {
        SettingsHandle=GfuiScreenCreate(bg);
        label(SettingsHandle,"Settings",40,410,GFUI_FONT_BIG_C);
        button(SettingsHandle,"Graphics, sound and options",110,310,420,nullptr,options);
        button(SettingsHandle,"Controls and input devices",110,245,420,nullptr,controls);
        button(SettingsHandle,"Back",210,100,220,MenuHandle,GfuiScreenActivate);
        GfuiMenuDefaultKeysAdd(SettingsHandle);
        GfuiAddKey(SettingsHandle,GFUIK_ESCAPE,"Back",MenuHandle,GfuiScreenActivate,nullptr);
    }
    GfuiScreenActivate(SettingsHandle);
}
static void quit(void*) { GfuiScreenActivate(ExitMenuInit(MenuHandle)); }
static void drive(void*) {
    unsigned pos=GfuiComboboxGetPosition(MenuHandle,lessonCombo);
    if(pos>=lessons.size()) {status("No usable lesson/track is installed.");return;}
    const auto& lesson=lessons[pos];
    auto car=GfCars::self()->getCar("sc-kanagawa-z35gts");
    if(!car) {status("Install Kanagawa Z35 GT-S (non-GT-R) before driving.");return;}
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
    MenuHandle=GfuiScreenCreate(bg);
    RmRaceSelectMenuHandle=MenuHandle;
    label(MenuHandle,"DRIFT SCHOOL",40,420,GFUI_FONT_BIG_C);
    label(MenuHandle,"Car",40,350);
    int cars=GfuiComboboxCreate(MenuHandle,GFUI_FONT_LARGE_C,40,305,560,24,24,"",80,text,text,nullptr,nullptr,nullptr,nullptr,nullptr);
    GfuiComboboxAddText(MenuHandle,cars,"Kanagawa Z35 GT-S - rear-wheel drive");
    label(MenuHandle,"Lesson",40,250);
    lessonCombo=GfuiComboboxCreate(MenuHandle,GFUI_FONT_LARGE_C,40,205,560,24,24,"",90,text,text,nullptr,nullptr,nullptr,nullptr,nullptr);
    // Optional XML lesson definitions. Missing definitions fall back to practice
    // scenarios on installed tracks, without conflating track and lesson identity.
    void* lh=GfParmReadFileLocal("config/driftschool/lessons.xml",GFPARM_RMODE_STD);
    if(lh) {
        if(GfParmListSeekFirst(lh,"Lessons")==0)do {
            const char* id=GfParmListGetCurEltName(lh,"Lessons");
            std::string path=std::string("Lessons/")+id;
            SchoolLesson l;l.id=id;l.title=GfParmGetStr(lh,path.c_str(),"title",id);
            l.track=GfParmGetStr(lh,path.c_str(),"track","");
            l.scenario=GfParmGetStr(lh,path.c_str(),"scenario","free-practice");
            auto t=GfTracks::self()->getTrack(l.track);
            if(t && l.scenario=="free-practice") {l.category=t->getCategoryId();lessons.push_back(l);}
        } while(GfParmListSeekNext(lh,"Lessons")==0);
        GfParmReleaseHandle(lh);
    }
    if(lessons.empty())for(auto t:GfTracks::self()->getTracksInCategory())
        lessons.push_back({"practice-"+t->getId(),"Free Practice - "+t->getName(),t->getId(),t->getCategoryId(),"free-practice"});
    // Always offer the diagnostic pad, including on existing lesson profiles.
    if(auto pad=GfTracks::self()->getTrack("school-skidpad"))
        lessons.insert(lessons.begin(),{"school-skidpad","Large Flat Skidpad - 400m wide","school-skidpad",pad->getCategoryId(),"free-practice"});
    for(const auto& l:lessons)GfuiComboboxAddText(MenuHandle,lessonCombo,l.title.c_str());
    button(MenuHandle,"DRIVE",40,115,260,nullptr,drive);
    button(MenuHandle,"Settings",340,115,260,nullptr,settings);
    button(MenuHandle,"Workshop",40,25,200,nullptr,schoolOpenWorkshop);
    button(MenuHandle,"Profile folder",260,25,200,nullptr,schoolOpenWorkshopFolder);
    button(MenuHandle,"Quit",480,25,120,nullptr,quit);
    statusLabel=GfuiLabelCreate(MenuHandle,"Choose a lesson and drive.",GFUI_FONT_MEDIUM_C,40,70,560,GFUI_ALIGN_HL,160,text);
    GfuiMenuDefaultKeysAdd(MenuHandle);
    GfuiAddKey(MenuHandle,GFUIK_RETURN,"Drive",nullptr,drive,nullptr);
    GfuiAddKey(MenuHandle,GFUIK_ESCAPE,"Quit",nullptr,quit,nullptr);
    return MenuHandle;
}
int MainMenuRun() {GfuiScreenActivate(MenuHandle);return 0;}
