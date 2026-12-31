#pragma once
namespace schoolDemo {
static void *menu=nullptr,*rideScreen=nullptr;
static int rideButton,ghostButton,latestButton;
static bool personal=false;
static int title,guideText,helpText[4],phaseButton,modeLabel;
static int focusPart=-1;
static double fromTime,toTime;
static RideClock movie;
static bool rideHeld[5];
static void show(void*);
static Navigation nav;
static bool held[6]={};
static void menuTick(unsigned,void*);
static void menuDraw(){
    GfuiRedraw();
    static const int y[]={319,272,225,45};
    float gold[]={1,.84f,.12f,1};
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT);
    glDisable(GL_DEPTH_TEST);glDisable(GL_LIGHTING);
    schoolStudent::box(nav.selected%2?326:27,y[nav.selected/2]-2,5,26,gold);
    glPopAttrib();
    GfuiSwapBuffers();
}
static void resume(void*){
    schoolMenuNavigate(true);
    schoolPauseResume(nullptr);
}
static void back(void*){schoolPauseOpen(nullptr);}
static void activate(void* screen){
    schoolMenuNavigate(true);
    GfuiScreenActivate(screen);
    GfuiApp().eventLoop().setRecomputeCB(schoolMenuIdle,nullptr);
    GfuiApp().eventLoop().setRedisplayCB(schoolBindingsDraw);
    GfuiMouseShow();
}
static void returnToDemo(void*){schoolRideSound::gain=0;show(nullptr);}
static void handbook(void*){
    static void* pages[24]={};
    const int page[]={7,15,16,14,7},detail[]={8,9,13,14};
    int n=focusPart<0?page[station]:detail[focusPart];
    if(!pages[n]){
        pages[n]=GfuiScreenCreate(settings::bg);
        char filename[80];
        snprintf(filename,sizeof(filename),"../../../Handbook/book-%02d.jpg",n);
        auto path=std::string(GfDataDir())+filename;
        if(GfuiStaticImageCreate(pages[n],46,52,548,424,path.c_str(),true)<0)
            GfuiLabelCreate(pages[n],"Open the full handbook from the launcher.",GFUI_FONT_MEDIUM_C,
                            65,255,520,GFUI_ALIGN_HL,100,settings::heading);
        GfuiButtonCreate(pages[n],"Back to instructor",GFUI_FONT_SMALL_C,200,12,240,GFUI_ALIGN_HC,
            GFUI_MOUSE_UP,nullptr,returnToDemo,nullptr,nullptr,nullptr);
        GfuiMenuDefaultKeysAdd(pages[n]);
        GfuiAddKey(pages[n],GFUIK_ESCAPE,"Back",nullptr,returnToDemo,nullptr);
    }
    activate(pages[n]);
}
static void coaching(void*){
    std::string key="Coach   /   "+schoolEye::binding();
    const char* lines[]={key.c_str(),"1   Start recording.   2   Review.   3   Clear and free drive.",
        "Look for the highlighted part. Try one change on the next pass.",
        "The right column shows your data. A ghost never earns a score."};
    for(int i=0;i<4;i++)GfuiLabelSetText(menu,helpText[i],lines[i]);
}
static void follow(void*){
    if(!clip.recorded)return;
    const auto first=clip.at(0);

    auto* params=LmRaceEngine().outData()->params;
    GfParmSetStr(params,"Drift School","start",station==Intro?"intro-line":sites[station].file);
    GfParmSetNum(params,"Drift School","custom start",nullptr,1);
    GfParmSetNum(params,"Drift School","start x",nullptr,first.x);
    GfParmSetNum(params,"Drift School","start y",nullptr,first.y);
    GfParmSetNum(params,"Drift School","start yaw",nullptr,
        first.yaw);
    pending=true;
    schoolRestartAtSavedPoint();
}
static void restartMovie(void*){movie.restart(SDL_GetTicks());}
static void pauseMovie(void*){movie.change(SDL_GetTicks(),0);}
static void slower(void*){movie.change(SDL_GetTicks(),-1);}
static void faster(void*){movie.change(SDL_GetTicks(),1);}
static void rideIdle(unsigned,void*){
    schoolPadsUpdate();SDL_JoystickUpdate();
    const SDL_GameControllerButton buttons[]={SDL_CONTROLLER_BUTTON_DPAD_LEFT,
        SDL_CONTROLLER_BUTTON_DPAD_RIGHT,SDL_CONTROLLER_BUTTON_X,
        SDL_CONTROLLER_BUTTON_A,SDL_CONTROLLER_BUTTON_B};
    const tfuiCallback actions[]={slower,faster,pauseMovie,restartMovie,returnToDemo};
    for(int i=0;i<5;++i){
        bool down=padDown(buttons[i]),edge=down&&!rideHeld[i];
        rideHeld[i]=down;
        if(edge){actions[i](nullptr);if(i==4)return;}
    }
    GfuiApp().eventLoop().postRedisplay();
}
// Race is stopped. Render a preview pose with the existing camera's selected
// car identity, then restore all state before any simulation tick can occur.
static void rideDraw(){
    auto* s=LmRaceEngine().outData()->s;
    if(!s || s->_ncars!=1 || !s->cars[0] || !LegacyMenu::self().graphicsEngine()){
        returnToDemo(nullptr);return;
    }
    movie.advance(SDL_GetTicks());
    const double elapsed=std::min(movie.elapsed,toTime-fromTime);
    double t=fromTime+std::min(toTime-fromTime,elapsed);
    auto f=clip.at(t),next=clip.at(t+.04);
    auto& car=*s->cars[0];
    const auto saved=car;
    double cs=std::cos(f.yaw),sn=std::sin(f.yaw);
    car._pos_X=f.x;car._pos_Y=f.y;car._yaw=f.yaw;
    car._speed_X=(next.x-f.x)*25;car._speed_Y=(next.y-f.y)*25;
    car._speed_x=cs*car._speed_X+sn*car._speed_Y;
    car._speed_y=-sn*car._speed_X+cs*car._speed_Y;
    car._speed_xy=distance2D(car._speed_x,car._speed_y);
    car._pos_Z=f.z;car._roll=f.roll;car._pitch=f.pitch;
    car._enginerpm=f.rpm*pi/30;car._gear=int(f.gear);
    for(int i=0;i<4;i++){
        for(int j=0;j<3;j++)car._posMat[i][j]=f.pose[i][j];
        auto& w=car.priv.wheel[i].relPos;
        const auto& r=f.wheel[i];
        w.x=r.x;w.y=r.y;w.z=r.z;w.ax=r.camber;w.ay=r.rotation;w.az=r.angle;
        car._wheelSpinVel(i)=r.spin;car._wheelFz(i)=r.load;
    }
    schoolRideSound::update(!movie.paused && t<toTime?f.rpm:0,f.gas);
    car.priv.schoolThrottleMapped=f.gas;car.priv.schoolBrakeInput=f.brake;
    car._steerCmd=f.appliedSteer;
    car.priv.schoolHandbrakeDown=f.hand>.5;
    car.priv.schoolClutchInput=f.clutch;car.priv.schoolSteerInput=f.steer;
    auto scene=*s;
    scene.currentTime+=elapsed;
    LegacyMenu::self().redrawGraphicsView(&scene);
    GfuiRedraw();
    bool enabled=schoolStudent::enabled;
    if(clip.recorded){schoolStudent::enabled=true;schoolStudent::draw(car,clip.displayLock);schoolStudent::enabled=enabled;}
    car=saved;
    float ink[]={.02f,.03f,.04f,.96f},gold[]={1,.83f,.12f,1},white[]={1,1,1,1};
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();
    glDisable(GL_DEPTH_TEST);glDisable(GL_LIGHTING);
    schoolStudent::box(10,394,620,68,ink);
    int part=phase(f.x,f.y);
    std::string caption=std::string(sites[station].name)+"   /   "+
        (part>=0?names[part]:(personal?"Your last run":"Recorded inputs"));
    GfuiDrawString(caption.c_str(),gold,GFUI_FONT_MEDIUM_C,20,434);
    std::string sub=std::to_string(int(f.rpm))+" rpm   Gear "+std::to_string(int(f.gear))+
        "   Front "+std::to_string(int(std::round((f.wheel[0].angle+f.wheel[1].angle)*90/pi)))+
        " deg   "+(f.hand>.5?"Handbrake  ":"");
    sub+=movie.level==0?"   25%":movie.level==1?"   50%":"   100%";
    if(t>=toTime)sub+="   End";
    else if(movie.paused)sub+="   Paused";
    schoolStudent::box(10,368,620,26,ink);
    GfuiDrawString("Left / Right  Speed     X / Space  Pause     A / Enter  Replay     B / Esc  Back",white,GFUI_FONT_SMALL_C,20,375);
    GfuiDrawString(sub.c_str(),white,GFUI_FONT_SMALL_C,20,408);
    schoolStudent::box(10,394,620*float((t-fromTime)/(toTime-fromTime)),3,gold);
    glPopMatrix();glPopAttrib();GfuiSwapBuffers();
}
static void ride(void* detail){
    if(!clip.recorded)return;
    schoolRideSound::load();
    fromTime=0;toTime=clip.length();
    if(detail && !clip.segment(focusPart,fromTime,toTime))return;
    if(!rideScreen){
        rideScreen=GfuiScreenCreate(black);
        GfuiAddKey(rideScreen,' ',"Pause / resume",nullptr,pauseMovie,nullptr);
        GfuiAddKey(rideScreen,SDLK_LEFT,"Slower",nullptr,slower,nullptr);
        GfuiAddKey(rideScreen,SDLK_RIGHT,"Faster",nullptr,faster,nullptr);
        GfuiAddKey(rideScreen,GFUIK_ESCAPE,"Return",nullptr,returnToDemo,nullptr);
        GfuiAddKey(rideScreen,GFUIK_RETURN,"Replay",nullptr,restartMovie,nullptr);
    }
    movie.level=detail?1:2;
    std::fill(rideHeld,rideHeld+5,true);
    restartMovie(nullptr);
    GfuiScreenActivate(rideScreen);
    GfuiApp().eventLoop().setRecomputeCB(rideIdle,nullptr);
    GfuiApp().eventLoop().setRedisplayCB(rideDraw);
}
static void lastRecording(void*){
    std::ifstream file(schoolDonut::session.lastRun.c_str());
    Clip candidate;
    if(!candidate.recording(file)){
        GfuiLabelSetText(menu,modeLabel,"Need a complete Coach run between 2 seconds and 10 minutes.");return;
    }
    clip=std::move(candidate);personal=true;
    const auto& mid=clip.frames[clip.frames.size()/2];
    station=closest(mid.x,mid.y);
    double start,finish;
    if(focusPart>=0 && clip.segment(focusPart,start,finish))station=Intro;
    else focusPart=-1;
    show(nullptr);
}
static void selectStation(void* data){
    personal=false;
    focusPart=-1;
    loadClip((station+int(reinterpret_cast<size_t>(data)))%Stations);
    show(nullptr);
}
static void show(void*){
    if(!menu){
        menu=GfuiScreenCreate(settings::bg);
        auto bg=std::string(GfDataDir())+"data/img/school-grid.png";
        GfuiStaticImageCreate(menu,0,0,640,480,bg.c_str(),true);
        auto text=[](int y,int font){return GfuiLabelCreate(menu,"",font,36,y,570,GFUI_ALIGN_HL,140,settings::heading);};
        auto button=[](const char* name,int x,int y,tfuiCallback cb,size_t val=0){
            return GfuiButtonCreate(menu,name,GFUI_FONT_MEDIUM_C,x,y,267,GFUI_ALIGN_HL,
                GFUI_MOUSE_UP,reinterpret_cast<void*>(val),cb,nullptr,nullptr,nullptr);
        };
        title=text(421,GFUI_FONT_LARGE_C);guideText=text(392,GFUI_FONT_SMALL_C);
        modeLabel=text(369,GFUI_FONT_SMALL_C);
        rideButton=button("Ride along",36,319,ride);
        ghostButton=button("Drift with ghost",335,319,follow);
        button("How to use Coach",36,272,coaching);
        button("Open handbook",335,272,handbook);
        phaseButton=button("Watch this part",36,225,ride,1);
        button("Next station",335,225,selectStation,1);
        for(int i=0;i<4;i++)helpText[i]=text(189-i*24,GFUI_FONT_SMALL_C);
        latestButton=button("Load my last run",36,45,lastRecording);button("Free drive",335,45,resume);
        GfuiLabelCreate(menu,"D-pad   Move       A   Select       B   Drive",GFUI_FONT_SMALL_C,
            36,90,570,GFUI_ALIGN_HL,90,settings::heading);
        GfuiMenuDefaultKeysAdd(menu);
        GfuiAddKey(menu,GFUIK_ESCAPE,"Return to driving",nullptr,resume,nullptr);
    }
    GfuiLabelSetText(menu,title,sites[station].name);
    GfuiLabelSetText(menu,guideText,sites[station].guide);
    GfuiLabelSetText(menu,modeLabel,personal?"Your last run   /   Private preview":clip.recorded?"Instructor recording   /   Ride along to see inputs":"No instructor recording yet. Record a run with Coach first.");
    GfuiVisibilitySet(menu,rideButton,clip.recorded?GFUI_VISIBLE:GFUI_INVISIBLE);
    GfuiVisibilitySet(menu,ghostButton,clip.recorded?GFUI_VISIBLE:GFUI_INVISIBLE);
    GfuiVisibilitySet(menu,latestButton,!schoolDonut::session.lastRun.empty()?GFUI_VISIBLE:GFUI_INVISIBLE);
    double start,finish;
    bool available=clip.segment(focusPart,start,finish);
    nav.begin(clip.recorded,available,!schoolDonut::session.lastRun.empty(),focusPart>=0);
    GfuiVisibilitySet(menu,phaseButton,available?GFUI_VISIBLE:GFUI_INVISIBLE);
    const char* lines[]={focusPart>=0?names[focusPart]:"Ghost practice",
        "Start together. Drive inside the ghost.",
        "Starting a ghost restarts the run on its practice line.",
        "Pause to end the ghost. Your saved scores stay unchanged."};
    for(int i=0;i<4;i++)GfuiLabelSetText(menu,helpText[i],lines[i]);
    if(!clip.recorded){
        const char* tips[]={"Make your own recording","Tap Coach before moving. Drive the exercise, then tap to review.",
            "Tap again to clear. Pause, open Instructor and load your last run.",
            "Preview it here before you start another attempt."};
        for(int i=0;i<4;i++)GfuiLabelSetText(menu,helpText[i],tips[i]);
    }
    if(focusPart>=0){
        GfuiLabelSetText(menu,title,names[focusPart]);
        GfuiLabelSetText(menu,modeLabel,available?"Watch this part   /   Recorded section available":
            "No recording for this part yet. Open handbook for the diagram.");
        for(int i=0;i<4;i++)GfuiLabelSetText(menu,helpText[i],hints[focusPart][i]);
    }
    activate(menu);
    std::fill(held,held+6,true);
    GfuiApp().eventLoop().setRecomputeCB(menuTick,nullptr);
    GfuiApp().eventLoop().setRedisplayCB(menuDraw);
}
static void menuTick(unsigned,void*){
    schoolPadsUpdate();SDL_JoystickUpdate();
    const SDL_GameControllerButton keys[]={SDL_CONTROLLER_BUTTON_DPAD_UP,SDL_CONTROLLER_BUTTON_DPAD_DOWN,
        SDL_CONTROLLER_BUTTON_DPAD_LEFT,SDL_CONTROLLER_BUTTON_DPAD_RIGHT,SDL_CONTROLLER_BUTTON_A,SDL_CONTROLLER_BUTTON_B};
    int pressed=-1;
    for(int i=0;i<6;i++){
        bool down=padDown(keys[i]);
        if(down && !held[i])pressed=i;
        held[i]=down;
    }
    if(pressed==5){resume(nullptr);return;}
    if(pressed==4 && nav.shown[nav.selected]){
        const tfuiCallback actions[]={ride,follow,coaching,handbook,ride,selectStation,lastRecording,resume};
        const int i=nav.selected;
        actions[i](i==4||i==5?reinterpret_cast<void*>(size_t(1)):nullptr);
        return;
    }
    if(pressed>=0 && pressed<4)nav.move(pressed==0?-1:pressed==1?1:0);
    GfuiApp().eventLoop().postRedisplay();
}
static int instructorButton;
static void open(void*){
    if(!schoolOnPad())return;
    if(following){endGhost();resume(nullptr);return;}
    if(schoolEye::drill.active || schoolDonut::enabled || schoolDonut::lesson.note || schoolLog.active()){
        GfuiLabelSetText(schoolPauseScreen,schoolEye::statusId,"End Eye Lead, clear Coach and finish any recording first.");return;
    }
    if(preview){clearPoints();preview=false;}
    focusPart=localPhase;
    int pick=nearby>=0?nearby:Intro;
    if(nearby<0 && focusPart<0){
        const auto* car=schoolLogPlayer();
        if(car){
            const double x=car->_pos_X,y=car->_pos_Y;
            pick=closest(x,y);
        }
    }
    personal=false;loadClip(pick);show(nullptr);
}
static void park(void*){
    if(!schoolOnPad() || !canOpen())return;
    if(localPhase>=0){schoolPauseOpen(nullptr);open(nullptr);return;}
    if(grid.site!=nearby || nearby<0)return;
    int action=choice>=0?choice:grid.selected;
    choice=-1;
    if(action<0 || action>=grid.count())return;
    if(action==Parking::Guide || action==Parking::CoachHelp){
        grid.detail=grid.detail==action?-1:action;
        return;
    }
    schoolPauseOpen(nullptr);
    if(action==Parking::Eye){schoolEye::toggle(nullptr);return;}
    if(preview){clearPoints();preview=false;}
    personal=false;focusPart=-1;loadClip(nearby);
    if(action==Parking::Book){handbook(nullptr);return;}
    if(!clip.recorded){show(nullptr);return;}
    if(action==Parking::Ghost)follow(nullptr);
    else ride(nullptr);
}
}
