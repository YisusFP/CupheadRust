#include "native.h"
#ifdef CUPHEAD_PSP_OPT
#include <malloc.h>
#include <initializer_list>
#include "live_cache.h"
#endif
#include "diagnostic.h"
#include "../../shared/render.h"
#include <pspgu.h>
#include <pspsuspend.h>
#include <psppower.h>
#include "boot_log.h"
#include <atomic>
#include <pspge.h>
#include <pspiofilemgr.h>
#include <pspkernel.h>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <lz4.h>
#include "prediction_policy.h"
#include "vector_copy.h"
namespace perf {unsigned hud_frame_us();}

#ifdef CUPHEAD_LIVE_ME
#include <me-mist-easy.h>
bool treeMeEnabled=false,treeMeFailed=false;
#endif
unsigned cache_misses, cache_errors;
namespace {
constexpr int pageBytes = 512*512, vramSlots = 5, ramSlots = 36;
constexpr int start = 2*512*272*2;
static_assert(start + vramSlots*pageBytes <= 2*1024*1024);
struct Slot {
    SDL_Texture* owner;
    unsigned stamp,bonus;
    bool mapPinned;
    bool openingPinned;
    bool inFlight; // Includes the CLUT, independent of LRU priority.
    alignas(64) uint32_t palette[256];
};
// The sixteen 8 KiB coin frames used to displace sixteen 256 KiB pages.
constexpr int smallBytes=8192, smallSlots=32, smallBase=vramSlots+ramSlots;
constexpr int spareSlot=smallBase+smallSlots, hudSlot=spareSlot+1;
constexpr int hudOffset=start+vramSlots*pageBytes, hudBytes=32*1024;
// The two pollen scratch strips occupy the final 128 KiB, outside all cache pages.
static_assert(hudOffset+hudBytes<=1920*1024);
#ifdef CUPHEAD_PSP_OPT
// The pollen scratch region is idle outside Cagney. Only the frog stage
// may map these two small sheets here. cache_reset fences the previous GE list.
constexpr int frogFirst=hudSlot+1, frogBytes=64*1024, frogOffset=1920*1024;
constexpr int liveBase=frogFirst+2, slotCount=liveBase+live_cache::maxPages;
static_assert(frogOffset+2*frogBytes<=2048*1024);
bool frogPool=false;
static_assert(slotCount<128);
// The GE needs each page contiguous, not the entire extension.
unsigned char* livePages[live_cache::maxPages]{};
static_assert(pageBytes==live_cache::page);
int liveCount=0;
bool treeLive=false,forestLive=false;
int liveX=0;
#ifdef CUPHEAD_LIVE
unsigned char* mapData=nullptr;
bool stageLive=false;
struct TreeCacheStats {
    unsigned mugEvicted, enemyEvicted, mugDecoded, enemyDecoded;
    unsigned mugUs, enemyUs;
    struct Miss {int x;const char* path;} misses[64];
    unsigned count;
    struct Replacement {int x; const char *oldPage, *newPage; bool predicted;} replaced[64];
    unsigned replacements;
} treeStats{};
bool treeEnemy(const char* path){return !strncmp(path,"assets/tree_en_",15);}
bool treeMug(const char* path){return !strncmp(path,"assets/mug/",11);}
SDL_Texture* treeSheet=nullptr;
#endif
#else
constexpr int slotCount=hudSlot+1;
#endif
Slot slots[slotCount];
bool forestCache=false;
alignas(64) unsigned char small[smallSlots][smallBytes];
// Boot with 28 RAM pages. Add up to eight only after the heap, audio
// and main thread are present, keeping at least 2 MiB free for the system.
constexpr int baseSlots=28;
alignas(64) unsigned char pages[baseSlots][pageBytes];
int packedSlots=0;
int activeSlots=vramSlots+baseSlots;
SceUID extraBlock=-1;
unsigned char* extra=nullptr;
alignas(64) unsigned char transfer[pageBytes];
SDL_Texture textures[704];
unsigned char uiKeys[704];
int count;
Slot* bound;
unsigned tick, async_started;
bool predictive=false;
unsigned predicted=0,usedEarly=0,unusedEarly=0;
unsigned candidates=0,budgetSkips=0,cardWarm=0,cardLate=0,decodeCount=0,decodeTime=0;
bool openingActive=false;
bool early[slotCount]{};
SDL_Texture* forecast=nullptr;
unsigned urgency=0;
struct Header { char magic[4]; uint16_t w,h,tw,th; uint32_t reserved; };
static_assert(sizeof(Header)==16);
#ifdef CUPHEAD_LIVE
#include "tree_unpack.h"
#endif
#ifdef CUPHEAD_LIVE_ME
#include "tree_me.h"
#endif
#include "devil_bank.h"
DevilBank devil_bank,playerBank,cardBank;
// The stage reserves at most 16 pages at the front. Store the player bank
// at the opposite end, before any texture has been assigned a slot.
constexpr int playerLimit=4;
static_assert(baseSlots-playerLimit>=16);
int playerSlots=0;
unsigned playerHits=0,playerFallback=0,cardHits=0,cardBytes=0;
// The callback only invalidates. The render thread owns the lock and bank.
std::atomic<unsigned> powerEpoch{0};
std::atomic<bool> powerReady{false};
unsigned loadedEpoch;
bool volatileHeld;
unsigned volatileBytes;
#include "isle_detail.h"
// Callback posts events only. I/O, GU and bank ownership stay on the main thread.
std::atomic<bool> sleeping{false}, woke{false}, resumeComplete{false};
// Only the callback writes these flags. RESUMING and COMPLETE describe
// the same wake, even if the main loop already consumed the first event.
bool announced=false;
int cache_power_event(int,int flags,void*){
    if(flags & PSP_POWER_CB_SUSPENDING){
        announced=false;
        resumeComplete.store(false);
        powerEpoch.store(powerEpoch.load()+1);
        sleeping.store(true);
    }
    if(flags & (PSP_POWER_CB_RESUMING | PSP_POWER_CB_RESUME_COMPLETE)){
        if(flags & PSP_POWER_CB_RESUME_COMPLETE)resumeComplete.store(true);
        if(!announced){
            announced=true;
            powerEpoch.store(powerEpoch.load()+1);
            woke.store(true);
        }
        sleeping.store(false);
    }
    return 0;
}
bool stale_bank(){ return volatileHeld && loadedEpoch!=powerEpoch.load(); }
void release_stage_bank(){
#ifdef CUPHEAD_LIVE_ME
    tree_me::stop();
#endif
    isleDetail.reset();
    devil_bank.close();
    if(volatileHeld)sceKernelVolatileMemUnlock(0);
    volatileHeld=false;
    volatileBytes=0;

}
struct CatalogEntry { char name[64]; Header header; };
static_assert(sizeof(CatalogEntry)==80);
// GUI1 on disk has padded 64-byte names. Store only actual names so the
// full index still fits the original 50 KiB, even with the HD atlases.
struct CatalogIndex { Header header; unsigned name; };
CatalogIndex catalog[1024];
char catalogNames[30*1024];
static_assert(sizeof catalog+sizeof catalogNames<=640*sizeof(CatalogEntry));
static bool readCatalog(FILE* f,unsigned n){
    if(n>sizeof catalog/sizeof *catalog)return false;
    unsigned used=0;
    CatalogEntry batch[8];
    for(unsigned i=0;i<n;){
        unsigned count=n-i>8?8:n-i;
        if(fread(batch,sizeof(CatalogEntry),count,f)!=count)return false;
        for(unsigned j=0;j<count;++j,++i){
            auto& entry=batch[j];
            if(!memchr(entry.name,0,sizeof entry.name))return false;
            unsigned bytes=strlen(entry.name)+1;
            if(bytes>sizeof catalogNames-used ||
               (i && strcmp(catalogNames+catalog[i-1].name,entry.name)>=0))return false;
            memcpy(catalogNames+used,entry.name,bytes);
            catalog[i]={entry.header,used};
            used+=bytes;
        }
    }
    return true;
}
unsigned catalogCount;
bool catalogTried;
bool lookup(const char* path,Header& h){
    if(!catalogTried){
        catalogTried=true;
        FILE* f=fopen("assets/gu.idx","rb");
        if(f){
            char tag[4]; uint32_t n;
            if(fread(tag,4,1,f)==1 && !memcmp(tag,"GUI1",4) && fread(&n,4,1,f)==1
                && readCatalog(f,n)) catalogCount=n;
#ifdef CUPHEAD_LIVE
            std::printf("GUINDEX loaded=%u\n",catalogCount);
#endif
            fclose(f);
        }
    }
    unsigned lo=0,hi=catalogCount;
    while(lo<hi){
        unsigned mid=(lo+hi)/2;
        int cmp=strcmp(path,catalogNames+catalog[mid].name);
        if(!cmp){h=catalog[mid].header;return true;}
        if(cmp<0)hi=mid;else lo=mid+1;
    }
    return false;
}
struct Pending {
    Header h;
    uint32_t palette[256];
    unsigned char image[pageBytes];
};
alignas(64) Pending pending;
SceUID fd=-1;
bool opening;
SDL_Texture* requested;
SDL_Texture* ready;

unsigned char* pixels(int i) {
#ifdef CUPHEAD_PSP_OPT
    if(i>=liveBase)return livePages[i-liveBase];
    if(i>=frogFirst)return (unsigned char*)sceGeEdramGetAddr()+frogOffset+(i-frogFirst)*frogBytes;
#endif
    if(i==hudSlot)return (unsigned char*)sceGeEdramGetAddr()+hudOffset;
    if(i==spareSlot)return reinterpret_cast<unsigned char*>(&pending);
    if(i>=smallBase) return small[i-smallBase];
    if (i>=vramSlots+baseSlots) return extra+(i-vramSlots-baseSlots)*pageBytes;
    if (i>=vramSlots) return pages[i-vramSlots];
    return (unsigned char*)sceGeEdramGetAddr()+start+i*pageBytes;
}

// While partial, a page has no texture owner and cannot be bound by the GE.
struct PartialPage {
    SDL_Texture* texture=nullptr;
    int slot=-1;
    unsigned done=0;
} partial;
unsigned sliced=0,finishedOnDemand=0;
bool read_page(SDL_Texture& t, int i,unsigned first=0) {
    auto& slot=slots[i];
    const int bytes=t.tw*t.th;
    unsigned copy_start=perf::now(), stored=bytes+1040, decode=0;
    if(ready==&t) {
        ++perf::frame.prefetched;
        memcpy(slot.palette,pending.palette,1024);
        copy_pixels(pixels(i),pending.image,bytes);
    } else {
        const bool inVram=i<vramSlots || i==hudSlot
#ifdef CUPHEAD_PSP_OPT
            || (i>=frogFirst && i<liveBase)
#endif
            ;
        auto dst=inVram ? transfer : pixels(i);
        if(stale_bank())return false;
        bool ok;
        if(t.path[0]=='#'){
            stored=0;
            const unsigned before=perf::now();
            if(!isleDetail.decode(t,slot.palette,dst,first))return false;
            decode=perf::now()-before;
            ok=true;
        }else if(!strncmp(t.path,"assets/mug/",11)){
#ifdef CUPHEAD_LIVE
            if(mapData)ok=cardBank.read(t,slot.palette,dst,stored,decode);
            else
#endif
            ok=playerBank.read(t,slot.palette,dst,stored,decode);
            if(ok)++playerHits;else ++playerFallback;
        }else{
            ok=devil_bank.read(t,slot.palette,dst,stored,decode,first);
            if(!ok && cardBank.read(t,slot.palette,dst,stored,decode)){
                ok=true;++cardHits;cardBytes+=stored;
            }
        }
        // Discard even a successful decode if sleep interrupted it.
        if(stale_bank())return false;
        if(!ok){
            FILE* file=fopen(t.path,"rb");
            if (!file) {perf::frame.io+=perf::now()-copy_start; return false;}
            Header h;
            ok=fread(&h,sizeof h,1,file)==1 && !memcmp(h.magic,"GU01",4)
                && h.tw==t.tw && h.th==t.th && h.w==t.w && h.h==t.h
                && fread(slot.palette,1024,1,file)==1 && fread(dst,bytes,1,file)==1;
            fclose(file);
        }
        const unsigned read_time=stored ? perf::now()-copy_start-decode : 0;
        perf::frame.io+=read_time;
        if(read_time>perf::frame.longest_read){
            perf::frame.longest_read=read_time;
            perf::frame.texture=t.path;
        }
        copy_start=perf::now();
        if (!ok) return false;
        if (inVram) copy_pixels(pixels(i),dst,bytes);
    }
    if(t.mugman){
        // Same remapping as assets.cpp, applied once to each T8 palette.
        for(auto& c:slot.palette){
            int r=c&255,g=(c>>8)&255,b=(c>>16)&255;
            if((c>>24)>=8 && r>70 && r>g+34 && r>b+34)
                c=(c&0xff000000u)|(b/2+12)|((g+(r-g)/2)<<8)|((r>245?255:r+10)<<16);
        }
    }
    sceKernelDcacheWritebackRange(pixels(i),bytes);
    sceKernelDcacheWritebackRange(slot.palette,1024);
    if(decode){++decodeCount;decodeTime+=decode;}
#ifdef CUPHEAD_LIVE
    if(treeLive && decode){
        if(treeMug(t.path)){++treeStats.mugDecoded;treeStats.mugUs+=decode;}
        if(treeEnemy(t.path)){++treeStats.enemyDecoded;treeStats.enemyUs+=decode;}
    }
#endif
    if(decode && !perf::frame.texture)perf::frame.texture=t.path;
    perf::frame.copy+=perf::now()-copy_start+decode;
    perf::frame.bytes+=stored;
    t.slot=i;
    slot.owner=&t;
    slot.bonus=0;
    if(predictive){
        if(!strncmp(t.path,"assets/weapons_",15))slot.bonus=180;
        else if(!strncmp(t.path,"assets/mug/",11) || !strncmp(t.path,"assets/cuphead_",15) ||
                !strncmp(t.path,"assets/actor_v1_",16))slot.bonus=100;
#ifdef CUPHEAD_PSP_OPT
        // Finite grace for recurring poses, never pin a slot or bypass GE fences.
        if((treeLive || forestLive) && (!strcmp(t.path,"assets/mug/v7a31bd70_5.gu") ||
                        !strcmp(t.path,"assets/mug/v7a31bd70_10.gu") ||
                        !strcmp(t.path,"assets/cuphead_atlas_1.gu") ||
                        !strcmp(t.path,"assets/cuphead_atlas_2.gu")))
            slot.bonus=720;
        if(treeLive && (!strcmp(t.path,"assets/mug/v7a31bd70_4.gu") ||
                        !strcmp(t.path,"assets/mug/v7a31bd70_11.gu")))
            slot.bonus=1200;
#endif
        // Cache age counts texture touches, not frames. Give only the four
        // frequently evicted effect sheets a longer, still finite grace.
        if(isleDetail.size && isleDetail.level==LEVEL_FROGS &&
           (!strcmp(t.path,"assets/cuphead_atlas_1.gu") || !strcmp(t.path,"assets/cuphead_atlas_2.gu") ||
            !strcmp(t.path,"assets/weapons_atlas_0.gu") || !strcmp(t.path,"assets/weapons_atlas_1.gu")))
            slot.bonus=1100;
#ifdef CUPHEAD_PSP_OPT
        // Keep a short history of repeated player effects through the
        // two actors' animation cycles. Units are binds, not milliseconds.
        if(frogPool && (!strcmp(t.path,"assets/cuphead_atlas_0.gu") ||
                        !strcmp(t.path,"assets/cuphead_atlas_1.gu") ||
                        !strcmp(t.path,"assets/cuphead_atlas_2.gu") ||
                        !strcmp(t.path,"assets/mug/v7a31bd70_5.gu") ||
                        !strcmp(t.path,"assets/mug/v7a31bd70_10.gu")))
            slot.bonus=6000;
#endif
    }
    return true;
}

bool prefer_slot(const Slot& candidate,const Slot& best) {
    if(candidate.inFlight!=best.inFlight)return !candidate.inFlight;
    if(candidate.openingPinned!=best.openingPinned)return !candidate.openingPinned;
    if(candidate.mapPinned!=best.mapPinned)return !candidate.mapPinned;
    if(bool(candidate.owner)!=bool(best.owner))return !candidate.owner;
    if(predictive){
        unsigned a=eviction_age(tick,candidate.stamp,candidate.bonus);
        unsigned b=eviction_age(tick,best.stamp,best.bonus);
        if(a!=b)return a>b;
    }
    return candidate.stamp<best.stamp;
}

bool resident(SDL_Texture& t,bool drawing,bool slice=false) {
    if(drawing){if(t.slot<0) ++perf::frame.misses; else ++perf::frame.hits;}
    if(t.slot<0) {
        const bool tiny=t.tw*t.th<=smallBytes;
        int i=-1;
        const bool resume=partial.texture==&t;
        auto consider=[&](int j){
            if(partial.slot==j || (slice && j<vramSlots))return;
            if(i<0 || prefer_slot(slots[j],slots[i]))i=j;
        };
        if(resume)i=partial.slot;
        else if(tiny){
            for(int j=smallBase;j<smallBase+smallSlots;++j)consider(j);
#ifdef CUPHEAD_PSP_OPT
        }else if(frogPool && t.tw*t.th<=frogBytes && !strcmp(t.path,"assets/frogs_slot.gu")){
            consider(frogFirst);
        }else if(frogPool && t.tw*t.th<=frogBytes && !strcmp(t.path,"assets/frogs_slot_flash.gu")){
            consider(frogFirst+1);
        }else if(frogPool && t.tw*t.th<=hudBytes && !strcmp(t.path,"assets/hud_atlas.gu")){
            consider(hudSlot);
#endif
        }else if(forestCache && t.tw*t.th<=hudBytes && !strcmp(t.path,"assets/hud_atlas.gu")){
            consider(hudSlot);
        }else{
            for(int j=0;j<activeSlots;++j){
                if(j>=vramSlots && j<vramSlots+packedSlots)continue;
                if(j>=vramSlots+baseSlots-playerSlots && j<vramSlots+baseSlots)continue;
                consider(j);
            }
            if(forestCache)consider(spareSlot);
#ifdef CUPHEAD_PSP_OPT
            for(int j=0;j<liveCount;++j)consider(liveBase+j);
#endif
        }
        if(i<0)return false;
        auto& slot=slots[i];
        if(slot.inFlight){
            if(!drawing){++perf::frame.deferred;return false;}
            ++perf::frame.slot_waits;
            gu_flush();
            if(slot.inFlight)return false;
        }
        if(slot.openingPinned && !drawing)return false;
        slot.openingPinned=false;
        if(bound==&slot) bound=nullptr;
        if(early[i]){++unusedEarly;early[i]=false;}
#ifdef CUPHEAD_LIVE
        if(treeLive && slot.owner){
            if(liveX>=9900 && liveX<11200 && treeStats.replacements<64)
                treeStats.replaced[treeStats.replacements++]={liveX,slot.owner->path,t.path,!drawing};
            treeStats.mugEvicted+=treeMug(slot.owner->path);
            treeStats.enemyEvicted+=treeEnemy(slot.owner->path);
        }
#endif
        if(slot.owner) slot.owner->slot=-1;
        slot.owner=nullptr;
        slot.stamp=0;
        const unsigned first=resume?partial.done:0;
        if(resume)partial={};
#ifdef CUPHEAD_LIVE
        if(slice && (treeLive || forestLive) && devil_bank.chunked()){
            if(
#ifdef CUPHEAD_LIVE_ME
               !tree_me::ready(&t) &&
#endif
               first+1<unsigned((t.tw*t.th+16383)/16384)){
                const unsigned start=perf::now();
                bool ok=devil_bank.chunk(t,pixels(i),first);
                const unsigned cost=perf::now()-start;
                perf::frame.copy+=cost;decodeTime+=cost;
                if(ok){partial={&t,i,first+1};++sliced;}
                else ++perf::frame.errors;
                return false;
            }
        }else
#endif
        if(slice && first<3){
            const unsigned start=perf::now();
            bool ok=isleDetail.chunks(t,pixels(i),first,first+1);
            const unsigned cost=perf::now()-start;
            perf::frame.copy+=cost;decodeTime+=cost;
            if(ok){partial={&t,i,first+1};++sliced;}
            else ++perf::frame.errors;
            return false;
        }
        if(first && drawing)++finishedOnDemand;
        if(!read_page(t,i,first)) { ++perf::frame.errors; ++cache_errors; return false; }
#ifdef CUPHEAD_LIVE
        if(drawing && treeLive && treeStats.count<64 &&
           ((liveX>=1480 && liveX<1700) || (liveX>=8400 && liveX<10580) || (liveX>=19900 && liveX<20100)))
            treeStats.misses[treeStats.count++]={liveX,t.path};
#endif
        if(drawing) ++cache_misses;
    }
    if(drawing && early[t.slot]){early[t.slot]=false;++usedEarly;}
    slots[t.slot].stamp=++tick;
    return true;
}
}

