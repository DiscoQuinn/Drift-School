#pragma once
// In-memory file substitute used only by the isolated score test.
#include <map>
#include <string>
constexpr int GFPARM_RMODE_CREAT = 1;
static std::map<std::string,int> values;
static bool writable=true;
inline void* GfParmReadFileLocal(const char*,int){ return &values; }
inline double GfParmGetNum(void*,const char* section,const char* key,const char*,double fallback){
    auto found = values.find(std::string(section)+"/"+key);
    return found==values.end() ? fallback : found->second;
}
inline void GfParmSetNum(void*,const char* section,const char* key,const char*,int value){
    values[std::string(section)+"/"+key]=value;
}
inline int GfParmWriteFileLocal(const char*,void*,const char*){ return writable ? 0 : -1; }
inline void GfParmReleaseHandle(void*){}
