#include "../../overrides/src/libs/tgf/school_trace.h"
#include <cassert>
#include <thread>
int main(){
 SchoolTraceQueue q;double ref[3],t;char row[100];assert(q.due(0,1,ref)==0);
 q.configure(true,0,800,200,50);auto ticket=q.due(0,1,ref);assert(ticket&&ref[0]==800&&ref[2]==50);
 q.push(ticket,0,1,"1,data");assert(q.due(0,1.005,ref)==0);assert(q.due(0,1.01,ref));
 assert(q.marker(1.001)==1);q.configure(false,-1,0,0,0);
 assert(q.pop(&t,row,100)&&t==1&&std::string(row)=="1,data");assert(q.pop(&t,row,100)&&std::string(row).find("# event marker=1")==0);
 q.configure(true,0,0,0,25);q.push(ticket,0,2,"stale");assert(!q.pop(&t,row,100));
 ticket=q.due(0,2,ref);for(int i=0;i<2050;++i)q.push(ticket,0,2+i*.01,"row");assert(q.dropped()==2);
 int count=0;while(q.pop(&t,row,100))++count;assert(count==2048);
 q.configure(true,0,0,0,25);ticket=q.due(0,0,ref);
 std::thread producer([&]{for(int i=0;i<1000;++i)q.push(ticket,0,i*.01,"thread row");});
 producer.join();count=0;while(q.pop(&t,row,100))++count;assert(count==1000);
}
