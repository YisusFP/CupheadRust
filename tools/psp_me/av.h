#pragma once
#include <pspgu.h>
#include <pspge.h>
#include <pspaudio.h>
#include <pspctrl.h>
#include <atomic>

static std::atomic<bool> stopSound;
static unsigned calls,gaps,peakGap,errors;
alignas(64) static short tone[1024*2];
static int play(SceSize,void*){
    unsigned prev=0;
    while(!stopSound.load()){
        if(sceAudioSRCOutputBlocking(PSP_AUDIO_VOLUME_MAX,tone)<0){++errors;break;}
        unsigned t=now();
        if(prev){
            unsigned dt=t-prev;
            if(dt>70000)++gaps;
            if(dt>peakGap)peakGap=dt;
        }
        prev=t;++calls;
    }
    return 0;
}
static int startSound(){
    for(int i=0;i<1024;i++){
        int x=i%128;
        tone[i*2]=tone[i*2+1]=short(26*((x<64?x:128-x)-32));
    }
    calls=gaps=peakGap=errors=0;
    stopSound.store(false);
    if(sceAudioSRCChReserve(1024,22050,2)<0)return -1;
    int id=sceKernelCreateThread("bench_audio",play,0x14,16384,PSP_THREAD_ATTR_USER,nullptr);
    if(id>=0 && sceKernelStartThread(id,0,nullptr)>=0)return id;
    if(id>=0)sceKernelDeleteThread(id);
    sceAudioSRCChRelease();
    return -1;
}
static bool stopAudio(int id){
    stopSound.store(true);
    SceUInt timeout=1000000;
    if(sceKernelWaitThreadEnd(id,&timeout)<0)return false;
    sceKernelDeleteThread(id);
    // A blocking submission can return with the last buffer still queued.
    int rc=sceAudioSRCChRelease();
    if(rc<0){
        LOG("AUDIO release=%08x draining\n",unsigned(rc));
        sceKernelDelayThread(150000);
        rc=sceAudioSRCChRelease();
    }
    if(rc<0)LOG("AUDIO release failed=%08x\n",unsigned(rc));
    return rc>=0 && calls && !errors;
}

