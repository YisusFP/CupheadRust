#pragma once
namespace powerlab {
// The governor indexes 0..3 only. Indices >=4 are manual tests.
constexpr int mhz[]={166,222,266,333,133
#if defined(CUPHEAD_LIVE) || defined(CUPHEAD_PSP_DEV)
    ,100,80,66,60,50,40,30,25,20
#endif
};
constexpr int profileSpeeds[]={3,1,2,1,0,4
#if defined(CUPHEAD_LIVE) || defined(CUPHEAD_PSP_DEV)
    ,5,6,7,8,9,10,11,12,13
#endif
};
constexpr int profileCount=sizeof(profileSpeeds)/sizeof(*profileSpeeds);
constexpr int initialSpeed(int profile){return profileSpeeds[profile];}
constexpr bool matches(int target,int cpu,int bus){
    // This PSP-1000 reports 165/95 for a successful 166/166/83 request.
    // Keep rejecting a stuck 166 MHz bus and unrelated profile mismatches.
    const bool nominal=bus>=target/2-1 && bus<=target/2+1;
    const bool measured=(target==166 || target==133
#if defined(CUPHEAD_LIVE) || defined(CUPHEAD_PSP_DEV)
                         || target==100 || target==80 || target==66 || target==60 || target==50 || target==40
                         || target==30 || target==25 || target==20
#endif
                        ) && bus==95 && (cpu==target-1 || cpu==target);
    return cpu>=target-1 && cpu<=target+1 && (nominal || measured);
}
constexpr int nextProfile(int selected,int direction){return (selected+direction+profileCount)%profileCount;}
struct Window {
    unsigned frames,elapsed,sum,peak,late,hist[161];
    constexpr void push(unsigned dt,unsigned work){
        ++frames;elapsed+=dt;sum+=work;
        if(work>peak)peak=work;
        late+=work>16667;
        ++hist[work>=40000?160:work/250];
    }
    constexpr unsigned p99()const{
        unsigned left=frames-frames/100;
        for(unsigned i=0;i<160;i++){
            if(hist[i]>=left)return (i+1)*250;
            left-=hist[i];
        }
        return peak;
    }
};
struct Governor {
    unsigned light=0,pressure=0;
    constexpr int update(int speed,const Window& w){
        if(speed<0 || speed>3)return 1;
        if(!w.frames)return speed;
        unsigned tail=w.p99();
        bool heavy=tail>=14750 || w.late;
        pressure=heavy && speed<3?pressure+1:0;
        light=(!heavy && speed>0 && tail*mhz[speed]<11500u*mhz[speed-1])?light+1:0;
        if(speed<3 && (w.late>=2 || pressure>=2)){
            light=pressure=0;
            return w.late>w.frames/10?3:speed+1;
        }
        if(light>=6){light=0;return speed-1;}
        return speed;
    }
};
}
