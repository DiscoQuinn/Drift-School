#pragma once
// Read the installed ZEE's AC3D triangle strips once. The ghost has no
// physics object. Every vertex uses the same camera as the student's car.
namespace schoolDemo {
struct GhostMesh {
    struct Point { double x,y,z; };
    struct Face { int a,b,c; };
    std::vector<Point> body;
    std::vector<Face> faces;
    bool load(){
        if(!body.empty())return true;
        std::ifstream src((std::string(GfDataDir())+"cars/models/sc-kanagawa-z35gts/sc-kanagawa-z35gts.acc").c_str());
        std::string line; int base=0,n=0;
        while(std::getline(src,line)){
            std::istringstream row(line);std::string token;row>>token;
            if(token=="numvert"){
                base=int(body.size());
                if(!(row>>n)||n<0||n>7800-base)return false;
                for(int i=0;i<n;i++){
                    Point p;
                    if(!std::getline(src,line))return false;
                    std::istringstream v(line);v.imbue(std::locale::classic());
                    if(!(v>>p.x>>p.z>>p.y))return false;
                    p.y=-p.y;body.push_back(p);
                }
            }else if(token=="refs"){
                int count,a=0,b=0;
                if(!(row>>count)||count<0||count>50000)return false;
                for(int i=0;i<count;i++){
                    if(!std::getline(src,line))return false;
                    std::istringstream v(line);int c;
                    if(!(v>>c)||c<0||c>=n)return false;
                    c+=base+1;
                    if(i>=2 && a!=b && b!=c && a!=c)faces.push_back({a,b,c});
                    a=b;b=c;
                }
            }
        }
        return !faces.empty();
    }
};
static GhostMesh mesh;
static constexpr int rim=7801,segments=24;
// Reserve ten points after the tire mesh for ground and top of each beacon.
static constexpr int beacon=rim+4*segments*2;
static_assert(beacon+2*Stations<=8192,"school projection capacity");
static void projectGhost(const Frame& f){
    auto p=GfSchoolEyePoint();
    p[0].active=true;
    auto mark=[&](int i,double x,double y,double z){
        auto axis=[&](int j){return f.pose[3][j]+x*f.pose[0][j]+y*f.pose[1][j]+z*f.pose[2][j];};
        p[i]={axis(0),axis(1),axis(2),0,0,true,false};
    };
    int index=1;
    for(auto v:mesh.body)mark(index++,v.x,v.y,v.z);
    for(int i=0;i<4;i++){
        const auto& w=f.wheel[i];double c=std::cos(w.angle),s=std::sin(w.angle);
        for(int j=0;j<segments;j++){
            double t=w.rotation+2*pi*j/segments;
            double x=.33*std::cos(t),z=-.33*std::sin(t);
            for(int side=0;side<2;side++){
                double y=(side?-.112:.112)*(i%2?1:-1);
                double lateral=y*std::cos(w.camber)-z*std::sin(w.camber);
                mark(rim+i*segments*2+j*2+side,w.x+c*x-s*lateral,w.y+s*x+c*lateral,
                    w.z+z*std::cos(w.camber)+y*std::sin(w.camber));
            }
        }
    }
}
static void ghost(){
    auto p=GfSchoolEyePoint();
    glPushAttrib(GL_DEPTH_BUFFER_BIT|GL_ENABLE_BIT|GL_CURRENT_BIT|GL_LINE_BIT);
    glDisable(GL_TEXTURE_2D);
    // HUD is drawn last. One depth per pixel prevents overlapping triangles
    // from accumulating opacity. Give wheel cues priority over bodywork.
    glEnable(GL_DEPTH_TEST);glDepthMask(GL_TRUE);glClearDepth(1);glClear(GL_DEPTH_BUFFER_BIT);glDepthFunc(GL_LESS);
    auto vertex=[&](int i){glVertex2f(float(640*p[i].u),float(480*p[i].v));};
    auto triangle=[&](int a,int b,int c){
        if(p[a].visible&&p[b].visible&&p[c].visible){vertex(a);vertex(b);vertex(c);}
    };
    glBegin(GL_TRIANGLES);
    // Continuous bands across the front tread remain readable at any RPM.
    // Interpolate between projected shoulders without extra renderer slots.
    for(int i=0;i<2;i++){
        int a=rim+i*segments*2;
        auto at=[&](int k,float u){
            glVertex2f(float(640*(p[k].u*(1-u)+p[k+1].u*u)),
                       float(480*(p[k].v*(1-u)+p[k+1].v*u)));
        };
        for(int j=0;j<segments;j++){
            int b=a+j*2,c=a+((j+1)%segments)*2;
            if(!p[b].visible||!p[b+1].visible||!p[c].visible||!p[c+1].visible)continue;
            auto band=[&](float l,float h){
                at(b,l);at(c,l);at(b,h);at(b,h);at(c,l);at(c,h);
            };
            glColor4f(1,.83f,.08f,.46f);band(.32f,.68f);
            glColor4f(1,1,1,.36f);band(.03f,.10f);band(.90f,.97f);
        }
    }
    // Three spokes rotate with the recorded sidewall. Only draw the face
    // with greater projected area, avoiding a second set through the tire.
    glColor4f(1,.83f,.13f,.34f);
    for(int i=0;i<4;i++){
        int a=rim+i*segments*2;
        auto area=[&](int k){
            return std::abs((p[k+12].u-p[k].u)*(p[k+24].v-p[k].v)-
                            (p[k+12].v-p[k].v)*(p[k+24].u-p[k].u));
        };
        if(area(a+1)>area(a))++a;
        if(!p[a].visible||!p[a+segments].visible)continue;
        for(int j=0;j<segments;j+=8){
            int b=a+2*j,c=a+2*(j+1);
            if(!p[b].visible||!p[c].visible)continue;
            glVertex2f(float(320*(p[a].u+p[a+segments].u)),float(240*(p[a].v+p[a+segments].v)));
            vertex(b);vertex(c);
        }
    }
    glColor4f(.1f,.16f,.21f,.25f);
    for(int i=0;i<4;i++){
        int a=rim+i*segments*2;
        for(int j=0;j<segments;j++){
            int b=a+j*2,c=a+(j+1)%segments*2;
            triangle(a,b,c);triangle(b,b+1,c);triangle(c,b+1,c+1);
        }
    }
    glColor4f(.05f,.93f,1,.10f);
    for(auto v:mesh.faces)triangle(v.a,v.b,v.c);
    glEnd();glPopAttrib();
}
}
