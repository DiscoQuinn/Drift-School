#pragma once
#include <SDL_opengl.h>
#include "school_motion.h"
#include "school_balance_panel.h"

// Body-plan view: nose up, vehicle left on screen left. Motion arrows point
// where the contact location travels OVER the ground (not ground-relative flow).
static void schoolMotionArrow(float x,float y,double heading,float length,float* color) {
    const float dx=-std::sin(heading),dy=std::cos(heading);
    const float ex=x+length*dx,ey=y+length*dy;
    glDisable(GL_TEXTURE_2D);glColor4fv(color);glLineWidth(2);
    glBegin(GL_LINES);
    glVertex2f(x,y);glVertex2f(ex,ey);
    glVertex2f(ex,ey);glVertex2f(ex-6*dx+3*dy,ey-6*dy-3*dx);
    glVertex2f(ex,ey);glVertex2f(ex-6*dx-3*dy,ey-6*dy+3*dx);
    glEnd();
}
static void schoolDrawMotionPanel(const tCarElt* car) {
    if(!car) return;
    float white[]={.94f,.95f,1,1},cyan[]={.1f,.85f,1,1},gold[]={1,.76f,.15f,1};
    float muted[]={.65f,.69f,.76f,1};
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_LINE_BIT|GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();
    // 80% size, anchored at the same bottom-right logical screen corner.
    glTranslatef(638*.2f,8*.2f,0);glScalef(.8f,.8f,1);
    glDisable(GL_TEXTURE_2D);glDisable(GL_DEPTH_TEST);glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(.025f,.035f,.055f,.98f);
    glBegin(GL_QUADS);glVertex2f(382,8);glVertex2f(638,8);glVertex2f(638,258);glVertex2f(382,258);glEnd();
    if(GfSchoolAssistMask()&(1u<<13)) {
        const auto b=SchoolBalanceMeasure(car->_speed_x,car->_speed_y,car->_yaw_rate,car->_accel_x,car->_accel_y);
        auto g=SchoolBalancePlot(b.gForward,b.gLeft,2), y=SchoolBalancePlot(b.yawForward,b.yawLeft,GfSchoolSetting(6));
        float grid[]={.3f,.36f,.44f,.3f},orange[]={1,.65f,.15f,.85f},yc[]={.1f,.85f,1,.75f};
        for(int i=1;i<=4;++i)schoolBalanceCircle(510,145,80*i/4,grid);
        float gx=510-80*g.left,gy=145+80*g.forward,yx=510-80*y.left,yy=145+80*y.forward;
        if(b.gValid&&b.yawValid){glDisable(GL_TEXTURE_2D);glColor4f(1,1,1,.35f);glBegin(GL_LINES);glVertex2f(gx,gy);glVertex2f(yx,yy);glEnd();}
        if(b.gValid)schoolBalanceCircle(gx,gy,5,orange,!g.clipped);
        if(b.yawValid)schoolBalanceCircle(yx,yy,7,yc);
    }
    char title[90];snprintf(title,sizeof(title),"TIRES + G2g / Y%.0fm",GfSchoolSetting(6));
    GfuiDrawString(title,white,GFUI_FONT_SMALL_C,392,243);
    GfuiDrawString("White: tire",white,GFUI_FONT_SMALL_C,392,228);
    GfuiDrawString("Cyan: travel",cyan,GFUI_FONT_SMALL_C,495,228);
    schoolMotionArrow(510,205,0,18,white); // body points straight up in this frame
    glDisable(GL_TEXTURE_2D);glColor4f(.3f,.34f,.4f,1);
    glBegin(GL_LINE_LOOP);glVertex2f(480,65);glVertex2f(540,65);glVertex2f(540,207);glVertex2f(480,207);glEnd();
    const char* names[]={"FR","FL","RR","RL"};
    for(int i=0;i<4;++i) {
        const auto& wheel=car->priv.wheel[i];
        const float x=(i%2)?442:577,y=(i<2)?187:102;
        const double heading=wheel.relPos.az;
        const auto motion=SchoolWheelMotion(wheel.contactVelocityX,wheel.contactVelocityY,0,0,0,heading);
        const bool loaded=wheel.contactValid && std::isfinite(wheel.Fz)&&wheel.Fz>20;
        const bool tempValid=std::isfinite(wheel.temp_mid)&&wheel.temp_mid>100;
        float tempColor[]={.5f,.5f,.5f,1};
        if(tempValid&&std::isfinite(wheel.temp_opt)&&wheel.temp_opt>100) {
            double d=(wheel.temp_mid-wheel.temp_opt)/20.0;
            double cold=std::fmin(1.0,std::fmax(0.0,-d)),hot=std::fmin(1.0,std::fmax(0.0,d));
            tempColor[0]=static_cast<float>(.1+.9*hot);
            tempColor[1]=static_cast<float>(.9-.6*std::fmax(cold,hot));
            tempColor[2]=static_cast<float>(.15+.85*cold);
        }
        glMatrixMode(GL_MODELVIEW);glPushMatrix();glTranslatef(x,y,0);glRotatef(static_cast<float>(heading*180/3.141592653589793),0,0,1);
        glDisable(GL_TEXTURE_2D);glColor4fv(tempColor);
        glBegin(GL_QUADS);glVertex2f(-7,-15);glVertex2f(7,-15);glVertex2f(7,15);glVertex2f(-7,15);glEnd();glPopMatrix();
        schoolMotionArrow(x,y,heading,22,white);
        if(motion.valid&&loaded)schoolMotionArrow(x,y-8,motion.heading,36,cyan);
        char text[80];
        if(tempValid)snprintf(text,sizeof(text),"%s %.0f C",names[i],wheel.temp_mid-273.15);
        else snprintf(text,sizeof(text),"%s -- C",names[i]);
        GfuiDrawString(text,white,GFUI_FONT_SMALL_C,x-30,y-33);
        if(!loaded)snprintf(text,sizeof(text),"NO LOAD");
        else if(!motion.valid)snprintf(text,sizeof(text),"slip --");
        else snprintf(text,sizeof(text),"slip %+.0f deg",motion.slip*180/3.141592653589793);
        GfuiDrawString(text,muted,GFUI_FONT_SMALL_C,x-38,y-46);
        const double tread=wheel.spinVel*car->_wheelRadius(i)*3.6;
        const double road=(wheel.contactVelocityX*std::cos(heading)+wheel.contactVelocityY*std::sin(heading))*3.6;
        if(loaded && std::isfinite(tread) && std::isfinite(road))
            snprintf(text,sizeof(text),"W%+.0f R%+.0f",tread,road);
        else if(std::isfinite(tread)) snprintf(text,sizeof(text),"W%+.0f R--",tread);
        else snprintf(text,sizeof(text),"W-- R--");
        GfuiDrawString(text,white,GFUI_FONT_SMALL_C,x-42,y-59);
    }
    // Place the CoM marker by interpolating its actual axle distances.
    const double front=.5*(car->priv.wheel[0].relPos.x+car->priv.wheel[1].relPos.x);
    const double rear=.5*(car->priv.wheel[2].relPos.x+car->priv.wheel[3].relPos.x);
    const float cy=std::fabs(front-rear)>.01 ? static_cast<float>(102+85*(car->_statGC_x-rear)/(front-rear)) : 134;
    const auto centre=SchoolWheelMotion(car->_speed_x,car->_speed_y,0,0,0,0);
    glDisable(GL_TEXTURE_2D);glColor4fv(gold);glBegin(GL_LINE_LOOP);
    for(int i=0;i<24;++i){double a=i*6.28318530718/24;glVertex2f(510+5*std::cos(a),cy+5*std::sin(a));}glEnd();
    if(centre.valid)schoolMotionArrow(510,cy,centre.heading,32,gold);
    GfuiDrawString("CoM",gold,GFUI_FONT_SMALL_C,497,cy-17);
    // Body/travel angle at CoM, distinct from each wheel's slip angle.
    char angle[80];const double planar=SchoolPlanSpeed(car->_speed_x,car->_speed_y);
    const double beta=std::atan2(car->_speed_y,car->_speed_x)*180/3.141592653589793;
    if(std::isfinite(planar)&&planar>=.5&&std::isfinite(beta))
        snprintf(angle,sizeof(angle),"BODY DRIFT %.1f deg %s",std::fabs(beta),beta>=0?"LEFT":"RIGHT");
    else snprintf(angle,sizeof(angle),"BODY DRIFT -- (low speed)");
    float alert[]={1,.5f,.25f,1};
    // Dedicated strip: do not cover rear tire slip/tread rows at y43–69.
    glDisable(GL_TEXTURE_2D);glColor4f(.025f,.035f,.055f,.98f);
    glBegin(GL_QUADS);glVertex2f(382,309);glVertex2f(638,309);glVertex2f(638,340);glVertex2f(382,340);glEnd();
    GfuiDrawString(angle,std::isfinite(beta)&&std::fabs(beta)>45&&planar>=.5?alert:gold,GFUI_FONT_MEDIUM_C,392,319);
    char speed[80];const int thermalMode=static_cast<int>(GfSchoolSetting(7));
    if(thermalMode==1)snprintf(speed,sizeof(speed),"%.1f km/h | Grip @ %.0f C",SchoolPlanSpeed(car->_speed_x,car->_speed_y)*3.6,GfSchoolSetting(8));
    else snprintf(speed,sizeof(speed),"%.1f km/h | Temp %s",SchoolPlanSpeed(car->_speed_x,car->_speed_y)*3.6,thermalMode==2?"BYPASS":"NORMAL");
    GfuiDrawString(speed,white,GFUI_FONT_SMALL_C,392,30);
    GfuiDrawString("W: tread / R: along tire (km/h)",muted,GFUI_FONT_SMALL_C,392,15);
    if(GfSchoolAssistMask()&(1u<<11)) {
        glDisable(GL_TEXTURE_2D);glColor4f(.025f,.035f,.055f,.98f);
        glBegin(GL_QUADS);glVertex2f(382,258);glVertex2f(638,258);glVertex2f(638,309);glVertex2f(382,309);glEnd();
        char diag[96];
        if(static_cast<int>(GfSchoolSetting(11))==0)snprintf(diag,sizeof(diag),"V23 slide %.0f%% / trim %+.1f",100*GfSchoolSteeringDiagnostic(6),GfSchoolSteeringDiagnostic(7));
        else snprintf(diag,sizeof(diag),"%s offset %+.1f deg",static_cast<int>(GfSchoolSetting(11))==2?"DIRECT":"NEW",GfSchoolSteeringDetail(2));
        GfuiDrawString(diag,white,GFUI_FONT_SMALL_C,392,294);
        snprintf(diag,sizeof(diag),"Cmd %+.1f / aim %+.1f deg",GfSchoolSteeringDiagnostic(3),GfSchoolSteeringDiagnostic(2));
        GfuiDrawString(diag,white,GFUI_FONT_SMALL_C,392,279);
        if(GfSchoolSteeringDiagnostic(1)<0)
            snprintf(diag,sizeof(diag),"Road: no loaded front contact");
        else snprintf(diag,sizeof(diag),"Road %+.1f deg / FL share %.0f%%",GfSchoolSteeringDiagnostic(0),100*GfSchoolSteeringDiagnostic(1));
        GfuiDrawString(diag,muted,GFUI_FONT_SMALL_C,392,264);
    }
    glMatrixMode(GL_MODELVIEW);glPopMatrix();glPopAttrib();
}
