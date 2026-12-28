#pragma once
#include "clock_policy.h"
namespace perf {unsigned hud_frame_us();}
extern bool vector_copy;
bool lab_vfpu=false;
int lab_margin=0;
unsigned lab_tail=0;
namespace powerlab {
const char* const names[]={"333 MHz","Ahorro auto","266 MHz","222 MHz","166 MHz","133 MHz"
#if defined(CUPHEAD_LIVE) || defined(CUPHEAD_PSP_DEV)
    ,"100 MHz","80 MHz","66 MHz","60 MHz","50 MHz","40 MHz","30 MHz","25 MHz","20 MHz"
#endif
};
static_assert(sizeof(names)/sizeof(*names)==profileCount);
int profile=0,speed=3,scene=-1;
bool fault=false,pending=false;
int selected=0;
struct Change {unsigned time;int mode,target,result,cpu,bus,stage;};
Change events[96];
unsigned changes=0;
void record(int target,int result,int stage){
    events[changes++%96]={perf::now(),profile,target,result,scePowerGetCpuClockFrequencyInt(),
                           scePowerGetBusClockFrequencyInt(),stage};
}
void saveClocks(){
    if(!changes)return;
    FILE* f=fopen("clock-gu.csv","a");
    if(!f)return;
    if(fseek(f,0,SEEK_END)==0 && ftell(f)==0)
        fprintf(f,"time_us,profile,target_mhz,result_hex,cpu,bus,stage\n");
    for(unsigned i=changes>96?changes-96:0;i<changes;i++){
        const auto& e=events[i%96];
        fprintf(f,"%u,%d,%d,%08X,%d,%d,%d\n",e.time,e.mode,e.target,unsigned(e.result),e.cpu,e.bus,e.stage);
    }
    if(fclose(f)==0)changes=0;
}
unsigned requestedAt=0;
int lastResult=0;
const char* label(){
    static char msg[36];
    if(!fault && !pending){
        if(profile<4 && profile!=1)return names[profile];
        snprintf(msg,sizeof msg,"%s (%d/%d)",names[profile],
                 scePowerGetCpuClockFrequencyInt(),scePowerGetBusClockFrequencyInt());
        return msg;
    }
    snprintf(msg,sizeof msg,"%s %s %d",names[selected],fault?"Fallo/real":"...",scePowerGetCpuClockFrequencyInt());
    return msg;
}
Governor gov{};
Window w{};
struct Sample {
    unsigned time,n,dt,mean,tail,peak,late;
    int level,profile,cpu,bus,charge,voltage,temp,flags;
};
#ifdef CUPHEAD_PSP_DEV
constexpr unsigned rowCap=600;
#else
constexpr unsigned rowCap=16;
#endif
Sample rows[rowCap];
unsigned cursor=0;
void flush(){
    saveClocks();
    if(!cursor)return;
    FILE* f=fopen("power-gu.csv","a");
    if(!f)return;
    if(fseek(f,0,SEEK_END)==0 && ftell(f)==0)
        fprintf(f,"time_us,scene,profile,cpu,bus,frames,elapsed_us,work_avg_us,work_p99_us,work_max_us,over_budget,battery_pct,mv,temp_c,flags\n");
    for(unsigned k=cursor>rowCap?cursor-rowCap:0;k<cursor;k++){
        auto&r=rows[k%rowCap];
        fprintf(f,"%u,%d,%d,%d,%d,%u,%u,%u,%u,%u,%u,%d,%d,%d,%d\n",r.time,r.level,r.profile,r.cpu,r.bus,r.n,r.dt,r.mean,r.tail,r.peak,r.late,r.charge,r.voltage,r.temp,r.flags);
    }
    if(fclose(f)==0)cursor=0;
}
// Stage 0: initial request. Stage 1: delayed readback. Stage 2: restore.
void apply(int index,bool force=false){
    if(!force && speed==index)return;
    const int cpu=mhz[index];
    // A 333 MHz PLL kept the bus at 166 MHz when requesting 166/83.
    lastResult=scePowerSetClockFrequency(cpu,cpu,cpu/2);
    speed=index;
    requestedAt=perf::now();
    pending=true;
    record(cpu,lastResult,0);
}
void verify(){
    if(!pending || perf::now()-requestedAt<150000u)return;
    pending=false;
    const int target=mhz[speed];
    record(target,lastResult,1);
    const auto& e=events[(changes-1)%96];
    if(lastResult>=0 && matches(target,e.cpu,e.bus))return;
    fault=true;profile=0;speed=3;gov={};w={};
    record(333,scePowerSetClockFrequency(333,333,166),2);
}
void restart(){
    gov={};w={};scene=-1;lab_tail=0;lab_margin=0;
}
void select(int direction){
    selected=nextProfile(selected,direction);
    profile=selected;
    fault=false;restart();
    apply(initialSpeed(profile),true);
}
void boost(){
    restart();apply(3);
}
void sample(int level,bool sync){
    if(level!=scene){
        restart();scene=level;
        apply(initialSpeed(profile));
        return;
    }
    if(pending)return;
    const unsigned dt=perf::hud_frame_us(),swap=perf::frame.swap;
    if(!dt || dt<swap)return;
    w.push(dt,dt-swap);
    // Rescue sustained overload before the first full second.
    const bool rescue=profile==1 && speed<3 && w.elapsed>=200000 && w.late>=3 && w.late>w.frames/5;
    if(!rescue && w.elapsed<1000000)return;
    lab_tail=w.p99();lab_margin=16667-int(w.sum/w.frames);
    rows[cursor++%rowCap]={perf::now(),w.frames,w.elapsed,w.sum/w.frames,lab_tail,w.peak,w.late,
        level,profile,scePowerGetCpuClockFrequencyInt(),scePowerGetBusClockFrequencyInt(),
        scePowerGetBatteryLifePercent(),scePowerGetBatteryVolt(),scePowerGetBatteryTemp(),
        int(sync)+2*int(lab_vfpu)+4+8*int(vector_copy)};
    if(profile==1)apply(gov.update(speed,w));
    w={};
}
}
