#pragma once
#include <pspkernel.h>
struct GameState;
namespace perf {
struct Times {
    unsigned logic, music, io, copy, gpu, draw, swap, bytes, audio_io, async_us;
    const char *texture;
    unsigned longest_read;
    unsigned slot_waits, deferred, bg_read_us, underruns;
    unsigned hits, misses, prefetched, calls, ticks, errors;
};
extern Times frame;
inline unsigned now(){return sceKernelGetSystemTimeLow();}
struct Timer {
    unsigned &counter, start;
    explicit Timer(unsigned &c):counter(c),start(now()){}
    ~Timer(){counter+=now()-start;}
};
void begin();
void end(const GameState&, bool loading,bool retry=false);
void save();
}