// Una sola lectura anticipada. Se publica entre listas GU, nunca mientras el GE lee el destino.
bool poll_page() {
    if(fd<0) return true;
    SceInt64 bytes=0;
    const int result=sceIoPollAsync(fd,&bytes);
    if(result>0) return false;
    if(opening) {
        opening=false;
        // The texture descriptor and its path remain stable until cache_reset.
        if(result==0 && bytes>=0 && requested->slot<0 &&
           sceIoReadAsync(fd,&pending,1040+requested->tw*requested->th)>=0) return false;
        sceIoClose(fd);
        fd=-1;
        return true;
    }
    sceIoClose(fd);
    fd=-1;
    perf::frame.async_us+=perf::now()-async_started;
    auto* t=requested;
    const auto& h=pending.h;
    if(result==0 && bytes==1040+t->tw*t->th && !memcmp(h.magic,"GU01",4)
       && h.tw==t->tw && h.th==t->th && h.w==t->w && h.h==t->h && t->slot<0) {
        ready=t;
        resident(*t,false);
        ready=nullptr;
    }
    return true;
}

#ifdef CUPHEAD_LIVE_ME
// A completed boss prediction stays private until the render thread owns a slot.
// Scene changes drain it in release_stage_bank before descriptors are recycled.
static bool boss_submit(SDL_Texture* t){
    if(!stageLive || treeLive || forestLive || !tree_me::active || stale_bank() ||
       tree_me::owner || tree_me::pending || partial.texture || fd>=0)return false;
    return t->path[0]=='#' ? isleDetail.predictME(*t) : devil_bank.waitPrediction(*t);
}
bool live_finish_boss_page(){
    if(!stageLive || forestLive || treeLive || !tree_me::active || stale_bank())return false;
    tree_me::poll();
    auto* t=const_cast<SDL_Texture*>(tree_me::owner);
    if(!t)return false;
    if(tree_me::pending)return true;
    if(t->slot>=0 || (t->path[0]=='#' && !isleDetail.enabled)){
        tree_me::owner=nullptr;
        ++tree_me::drops;
        return false;
    }
    if(resident(*t,false)){early[t->slot]=true;++predicted;}
    return true;
}
#endif

