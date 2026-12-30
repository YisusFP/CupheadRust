#include "native.h"
#include "diagnostic.h"
#include "tree_perf.h"
#include <cstdio>
#include <psppower.h>
#include "map_perf.h"
void save_devil_detail();
void save_isle_detail();
namespace perf {
Times frame;
namespace {
struct Record {
    Times t;
    unsigned attempt;
    unsigned seq, start, count, elapsed, longest, free_kb;
    int x,y,hp;
    unsigned char level, phase, sub, underground, mode;
    unsigned mhz;
};
template<unsigned N> struct Ring {
    Record data[N];
    unsigned used;
    void push(const Record &v){data[used++%N]=v;}
    template<class Sink>
    static void row(Sink sink,const char* kind,const Record& v,unsigned overwritten){
        const auto& t=v.t;
        sink("%s,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%d,%d,%d,%u,"
                "%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%s,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u\n",
                kind,v.seq,v.start,v.count,v.elapsed,v.longest,v.level,v.phase,v.sub,v.underground,
                v.mode,t.ticks,v.x,v.y,v.hp,v.free_kb,t.logic,t.music,t.audio_io,t.io,t.copy,t.gpu,
                t.draw,t.swap,t.bytes,t.async_us,t.hits,t.misses,t.prefetched,t.calls,t.errors,overwritten,
                t.texture?t.texture:"",t.longest_read,v.attempt,t.slot_waits,t.deferred,t.bg_read_us,t.underruns,
                v.mhz,t.prof[0],t.prof[1],t.prof[2],t.prof[3],t.prof[4],t.prof[5]);
    }
    void write(FILE *out,const char *kind,const char *grouped=nullptr){
        for(unsigned i=used>N?used-N:0;i<used;++i)
            row([out](const char* fmt,auto... args){std::fprintf(out,fmt,args...);},
                grouped && data[i%N].count>1?grouped:kind,data[i%N],used>N?used-N:0);
    }
};
// Detail is drained between fights. Totals cover the whole session even
// when a long fight fills a ring. Avoid writing to storage during a retry.
#ifdef CUPHEAD_PSP_DEV
Ring<400> windows;
Ring<256> slow;
#else
Ring<16> windows;
Ring<16> slow;
#endif
#ifdef CUPHEAD_LIVE
// Emit at most one complete line per frame. Sending half a second of
// accumulated rows at once delayed simulation by up to 45 ms at 133 MHz.
unsigned unsent=0;
void sendSlow(const Record& r){
    char line[768]; // 44 decimal fields, separators, tag and a 63-byte path.
    slow.row([&](const char* fmt,auto... args){
        const int n=std::snprintf(line,sizeof line,fmt,args...);
        if(n>0 && n<int(sizeof line)){
            if(std::fwrite(line,1,n,stdout)!=unsigned(n) || std::fflush(stdout)!=0)++unsent;
        }else ++unsent;
    },"CHS",r,unsent);
}
#endif
Ring<32> loads;
bool appended;
unsigned attempt;
struct Totals {
    unsigned long long elapsed, ticks, io, draw, logic, wait, music, bytes;
    unsigned frames, over16, over25, over50, over100, misses, errors, free_min;
    unsigned peak, seq, phase, sub, at, read, audio;
    const char* texture;
    void include(const Record& r){
        const auto &t=r.t;
        elapsed+=r.elapsed;
        ticks+=t.ticks;
        io+=t.io;
        draw+=t.draw;
        logic+=t.logic;
        wait+=t.gpu;
        music+=t.music;
        bytes+=t.bytes;
        misses+=t.misses;
        errors+=t.errors;
        if(!frames || r.free_kb<free_min)free_min=r.free_kb;
        ++frames;
        over16+=r.elapsed>16666;
        over25+=r.elapsed>25000;
        over50+=r.elapsed>50000;
        over100+=r.elapsed>100000;
        if(r.elapsed>peak){
            peak=r.elapsed;seq=r.seq;phase=r.phase;sub=r.sub;at=r.attempt;
            texture=t.texture;read=t.io;audio=t.music;
        }
    }
};
constexpr unsigned levels=LEVEL_MAUSOLEUM_3+1;
Totals totals[levels][4];
const char* modes[]={"combate","resultado","entrada","reintento"};
void summary(){
    FILE* out=std::fopen("perf-resumen.csv","w");
    if(!out)return;
    std::fputs("level,mode,frames,elapsed_us,fps,ticks,max_us,over_16_67ms,over_25ms,over_50ms,over_100ms,"
        "misses,errors,free_min_kb,tex_read_us,draw_us,rust_us,gu_wait_us,music_us,tex_bytes,"
        "peak_seq,peak_attempt,peak_phase,peak_sub,peak_texture,peak_read_us,peak_music_us\n",out);
    for(unsigned id=0;id<levels;++id)for(unsigned m=0;m<4;++m){
        const auto& v=totals[id][m];
        if(!v.frames)continue;
        unsigned fps=v.elapsed?unsigned((v.frames*100000000ULL+v.elapsed/2)/v.elapsed):0;
        std::fprintf(out,"%u,%s,%u,%llu,%u.%02u,%llu,%u,%u,%u,%u,%u,%u,%u,%u,"
            "%llu,%llu,%llu,%llu,%llu,%llu,%u,%u,%u,%u,%s,%u,%u\n",
            id,modes[m],v.frames,v.elapsed,fps/100,fps%100,v.ticks,v.peak,v.over16,v.over25,
            v.over50,v.over100,v.misses,v.errors,v.free_min,v.io,v.draw,v.logic,v.wait,
            v.music,v.bytes,v.seq,v.at,v.phase,v.sub,v.texture?v.texture:"",v.read,v.audio);
    }
    std::fclose(out);
}
Record window;
unsigned start,serial,free_kb,last_ram,mhz;
void flush(){
    if(window.count)windows.push(window);
    window={};
}
void add(Times &a,const Times &b){
    if(b.longest_read>a.longest_read){a.texture=b.texture;a.longest_read=b.longest_read;}
    a.logic+=b.logic; a.music+=b.music; a.io+=b.io; a.copy+=b.copy;
    a.gpu+=b.gpu; a.draw+=b.draw; a.swap+=b.swap; a.bytes+=b.bytes;
    a.slot_waits+=b.slot_waits; a.deferred+=b.deferred;
    a.bg_read_us+=b.bg_read_us; a.underruns+=b.underruns;
    a.audio_io+=b.audio_io; a.async_us+=b.async_us;
    a.hits+=b.hits; a.misses+=b.misses; a.prefetched+=b.prefetched;
    a.calls+=b.calls; a.ticks+=b.ticks; a.errors+=b.errors;
    for(int i=0;i<PROF_COUNT;++i)a.prof[i]+=b.prof[i];
}
}
unsigned hud_frame_us(){return now()-start;}
void begin(){
    frame={};
    start=now();
}
void end(const GameState &s,bool loading,bool retry){
    const unsigned dt=now()-start;
    if(!serial || start-last_ram>=500000){
        free_kb=sceKernelTotalFreeMemSize()/1024;
        mhz=unsigned(scePowerGetCpuClockFrequencyInt());
        last_ram=start;
    }
    const bool devil=s.level_id==LEVEL_DEVIL;
    if(loading || !attempt)++attempt;
    Record r={frame,attempt,++serial,start,1,dt,dt,free_kb,int(s.x),int(s.y),s.hp,s.level_id,
        (unsigned char)(devil?s.devil.boss_state:s.enemy.phase),
        (unsigned char)(devil?s.devil.sub_phase:0),
        (unsigned char)(devil && s.devil.underground),
        (unsigned char)(loading?(retry?3:2):(s.hp<=0 || s.level_won)),mhz};
    if(r.level<levels)totals[r.level][r.mode].include(r);
    if(loading){flush();loads.push(r);return;}
    if(window.count && (window.level!=r.level || window.phase!=r.phase ||
       window.sub!=r.sub || window.underground!=r.underground || window.mode!=r.mode ||
       start-window.start-window.elapsed>10000))flush();
    if(!window.count)window=r;
    else {
        ++window.count;
        window.elapsed+=dt;
        if(dt>window.longest)window.longest=dt;
        add(window.t,frame);
    }
    if(window.elapsed>=500000)flush();
    // Separate display waits from work on result screens.
    if(!r.mode && dt>16666){
#ifdef CUPHEAD_LIVE
        const unsigned sendStart=now();
        sendSlow(r);
        const unsigned sendUs=now()-sendStart;
        if(devil && sendUs>10000)
            std::printf("DEVUSB slow start=%u us=%u\n",sendStart,sendUs);
        if(slow.used==256)slow.used=treeperf::compact(slow.data);
#endif
        slow.push(r);
    }
}
void save(){
    save_devil_detail();
    save_isle_detail();
    save_map();
    flush();
    if(!windows.used && !loads.used && !slow.used)return;
    summary();
    FILE *out=std::fopen("perf-gu.csv",appended?"a":"w");
    if(!out)return;
    if(!appended)std::fputs("kind,seq,start_us,frames,elapsed_us,max_us,level,phase,sub,underground,mode,ticks,x,y,hp,free_kb,"
        "rust_us,music_us,music_read_us,tex_read_us,tex_copy_us,gu_wait_us,draw_us,swap_us,tex_bytes,"
        "async_latency_us,hits,misses,prefetched,draw_calls,errors,overwritten,texture,longest_read_us,attempt,slot_waits,slot_deferred,music_worker_us,music_underruns,mhz,prof_prep_us,prof_world_us,prof_hud_us,prof_tail_us,prof_prim_us,prof_panel_us\n",out);
    loads.write(out,"window");
    windows.write(out,"window");
    slow.write(out,"slow","slow_peak");
    const bool ok=!std::ferror(out);
    if(std::fclose(out)==0 && ok){
        appended=true;
        windows.used=loads.used=slow.used=0;
    }
}
}

