#include <cassert>
#include <limits>
#include "../../src/modules/userinterface/legacymenu/school_speed.h"
int main(){
 assert(SchoolHelpVisible(0,0,0));
 assert(SchoolHelpVisible(4.99/3.6,0,0));
 assert(!SchoolHelpVisible(5.0/3.6,0,0));
 assert(!SchoolHelpVisible(-5.0/3.6,0,0));
 assert(!SchoolHelpVisible(0,5.0/3.6,0));
 assert(!SchoolHelpVisible(1,1,0));
 assert(!SchoolHelpVisible(std::numeric_limits<double>::quiet_NaN(),0,0));
}
