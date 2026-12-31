#pragma once
#include <atomic>
#include <cstdio>
#include <cstring>

namespace live_pad {
struct Command { unsigned id, mask, ms, received; };
struct Parser {
    char line[16]{};
    unsigned n=0;
    bool feed(char c,Command& out){
        if(c!='\n'){
            if(n<16)line[n]=c;
            if(n<=16)++n;
            return false;
        }
        unsigned len=n;n=0;
        if(len!=16 || std::memcmp(line,"PAD1",4))return false;
        unsigned words[3]={};
        for(unsigned i=4;i<16;i++){
            char ch=line[i];
            unsigned digit=ch>='0' && ch<='9'?ch-'0':ch>='A' && ch<='F'?ch-'A'+10:16;
            if(digit>15)return false;
            auto& w=words[i/4-1];w=w*16+digit;
        }
        unsigned mask=words[1],ms=words[2];
        if((mask&~0xf3f9u) || (mask&0x50)==0x50 || (mask&0xa0)==0xa0)return false;
        // No buttons: 0 release, 1 ping, 2..4 tape, 5 screenshot, 6 replay+captures, 7 Steam trace,
        // 8..10 record clip (1/2, 1/1 debug, 1/4), 11 stop clip, 12 bench immortal replay, 13 query,
        // 0x1000|p set MHz profile (0..14), 0x2000|b set sync (0/1), 0x3000|c launch choice (0..31; 31=exit to selector).
        bool ext=!mask && (
            ((ms&0xf000u)==0x1000u && (ms&0x0fffu)<16u) ||
            ((ms&0xf000u)==0x2000u && (ms&0x0fffu)<=1u) ||
            ((ms&0xf000u)==0x3000u && (ms&0x0fffu)<32u));
        if(mask?(ms<30 || ms>1000):(ms>13 && !ext))return false;
        out={words[0],mask,ms,0};
        return true;
    }
};
struct Pad {
    unsigned mask=0,start=0,length=0;
    unsigned sample(unsigned now){
        if(now-start>=length)mask=0;
        return mask;
    }
    bool apply(Command c,unsigned now){
        if(!c.mask && c.ms==1)return true;
        if(c.mask && now-c.received>=c.ms*1000)return false;
        mask=c.mask;start=c.received;length=c.ms*1000;
        return true;
    }
};
#ifdef __PSP__
void request_shot(unsigned id);
void request_tick(unsigned attempt,unsigned tick,unsigned checksum);
void request_rec(unsigned id,unsigned every);
void stop_rec();
inline std::atomic<bool> pending{false};
inline Command mailbox{};
inline Pad pad{};
inline int req_mhz=-1, req_sync=-1, req_launch=-1;
inline int reader(SceSize,void*){
    Parser parser;
    char bytes[64];
    for(;;){
        int n=sceIoRead(sceKernelStdin(),bytes,sizeof bytes);
        if(n<=0){sceKernelDelayThread(100000);continue;}
        for(int i=0;i<n;i++){
            Command c;
            if(parser.feed(bytes[i],c) && !pending.load(std::memory_order_acquire)){
                c.received=sceKernelGetSystemTimeLow();
                mailbox=c;
                pending.store(true,std::memory_order_release);
            }
        }
    }
}
inline void begin(){
    SceUID id=sceKernelCreateThread("LivePad",reader,0x20,8192,PSP_THREAD_ATTR_USER,nullptr);
    if(id>=0 && sceKernelStartThread(id,0,nullptr)>=0)std::puts("CHPAD,READY");
    else std::puts("CHPAD,UNAVAILABLE");
    std::fflush(stdout);
}
inline unsigned poll(bool resumed,unsigned physical){
    unsigned now=sceKernelGetSystemTimeLow();
    if(resumed){pad={};pending.store(false,std::memory_order_release);return 0;}
    if(pending.load(std::memory_order_acquire)){
        Command c=mailbox;
        pending.store(false,std::memory_order_release);
        // Read the clock after acquiring the mailbox, even if the reader preempted poll.
        now=sceKernelGetSystemTimeLow();
        bool ok=true;
        if(!c.mask && c.ms==5)request_shot(c.id);
        else if(!c.mask && c.ms==8)request_rec(c.id,2);
        else if(!c.mask && c.ms==9)request_rec(c.id,1);
        else if(!c.mask && c.ms==10)request_rec(c.id,4);
        else if(!c.mask && c.ms==11)stop_rec();
        else if(!c.mask && c.ms==12)tape::command(12);
        else if(!c.mask && c.ms==13){/* query only */}
        else if(!c.mask && (c.ms&0xf000u)==0x1000u)req_mhz=int(c.ms&0x0fffu);
        else if(!c.mask && (c.ms&0xf000u)==0x2000u)req_sync=int(c.ms&0x0fffu);
        else if(!c.mask && (c.ms&0xf000u)==0x3000u)req_launch=int(c.ms&0x0fffu);
        else if(!c.mask && c.ms>=2)tape::command(c.ms);
        else ok=pad.apply(c,now);
        if(c.id>=0x8000 && (c.mask || !c.ms)){
            unsigned age=sceKernelGetSystemTimeLow()-c.received;
            std::printf("CHPAD,%04X,%s,%04X,%u,%04X,%u,%u,%u,%u,%u,%u\n",
                c.id,ok?"OK":"EXPIRED",c.mask,c.ms,physical|pad.sample(now),age,
                unsigned(scePowerGetCpuClockFrequencyInt()),live::scene,live::level,live::lastSync,live::attempt);
        }else if(!c.mask && (c.ms==13 || (c.ms&0xf000u)>=0x1000u)){
            std::printf("CHPAD,%04X,OK,0000,%u,%04X,%u,%u,%u,%u,%u\n",
                c.id,c.ms,physical|pad.sample(now),
                unsigned(scePowerGetCpuClockFrequencyInt()),live::scene,live::level,live::lastSync,live::attempt);
        }else{
            std::printf("CHPAD,%04X,%s,%04X,%u,%04X\n",c.id,ok?"OK":"EXPIRED",c.mask,c.ms,physical|pad.sample(now));
        }
        std::fflush(stdout);
    }
    return pad.sample(now);
}
#endif
}
