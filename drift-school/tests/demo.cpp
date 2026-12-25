#include <cmath>
#define hypot _hypot
#include "../../overrides/src/interfaces/school_demo.h"
#undef hypot
#include <cassert>
using namespace schoolDemo;
int main(){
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
    std::istringstream rows("0 675 180 3 0 0 0 0 0 900\n1 676 180 -3 1 0 0 0 1 1900\n2 677 180 -2 1 0 0 0 0 2000");
    assert(c.read(rows) && c.recorded);
    assert(std::abs(c.at(.5).yaw-pi)<.001 && c.at(.5).gas==.5);
    std::istringstream bad("0 675 180 3 0 0 0 0 0 900\n-1");
    assert(!c.read(bad));
}