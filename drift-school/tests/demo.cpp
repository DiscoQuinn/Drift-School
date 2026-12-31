#include <cmath>
#define hypot _hypot
#include "../../overrides/src/interfaces/school_demo.h"
#undef hypot
#include <cassert>
using namespace schoolDemo;
int main(){
    for(int id=Intro;id<Stations;++id){
        Parking grid;
        assert(grid.poll(id,24,-1)==-1 && grid.selected==-1);
        assert(grid.count()==((id==Donut||id==Eight)?6:5));
        grid.poll(id,0,-1);
        assert(grid.poll(id,16,-1)==-1);
        for(int i=0;i<grid.count();++i){
            grid.poll(id,32,-1);
            assert(grid.selected==i);
            assert(grid.poll(id,16,-1)==i);
            assert(grid.poll(id,16,-1)==-1);
            int hover=grid.hit(Parking::left(i)+10,Parking::bottom(i)+10);
            grid.poll(id,64,hover);
            assert(grid.poll(id,0,hover)==i);
        }
        grid.poll(id,64,0);
        assert(grid.poll(-1,0,0)==-1 && grid.selected==-1);
        grid.poll(id,0,-1);grid.poll(id,8,-1);
        assert(grid.selected==1);
        grid.poll(id,2,-1);assert(grid.selected==3);
        grid.poll(id,0,-1);grid.poll(id,2,-1);
        assert(grid.selected==grid.count()-1);
    }
    for(int preset=0;preset<3;++preset){
        double full=school::zeeLock(preset),other=full-school::zeeGap(preset);
        double limit=schoolHud::liveLock(full);
        assert(schoolHud::position(-.002,.002,limit)==0);
        assert(std::abs(schoolHud::position(other,full,limit)-1)<1e-6);
        assert(std::abs(schoolHud::position(-full,-other,limit)+1)<1e-6);
        schoolHud::LockVotes votes;
        votes.sample(0,0,0);
        assert(votes.limit()==0);
        votes.sample(-1,-full,-other);
        assert(votes.limit()==limit);
    }
    RideClock ride;
    ride.restart(100);
    ride.change(1100,-1);ride.advance(2100);
    assert(ride.elapsed==1.5);
    ride.change(2100,0);ride.advance(5100);assert(ride.elapsed==1.5);
    ride.change(5100,-1);ride.change(5100,0);ride.advance(6100);
    assert(ride.elapsed==1.75);
    ride.restart(6200);assert(!ride.paused && ride.rate()==.25 && ride.elapsed==0);
    IntroPass intro;
    for(int i=0;i<10;i++)intro.sample(.1*i,895,94,10,0);
    assert(intro.visited==1 && intro.best==0);
    for(int i=10;i<20;i++)intro.sample(.1*i,895,94,10,3);
    assert(intro.best>.8);
    Navigation nav;
    for(int mask=0;mask<16;mask++){
        nav.begin(mask&1,(mask&3)==3,mask&4,mask&8);
        assert(nav.shown[nav.selected]);
        if((mask&3)==3)assert(nav.selected==4);
        bool reached[8]={};
        reached[nav.selected]=true;
        for(int i=0;i<8;i++)for(int j=0;j<8;j++)if(reached[j]){
            for(int step=-1;step<=1;step++){
                nav.selected=j;nav.move(step);reached[nav.selected]=true;
            }
        }
        // Every visible button is reachable, even with an empty row.
        for(int j=0;j<8;j++)if(nav.shown[j]){
            assert(reached[j]);nav.selected=j;
            nav.move(1);assert(nav.shown[nav.selected]);
            nav.move(-1);assert(nav.selected==j);
            nav.move(0);assert(nav.shown[nav.selected]);
        }
    }
    Clip c;
    for(int i=0;i<Stations;i++){
        assert(bay(sites[i].x,sites[i].y)==i);
        c.guide(i);
        assert(!c.recorded && c.length()>5);
        int visited=0;
        for(double t=0;t<c.length();t+=.01){
            Frame f=c.at(t),g=c.at(t+.01);
            assert(std::hypot(f.x-g.x,f.y-g.y)<.3);
            assert(std::cos(f.yaw-g.yaw)>.98);
            assert(bay(f.x,f.y)<0);
            int p=phase(f.x,f.y);
            if(p>=0)visited|=1<<p;
        }
        assert(visited==(i==Intro?15:0));
    }
    assert(bay(854,107)<0 && bay(904,117)<0 && bay(880.5,99.25)==Intro);
    assert(bay(877.75,94.25)==Intro && bay(883.25,104.25)==Intro);
    assert(bay(880.5,108.25)<0 && phase(880.5,108.25)<0);
    assert(bay(880.5,104.25)==Intro);
    assert(bay(883.5,99.25)<0 && bay(880.5,104.5)<0);
    assert(phase(895,94)==0);
    c.guide(Intro);
    double a=0,b=0;
    assert(!c.segment(0,a,b));
    c.recorded=true; // synthetic fixture only
    for(int i=0;i<4;i++){
        assert(c.segment(i,a,b) && b>a && b<=c.length());
        assert(phase(c.at((a+b)*.5).x,c.at((a+b)*.5).y)==i);
    }
    c.guide(Donut);c.recorded=true;
    assert(!c.segment(0,a,b));
    std::istringstream rows("0 675 180 3 0 0 0 0 0 900\n1 676 180 -3 1 0 0 0 1 1900\n2 677 180 -2 1 0 0 0 0 2000");
    assert(c.read(rows) && c.recorded);
    assert(std::abs(c.at(.5).yaw-pi)<.001 && c.at(.5).gas==.5);
    std::istringstream bad("0 675 180 3 0 0 0 0 0 900\n-1");
    assert(!c.read(bad));

    // A steering assist can make applied steering differ from driver intent.
    std::ostringstream trace;
    trace<<"# V46 school-skidpad; layout=fork-1; test"<<std::endl
         <<"sim_s,x_m,y_m,body_heading_rad,fr_steer_rad,rl_load_N"<<std::endl;
    for(int n=0;n<3;++n){
        double v[71]={};
        v[0]=n;v[1]=895;v[2]=94;v[8]=n-1;v[15]=.25;v[19]=n==1;
        for(int k=0;k<71;k++)trace<<(k?",":"")<<v[k];
        trace<<std::endl;
    }
    std::istringstream recorded(trace.str());
    assert(c.recording(recorded));
    assert(c.at(.5).steer==.25 && c.at(.5).appliedSteer==-.5);
    assert(c.at(1).hand==1 && c.at(2).hand==0);
}