bool queue_page(Sprite sprite,bool asyncOpen) {
    if(forestCache)return false;
    auto t=sprite.tex;
    if(!t) return false;
    if(t->slot>=0) {
        if(asyncOpen) slots[t->slot].stamp=++tick;
        return false;
    }
    if(!stale_bank() && devil_bank.cached(t->path)){
#ifdef CUPHEAD_LIVE_ME
        if(boss_submit(t))return true;
#endif
        // Called between lists. Decode at most one anticipated page per frame.
        resident(*t,false);
        return true;
    }
    async_started=perf::now();
    fd=asyncOpen?sceIoOpenAsync(t->path,PSP_O_RDONLY,0):sceIoOpen(t->path,PSP_O_RDONLY,0);
    if(!asyncOpen) perf::frame.io+=perf::now()-async_started;
    if(fd<0) return false;
    requested=t;
    opening=asyncOpen;
    if(opening) return true;
    if(sceIoReadAsync(fd,&pending,1040+t->tw*t->th)>=0) return true;
    sceIoClose(fd);
    fd=-1;
    return false;
}

bool queue_page(Sprite sprite) { return queue_page(sprite,false); }

void register_cache_power_callback(){
    int cb=sceKernelCreateCallback("GU cache power",cache_power_event,nullptr);
    if(cb<0)return;
    if(scePowerRegisterCallback(-1,cb)<0){sceKernelDeleteCallback(cb);return;}
    powerReady.store(true);
}

