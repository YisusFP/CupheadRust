#pragma once
// Live only. MIST and me-core-mapper by mcidclan (MIT).
// The worker never receives a pointer to volatile memory, a GE slot or a descriptor.
namespace tree_me {
struct alignas(64) Request {unsigned seq,done,size,bytes,ok;};
static Request req;
alignas(64) static unsigned char input[144*1024], output[256*1024];
static MistTrigger trigger={MIST_SYSCALL_INDEX_13,&req};
MIST_TASK(worker,index,param,{
    meCoreDcacheInvalidateRange(param,64);
    Request* r=(Request*)param;
    meCoreDcacheInvalidateRange(input,sizeof input);
    meCoreDcacheInvalidateRange(output,sizeof output);
    r->ok=unpack_tree(input,r->size,output,r->bytes,0,(r->bytes+16383)/16384);
    meCoreDcacheWritebackRange(output,sizeof output);
    r->done=r->seq;
    meCoreDcacheWritebackRange(param,64);
});
static bool registered,active,pending;
static const SDL_Texture* owner;
static unsigned seq,started,sent,hits,late,drops,cost;
static void fail(){
    treeMeFailed=true;
    active=false;
    owner=nullptr;
    std::printf("TREE_ME disabled seq=%u\n",seq);
}
static void poll(bool drain=false){
    if(!pending || treeMeFailed)return;
    sceKernelDcacheInvalidateRange(&req,64);
    if(!drain && req.done!=seq && perf::now()-started<250000)return;
    meEasyMistWait();
    sceKernelDcacheInvalidateRange(&req,64);
    pending=false;
    if(req.done!=seq || !req.ok){fail();return;}
    sceKernelDcacheInvalidateRange(output,sizeof output);
}
static void stop(){
    poll(true);
    active=false;
    owner=nullptr;
}
static void begin(bool available){
    stop();
    sent=hits=late=drops=cost=0;
    if(treeMeEnabled && available && !treeMeFailed){
        if(!registered){
            if(meEasyMistRegisterTrigger(&trigger,(u32)worker)<0){fail();return;}
            sceKernelDcacheWritebackInvalidateAll();
            registered=true;
        }
        active=true;
    }
    std::printf("TREE_ME active=%u requested=%u\n",unsigned(active),unsigned(treeMeEnabled));
}
static bool ready(const SDL_Texture* t){return active && owner==t && !pending;}
static bool predict(const SDL_Texture* t,const unsigned char* src,unsigned size,unsigned bytes){
    if(!active || size>sizeof input || !bytes || bytes>sizeof output)return false;
    poll();
    if(!active)return false;
    if(pending)return true;
    if(owner==t)return false;
    if(owner)++drops;
    started=perf::now();
    memcpy(input,src,size);
    sceKernelDcacheWritebackRange(input,(size+63)&~63u);
    sceKernelDcacheWritebackInvalidateRange(output,sizeof output);
    req={++seq,0,size,bytes,0};
    sceKernelDcacheWritebackInvalidateRange(&req,64);
    if(meMistTrigger(&trigger)<0){fail();return false;}
    owner=t;pending=true;++sent;
    unsigned dt=perf::now()-started;
    cost+=dt;perf::frame.copy+=dt;
    return true;
}
static bool consume(const SDL_Texture* t,unsigned char* dst,unsigned bytes){
    if(!active || owner!=t)return false;
    poll();
    if(!active)return false;
    owner=nullptr;
    if(pending){++late;return false;}
    if(bytes!=req.bytes){fail();return false;}
    memcpy(dst,output,bytes);
    ++hits;
    return true;
}
static void report(){
    std::printf("TREE_ME sent=%u hits=%u late=%u dropped=%u submit_us=%u failed=%u\n",
                sent,hits,late,drops,cost,unsigned(treeMeFailed));
}
}
