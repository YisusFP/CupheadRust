#pragma once
#ifdef CUPHEAD_LIVE
#include <malloc.h>
#include <psppower.h>
#include <cstdio>
#include "diagnostic.h"

unsigned hud_volatile_kib();
unsigned hud_vram_kib();
unsigned live_texture_count();
unsigned live_slot_count();
namespace live {
inline unsigned wavBytes, wavCount;
enum Scene : unsigned {
    Title, Book, House, Tutorial, Map, Shop, Selector, Options, Pause, Intro,
    Play, Death, Card, Victory, Fade, Results, Load, Retry, Release, Return,
    SceneLoad, Resume, ResultLoad, Phase, Start, Save
};
struct Window {
    unsigned n, dt, peak, logic, ge, io, misses, errors;
};
inline Window w{};
inline unsigned seq, prev, attempt, phase, lastSync, level=999, scene=Selector;
inline bool started;
inline void emit() {
    const unsigned emitStart=perf::now();
    const auto h=mallinfo();
    std::printf("CH2,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u\n",
        ++seq,prev,level,lastSync,w.n,w.dt,w.peak,w.logic,w.ge,w.io,w.misses,w.errors,
        unsigned(scePowerGetCpuClockFrequencyInt()),unsigned(sceKernelTotalFreeMemSize()/1024),
        hud_vram_kib(),hud_volatile_kib(),scene,attempt,phase,unsigned(h.uordblks),
        unsigned(h.fordblks),unsigned(h.ordblks),unsigned(sceKernelMaxFreeMemSize()),
        wavBytes,wavCount,live_texture_count(),live_slot_count());
    std::fflush(stdout);
    const unsigned emitUs=perf::now()-emitStart;
    if(emitUs>10000)
        std::printf("DEVUSB window start=%u us=%u\n",emitStart,emitUs);
    w={};
}
inline void flush(){ if(w.n)emit(); }
// Bracket blocking operations on the main thread. These records have zero frames.
struct Event {
    unsigned start, kind;
    explicit Event(Scene k):kind(k){
        flush();
        start=k==Resume && started?prev:perf::now();
    }
    ~Event(){
        prev=perf::now();
        w.dt=prev-start;
        scene=kind;
        emit();
        prev=perf::now();
        started=true;
    }
};
inline void frame(unsigned next,unsigned id,unsigned part,bool sync){
    const unsigned now=perf::now();
    if(!started){prev=now;started=true;return;}
    const unsigned elapsed=now-prev;
    if(next!=scene || level!=id || phase!=part || lastSync!=unsigned(sync)){
        flush();
        if(scene==Play && next==Play && level==id && phase!=part)next=Phase;
    }
    prev=now;scene=next;level=id;phase=part;lastSync=sync;
    ++w.n;
    w.dt+=elapsed;
    if(elapsed>w.peak)w.peak=elapsed;
    w.logic+=perf::frame.logic; w.ge+=perf::frame.gpu; w.io+=perf::frame.io;
    w.misses+=perf::frame.misses; w.errors+=perf::frame.errors;
    if(w.dt>=500000 || scene==Phase)emit();
}
unsigned result_scene();
}
#endif
