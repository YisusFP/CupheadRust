#include "loading.h"
#include "boot_log.h"
#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspge.h>
#include <pspgu.h>
#include <cstdint>
#include <cstdio>
#include <cstring>

unsigned char* loading_storage();
int& loading_draw_offset();

namespace {
constexpr unsigned width=76,height=124,count=53;
constexpr unsigned bytes=width*height/2;
constexpr unsigned total=36+bytes*count;
constexpr int bufferSize=512*272*2;
int stop;

int present(SceSize,void*) {
    auto* data=loading_storage();
    const auto* palette=reinterpret_cast<const uint16_t*>(data+4);
    auto* vram=reinterpret_cast<unsigned char*>(uintptr_t(sceGeEdramGetAddr())|0x40000000u);
    int& offset=loading_draw_offset();
    const unsigned start=sceKernelGetSystemTimeLow();
    unsigned previous=~0u;
    unsigned cleared=0, shown=0;
    while(!__atomic_load_n(&stop,__ATOMIC_ACQUIRE)) {
        const unsigned elapsed=sceKernelGetSystemTimeLow()-start;
        const unsigned tick=(uint64_t(elapsed)*24)/1000000;
        if(previous==tick) {sceKernelDelayThread(2000); continue;}
        if(offset!=0 && offset!=bufferSize) break;
        auto* screen=reinterpret_cast<uint16_t*>(vram+offset);
        if(cleared<2) {std::memset(screen,0,bufferSize);++cleared;}
        const auto* pixels=data+36+(tick%count)*bytes;
        for(unsigned y=0;y<height;++y) {
            auto* dst=screen+(136+y)*512+396;
            for(unsigned x=0;x<width;x+=2) {
                unsigned pair=*pixels++;
                dst[x]=palette[pair&15];
                dst[x+1]=palette[pair>>4];
            }
        }
        sceDisplayWaitVblankStart();
        offset=int(sceGuSwapBuffers());
        previous=tick;
        ++shown;
    }
    return int(shown);
}
}

LoadingScreen::LoadingScreen(bool enabled) {
    if(!enabled) return;
    auto* data=loading_storage();
    auto* f=std::fopen("assets/hourglass.bin","rb");
    if(!f) return;
    const auto n=std::fread(data,1,total,f);
    std::fclose(f);
    if(n!=total || std::memcmp(data,"HG13",4)) return;
    __atomic_store_n(&stop,0,__ATOMIC_RELEASE);
    thread=sceKernelCreateThread("loading_icon",present,0x18,16384,PSP_THREAD_ATTR_USER,nullptr);
    if(thread>=0 && sceKernelStartThread(thread,0,nullptr)<0) {
        sceKernelDeleteThread(thread);
        thread=-1;
    }
}
LoadingScreen::~LoadingScreen() {
    if(thread<0) return;
    __atomic_store_n(&stop,1,__ATOMIC_RELEASE);
    sceKernelWaitThreadEnd(thread,nullptr);
    if(tracing_boot) {
        char line[48];
        std::snprintf(line,sizeof line,"hourglass frames=%d",sceKernelGetThreadExitStatus(thread));
        trace_first(line);
    }
    sceKernelDeleteThread(thread);
}
