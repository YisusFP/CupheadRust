#pragma once
#include <pspkernel.h>
#include <pspiofilemgr.h>
#include <cstdio>
#include <cstring>

inline constexpr char boot_tag[]="GU isla1 r14 main";

// If an interrupted boot did not present a frame, preserve its log and
// start in the quick selector. SELECT from there explicitly retries the title.
inline bool interrupted_boot(){
    int fd=sceIoOpen("arranque.log",PSP_O_RDONLY,0);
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
    int fd=sceIoOpen("arranque.log", PSP_O_WRONLY|PSP_O_CREAT|
                     (start?PSP_O_TRUNC:PSP_O_APPEND),0666);
    if(fd<0) return;
    char line[128];
    int n=snprintf(line,sizeof line,"%s free=%u largest=%u\n",stage,
        (unsigned)sceKernelTotalFreeMemSize(),(unsigned)sceKernelMaxFreeMemSize());
    if(n>0 && n<(int)sizeof line) sceIoWrite(fd,line,n);
    sceIoClose(fd);
}
inline void trace_first(const char* stage){ if(tracing_boot) boot_log(stage); }
