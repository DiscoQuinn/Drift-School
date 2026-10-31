#pragma once
#include <string>
#include <map>
#include <vector>
#include <cstdarg>
#include <cstdlib>
#define RM_DRV_HUMAN 1
#define GFPARM_RMODE_REREAD 2
#define GFPARM_RMODE_STD 1
struct tCarElt{int _driverType;const char* _carName;void* _carHandle;};
struct Row{std::string path,key,unit;double value;};
static std::vector<Row> rows;static unsigned cursor=0,applied=0;static bool available=true;
inline void* GfParmReadFileLocal(const char*,int,bool=true){return available?&rows:nullptr;}
inline void* GfParmReadFile(const char*,int){return &rows;}
inline int GfParmListSeekFirst(void*,const char*){cursor=0;return rows.empty()?-1:0;}
inline int GfParmListSeekNext(void*,const char*){return ++cursor<rows.size()?0:-1;}
inline const char* GfParmListGetCurEltName(void*,const char*){return "row";}
inline const char* GfParmGetStr(void*,const char*,const char* k,const char*){return std::string(k)=="path"?rows[cursor].path.c_str():std::string(k)=="key"?rows[cursor].key.c_str():rows[cursor].unit.c_str();}
inline float GfParmGetNum(void*,const char*,const char*,const char*,float){return rows[cursor].value;}
inline int GfParmSetNum(void*,const char*,const char*,const char*,float,float,float){++applied;return 0;}
inline int GfParmSetStr(void*,const char*,const char*,const char*){return 0;}
inline void GfParmReleaseHandle(void*){}
inline void GfLogInfo(const char*,...){}
inline void GfLogWarning(const char*,...){}
inline const char* GfDataDir(){return "C:/test folder/";}
inline const char* GfLocalDir(){return "C:/test folder/";}