// Keep the debug console in low VRAM. Render into a separate 256x128 target.
constexpr unsigned target=1024*1024;
alignas(64) static unsigned list[8192],lut[256];
struct Vertex {float u,v,x,y,z;};
static void draw(const Buffer& src,int width,int height){
    sceGuStart(GU_DIRECT,list);
    sceGuDrawBuffer(GU_PSM_8888,(void*)target,256);
    sceGuOffset(2048-128,2048-64);
    sceGuViewport(2048,2048,256,128);
    sceGuScissor(0,0,256,128);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuDisable(GU_DEPTH_TEST);
    sceGuDisable(GU_BLEND);
    sceGuDisable(GU_CULL_FACE);
    sceGuDisable(GU_DITHER);
    sceGuEnable(GU_TEXTURE_2D);
    sceGuTexMode(GU_PSM_T8,0,0,GU_TRUE);
    sceGuClutMode(GU_PSM_8888,0,255,0);
    sceGuClutLoad(32,lut);
    sceGuTexImage(0,width,height,width,src.data);
    sceGuTexFilter(GU_NEAREST,GU_NEAREST);
    sceGuTexFunc(GU_TFX_REPLACE,GU_TCC_RGBA);
    sceGuTexFlush();
    sceGuClearColor(0x0000ff00);
    sceGuClear(GU_COLOR_BUFFER_BIT);
    auto* v=(Vertex*)sceGuGetMemory(16*sizeof(Vertex));
    for(int j=0;j<8;j++){
        float x=float(j*32);
        v[2*j]={x,0,x,0,0};
        v[2*j+1]={x+32,128,x+32,128,0};
    }
    for(int i=0;i<4;i++)
        sceGuDrawArray(GU_SPRITES,GU_TEXTURE_32BITF|GU_VERTEX_32BITF|GU_TRANSFORM_2D,16,nullptr,v);
    sceGuFinish();
}
static bool checkPixels(const Buffer& src,int width){
    auto* pixels=(volatile unsigned*)((unsigned)sceGeEdramGetAddr()|0x40000000u);
    pixels+=target/4;
    for(unsigned y=0;y<128;++y)for(unsigned x=0;x<256;++x){
        unsigned offset=(y/8)*width*8+(x/16)*128+(y%8)*16+x%16;
        // The top byte of the render target is stencil, not texture alpha.
        unsigned actual=pixels[256*y+x],expected=lut[src.data[offset]];
        static bool reported=false;
        if(!reported && actual!=expected){
            LOG("VRAM x=%u y=%u got=%08x LUT=%08x\n",x,y,actual,expected);
            reported=true;
        }
        if((actual^expected)&0xffffff)return false;
    }
    return true;
}
static bool parallelPass(int profile,int count){
    unsigned total=0,peak=0,wait=0,late=0;
    Buffer *front=&a,*back=&b;
    int prev=77;
    if(decode(pages[prev],front->data)<0)return false;
    sceKernelDcacheWritebackRange(front,sizeof *front);
    for(int i=0;i<count;i++){
        Page p=pages[i];
        const int width=pages[prev].bytes==cap?512:256;
        const int height=pages[prev].bytes/width;
        if(height<128)return false;
        sceKernelDcacheWritebackInvalidateRange(back,sizeof *back);
        unsigned start=now();
        if(!submit(p,back))return false;
        draw(*front,width,height);
        int result=decode(p,reference.data);
        int ge=sceGuSync(GU_SYNC_FINISH,GU_SYNC_WHAT_DONE);
        unsigned t=now();
        bool ack=finish();
        unsigned end=now();
        total+=end-start;wait+=end-t;
        if(end-start>peak)peak=end-start;
        if(end-start>16666)++late;
        if(!ack||ge!=0||result!=job.result){LOG("SYNC FAIL %d %d\n",i,ge);return false;}
        sceKernelDcacheInvalidateRange(back,sizeof *back);
        if(!intact(*back)||memcmp(reference.data,back->data,p.bytes)||
           hashPage(back->data,p.bytes)!=sums[i]){LOG("DATA FAIL %d\n",i);return false;}
        if(!checkPixels(*front,width)){LOG("PIXEL FAIL %d\n",prev);return false;}
        auto* swap=front;front=back;back=swap;prev=i;
    }
    int width=pages[prev].bytes==cap?512:256;
    draw(*front,width,pages[prev].bytes/width);
    if(sceGuSync(GU_SYNC_FINISH,GU_SYNC_WHAT_DONE)!=0||!checkPixels(*front,width))return false;
    LOG("AV cpu=%d pages=%d total=%u peak=%u wait=%u late=%u\n",profile,count,total,peak,wait,late);
    return true;
}
static bool exercise(int profile,int count){
    for(unsigned i=0;i<256;i++)lut[i]=0xff000000u|i*0x010101u;
    sceKernelDcacheWritebackRange(lut,sizeof lut);
    int id=startSound();
    if(id<0){LOG("AUDIO INIT FAIL\n");return false;}
    sceGuInit();
    bool ok=parallelPass(profile,count);
    sceGuTerm();
    bool audioOk=stopAudio(id);
    LOG("AUDIO calls=%u gaps=%u max_us=%u errors=%u\n",calls,gaps,peakGap,errors);
    return ok&&audioOk;
}
static bool discard(){
    // Simulate leaving a scene: drain the obsolete job without publishing it.
    sceKernelDcacheWritebackInvalidateRange(&b,sizeof b);
    if(!submit(pages[0]))return false;
    unsigned abandoned=seq;
    if(!finish()||job.done!=abandoned)return false;
    sceKernelDcacheInvalidateRange(&b,sizeof b);
    if(!intact(b)||!submit(pages[1])||!finish()||job.done==abandoned)return false;
    sceKernelDcacheInvalidateRange(&b,sizeof b);
    return intact(b)&&hashPage(b.data,pages[1].bytes)==sums[1];
}
#ifdef WAKE_TEST
static volatile bool suspended,awake;
static int powerEvent(int,int flags,void*){
    if(flags&PSP_POWER_CB_SUSPENDING)suspended=true;
    if((flags&PSP_POWER_CB_RESUME_COMPLETE)&&suspended)awake=true;
    return 0;
}
static bool wakeTrial(){
    if(!exercise(333,8))return false;
    int cb=sceKernelCreateCallback("bench_resume",powerEvent,nullptr);
    if(cb<0)return false;
    int slot=scePowerRegisterCallback(-1,cb);
    if(slot<0)return false;
    // No outstanding GE lists, audio thread or ME job at this point.
    LOG("READY SLEEP - POWER breve o circulo para cancelar\n");
    offline=true; // PSPLink may be gone on wake. Do not call host0 or stdout.
    if(scePowerUnlock(0)<0)return false;
    while(!awake){
        sceKernelDelayThreadCB(50000);
        SceCtrlData pad{};
        sceCtrlPeekBufferPositive(&pad,1);
        if(pad.Buttons&PSP_CTRL_CIRCLE)break;
    }
    int locked=scePowerLock(0);
    scePowerUnregisterCallback(slot);
    sceKernelDeleteCallback(cb);
    if(!awake||locked<0)return false;
    sceKernelDelayThread(500000);
    LOG("RESUME - comprobando ME\n");
    sceKernelDcacheWritebackInvalidateAll();
    if(!submit({})||!finish()||job.result!=1234||!discard())return false;
    LOG("ME ACK OK - reiniciando audio y GE\n");
    return exercise(scePowerGetCpuClockFrequencyInt(),8);
}
#endif
static bool avRun(){
    scePowerSetClockFrequency(333,333,166);
    sceKernelDelayThread(250000);
    if(meEasyMistRegisterTrigger(&trigger,(u32)pageTask)<0)return false;
    sceKernelDcacheWritebackInvalidateAll();
    if(!submit({})||!finish()||job.result!=1234||!discard())return false;
    LOG("ACK + DISCARD OK\n");
#ifdef WAKE_TEST
    return wakeTrial();
#else
    for(int mhz:{333,222,133,66,50}){
        scePowerSetClockFrequency(mhz,mhz,mhz/2);
        sceKernelDelayThread(250000);
        int actual=scePowerGetCpuClockFrequencyInt();
        LOG("PROFILE requested=%d actual=%d\n",mhz,actual);
        if(actual<mhz-1||actual>mhz+1||!exercise(actual,78))return false;
    }
    return true;
#endif
}