// Only the compressed copy lives here. GE reads normal RAM/VRAM exclusively.
void open_stage_bank(const char* path){

#ifdef CUPHEAD_PSP_OPT
    frogPool=!strcmp(path,"assets/frogs.lz4");
    forestLive=!strcmp(path,"assets/forest.lz4");
    treeLive=!strcmp(path,"assets/tree.lz4");
#endif
#ifdef CUPHEAD_LIVE
    stageLive=true;
    const bool tryChunks=forestLive || treeLive;
#ifdef CUPHEAD_LIVE_ME
    // Complete the one-time ME startup before filling volatile RAM.
    tree_me::prepare();
#endif
    devil_bank.open(forestLive?"host0:/forest_chunks.lz4":tryChunks?"host0:/tree_chunks.lz4":path);
#else
    devil_bank.open(path);
#endif
    loadedEpoch=powerEpoch.load();
    int capacity=0;
    void* ptr=nullptr;
    int rc=powerReady.load()?sceKernelVolatileMemTryLock(0,&ptr,&capacity):-1;
    unsigned bytes=0;
    if(rc==0){
        volatileHeld=true;
        if(ptr && capacity>0)
            bytes=devil_bank.preload(static_cast<unsigned char*>(ptr),capacity);
#ifdef CUPHEAD_LIVE
#ifdef CUPHEAD_LIVE_ME
        if(tryChunks && bytes && devil_bank.chunked() && !stale_bank()){
            bool ok=devil_bank.checkFinishPages(transfer);
            std::printf("%s verified=%u\n",forestLive?"FOREST_FINISH":"TREE_FINISH",unsigned(ok));
            if(!ok)bytes=0;
        }
#endif
        if(tryChunks && !bytes && ptr && capacity>0 && !stale_bank()){
            devil_bank.open(path);
            bytes=devil_bank.preload(static_cast<unsigned char*>(ptr),capacity);
        }
#endif
        if(!bytes || stale_bank()){
            release_stage_bank();

            devil_bank.open(path);
            bytes=0;
        }
    }
    // Preserve the original RAM fallback only for the two small boss banks.
    if(!bytes && !packedSlots && (!strcmp(path,"assets/slime.lz4") || !strcmp(path,"assets/flower.lz4"))
       && tick==0){
        unsigned used=devil_bank.preload(reinterpret_cast<unsigned char*>(&pages),16*pageBytes);
        packedSlots=(used+pageBytes-1)/pageBytes;
    }
    if(bytes && !strcmp(path,"assets/devil.lz4") && !stale_bank()){
        char detail[64];
        snprintf(detail,sizeof detail,"devil extra RAM=%u",devil_bank.warm_attacks());
        boot_log(detail);
    }
    volatileBytes=bytes;
    if(bytes && !stale_bank()){
        const char* paths[]={"assets/veggies.lz4","","assets/slime.lz4","assets/frogs.lz4","assets/flower.lz4","assets/blimp.lz4"};
        const unsigned startOffset=(bytes+63u)&~63u;
        if(startOffset<=unsigned(capacity)){
            for(unsigned i=0;i<6;++i)if(!strcmp(path,paths[i])){
                isleDetail.open(i,static_cast<unsigned char*>(ptr)+startOffset,capacity-startOffset);
                if(isleDetail.size)volatileBytes+=isleDetail.stats[i].moved;
            }
        }
    }
    if(bytes && fd<0 && !strcmp(path,"assets/forest.lz4"))forestCache=true;
#ifdef CUPHEAD_LIVE
    if(tryChunks && rc!=0)devil_bank.open(path);
#ifdef CUPHEAD_LIVE_ME
    tree_me::begin(bytes && !stale_bank() && (!tryChunks || devil_bank.chunked()),treeLive);
    std::printf("STAGE_BANK path=%s chunks=%u bytes=%u\n",path,unsigned(devil_bank.chunked()),bytes);
#endif
    if(treeLive)std::printf("TREE_BANK chunks=%u bytes=%u\n",unsigned(devil_bank.chunked()),bytes);
#endif
#ifdef CUPHEAD_PSP_OPT
    if(treeLive && can_reuse_pending(bytes,fd,ready!=nullptr,stale_bank()))forestCache=true;
#endif
    char msg[80];
    snprintf(msg,sizeof msg,"%.23s volatile=%u capacity=%d rc=%d",path,bytes,capacity,rc);
    boot_log(msg);
}
bool stage_in_ram(){return volatileHeld || packedSlots!=0;}

