#pragma once
// Integer-only ABI between the O32 core and PSP EABI. Called on the game thread.
extern "C" void live_weapon_begin();
extern "C" void live_weapon_end_v2(const GameState*,unsigned*);
namespace live {
struct WeaponWindow {
    unsigned run, mhz, sync, weapon, ticks, held, active, peak, spread, redPeak;
    unsigned cost, worst, logic, stamp;
    unsigned probes, terrain, targets;
    int x,y;
    void flush(){
        if(!ticks)return;
        std::printf("CHW,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%d,%d,%u,%u,%u,%u\n",
            run,mhz,sync,weapon,ticks,held,active,peak,spread,redPeak,cost,worst,logic,x,y,stamp,
            probes,terrain,targets);
        std::fflush(stdout);
        *this={};
    }
    void sample(const GameState& s,bool firing,bool synced,unsigned dt){
        unsigned v[7]{};
        live_weapon_end_v2(&s,v);
        if(ticks && (weapon!=v[0] || run!=attempt || sync!=unsigned(synced)))flush();
        if(!ticks){
            run=attempt;mhz=scePowerGetCpuClockFrequencyInt();sync=synced;weapon=v[0];
        }
        ++ticks;held+=firing;active+=v[1];spread+=v[2];cost+=v[3];logic+=dt;
        probes+=v[4];terrain+=v[5];targets+=v[6];
        if(v[1]>peak)peak=v[1];
        if(v[2]>redPeak)redPeak=v[2];
        if(v[3]>worst)worst=v[3];
        x=int(s.x);y=int(s.y);stamp=perf::now();
        if(ticks==30)flush();
    }
};
inline WeaponWindow weapons{};
}