namespace perf {
namespace {
// Bounded RAM samples. Preserve the first 12 seconds of the latest wake
// even if the player stays on the island for several minutes.
struct MapWindow {
    unsigned visit, reason, offset, load, count, elapsed, worst, over25, over50;
    int cpu, bus;
    unsigned ram;
    Times times;
};
MapWindow firstWake[48], recent[64], active;
unsigned nw, nr, visitId, visitStart, reason, loadTime;
bool mapAppended;
void finish_map_window(){
    if(!active.count)return;
    if(active.reason && active.offset<12000000 && nw<48)firstWake[nw++]=active;
    else recent[nr++%64]=active;
    active={};
}
void write_map(FILE* f,const MapWindow& m){
    const auto& t=m.times;
    const unsigned fps100=unsigned(100000000ull*m.count/(m.elapsed?m.elapsed:1));
    std::fprintf(f,"%u,%s,%u,%u,%u,%u,%u.%02u,%u,%u,%u,%d,%d,%u,"
        "%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%s,%u\n",
        m.visit,m.reason==1?"wake_level":m.reason==2?"wake_menu":"normal",
        m.offset,m.load,m.count,m.elapsed,fps100/100,fps100%100,m.worst,m.over25,m.over50,
        m.cpu,m.bus,m.ram,t.logic,t.music,t.audio_io,t.io,t.copy,t.gpu,t.draw,t.swap,
        t.hits,t.misses,t.calls,t.errors,t.bytes,t.texture?t.texture:"",t.longest_read);
}
}
void map_enter(unsigned loadStart){
    finish_map_window();
    ++visitId;
    visitStart=now();
    loadTime=visitStart-loadStart;
    reason=0;
}
void map_wake(bool fromLevel){
    finish_map_window();
    if(!fromLevel)map_enter(now());
    reason=fromLevel?1:2;
    nw=0;
    visitStart=now();
}
void map_sample(){
    const unsigned dt=now()-start;
    if(!active.count){
        active.visit=visitId;
        active.reason=reason;
        active.offset=start-visitStart;
        active.load=loadTime;
        active.cpu=scePowerGetCpuClockFrequencyInt();
        active.bus=scePowerGetBusClockFrequencyInt();
        active.ram=sceKernelTotalFreeMemSize()/1024;
    }
    ++active.count;
    active.elapsed+=dt;
    if(dt>active.worst)active.worst=dt;
    active.over25+=dt>25000;
    active.over50+=dt>50000;
    add(active.times,frame);
    if(active.elapsed>=(active.offset<12000000?250000u:1000000u))finish_map_window();
}
void save_map(){
    finish_map_window();
    if(!nw && !nr)return;
    FILE* f=std::fopen("perf-mapa.csv",mapAppended?"a":"w");
    if(!f)return;
    if(!mapAppended)std::fputs("visit,reason,offset_us,load_us,frames,elapsed_us,fps,max_us,over_25ms,over_50ms,"
        "cpu_mhz,bus_mhz,free_kb,map_update_us,music_us,music_read_us,tex_read_us,tex_copy_us,gu_wait_us,"
        "draw_us,swap_us,hits,misses,draw_calls,errors,tex_bytes,texture,longest_read_us\n",f);
    for(unsigned i=nr>64?nr-64:0;i<nr;++i)write_map(f,recent[i%64]);
    for(unsigned i=0;i<nw;++i)write_map(f,firstWake[i]);
    const bool ok=!std::ferror(f);
    if(!std::fclose(f) && ok){mapAppended=true;nw=nr=0;}
}
}