// Never reload a retired level on wake. Drop its lock between GU frames.
bool wait_for_resume(volatile bool& running){
    if(sleeping.load()){
        if(volatileHeld)release_stage_bank();
        while(running && sleeping.load())sceKernelDelayThread(10000);
    }
    if(!woke.exchange(false))return false;
    // COMPLETE can arrive late or be omitted. Never block indefinitely on it.
    const unsigned began=perf::now();
    for(int n=0;n<25 && running && !resumeComplete.load();++n)sceKernelDelayThread(10000);
    // Probe a real asset before reopening audio and filling the map cache.
    bool ready=false;
    for(int n=0;n<30 && running;++n){
        int probe=sceIoOpen("assets/world1_sprites/w1_water_atlas_0.gu",PSP_O_RDONLY,0);
        if(probe>=0){
            char tag[4];
            ready=sceIoRead(probe,tag,4)==4 && !memcmp(tag,"GU01",4);
            sceIoClose(probe);
            if(ready)break;
        }
        sceKernelDelayThread(50000);
    }
    char msg[80];
    snprintf(msg,sizeof msg,"wake: complete=%d storage=%d wait_us=%u",int(resumeComplete.load()),int(ready),perf::now()-began);
    boot_log(msg);
    return true;
}

void release_map_pages(){
    for(auto& slot:slots)slot.mapPinned=false;
}
bool protect_map_page(Sprite sprite){
    auto* t=sprite.tex;
    if(!t || !resident(*t,false))return false;
    slots[t->slot].mapPinned=true;
    return true;
}
void cache_ge_finished(){
    for(auto& s:slots)s.inFlight=false;
    bound=nullptr;
}

void finish_pending_page(){
    if(fd>=0) {
        SceInt64 bytes;
        sceIoWaitAsync(fd,&bytes);
        sceIoClose(fd);
        fd=-1;
    }
    opening=false;
    requested=nullptr;
}

