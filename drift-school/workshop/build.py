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
(root/'school_workshop_ui.h').write_text((root/'native_launcher.h').read_text())
print('Generated',len(fields),'native fields and executable launcher')
