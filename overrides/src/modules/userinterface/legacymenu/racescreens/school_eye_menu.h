#pragma once
// Called from the existing Skid Pad pause menu. Only a correct quiz answer
// can advance the drill. Grades and coaching history are independent.
namespace schoolEye {
static void* quizScreen=nullptr;
static int toggleId=-1, statusId=-1, titleId=-1, options[4]={};
static std::string status;
static void setActive(bool on) {
    schoolDonut::eyeActive=on;
    if(on) drill.begin(progress(),SDL_GetTicks()/7);
    else drill=Drill{};
    *GfSchoolEyePoint()=SchoolEyePoint{};
}
static void toggle(void*) {
    if(schoolDonut::enabled || schoolDonut::lesson.note) {
        GfuiLabelSetText(schoolPauseScreen,statusId,"Finish and clear Coach before starting Eye Lead Time.");
        return;
    }
    schoolDemo::preview=false;
    schoolDemo::clearPoints();
    schoolDemo::endGhost();
    setActive(!drill.active);
    status.clear();
    schoolPauseResume(nullptr);
}
static void refreshMenu(bool pad) {
    GfuiVisibilitySet(schoolPauseScreen,toggleId,pad?GFUI_VISIBLE:GFUI_INVISIBLE);
    GfuiVisibilitySet(schoolPauseScreen,statusId,pad?GFUI_VISIBLE:GFUI_INVISIBLE);
    if(!pad) return;
    GfuiButtonSetText(schoolPauseScreen,toggleId,drill.active?"End Eye Lead Time":"Eye Lead Time");
    GfuiLabelSetText(schoolPauseScreen,statusId,status.empty()?
        "Eye Lead Time   /   Read five letters ahead on a donut or Figure 8.":status.c_str());
}
static void answer(void* data) {
    const int pick=int(reinterpret_cast<size_t>(data))-1;
    int next=drill.level;
    if(pick<0) {
        setActive(false);
        status="Eye Lead Time ended. Your completed levels are saved.";
    } else {
        if(pick==drill.answer) {
            if(!save(next+1)) status="Correct, but saving failed. Resume to retry.";
            else if(++next==3) status="Eye Lead Time complete! Gold badge earned. Resume to free drive.";
            else status="Correct! Resume for level "+std::to_string(next+1)+". Look further ahead.";
        } else status="Try again. Follow the paint further ahead of the car.";
        if(next==3) setActive(false);
        else {
            drill.begin(next,SDL_GetTicks()/7);
            *GfSchoolEyePoint()=SchoolEyePoint{};
        }
    }
    schoolPauseOpen(nullptr);
}
static void idle(unsigned,void*) {
    schoolMenuNavigate();
    GfuiApp().eventLoop().postRedisplay();
}
static void showQuiz() {
    schoolPanelOpen=true;
    schoolHornHeld=false;
    LmRaceEngine().stop();
    if(LegacyMenu::self().soundEngine()) LegacyMenu::self().soundEngine()->mute(true);
    if(!quizScreen) {
        quizScreen=GfuiScreenCreate(settings::bg);
        const auto path=std::string(GfDataDir())+"data/img/school-grid.png";
        if(GfFileExists(path.c_str())) GfuiStaticImageCreate(quizScreen,0,0,640,480,path.c_str(),true);
        titleId=GfuiLabelCreate(quizScreen,"Eye Lead Time",GFUI_FONT_LARGE_C,55,397,540,GFUI_ALIGN_HL,64,settings::heading);
        GfuiLabelCreate(quizScreen,"Which word did you see?",GFUI_FONT_MEDIUM_C,55,335,540,GFUI_ALIGN_HL,64);
        for(int i=0;i<4;++i)
            options[i]=GfuiButtonCreate(quizScreen,"ANGLE",GFUI_FONT_LARGE_C,55+270*(i%2),247-81*(i/2),245,
                GFUI_ALIGN_HC,GFUI_MOUSE_UP,reinterpret_cast<void*>(size_t(i+1)),answer,nullptr,nullptr,nullptr);
        GfuiButtonCreate(quizScreen,"End drill",GFUI_FONT_MEDIUM_C,55,62,210,GFUI_ALIGN_HL,
                         GFUI_MOUSE_UP,nullptr,answer,nullptr,nullptr,nullptr);
        GfuiMenuDefaultKeysAdd(quizScreen);
        GfuiAddKey(quizScreen,GFUIK_ESCAPE,"End drill",nullptr,answer,nullptr);
    }
    auto title="Eye Lead Time    /    Level "+std::to_string(drill.level+1);
    GfuiLabelSetText(quizScreen,titleId,title.c_str());
    for(int i=0;i<4;++i) GfuiButtonSetText(quizScreen,options[i],drill.choice(i));
    schoolMenuNavigate(true);
    GfuiScreenActivate(quizScreen);
    GfuiApp().eventLoop().setRecomputeCB(idle,nullptr);
    GfuiApp().eventLoop().setRedisplayCB(schoolBindingsDraw);
    GfuiMouseShow();
}
}
