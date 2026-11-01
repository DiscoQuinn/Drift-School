#include "school_workshop.h"
#include "native_launcher.h"
#include <cassert>
int main(){tCarElt car{1,"sc-kanagawa-z35gts",nullptr};
rows={{"Car","mass","kg",1400}};schoolApplyWorkshop(&car);assert(applied==1);
applied=0;rows.push_back({"Car","mass","kg",5000});schoolApplyWorkshop(&car);assert(applied==0);
rows={{"Car","mass","kg",1400},{"Car","mass","kg",1500}};schoolApplyWorkshop(&car);assert(applied==0);
rows={{"Car","mass","lb",1400}};schoolApplyWorkshop(&car);assert(applied==0);
rows={{"Unknown","mass","kg",1400}};schoolApplyWorkshop(&car);assert(applied==0);
rows={{"Car","mass","kg",NAN}};schoolApplyWorkshop(&car);assert(applied==0);
rows={{"Car","mass","kg",1400}};car._carName="other";schoolApplyWorkshop(&car);assert(applied==0);
car._carName="sc-kanagawa-z35gts";car._driverType=0;schoolApplyWorkshop(&car);assert(applied==0);

#ifdef _WIN32
assert(schoolWorkshopArg(L"C:\\path with spaces\\")==L"\"C:\\path with spaces\\\\\"");
assert(schoolWorkshopWide("plain")==L"plain");
#endif
}
