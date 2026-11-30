#pragma once
#include <SDL_opengl.h>
#include "school_motion.h"
#include "school_balance_panel.h"

// Top-down plan view. Both angles use vehicle-forward as zero.
static void schoolMotionArrow(float x,float y,double heading,float length,const float* color)
{
    const float dx=-std::sin(heading),dy=std::cos(heading);
    const float tipX=x+length*dx,tipY=y+length*dy;
    glDisable(GL_TEXTURE_2D);
    glColor4fv(color);
    glBegin(GL_LINES);
    glVertex2f(x,y);glVertex2f(tipX,tipY);
    glVertex2f(tipX,tipY);glVertex2f(tipX-4*dx+2*dy,tipY-4*dy-2*dx);
    glVertex2f(tipX,tipY);glVertex2f(tipX-4*dx-2*dy,tipY-4*dy+2*dx);
    glEnd();
}

static double schoolDisplaySpeed(double value)
{
    return std::abs(value)<.5?0:value;
}

static void schoolDrawMotionPanel(const tCarElt* car)
{
    if(!car)return;
    constexpr float width=306,height=184,scale=.70f;
    constexpr float cx=256,frontY=94,rearY=42;
    float white[]={.94f,.95f,1,1},muted[]={.66f,.72f,.81f,1};
    float cyan[]={.1f,.85f,1,1},gold[]={1,.76f,.15f,1},alert[]={1,.5f,.25f,1};

    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_LINE_BIT|GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();
    glTranslatef(638-width*scale,8,0);glScalef(scale,scale,1);
    glDisable(GL_TEXTURE_2D);glDisable(GL_DEPTH_TEST);glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(.025f,.035f,.055f,.90f);
    glBegin(GL_QUADS);
    glVertex2f(0,0);glVertex2f(width,0);glVertex2f(width,height);glVertex2f(0,height);
    glEnd();

    const double speed=SchoolPlanSpeed(car->_speed_x,car->_speed_y);
    const double drift=std::atan2(car->_speed_y,car->_speed_x)*180/3.141592653589793;
    const bool haveDrift=std::isfinite(speed)&&speed>=.5&&std::isfinite(drift);
    char text[88];
    if(haveDrift)
        snprintf(text,sizeof(text),"Drift Angle %.1f\xB0 %s",std::abs(drift),drift>=0?"L":"R");
    else
        snprintf(text,sizeof(text),"Drift Angle --");
    GfuiDrawString(text,haveDrift&&std::abs(drift)>45?alert:gold,GFUI_FONT_MEDIUM_C,8,163);
    snprintf(text,sizeof(text),"Road Speed %.1f km/h",speed*3.6);
    GfuiDrawString(text,white,GFUI_FONT_SMALL_C,177,163);

    if(GfSchoolAssistMask()&(1u<<11)){
        const bool original=static_cast<int>(GfSchoolSetting(11))==0;
        const double adjustment=original?GfSchoolSteeringDiagnostic(7):GfSchoolSteeringDetail(2);
        snprintf(text,sizeof(text),"Steering Adjustment %+.1f\xB0",adjustment);
        GfuiDrawString(text,white,GFUI_FONT_SMALL_C,8,143);
        snprintf(text,sizeof(text),"Steering Angle %+.1f\xB0",GfSchoolSteeringDiagnostic(3));
        GfuiDrawString(text,white,GFUI_FONT_SMALL_C,177,143);
    }

    glDisable(GL_TEXTURE_2D);glColor4f(.45f,.53f,.63f,.42f);
    glBegin(GL_LINES);
    glVertex2f(8,134);glVertex2f(width-8,134);
    glVertex2f(8,24);glVertex2f(width-8,24);
    glVertex2f(220,31);glVertex2f(220,127);
    glEnd();

    GfuiDrawString("Tire",muted,GFUI_FONT_SMALL_C,8,115);
    GfuiDrawString("Temp",muted,GFUI_FONT_SMALL_C,35,115);
    GfuiDrawString("Slip",muted,GFUI_FONT_SMALL_C,75,115);
    GfuiDrawString("Wheel Speed",muted,GFUI_FONT_SMALL_C,105,115);
    GfuiDrawString("Road Speed",muted,GFUI_FONT_SMALL_C,166,115);
    GfuiDrawString("km/h",muted,GFUI_FONT_SMALL_C,105,103);
    GfuiDrawString("km/h",muted,GFUI_FONT_SMALL_C,166,103);

    const int thermal=static_cast<int>(GfSchoolSetting(7));
    if(thermal==1)
        snprintf(text,sizeof(text),"Grip @ %.0f\xB0""C",GfSchoolSetting(8));
    else
        snprintf(text,sizeof(text),"Temp %s",thermal==2?"BYPASS":"NORMAL");
    GfuiDrawString(text,muted,GFUI_FONT_SMALL_C,8,8);

    if(GfSchoolAssistMask()&(1u<<13)){
        const auto balance=SchoolBalanceMeasure(car->_speed_x,car->_speed_y,car->_yaw_rate,car->_accel_x,car->_accel_y);
        const auto g=SchoolBalancePlot(balance.gForward,balance.gLeft,2);
        const auto yaw=SchoolBalancePlot(balance.yawForward,balance.yawLeft,GfSchoolSetting(6));
        constexpr float plotRadius=25,plotY=68;
        float grid[]={.37f,.43f,.52f,.25f};
        float orange[]={1,.65f,.15f,.9f};
        float yawColor[]={.1f,.85f,1,.8f};
        for(int i=1;i<=3;++i)schoolBalanceCircle(cx,plotY,plotRadius*i/3,grid);
        if(balance.gValid)schoolBalanceCircle(cx-plotRadius*g.left,plotY+plotRadius*g.forward,3,orange,!g.clipped);
        if(balance.yawValid)schoolBalanceCircle(cx-plotRadius*yaw.left,plotY+plotRadius*yaw.forward,4,yawColor);
    }

    // Symmetric nose, sides and tail, all centered on the same line as the axles.
    glDisable(GL_TEXTURE_2D);glColor4f(.55f,.64f,.75f,.85f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(cx-10,112);glVertex2f(cx+10,112);
    glVertex2f(cx+16,103);glVertex2f(cx+16,37);
    glVertex2f(cx+11,29);glVertex2f(cx-11,29);
    glVertex2f(cx-16,37);glVertex2f(cx-16,103);
    glEnd();

    const int order[]={1,0,3,2};
    const char* names[]={"FL","FR","RL","RR"};
    for(int row=0;row<4;++row){
        const int i=order[row];
        const auto& wheel=car->priv.wheel[i];
        const float y=87-18*row;
        const float wheelX=cx+((i%2)?-20:20),wheelY=i<2?frontY:rearY;
        const double heading=wheel.relPos.az;
        const auto motion=SchoolWheelMotion(wheel.contactVelocityX,wheel.contactVelocityY,0,0,0,heading);
        const bool loaded=wheel.contactValid&&std::isfinite(wheel.Fz)&&wheel.Fz>20;
        const bool haveTemp=std::isfinite(wheel.temp_mid)&&wheel.temp_mid>100;
        float tempColor[]={.57f,.61f,.68f,1};
        if(haveTemp&&std::isfinite(wheel.temp_opt)&&wheel.temp_opt>100){
            const double delta=(wheel.temp_mid-wheel.temp_opt)/20;
            const double cold=std::fmin(1.0,std::fmax(0.0,-delta));
            const double hot=std::fmin(1.0,std::fmax(0.0,delta));
            tempColor[0]=static_cast<float>(.18+.82*hot);
            tempColor[1]=static_cast<float>(.95-.48*std::fmax(cold,hot));
            tempColor[2]=static_cast<float>(.24+.76*cold);
        }
        GfuiDrawString(names[row],white,GFUI_FONT_SMALL_C,8,y);
        if(haveTemp)snprintf(text,sizeof(text),"%.0f\xB0""C",wheel.temp_mid-273.15);
        else snprintf(text,sizeof(text),"--");
        GfuiDrawString(text,tempColor,GFUI_FONT_SMALL_C,35,y);
        if(loaded&&motion.valid)snprintf(text,sizeof(text),"%+.0f\xB0",motion.slip*180/3.141592653589793);
        else snprintf(text,sizeof(text),"--");
        GfuiDrawString(text,white,GFUI_FONT_SMALL_C,75,y);
        const double tread=wheel.spinVel*car->_wheelRadius(i)*3.6;
        const double road=(wheel.contactVelocityX*std::cos(heading)+wheel.contactVelocityY*std::sin(heading))*3.6;
        if(std::isfinite(tread))snprintf(text,sizeof(text),"%.0f",schoolDisplaySpeed(tread));
        else snprintf(text,sizeof(text),"--");
        GfuiDrawString(text,white,GFUI_FONT_SMALL_C,105,y);
        if(loaded&&std::isfinite(road))snprintf(text,sizeof(text),"%.0f",schoolDisplaySpeed(road));
        else snprintf(text,sizeof(text),"--");
        GfuiDrawString(text,white,GFUI_FONT_SMALL_C,166,y);

        glMatrixMode(GL_MODELVIEW);glPushMatrix();glTranslatef(wheelX,wheelY,0);
        glRotatef(static_cast<float>(heading*180/3.141592653589793),0,0,1);
        glDisable(GL_TEXTURE_2D);glColor4fv(tempColor);
        glBegin(GL_QUADS);
        glVertex2f(-3,-7);glVertex2f(3,-7);glVertex2f(3,7);glVertex2f(-3,7);
        glEnd();glPopMatrix();
        schoolMotionArrow(wheelX,wheelY,heading,12,white);
        if(loaded&&motion.valid)schoolMotionArrow(wheelX,wheelY,motion.heading,16,cyan);
    }

    const double front=.5*(car->priv.wheel[0].relPos.x+car->priv.wheel[1].relPos.x);
    const double rear=.5*(car->priv.wheel[2].relPos.x+car->priv.wheel[3].relPos.x);
    const float cy=std::abs(front-rear)>.01?static_cast<float>(rearY+(frontY-rearY)*(car->_statGC_x-rear)/(front-rear)):68;
    const auto center=SchoolWheelMotion(car->_speed_x,car->_speed_y,0,0,0,0);
    schoolBalanceCircle(cx,cy,3,gold);
    if(center.valid)schoolMotionArrow(cx,cy,center.heading,17,gold);

    glMatrixMode(GL_MODELVIEW);glPopMatrix();glPopAttrib();
}