void open_fast_pages(bool mug,bool plane,bool predict){
    predictive=predict;
    if(tick || playerSlots)return;
    cardBank.open("assets/cards_v1.lz4");
    if(!mug)return;
    const int n=plane?2:4;
    playerBank.open(plane?"assets/mm_plane_v1.lz4":"assets/mm_foot_v1.lz4");
    auto* dst=reinterpret_cast<unsigned char*>(&pages)+(baseSlots-n)*pageBytes;
    if(playerBank.preload(dst,n*pageBytes))playerSlots=n;
    else playerBank.close();
}

#ifdef CUPHEAD_PSP_OPT
namespace {
void allocate_live_pages(unsigned requested){
    if(livePages[0] || !requested)return;
    // Recheck the reserve after each allocation (alignment and allocator overhead).
    const unsigned count=live_cache::pages(requested,mallinfo().uordblks);
    for(unsigned i=0;i<count;++i){
        if(!live_cache::fits(pageBytes+128,mallinfo().uordblks))break;
        auto* page=static_cast<unsigned char*>(memalign(64,pageBytes));
        if(!page)break;
        livePages[i]=page;
        ++liveCount;
    }
}
}
#ifdef CUPHEAD_LIVE
SDL_Texture* live_tree_sheet(){return treeSheet;}
static void load_tree_sheet(){
    // Reserve one of the existing LIVE slots, never read host0 during play.
    if(liveCount<2 || treeSheet)return;
    const char* path="host0:/tree_bg_v1.gu";
    SceIoStat st{};
    if(sceIoGetstat(path,&st)<0 || st.st_size!=1040+512*256)return;
    auto* t=load_sprite(nullptr,path).tex;
    if(!t || t->tw!=512 || t->th!=256 || t->w!=512 || t->h!=256)return;
    const int i=liveBase+liveCount-1;
    if(slots[i].owner || slots[i].inFlight || !read_page(*t,i))return;
    --liveCount;
    treeSheet=t;
    std::printf("TREE_BG holes=50 sides=75\n");
}
#endif
void warm_live_foot_poses();
void live_expand_level(unsigned id){
    // Keep extra slots outside the packed banks and the small/GE pools.
    switch(id){
    case LEVEL_FOREST: allocate_live_pages(16);break;
    case LEVEL_TREE:
        allocate_live_pages(10);
#ifdef CUPHEAD_LIVE
        load_tree_sheet();
#endif
        break;
    case LEVEL_FROGS: allocate_live_pages(8);break;
#ifdef CUPHEAD_LIVE
    case LEVEL_FLOWER: allocate_live_pages(13);break;
#else
    case LEVEL_FLOWER: allocate_live_pages(8);break;
#endif
    case LEVEL_BLIMP: allocate_live_pages(3);break;
    case LEVEL_SLIME: case LEVEL_VEGGIES:
        allocate_live_pages(8);
        if(liveCount>=7)warm_live_foot_poses();
        break;
    case LEVEL_DEVIL: allocate_live_pages(2);break;
    case LEVEL_MAUSOLEUM: case LEVEL_SHMUP_TUTORIAL: case LEVEL_DICE_GATE:
        allocate_live_pages(3);break;
    default:return;
    }
#ifdef CUPHEAD_LIVE
    std::printf("CACHE level=%u extra=%d\n",id,liveCount);
#endif
}
#ifdef CUPHEAD_LIVE
void live_map_bank(){
    if(mapData || livePages[0])return;
    // No volatile RAM. Complete the USB read before drawing, keep no host file open.
    const char* path="host0:/map_live.lz4";
    SceIoStat st{};
    if(sceIoGetstat(path,&st)>=0 && st.st_size>8 && st.st_size<=3584*1024){
        const unsigned bytes=unsigned(st.st_size);
        if(live_cache::fits(bytes,mallinfo().uordblks)){
            mapData=static_cast<unsigned char*>(memalign(64,bytes));
            if(mapData){
                cardBank.open(path);
                if(cardBank.preload(mapData,bytes)!=bytes){
                    cardBank.close();free(mapData);mapData=nullptr;
                }
            }
        }
    }
    allocate_live_pages(8);
    std::printf("CACHE map=%d extra=%d\n",mapData!=nullptr,liveCount);
}
#endif
#endif
void cache_reset() {
    for(auto& s:slots)if(s.inFlight){gu_flush();break;}
    release_map_pages();
    forestCache=false;
    packedSlots=0;
    playerBank.close();cardBank.close();
    partial={};sliced=finishedOnDemand=0;
    predictive=false;forecast=nullptr;openingActive=false;
    candidates=budgetSkips=cardWarm=cardLate=decodeCount=decodeTime=0;
    memset(early,0,sizeof early);
    vectorBytes=predicted=usedEarly=unusedEarly=0;
    playerSlots=0;
    playerHits=playerFallback=cardHits=cardBytes=0;
    release_stage_bank();
    finish_pending_page();
    for(auto& s: slots) {
        if(s.owner) s.owner->slot=-1;
        s.owner=nullptr;
        s.openingPinned=false;
        s.stamp=0;
    }
#ifdef CUPHEAD_PSP_OPT
    // After finishing the GE list, invalidating owners and closing the bank.
    frogPool=false;
    treeLive=forestLive=false;
#ifdef CUPHEAD_LIVE
    stageLive=false;treeStats={};
    treeSheet=nullptr;
    free(mapData);mapData=nullptr;
#endif
    // treeSheet may own a page beyond liveCount.
    for(auto& page:livePages){free(page);page=nullptr;}
    liveCount=0;
#endif
    bound=nullptr;
    tick=0;
    cache_misses=0;
}

