#pragma once
#include <mutex>
#include <deque>
#include <string>
#include <cmath>
#include <cstring>
class SchoolTraceQueue {
    std::mutex mutex;
    struct Frame {double time;std::string text;};
    std::deque<Frame> frames;
    bool active=false;int car=-1;unsigned epoch=0,marks=0,lost=0;
    double last=-1e30,refs[3]={800,200,50};
public:
    void configure(bool enabled,int index,double x,double y,double radius){
        std::lock_guard<std::mutex> lock(mutex);active=enabled;car=index;++epoch;
        if(enabled){frames.clear();marks=lost=0;last=-1e30;refs[0]=x;refs[1]=y;refs[2]=radius;}
    }
    unsigned due(int index,double time,double* reference){
        std::lock_guard<std::mutex> lock(mutex);
        if(!active||index!=car||!std::isfinite(time)||(time>=last&&time-last<.009999))return 0;
        for(int i=0;i<3;++i)reference[i]=refs[i];return epoch;
    }
    void push(unsigned ticket,int index,double time,const char* text){
        std::lock_guard<std::mutex> lock(mutex);
        if(!active||ticket!=epoch||index!=car)return;
        if(frames.size()>=2048){frames.pop_front();++lost;}
        frames.push_back({time,text});last=time;
    }
    bool pop(double* time,char* text,unsigned capacity){
        std::lock_guard<std::mutex> lock(mutex);
        if(frames.empty()||frames.front().text.size()+1>capacity)return false;
        *time=frames.front().time;std::memcpy(text,frames.front().text.c_str(),frames.front().text.size()+1);frames.pop_front();return true;
    }
    unsigned marker(double time){
        std::lock_guard<std::mutex> lock(mutex);if(!active)return 0;
        ++marks;if(frames.size()>=2048){frames.pop_front();++lost;}
        frames.push_back({time,"# event marker="+std::to_string(marks)+" sim_s="+std::to_string(time)});return marks;
    }
    unsigned dropped(){std::lock_guard<std::mutex> lock(mutex);return lost;}
};
