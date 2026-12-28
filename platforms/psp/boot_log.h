#pragma once
#include <pspkernel.h>
#include <pspiofilemgr.h>
#include <cstdio>
#include <cstring>
#include "../../shared/version.h"

inline constexpr char boot_tag[]="CupheadPort " CUPHEAD_BUILD_LABEL;

// Logs live inside <game_dir>/00_LOGS/ (sorts first in Explorer, deleted with the game).
const char* game_log_dir();
void game_log_start(const char* argv0);
void game_log_scene(int scene, bool mug);
void game_log_level(int level, bool mug);
bool game_log_has_error();
const char* game_log_notice();
unsigned game_io_retry_epoch();
void io_report(const char* what, const char* path, int code=0);

inline void game_log_file(const char* name, char (&out)[64]){
    snprintf(out, sizeof out, "%s%s", game_log_dir(), name);
}

// If an interrupted boot did not present a frame, preserve its log and
// start in the quick selector. SELECT from there explicitly retries the title.
inline bool interrupted_boot(){
    char path[64];
    game_log_file("arranque.log", path);
    int fd=sceIoOpen(path,PSP_O_RDONLY,0);
    if(fd<0) return false;
    char log[1536];
    int n=sceIoRead(fd,log,sizeof(log)-1);
    sceIoClose(fd);
    if(n<=0) return false;
    log[n]=0;
    return !strncmp(log,boot_tag,sizeof(boot_tag)-1) && !strstr(log,"first frame");
}
inline bool tracing_boot=false;
inline void trace_first(const char* stage);


// Close at each checkpoint so the last completed step survives a reset.
// No logging after boot. Avoid stdio streams before the heap is ready.
inline void boot_log(const char* stage,bool start=false){
    char path[64];
    game_log_file("arranque.log", path);
    int fd=sceIoOpen(path, PSP_O_WRONLY|PSP_O_CREAT|
                     (start?PSP_O_TRUNC:PSP_O_APPEND),0666);
    if(fd<0) return;
    char line[128];
    int n=snprintf(line,sizeof line,"%s free=%u largest=%u\n",stage,
        (unsigned)sceKernelTotalFreeMemSize(),(unsigned)sceKernelMaxFreeMemSize());
    if(n>0 && n<(int)sizeof line) sceIoWrite(fd,line,n);
    sceIoClose(fd);
}
inline void trace_first(const char* stage){ if(tracing_boot) boot_log(stage); }