void report_fast_pages(){
#ifdef CUPHEAD_LIVE
#ifdef CUPHEAD_LIVE_ME
    if(stageLive)tree_me::report();
#endif
    if(treeLive){
#ifdef CUPHEAD_LIVE_ME
        for(unsigned i=0;i<treeStats.replacements;++i){
            const auto& e=treeStats.replaced[i];
            std::printf("TREE_REPLACE x=%d old=%s new=%s background=%d\n",e.x,e.oldPage,e.newPage,int(e.predicted));
        }
        for(unsigned i=0;i<treeStats.count;++i)
            std::printf("TREE_MISS x=%d page=%s\n",treeStats.misses[i].x,treeStats.misses[i].path);
#endif
        std::printf("TREE_CACHE spare=%u mug_evicted=%u enemy_evicted=%u mug_decodes=%u enemy_decodes=%u mug_us=%u enemy_us=%u slices=%u demand=%u\n",
            unsigned(forestCache),treeStats.mugEvicted,treeStats.enemyEvicted,
            treeStats.mugDecoded,treeStats.enemyDecoded,treeStats.mugUs,treeStats.enemyUs,sliced,finishedOnDemand);
        std::fflush(stdout);
    }
#endif
    if(auto* log=fopen("opening-gu.csv","a")){
        if(fseek(log,0,SEEK_END)==0 && ftell(log)==0)
            fprintf(log,"card_warm,card_late,candidates,budget_skips,predictions,used,decode_count,decode_us,slices,finished_on_demand\n");
        fprintf(log,"%u,%u,%u,%u,%u,%u,%u,%u,%u,%u\n",cardWarm,cardLate,candidates,budgetSkips,predicted,usedEarly,decodeCount,decodeTime,sliced,finishedOnDemand);
        fclose(log);
    }
    if(auto* log=fopen("forecast-gu.csv","a")){
        if(fseek(log,0,SEEK_END)==0 && ftell(log)==0)
            fprintf(log,"predicted,drawn,evicted_unused,vfpu_bytes\n");
        fprintf(log,"%u,%u,%u,%u\n",predicted,usedEarly,unusedEarly,vectorBytes);
        fclose(log);
    }
    FILE* f=fopen("fast-pages.csv","a");
    if(!f)return;
    if(fseek(f,0,SEEK_END)==0 && ftell(f)==0)
        fprintf(f,"player_slots,player_ram_decodes,player_fallbacks,ui_decodes,ui_read_bytes\n");
    fprintf(f,"%d,%u,%u,%u,%u\n",playerSlots,playerHits,playerFallback,cardHits,cardBytes);
    fclose(f);
}
void invalidate_texture_binding(){bound=nullptr;}
void cache_frame() {
    forecast=nullptr;urgency=0;
    bound=nullptr;

}

// Read the alpha of an already warmed GU_PSM_T8 texel. The swizzle uses
// 16-byte by 8-row blocks (pack.py). Never perform I/O for a mask sample.
bool cache_opaque(const SDL_Texture* t,int u,int v){
    if(!t || t->slot<0 || u<0 || v<0 || u>=t->tw || v>=t->th)return false;
    const int offset=(v/8)*t->tw*8+(u/16)*128+(v%8)*16+u%16;
    return (slots[t->slot].palette[pixels(t->slot)[offset]]>>24)>=100;
}

bool cache_bind(SDL_Texture* t) {
    if(!resident(*t,true)) return false;
    auto& slot=slots[t->slot];
    slot.inFlight=true;
    if(bound!=&slot) {
        sceGuClutLoad(32,slot.palette);
        sceGuTexImage(0,t->tw,t->th,t->tw,pixels(t->slot));
        bound=&slot;
    }
    return true;
}

// A completed intro can yield its pages to the next read. Keep them resident
// until a replacement actually arrives, including for an immediate retry.
void deprioritize_page(Sprite sprite){
    if(sprite.tex && sprite.tex->slot>=0) slots[sprite.tex->slot].stamp=0;
}

void warm_page(Sprite sprite) {
    if(sprite.tex) resident(*sprite.tex,false);
}

Sprite load_sprite(SDL_Renderer*, const char* path, SDL_BlendMode mode, bool mug) {
    char name[64];
    if(snprintf(name,sizeof name,"%s",path)>=(int)sizeof name) return {};
    char* dot=strrchr(name,'.');
    if (!dot || dot-name>60) return {};
    strcpy(dot,".gu");
    for (int i=0;i<count;++i) {
        auto& t=textures[i];
        if(mug==t.mugman && !strcmp(name,t.path)) return {&t,t.w,t.h};
    }
    if(count>=704) { ++cache_errors; return {}; }
    Header h={};
    if(!lookup(name,h)){
        FILE* file=fopen(name,"rb");
        if(file) { if(fread(&h,sizeof h,1,file)!=1) h={}; fclose(file); }
    }
    if(memcmp(h.magic,"GU01",4) || !h.w || !h.h || h.tw>512 || h.th>512 ||
       h.tw<16 || h.th<8 || (h.tw&(h.tw-1)) || (h.th&(h.th-1))) {
        ++cache_errors;
        return {};
    }
    auto& t=textures[count++];
    strcpy(t.path,name);
    t.w=h.w; t.h=h.h; t.tw=h.tw; t.th=h.th; t.slot=-1;
    t.u_scale=float(h.tw)/h.w;t.v_scale=float(h.th)/h.h;
    t.crop={0,0,h.w,h.h};
    t.color={255,255,255,255};
    t.mode=mode;
    t.mugman=mug;
    extern unsigned char menu_group(const char*);
    uiKeys[count-1]=menu_group(name);
    extern void mug_tag(int,const char*);
    mug_tag(count-1,name);
    return {&t,t.w,t.h};
}
void free_sprite(Sprite& sprite) { sprite={}; }
void cache_expand() {
    if(extraBlock>=0) return;
    const int reserve=2*1024*1024;
    for(int n=ramSlots-baseSlots;n>0;--n) {
        const int bytes=n*pageBytes;
        if(sceKernelMaxFreeMemSize()<SceSize(bytes+reserve)) continue;
        SceUID id=sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER,"gu_pages",
                                               PSP_SMEM_Low,bytes,nullptr);
        if(id<0) continue;
        extra=(unsigned char*)sceKernelGetBlockHeadAddr(id);
        if(!extra) {sceKernelFreePartitionMemory(id);continue;}
        extraBlock=id;
        activeSlots=vramSlots+baseSlots+n;
        break;
    }
}
void gu_release() {
    cache_reset();
    count=0;
    if(extraBlock>=0) sceKernelFreePartitionMemory(extraBlock);
    extraBlock=-1;
    extra=nullptr;
    activeSlots=vramSlots+baseSlots;
}

