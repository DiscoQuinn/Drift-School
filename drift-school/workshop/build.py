"""Generate embedded UI and native whitelist from schema.json. Run from this directory."""
import json,pathlib
root=pathlib.Path(__file__).resolve().parent
fields=json.loads((root/'schema.json').read_text())
rows=',\n'.join('{'+','.join([json.dumps(f['path']),json.dumps(f['key']),json.dumps(f['unit']),str(f['min']),str(f['max']),str(f['value'])])+'}' for f in fields)
header='''#pragma once
#include <tgf.h>
#include <cmath>
#include <cstring>
#include <string>
#include <vector>
struct SchoolWorkshopField {const char* path;const char* key;const char* unit;double low,high,fallback;};
static const SchoolWorkshopField schoolWorkshopFields[]={
'''+rows+'''};
inline void schoolApplyWorkshop(tCarElt* car){
 if(car->_driverType!=RM_DRV_HUMAN || strcmp(car->_carName,"sc-kanagawa-z35gts"))return;
 void* p=GfParmReadFileLocal("workshop-active.xml",GFPARM_RMODE_REREAD,false);
 if(!p)return;
 std::vector<std::pair<const SchoolWorkshopField*,double>> pending;
 bool valid=true;
 if(GfParmListSeekFirst(p,"Values")==0)do{
  const std::string row=std::string("Values/")+GfParmListGetCurEltName(p,"Values");
  const char* path=GfParmGetStr(p,row.c_str(),"path","");
  const char* key=GfParmGetStr(p,row.c_str(),"key","");
  const char* unit=GfParmGetStr(p,row.c_str(),"unit","");
  const double v=GfParmGetNum(p,row.c_str(),"value",nullptr,NAN);
  const SchoolWorkshopField* match=nullptr;
  for(const auto& f:schoolWorkshopFields)if(!strcmp(path,f.path)&&!strcmp(key,f.key)&&!strcmp(unit,f.unit)&&std::isfinite(v)&&v>=f.low&&v<=f.high){match=&f;break;}
  if(!match){valid=false;break;}
  for(const auto& entry:pending)if(entry.first==match)valid=false;
  pending.push_back({match,v});
 }while(GfParmListSeekNext(p,"Values")==0);
 if(valid){
  for(const auto& entry:pending){const auto& f=*entry.first;const double v=entry.second;
   GfParmSetNum(car->_carHandle,f.path,f.key,f.unit[0]?f.unit:nullptr,v,v,v);
  }
  GfParmSetStr(car->_carHandle,"Drift School Workshop","preset","workshop-active.xml");
  GfLogInfo("Workshop: applied %u validated native fields\\n",unsigned(pending.size()));
 }else GfLogWarning("Workshop: rejected invalid preset; no fields applied\\n");
 GfParmReleaseHandle(p);
}
'''
(root/'school_workshop.h').write_text(header)
html=(root/'ui.html').read_text().replace('__SCHEMA__',json.dumps(fields))
# MSVC C2026 limits individual string literals. Keep each UTF-8 chunk below
# that limit and append separately (not adjacent-literal concatenation).
assert ')WORKSHOP"' not in html
chunks=[html[i:i+4000] for i in range(0,len(html),4000)]
assert all(len(c.encode('utf-8')) < 16000 for c in chunks)
embedded='std::string html;\n'+''.join(' html += R"WORKSHOP('+c+')WORKSHOP";\n' for c in chunks)
cpp='''#pragma once
#include <fstream>
#include <sstream>
#include <iomanip>
#include <locale>
#include <SDL.h>
#include <school_workshop.h>
inline std::string schoolWorkshopURL(std::string path){
 std::string out="file:///";const char* hex="0123456789ABCDEF";
 for(unsigned char c:path){if(c=='\\\\')c='/';if(c==' '||c=='#'||c=='%'||c=='?'||c>=128){out+='%';out+=hex[c>>4];out+=hex[c&15];}else out+=char(c);}return out;
}
static void schoolOpenWorkshop(void*){
 void* p=GfParmReadFile((std::string(GfDataDir())+"cars/models/sc-kanagawa-z35gts/sc-kanagawa-z35gts.xml").c_str(),GFPARM_RMODE_STD);
 if(!p){GfLogWarning("Workshop: installed car could not be read\\n");return;}
 std::ostringstream values;values.imbue(std::locale::classic());values<<std::setprecision(9)<<'[';
 unsigned n=0;for(const auto& f:schoolWorkshopFields){if(n++)values<<',';
 const double v=GfParmGetNum(p,f.path,f.key,f.unit[0]?f.unit:nullptr,f.fallback);
 values<<(std::isfinite(v)?v:f.fallback);}
 values<<']';GfParmReleaseHandle(p);
 '''+embedded+'''
 const auto pos=html.find("__VALUES__");html.replace(pos,10,values.str());
 const std::string path=std::string(GfLocalDir())+"car-workshop.html";
 std::ofstream out(path.c_str(),std::ios::binary);out<<html;out.close();
 if(!out){GfLogWarning("Workshop: could not write page\\n");return;}
 SDL_OpenURL(schoolWorkshopURL(path).c_str());
}
static void schoolOpenWorkshopFolder(void*){SDL_OpenURL(schoolWorkshopURL(GfLocalDir()).c_str());}
'''
(root/'school_workshop_ui.h').write_text(cpp)
print('Generated',len(fields),'native fields')
