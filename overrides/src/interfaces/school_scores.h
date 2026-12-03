#pragma once
#include <algorithm>
#include <string>
#include <tgf.h>

namespace schoolScores {
struct Progress { int streak = 0; bool silver = false, gold = false; };

inline Progress read(void* file, const std::string& key)
{
    if (!file) return {};
    return {int(GfParmGetNum(file,key.c_str(),"streak",nullptr,0)),
            GfParmGetNum(file,key.c_str(),"silver",nullptr,0) > 0,
            GfParmGetNum(file,key.c_str(),"gold",nullptr,0) > 0};
}

inline Progress record(const std::string& key, int score)
{
    void* file = GfParmReadFileLocal("config/school-scores.xml",GFPARM_RMODE_CREAT);
    if (!file) return {};
    auto progress = read(file,key);
    const auto previous = progress;
    progress.streak = score >= 8 ? std::min(5,progress.streak+1) : 0;
    progress.silver = progress.silver || score >= 8;
    progress.gold = progress.gold || progress.streak == 5;
    GfParmSetNum(file,key.c_str(),"streak",nullptr,progress.streak);
    GfParmSetNum(file,key.c_str(),"silver",nullptr,progress.silver);
    GfParmSetNum(file,key.c_str(),"gold",nullptr,progress.gold);
    const bool saved = GfParmWriteFileLocal("config/school-scores.xml",file,"Drift School Scores") == 0;
    GfParmReleaseHandle(file);
    return saved ? progress : previous;
}

inline std::string verdict(int score, const std::string& key)
{
    const auto progress = key.empty() ? Progress{} : record(key,score);
    std::string label = std::to_string(score)+"/10";
    if (score < 8) return label+" - Needs improvement"+(progress.silver ? " (passed previously)" : "");
    if (progress.gold) return label+" - GOLD - Badge earned";
    return label+" - SILVER"+(key.empty() ? "" : " - streak "+std::to_string(progress.streak)+"/5");
}
}
