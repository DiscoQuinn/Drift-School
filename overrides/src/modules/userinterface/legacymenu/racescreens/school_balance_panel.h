#pragma once
#include "school_balance.h"

static void schoolBalanceCircle(float x,float y,float radius,float* color,bool filled=false) {
    glDisable(GL_TEXTURE_2D);glColor4fv(color);
    glBegin(filled?GL_TRIANGLE_FAN:GL_LINE_LOOP);
    if(filled)glVertex2f(x,y);
    const int count=48;
    for(int i=0;i<=(filled?count:count-1);++i){
        double a=i*6.283185307179586/count;
        glVertex2f(x+radius*std::cos(a),y+radius*std::sin(a));
    }
    glEnd();
}
static void schoolDrawBalancePanel(const tCarElt* car) {
    if(!car)return;
    float white[]={.94f,.95f,1,1},muted[]={.62f,.68f,.75f,1};
    float grid[]={.24f,.29f,.35f,1},orange[]={1,.65f,.15f,1},cyan[]={.1f,.85f,1,1};
    const auto b=SchoolBalanceMeasure(car->_speed_x,car->_speed_y,car->_yaw_rate,car->_accel_x,car->_accel_y);
    const double yawRange=GfSchoolSetting(6);
    const auto g=SchoolBalancePlot(b.gForward,b.gLeft,2);
    const auto yaw=SchoolBalancePlot(b.yawForward,b.yawLeft,yawRange);
    const float cx=510,cy=155,radius=86;
    const float gx=cx-radius*g.left,gy=cy+radius*g.forward;
    const float yx=cx-radius*yaw.left,yy=cy+radius*yaw.forward;
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_LINE_BIT|GL_COLOR_BUFFER_BIT|GL_TRANSFORM_BIT);
    glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();
    glTranslatef(638*.2f,8*.2f,0);glScalef(.8f,.8f,1);
    glDisable(GL_DEPTH_TEST);glDisable(GL_LIGHTING);glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(.025f,.035f,.055f,.98f);
    glBegin(GL_QUADS);glVertex2f(382,8);glVertex2f(638,8);glVertex2f(638,309);glVertex2f(382,309);glEnd();
    GfuiDrawString("G-BALL + YAW POINT",white,GFUI_FONT_SMALL_C,392,294);
    GfuiDrawString("Orange: felt G / Cyan: yaw",white,GFUI_FONT_SMALL_C,392,279);
    char text[120];
    snprintf(text,sizeof(text),"2 scales: G2g / Y%.0fm  * off-scale",yawRange);
    GfuiDrawString(text,muted,GFUI_FONT_SMALL_C,392,264);
    glLineWidth(1);
    for(int i=1;i<=4;++i)schoolBalanceCircle(cx,cy,radius*i/4,grid);
    glDisable(GL_TEXTURE_2D);glColor4fv(grid);
    glBegin(GL_LINES);
    glVertex2f(cx-radius,cy);glVertex2f(cx+radius,cy);
    glVertex2f(cx,cy-radius);glVertex2f(cx,cy+radius);
    glEnd();
    GfuiDrawString("FWD",muted,GFUI_FONT_SMALL_C,499,246);
    GfuiDrawString("L",muted,GFUI_FONT_SMALL_C,407,151);
    GfuiDrawString("R",muted,GFUI_FONT_SMALL_C,608,151);
    // Connector is only a visual comparison across two explicitly different
    // scales. It is NOT a distance, force, moment arm or load-transfer vector.
    if(b.gValid&&b.yawValid){
        glDisable(GL_TEXTURE_2D);glColor4f(.9f,.93f,1,.6f);glLineWidth(1);
        glBegin(GL_LINES);glVertex2f(gx,gy);glVertex2f(yx,yy);glEnd();
    }
    glLineWidth(2);
    if(b.gValid)schoolBalanceCircle(gx,gy,5,orange,!g.clipped);
    if(b.yawValid){schoolBalanceCircle(yx,yy,7,cyan);if(!yaw.clipped)schoolBalanceCircle(yx,yy,2,cyan,true);}
    if(b.gValid)snprintf(text,sizeof(text),"G F%+.2f L%+.2f g%s",b.gForward,b.gLeft,g.clipped?" *":"");
    else snprintf(text,sizeof(text),"G: acceleration unavailable");
    GfuiDrawString(text,orange,GFUI_FONT_SMALL_C,392,47);
    if(b.yawValid)snprintf(text,sizeof(text),"Yaw F%+.1f L%+.1f m%s",b.yawForward,b.yawLeft,yaw.clipped?" *":"");
    else snprintf(text,sizeof(text),"Yaw -- (low rate / invalid)");
    GfuiDrawString(text,cyan,GFUI_FONT_SMALL_C,392,32);
    const double toDeg=57.29577951308232;
    snprintf(text,sizeof(text),"r %+.1f deg/s  a %+.0f deg/s2",car->_yaw_rate*toDeg,car->_DynGC.acc.az*toDeg);
    GfuiDrawString(text,muted,GFUI_FONT_SMALL_C,392,17);
    glMatrixMode(GL_MODELVIEW);glPopMatrix();glPopAttrib();
}
