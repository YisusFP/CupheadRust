#pragma once
// Live only. MIST and me-core-mapper by mcidclan (MIT).
// The worker never receives a pointer to volatile memory, a GE slot or a descriptor.
namespace tree_me {
struct alignas(64) Scratch {unsigned char input[144*1024],output[256*1024];};
enum Format : unsigned { RawLz4, RunChunks, DetailChunks };
struct alignas(64) Request {unsigned seq,done,size,bytes,ok; Scratch* scratch; Format format;};
static bool decodePage(Format format,const unsigned char* src,unsigned size,unsigned char* out,unsigned bytes){
    if(size<=1024 || !bytes || bytes>256*1024)return false;
    if(format==RunChunks)return unpack_tree(src,size,out,bytes,0,(bytes+16383)/16384);
    if(format==RawLz4)return LZ4_decompress_safe((const char*)src+1024,(char*)out,size-1024,bytes)==int(bytes);
    if(size<1040 || bytes!=256*1024)return false;
    unsigned offset=1040;
    for(unsigned i=0;i<4;++i){
        const auto* n=src+1024+4*i;
        unsigned length=n[0]|(unsigned(n[1])<<8)|(unsigned(n[2])<<16)|(unsigned(n[3])<<24);
        if(!length || length>size-offset)return false;
        char* dst=(char*)out+i*65536;
        if(LZ4_decompress_safe_usingDict((const char*)src+offset,dst,length,65536,
            i?dst-65536:nullptr,i?65536:0)!=65536)return false;
        offset+=length;
    }
    return offset==size;
}
static_assert(sizeof(Request)==64);
static Scratch* pool;
static Request req;
static MistTrigger trigger={MIST_SYSCALL_INDEX_13,&req};
MIST_TASK(worker,index,param,{
    meCoreDcacheInvalidateRange(param,64);
    Request* r=(Request*)param;
    auto& input=r->scratch->input;
    auto& output=r->scratch->output;
    meCoreDcacheInvalidateRange(input,sizeof input);
    meCoreDcacheInvalidateRange(output,sizeof output);
    r->ok=decodePage(r->format,input,r->size,output,r->bytes);
    meCoreDcacheWritebackRange(output,sizeof output);
    r->done=r->seq;
    meCoreDcacheWritebackRange(param,64);
});
static bool registered,active,pending;
static const SDL_Texture* owner;
static const char* label="STAGE_ME";
static unsigned seq,started,sent,hits,late,drops,cost;
static void fail(){
    treeMeFailed=true;
    active=false;
    owner=nullptr;
    std::printf("%s disabled seq=%u\n",label,seq);
}
static void poll(bool drain=false){
    if(!pending || treeMeFailed)return;
    sceKernelDcacheInvalidateRange(&req,64);
    if(!drain && req.done!=seq && perf::now()-started<250000)return;
    meEasyMistWait();
    sceKernelDcacheInvalidateRange(&req,64);
    pending=false;
    if(req.done!=seq || !req.ok){fail();return;}
    sceKernelDcacheInvalidateRange(pool->output,sizeof pool->output);
}
static void stop(){
    poll(true);
    // Quarantine the allocation if completion was not confirmed.
    if(pool && !treeMeFailed){free(pool);pool=nullptr;}
    active=false;
    owner=nullptr;
}
static void prepare(){
    stop();
    if(!treeMeEnabled || treeMeFailed || registered)return;
    if(meEasyMistRegisterTrigger(&trigger,(u32)worker)<0){fail();return;}
    sceKernelDcacheWritebackInvalidateAll();
    registered=true;
}
static void begin(bool available,bool tree){
    label=tree?"TREE_ME":"STAGE_ME";
    sent=hits=late=drops=cost=0;
    active=treeMeEnabled && available && registered && !treeMeFailed;
    std::printf("%s active=%u requested=%u\n",label,unsigned(active),unsigned(treeMeEnabled));
}
static bool ready(const SDL_Texture* t){return active && owner==t && !pending;}
static bool predict(const SDL_Texture* t,const unsigned char* src,unsigned size,unsigned bytes,Format format){
    if(!active || !src || size<=1024 || size>sizeof(Scratch::input) || !bytes || bytes>sizeof(Scratch::output))return false;
    // Allocate only after the stage has claimed its texture slots.
    if(!pool){
        constexpr unsigned budget=live_cache::heap-1024*1024-sizeof(Scratch)-4096;
        if(unsigned(mallinfo().uordblks)>budget){
            active=false;
            std::printf("%s CPU fallback: heap margin\n",label);
            return false;
        }
        pool=static_cast<Scratch*>(memalign(64,sizeof(Scratch)));
        if(!pool){
            active=false;
            std::printf("%s CPU fallback: allocation\n",label);
            return false;
        }
    }
    auto& input=pool->input;
    auto& output=pool->output;
    poll();
    if(!active)return false;
    if(pending)return true;
    if(owner==t)return false;
    if(owner)++drops;
    started=perf::now();
    memcpy(input,src,size);
    sceKernelDcacheWritebackRange(input,(size+63)&~63u);
    sceKernelDcacheWritebackInvalidateRange(output,sizeof output);
    req={++seq,0,size,bytes,0,pool,format};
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
    memcpy(dst,pool->output,bytes);
    ++hits;
    return true;
}
static void report(){
    std::printf("%s sent=%u hits=%u late=%u dropped=%u submit_us=%u failed=%u\n",
                label,sent,hits,late,drops,cost,unsigned(treeMeFailed));
}
}
