#pragma once
#include <pspkernel.h>
struct GameState;
namespace perf {
// Live only: where the draw window goes. PRIM is a subset of WORLD and HUD.
enum Prof{PROF_PREP,PROF_WORLD,PROF_HUD,PROF_TAIL,PROF_PRIM,PROF_PANEL,PROF_COUNT};
struct Times {
    unsigned logic, music, io, copy, gpu, draw, swap, bytes, audio_io, async_us;
    const char *texture;
    unsigned longest_read;
    unsigned slot_waits, deferred, bg_read_us, underruns;
    unsigned hits, misses, prefetched, calls, ticks, errors;
    unsigned prof[PROF_COUNT];
};
extern Times frame;
inline unsigned now(){return sceKernelGetSystemTimeLow();}
struct Timer {
    unsigned &counter, start;
    explicit Timer(unsigned &c):counter(c),start(now()){}
    ~Timer(){counter+=now()-start;}
};
#ifdef CUPHEAD_LIVE
#define PERF_PROF(slot) perf::Timer perf_prof_##slot(perf::frame.prof[perf::slot])
#else
#define PERF_PROF(slot) do{}while(0)
#endif
void begin();
void end(const GameState&, bool loading,bool retry=false);
void save();
}
