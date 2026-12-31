#pragma once
#include "ffi_psp.h"
#include <cstdint>
#include <initializer_list>
#include <cstdio>
#include <cstring>
#include <cmath>

namespace tape {
constexpr unsigned limit=60*180, magic=0x31524c43;
enum Mode { Off, Capture, Replay };
struct Header {
    uint32_t version,choice,seed,config,count,trajectory,checksum;
};
struct Take {
    Header h;
    uint16_t keys[limit];
};
inline Take data{};
inline Mode mode=Off,armed=Off;
inline unsigned index=0,hash=0;
inline bool change=false;
struct Plan {
    uint32_t checksum,count,ticks[32];
    bool valid(const Header& h)const{
        if(checksum!=h.checksum || count==0 || count>32)return false;
        unsigned prev=0;
        for(unsigned i=0;i<count;++i){
            if(ticks[i]<=prev || ticks[i]>h.count)return false;
            prev=ticks[i];
        }
        return true;
    }
};
inline Plan plan{};
inline bool armShots=false;
inline unsigned cursor=0;
inline unsigned mix(unsigned h,unsigned value){return (h^value)*16777619u;}
inline unsigned checksum(const Take& t){
    unsigned v=2166136261u;
    for(unsigned n:{t.h.version,t.h.choice,t.h.seed,t.h.config,t.h.count,t.h.trajectory})v=mix(v,n);
    for(unsigned i=0;i<t.h.count;++i)v=mix(v,t.keys[i]);
    return v;
}
inline unsigned size(){return sizeof(Header)+data.h.count*sizeof(uint16_t);}
constexpr unsigned steamProfile=0x53540001, eventProfile=steamProfile+1;
inline bool valid(unsigned bytes,unsigned choice){
    auto& h=data.h;
    if(bytes<sizeof(Header)||h.version!=magic||h.choice!=choice||!h.count||h.count>limit||
       bytes!=size()||checksum(data)!=h.checksum)return false;
    for(unsigned i=0;i<h.count;++i){
        unsigned k=data.keys[i];
        if(k>=(h.config==eventProfile?16384u:4096u) || (k&3)==3 || (k&12)==12)return false;
    }
    return true;
}
inline uint16_t encode(const InputState& f,bool swap){
    return (1+f.move_x)|((1+f.move_y)<<2)|(f.jump_pressed<<4)|(f.jump_held<<5)|
        (f.dash_pressed<<6)|(f.dash_held<<7)|(f.ex_pressed<<8)|(f.lock_held<<9)|
        (f.shoot_held<<10)|(swap<<11);
}
inline void decode(unsigned k,InputState& f){
    f.move_x=int(k&3)-1;f.move_y=int((k>>2)&3)-1;
    f.jump_pressed=k&16;f.jump_held=k&32;f.dash_pressed=k&64;f.dash_held=k&128;
    f.ex_pressed=k&256;f.lock_held=k&512;f.shoot_held=k&1024;
}
inline void observe(float x,float y,int hp){
    uint32_t a,b;
    std::memcpy(&a,&x,4);std::memcpy(&b,&y,4);
    hash=mix(mix(mix(hash,a),b),unsigned(hp));
}
// Profile 1 is a Steam Root Pack trace starting at Level.Started.
struct Sample {float x,y;int32_t hp;float boss;};
static_assert(sizeof(Sample)==16 && sizeof(Header)==28);
inline Sample samples[3072];
inline bool steam=false,armSteam=false;
inline bool bench_immortal=false,armBench=false;
inline bool compatible(){
    return data.h.choice==0 && (data.h.config==steamProfile || data.h.config==eventProfile) && data.h.count<=3072;
}
inline void equipSteam(GameState& s){
    game_set_difficulty(&s,1);
    game_set_weapon(&s,WEAPON_SPREAD,WEAPON_BOUNCER);
    game_set_charm(&s,CHARM_SMOKE_DASH);
    game_set_super(&s,SUPER_NONE);
}
// Assisted reference clock. No writes to player motion, hit points or damage.
inline bool beforeEvents(GameState& s,unsigned k){
    if(data.h.config!=eventProfile)return false;
    if(s.enemy.phase==2 && s.veggies.carrot_beam_state>=3 && s.enemy_shot_count<15){
        bool ring=k&8192;
        if(ring && s.veggies.carrot_beam_state==3){
            // Unity aims between fixed updates, before this tick's player input.
            float dx=s.x+9.f,dy=s.y+(s.grounded?62.f:57.f)-280.3f;
            float norm=std::sqrt(dx*dx+dy*dy);
            if(norm>0.f){
                s.enemy.beam_vx=800.f*dx/norm;
                s.enemy.beam_vy=800.f*dy/norm;
                s.veggies.carrot_beam_state=4;
            }
        }
        s.veggies.carrot_beam_timer=ring?0.f:1.f;
    }
    bool hold=(k&4096) && s.ex_timer>0 && !s.ex_fired;
    if(hold)s.ex_timer+=1.f/60;
    return hold;
}
inline void afterEvents(GameState& s,bool hold){
    if(hold && s.ex_timer>0)s.ex_timer-=1.f/60;
}
#ifdef __PSP__
inline void report(const char* event){
    std::printf("CHT,%s,%u,%u,%u,%08X\n",event,unsigned(data.h.choice),unsigned(data.h.seed),index,hash);
    std::fflush(stdout);
}
inline void finish(){
    const auto previous=mode;
    mode=Off;change=false;bench_immortal=false;
    if(previous==Capture && index){
        data.h.count=index;data.h.trajectory=hash;data.h.checksum=checksum(data);
        int fd=sceIoOpen("host0:/live_take.part",PSP_O_WRONLY|PSP_O_CREAT|PSP_O_TRUNC,0666);
        int n=fd<0?-1:sceIoWrite(fd,&data,size());
        bool ok=fd>=0 && sceIoClose(fd)>=0 && n==int(size());
        report(ok?"SAVED":"WRITE_ERROR");
    }else if(previous==Replay){
        if(steam){
            int fd=sceIoOpen("host0:/steam_actual.bin",PSP_O_WRONLY|PSP_O_CREAT|PSP_O_TRUNC,0666);
            int bytes=int(index*sizeof(Sample));
            bool ok=fd>=0 && sceIoWrite(fd,&data.h,sizeof(Header))==int(sizeof(Header))
                && sceIoWrite(fd,samples,bytes)==bytes;
            if(fd>=0 && sceIoClose(fd)<0)ok=false;
            report(!ok?"STEAM_WRITE_ERROR":index==data.h.count?"STEAM_DONE":"STEAM_EARLY");
            return;
        }
        report(index!=data.h.count?"INTERRUPTED":hash==data.h.trajectory?"MATCH":"DIVERGED");
    }
}
inline void command(unsigned op){
    armSteam=op==7;
    armShots=op==6;
    armBench=op==12;
    if(op==4){armed=Off;armBench=false;finish();return;}
    armed=op==2?Capture:Replay;
    report(armed==Capture?"ARM_RECORD":armBench?"ARM_BENCH":"ARM_PLAY");
}
inline unsigned prepare(unsigned choice,unsigned seed){
    finish();
    bool requested=armSteam;steam=armSteam=false;
    bool wantBench=armBench;bench_immortal=armBench=false;
    mode=armed;armed=Off;index=0;hash=2166136261u;
    plan.count=cursor=0;
    bool useShots=armShots;armShots=false;
    if(mode==Capture)data.h={magic,choice,seed,0,0,0,0};
    if(mode==Replay){
        int fd=sceIoOpen(requested?"host0:/steam_take.bin":"host0:/live_take.bin",PSP_O_RDONLY,0);
        int n=-1;
        if(fd>=0){
            n=sceIoRead(fd,&data,sizeof data);
            char extra;
            if(sceIoRead(fd,&extra,1)!=0)n=-1;
            sceIoClose(fd);
        }
        if(n<0 || !valid(unsigned(n),choice) || (requested&&!compatible())){mode=Off;report("INVALID_OR_WRONG_LEVEL");}
        else {
            steam=requested;
            bench_immortal=wantBench;
            if(useShots){
                int f=sceIoOpen("host0:/tickplan.bin",PSP_O_RDONLY,0);
                int bytes=f<0?-1:sceIoRead(f,&plan,sizeof plan);
                if(f>=0)sceIoClose(f);
                if(bytes!=int(sizeof plan) || !plan.valid(data.h)){
                    plan.count=0;mode=Off;report("INVALID_PLAN");return seed;
                }
                report("PLAN");
            }
            return data.h.seed;
        }
    }
    return seed;
}
inline void configure(unsigned config){
    if(mode==Capture){data.h.config=config;report("RECORD");}
    if(mode==Replay){
        if(steam){report(data.h.config==eventProfile?"STEAM_EVENTS":"STEAM_PLAY");return;}
        if(data.h.config!=config){mode=Off;report("WRONG_LOADOUT");}
        else report("PLAY");
    }
}
inline bool input(InputState& f){
    if(mode==Replay){
        const unsigned k=data.keys[index];decode(k,f);return k&2048;
    }
    if(mode==Capture){data.keys[index]=encode(f,change);change=false;}
    return false;
}
inline void after(float x,float y,int hp,bool won){
    if(mode==Off)return;
    observe(x,y,hp);++index;
    if(hp<=0 || won || index==(mode==Replay?data.h.count:limit))finish();
}
#endif
}