#ifdef CUPHEAD_LIVE
unsigned live_texture_count(){ return count; }
unsigned live_slot_count(){
    unsigned n=0;
    for(const auto& slot:slots)if(slot.owner)++n;
    return n;
}
#endif
unsigned hud_volatile_kib(){return volatileBytes/1024;}
unsigned hud_vram_kib(){
#ifdef CUPHEAD_PSP_OPT
    if(frogPool)return (hudOffset+hudBytes+2*frogBytes)/1024;
#endif
    return (hudOffset+(forestCache?hudBytes:0))/1024;
}

bool isle_detail_enabled(){return isleDetail.enabled;}
void toggle_isle_detail(){isleDetail.enabled=!isleDetail.enabled;}
void tag_isle_sprite(SDL_Texture* t,const char* name,int page){
    if(!isleDetail.size || !t)return;
    const char* groups[]={"potato","onion","carrot","slime","frogs","frogs_morph","blimp","flower"};
    for(unsigned i=0;i<8;++i)if(!strcmp(name,groups[i])){
        isleDetail.tags[t-textures]=(i+1)*256+page;
        return;
    }
}
// Forecast only a page already backed by RAM. Resolve the exact enhanced
// tile used by bind_isle_sprite, not a redundant low-resolution atlas.
void forecast_pose(const Sprite* pages,const SpriteFrame& f,unsigned priority){
    if(!predictive || priority<=urgency || !pages)return;
    auto* base=pages[f.page].tex;
    if(!base || uintptr_t(base)<uintptr_t(textures) || uintptr_t(base)>=uintptr_t(textures+count))return;
    SDL_Rect rect={f.x,f.y,f.w,f.h};
    auto* detail=isleDetail.find(isleDetail.tags[base-textures],rect,false);
    auto* t=detail?detail:base;
#ifdef CUPHEAD_PSP_OPT
    // Both frogs can draw a different page next frame. Protect a predicted
    // hit from being picked as the victim of the other frog's prefetch.
    if(frogPool && t->slot>=0 && priority>=2)slots[t->slot].stamp=tick;
#endif
    if(t->slot>=0 || (!detail && !devil_bank.cached(t->path)))return;
    forecast=t;urgency=priority;++candidates;
}
bool spend_prediction(){
    if(partial.texture){
        if(!isleDetail.size || !isleDetail.enabled || stale_bank()){partial={};return false;}
        forecast=partial.texture;
    }
    if(!predictive || fd>=0 || stale_bank() ||
       !allow_prediction(perf::hud_frame_us(),perf::frame.copy,perf::frame.io,perf::frame.misses)){
        if(forecast)++budgetSkips;
        return false;
    }
    if(!forecast || forecast->slot>=0)return true;
#ifdef CUPHEAD_LIVE_ME
    if(boss_submit(forecast))return false;
#endif
    if(resident(*forecast,false,isleDetail.chunked && forecast->path[0]=='#')){
        early[forecast->slot]=true;
        ++predicted;
    }
    return false;
}
#ifdef CUPHEAD_PSP_OPT
void live_tree_position(int x){liveX=x;}
void live_touch(Sprite page){
    if(page.tex && page.tex->slot>=0)slots[page.tex->slot].stamp=++tick;
}
bool live_warm_cached(Sprite page){
    auto* t=page.tex;
    if(!t)return true;
    if(stale_bank() || fd>=0)return false;
    if(t->slot>=0){slots[t->slot].stamp=++tick;return true;}
    if(partial.texture && partial.texture!=t)partial={};
    if(!devil_bank.cached(t->path))return true;
    if(perf::frame.copy || perf::frame.io || perf::frame.misses)return false;
    const unsigned elapsed=perf::hud_frame_us();
    if(elapsed>10500){
#ifdef CUPHEAD_LIVE_ME
        // Dispatch only. Defer the full upload until a frame with more margin.
        if((treeLive || forestLive) && tree_me::active && elapsed<13700 && devil_bank.chunked())
            devil_bank.waitPrediction(*t);
#endif
        return false;
    }
#ifdef CUPHEAD_LIVE
    if(devil_bank.chunked()){
#ifdef CUPHEAD_LIVE_ME
        if((treeLive || forestLive) && tree_me::active){
            if(devil_bank.waitPrediction(*t))return false;
            if(stale_bank())return false;
        }
#endif
        if(!resident(*t,false,true))return false;
        early[t->slot]=true;++predicted;
    }else
#endif
    if(resident(*t,false)){early[t->slot]=true;++predicted;}
    return true;
}
#endif
void warm_isle_pose(SDL_Texture* base,SDL_Rect rect){
    if(!base)return;
    SDL_Texture* detail=isleDetail.find(isleDetail.tags[base-textures],rect,false);
    resident(detail?*detail:*base,false);
}
#include "menu_detail.h"
#include "mug_detail.h"
#ifdef CUPHEAD_PSP_OPT
void warm_live_foot_poses(){
    // Refresh the first movement and firing poses only after allocating
    // live pages, so they do not displace the opening card during loading.
    if(!mugActive || !playerSlots || strcmp(mugPrefix,"v7a31bd70_"))return;
    static_assert(sizeof(mugSheets)/sizeof(*mugSheets)>10);
    for(int i:{4,5,10})resident(mugSheets[i],false);
}
#endif
SDL_Texture* bind_isle_sprite(SDL_Texture* base,SDL_Rect& rect){
    if(!isleDetail.size || base->source)return nullptr;
    const auto addr=reinterpret_cast<uintptr_t>(base);
    if(addr<reinterpret_cast<uintptr_t>(textures) || addr>=reinterpret_cast<uintptr_t>(textures+count))return nullptr;
    SDL_Rect r=rect;
    auto* t=isleDetail.find(isleDetail.tags[base-textures],r);
    if(!t || !cache_bind(t))return nullptr;
    rect=r;
    return t;
}
void save_isle_detail(){
    bool used=false;
    for(auto& a:isleDetail.stats)used|=a.bytes!=0;
    if(!used)return;
    auto* f=fopen("perf-jefes.csv","w");
    if(!f)return;
    fprintf(f,"level,bytes,tiles,draws,decodes,errors,load_us,detail_volatile_bytes,detail_ram_slots\n");
    for(unsigned i=0;i<6;++i){
        const auto& a=isleDetail.stats[i];
        if(a.bytes)fprintf(f,"%u,%u,%u,%u,%u,%u,%u,%u,%u\n",i,a.bytes,a.tiles,a.hits,a.decodes,a.errors,a.us,a.moved,a.slots);
    }
    fclose(f);
}
