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
static Result result;
static void* resultScreen=nullptr;
static int continueId=-1;
static unsigned resultStarted=0;
static void idle(unsigned,void*);
static void leaveResult(void* pause){
    if(!GfuiScreenIsActive(resultScreen) || SDL_GetTicks()-resultStarted<350)return;
    if(pause)schoolPauseOpen(nullptr);
    else schoolPauseResume(nullptr);
}
static void drawResult(){
    GfuiRedraw();
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();
    glDisable(GL_DEPTH_TEST);glDisable(GL_LIGHTING);glDisable(GL_TEXTURE_2D);glDisable(GL_CULL_FACE);
    float paper[]={1,1,1,1},gold[]={1,.83f,.14f,1},red[]={1,.39f,.34f,1},ink[]={.03f,.04f,.06f,1};
    float* accent=result.correct?gold:red;
    schoolStudent::box(48,157,544,282,ink);
    schoolStudent::box(48,435,544,4,accent);
    glColor4fv(accent);
    if(result.correct){
        const double t=std::min(1.,(SDL_GetTicks()-resultStarted)/450.);
        const double radius=39+9*std::sin(pi*t);
        glBegin(GL_TRIANGLE_FAN);glVertex2f(320,374);
        for(int j=0;j<=10;++j){
            double a=j*pi/5,r=radius*(j%2?.47:1.);
            glVertex2f(float(320+r*std::sin(a)),float(374+r*std::cos(a)));
        }
        glEnd();
    }else{
        glBegin(GL_QUADS);
        for(int d:{-1,1}){
            glVertex2f(290,374-25*d);glVertex2f(295,374-30*d);
            glVertex2f(350,374+25*d);glVertex2f(345,374+30*d);
        }
        glEnd();
    }
    auto center=[](const std::string& text,int font,int y,float* color){
        if(GfuiFontWidth(font,text.c_str())>514)font=GFUI_FONT_SMALL_C;
        GfuiDrawString(text.c_str(),color,font,320-GfuiFontWidth(font,text.c_str())/2,y);
    };
    center(result.title,GFUI_FONT_LARGE_C,289,accent);
    center(result.detail,GFUI_FONT_MEDIUM_C,239,paper);
    center(result.progressText,GFUI_FONT_MEDIUM_C,186,result.correct?gold:paper);
    center("A / Enter   Continue      B / Esc   Pause",GFUI_FONT_SMALL_C,44,paper);
    glPopMatrix();glPopAttrib();GfuiSwapBuffers();
}
static void answer(void* data) {
    if(!drill.quiz)return;
    const int pick=int(reinterpret_cast<size_t>(data))-1;
    if(pick<0){
        setActive(false);
        status="Eye Lead Time ended. Your completed levels are saved.";
        schoolPauseOpen(nullptr);
        return;
    }
    const bool correct=pick==drill.answer;
    const int saved=progress();
    const bool stored=correct && (saved>=drill.level+1 || save(drill.level+1));
    result.resolve(drill.level,correct,saved,stored,drill.choice(pick),drill.choice(drill.answer));
    status=result.progressText;
    if(result.next==3)setActive(false);
    else drill.begin(result.next,SDL_GetTicks()/7);
    *GfSchoolEyePoint()=SchoolEyePoint{};
    if(!resultScreen){
        resultScreen=GfuiScreenCreate(settings::bg);
        const auto path=std::string(GfDataDir())+"data/img/school-grid.png";
        if(GfFileExists(path.c_str()))GfuiStaticImageCreate(resultScreen,0,0,640,480,path.c_str(),true);
        continueId=GfuiButtonCreate(resultScreen,"Continue",GFUI_FONT_MEDIUM_C,165,95,310,
            GFUI_ALIGN_HC,GFUI_MOUSE_UP,nullptr,leaveResult,nullptr,nullptr,nullptr);
        GfuiAddKey(resultScreen,GFUIK_RETURN,"Continue",nullptr,leaveResult,nullptr);
        GfuiAddKey(resultScreen,GFUIK_ESCAPE,"Pause",resultScreen,leaveResult,nullptr);
    }
    GfuiButtonSetText(resultScreen,continueId,result.action.c_str());
    resultStarted=SDL_GetTicks();
    schoolMenuNavigate(true);
    GfuiScreenActivate(resultScreen);
    GfuiApp().eventLoop().setRecomputeCB(idle,nullptr);
    GfuiApp().eventLoop().setRedisplayCB(drawResult);
    GfuiMouseShow();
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
