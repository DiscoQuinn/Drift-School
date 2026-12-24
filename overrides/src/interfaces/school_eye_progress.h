#pragma once
#include <tgf.h>

namespace schoolEye {
inline int completed(void* file) {
    int n=file?int(GfParmGetNum(file,"eye-lead","levels",nullptr,0)):0;
    return n>=0 && n<=3?n:0;
}
inline int progress() {
    auto file=GfParmReadFileLocal("config/school-scores.xml",GFPARM_RMODE_STD);
    int n=completed(file);
    if(file) GfParmReleaseHandle(file);
    return n;
}
inline bool save(int level) {
    auto file=GfParmReadFileLocal("config/school-scores.xml",GFPARM_RMODE_CREAT);
    if(!file) return false;
    if(completed(file)<level) GfParmSetNum(file,"eye-lead","levels",nullptr,level);
    bool ok=GfParmWriteFileLocal("config/school-scores.xml",file,"Drift School Scores")==0;
    GfParmReleaseHandle(file);
    return ok;
}
}
