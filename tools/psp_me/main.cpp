// Standalone PSPLink benchmark. MIST and me-core-mapper by mcidclan (MIT).
#include <pspkernel.h>
#include <psppower.h>
#include <pspdebug.h>
#include <cstdio>
#include <initializer_list>
#include <cstring>
#include <lz4.h>
#ifdef WITH_ME
#include <me-mist-easy.h>
#endif

PSP_MODULE_INFO("PageBench",0,1,0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);
PSP_MAIN_THREAD_STACK_SIZE_KB(128);
PSP_HEAP_SIZE_KB(1024);

constexpr unsigned cap=262144, chunk=16384;
alignas(64) static unsigned char bank[4194304];
struct alignas(64) Buffer { unsigned char data[cap]; unsigned char guard[64]; };
static Buffer a,b,reference;
struct Page {unsigned off,size,bytes;};
static Page pages[78];
static unsigned get16(const unsigned char* p){return p[0]+256u*p[1];}
static unsigned get32(const unsigned char* p){return get16(p)+(get16(p+2)<<16);}
static bool load(){
    int fd=sceIoOpen("host0:/tree_chunks.lz4",PSP_O_RDONLY,0);
    if(fd<0)return false;
    int len=sceIoLseek32(fd,0,PSP_SEEK_END);
    bool ok=len>=8+88*78 && unsigned(len)<=sizeof bank && sceIoLseek32(fd,0,PSP_SEEK_SET)==0 &&
        sceIoRead(fd,bank,len)==len;
    sceIoClose(fd);
    if(!ok || memcmp(bank,"DLZ2",4) || get32(bank+4)!=78)return false;
    unsigned end=8+88*78;
    for(int i=0;i<78;i++){
        auto* h=bank+8+88*i;
        unsigned w=get16(h+72),height=get16(h+74),off=get32(h+80),size=get32(h+84);
        if(memcmp(h+64,"GU01",4)||!w||!height||w>512||height>512||off!=end||
           size>unsigned(len)-off||size<=1024)return false;
        end+=size;
        pages[i]={off+1024,size-1024,w*height};
    }
    return end==unsigned(len);
}
static int decode(Page p,unsigned char* out){
    const auto* src=bank+p.off;
    unsigned n=(p.bytes+chunk-1)/chunk,pos=2*n;
    if(pos>p.size)return -1;
    for(unsigned k=0;k<n;k++){
        unsigned len=get16(src+2*k),offset=k*chunk;
        if(!len||len>p.size-pos)return -2;
        int bytes=p.bytes-offset<chunk?p.bytes-offset:chunk;
        int history=offset<65536?offset:65536;
        char* d=(char*)out+offset;
        if(LZ4_decompress_safe_usingDict((const char*)src+pos,d,len,bytes,
                history?d-history:nullptr,history)!=bytes)return -3;
        pos+=len;
    }
    return pos==p.size?int(n):-4;
}
static bool intact(const Buffer& buf){
    for(auto x:buf.guard)if(x!=0xa5)return false;
    return true;
}
static bool offline;
#define LOG(...) do{if(!offline){printf(__VA_ARGS__);fflush(stdout);}pspDebugScreenPrintf(__VA_ARGS__);}while(0)
static unsigned now(){return sceKernelGetSystemTimeLow();}
static unsigned sums[78];
static unsigned hashPage(const unsigned char* p,unsigned n){
    unsigned v=2166136261u;
    for(unsigned i=0;i<n;i++)v=(v^p[i])*16777619u;
    return v;
}
#ifndef WITH_ME
static bool baseline(int profile){
    unsigned total=0,peak=0,blocks=0;
    for(int i=0;i<78;i++){
        auto p=pages[i];
        unsigned start=now();
        int n=decode(p,a.data);
        sceKernelDcacheWritebackRange(a.data,p.bytes);
        unsigned dt=now()-start;
        if(n<0||!intact(a)||hashPage(a.data,p.bytes)!=sums[i])return false;
        blocks+=n;total+=dt;if(dt>peak)peak=dt;
    }
    LOG("CPU profile=%d cpu=%d bus=%d blocks=%u total_us=%u peak_us=%u\n",
        profile,scePowerGetCpuClockFrequencyInt(),scePowerGetBusClockFrequencyInt(),blocks,total,peak);
    return blocks==1234;
}
#endif
#ifdef WITH_ME
struct alignas(64) Job{ Page page; unsigned seq,done; int result; Buffer* dst; };
static Job job;
static MistTrigger trigger={MIST_SYSCALL_INDEX_13,&job};
MIST_TASK(pageTask,index,param,{
    meCoreDcacheInvalidateRange(param,64);
    Job* j=(Job*)param;
    if(j->page.bytes){
        meCoreDcacheInvalidateRange(j->dst,sizeof b);
        j->result=decode(j->page,j->dst->data);
        meCoreDcacheWritebackRange(j->dst,sizeof b);
    }else{
        j->result=1234;
    }
    j->done=j->seq;
    meCoreDcacheWritebackRange(param,64);
});
static unsigned seq;
static bool submit(Page p,Buffer* dst=&b){
    job={p,++seq,0,-1,dst};
    sceKernelDcacheWritebackInvalidateRange(&job,64);
    return meMistTrigger(&trigger)>=0;
}
static bool finish(){
    meEasyMistWait();
    sceKernelDcacheInvalidateRange(&job,64);
    return job.done==seq && job.result>0;
}
#ifdef AV_TEST
#include "av.h"
#else
static bool dual(int profile){
    unsigned serial=0,parallel=0,wait=0,peak=0;
    for(int i=0;i<78;i++){
        auto p=pages[i],q=pages[(i+1)%78];
        unsigned start=now();
        int n=decode(p,reference.data);
        int m=decode(q,a.data);
        sceKernelDcacheWritebackRange(reference.data,p.bytes);
        sceKernelDcacheWritebackRange(a.data,q.bytes);
        serial+=now()-start;
        if(n<0||m<0||hashPage(reference.data,p.bytes)!=sums[i])return false;
        memset(b.data,0x5a,p.bytes);
        sceKernelDcacheWritebackInvalidateRange(&b,sizeof b);
        start=now();
        if(!submit(p))return false;
        int k=decode(q,a.data);
        sceKernelDcacheWritebackRange(a.data,q.bytes);
        unsigned before=now();
        if(!finish())return false;
        unsigned end=now();
        parallel+=end-start;wait+=end-before;
        if(end-start>peak)peak=end-start;
        sceKernelDcacheInvalidateRange(&b,sizeof b);
        if(k!=m || job.result!=n || memcmp(reference.data,b.data,p.bytes) ||
           !intact(a)||!intact(b)||!intact(reference)||hashPage(a.data,q.bytes)!=sums[(i+1)%78]){
            LOG("Mismatch page=%d\n",i);return false;
        }
    }
    LOG("DUAL profile=%d cpu=%d bus=%d serial_us=%u parallel_us=%u wait_us=%u peak_us=%u\n",
        profile,scePowerGetCpuClockFrequencyInt(),scePowerGetBusClockFrequencyInt(),serial,parallel,wait,peak);
    return true;
}
#endif
#endif
static bool run(){
    int fd=sceIoOpen("host0:/pages.bin",PSP_O_RDONLY,0);
    if(fd<0)return false;
    int bytes=sceIoRead(fd,sums,sizeof sums);
    sceIoClose(fd);
    if(bytes!=sizeof sums||!load())return false;
    for(auto* v:{&a,&b,&reference})memset(v->guard,0xa5,64);
#ifdef AV_TEST
    return avRun();
#else
    for(int profile:{333,222,133,66,50}){
        scePowerSetClockFrequency(profile,profile,profile/2);
        sceKernelDelayThread(250000);
        int delta=scePowerGetCpuClockFrequencyInt()-profile;
        if(delta>1||delta< -1){LOG("SKIP %d\n",profile);continue;}
#ifdef WITH_ME
        if(profile==333){
            LOG("MIST init\n");
            if(meEasyMistRegisterTrigger(&trigger,(u32)pageTask)<0)return false;
            sceKernelDcacheWritebackInvalidateAll();
            if(!submit({})||!finish()||job.result!=1234)return false;
            LOG("MIST ack OK\n");
        }
        if(!seq||!dual(profile))return false;
#else
        if(!baseline(profile))return false;
#endif
    }
    return true;
#endif
}
int main(){
    pspDebugScreenInit();
    LOG("PageBench start\n");
    if(scePowerLock(0)<0){LOG("POWER LOCK FAILED\n");return 1;}
    bool ok=run();
    scePowerSetClockFrequency(333,333,166);
    scePowerUnlock(0);
    LOG("BENCH %s\n",ok?"OK":"FAILED");
#ifdef WAKE_TEST
    if(offline){
        pspDebugScreenPrintf("X: volver al menu\n");
        for(;;){
            SceCtrlData pad{};
            sceCtrlPeekBufferPositive(&pad,1);
            if(pad.Buttons&PSP_CTRL_CROSS)break;
            sceKernelDelayThread(50000);
        }
        sceKernelExitGame();
    }
#endif
    sceKernelSleepThread();
    return 0;
}
