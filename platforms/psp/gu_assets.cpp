#include "native.h"
#ifdef CUPHEAD_PSP_OPT
#include <malloc.h>
#include <initializer_list>
#include "live_cache.h"
#endif
#include "diagnostic.h"
#include "../../shared/render.h"
#include "../../shared/render_supers.h"
#include "super_format.h"
#include "phase_plan.h"
#include <pspgu.h>
#include <pspsuspend.h>
#include <psppower.h>
#include "boot_log.h"
#include <atomic>
#include <pspge.h>
#include <pspiofilemgr.h>
#include <pspkernel.h>
#include <cstdio>
#include <cerrno>
#include <cstring>
#include <cmath>
#include <algorithm>
#include "prediction_policy.h"
#include "vector_copy.h"
#include "page_lz.h"
bool mug_native();
uint32_t player_clips_id(); // shared/render_player_body.cpp
#ifdef CUPHEAD_PSP_OPT
bool is_hot_mug_foot(const char* path);
#endif
namespace perf {unsigned hud_frame_us();}
void close_hd_bank();

#ifdef CUPHEAD_LIVE_ME
#include <me-mist-easy.h>
bool treeMeEnabled=false,treeMeFailed=false;
#endif
unsigned cache_misses, cache_errors;
namespace {
constexpr int pageBytes = 512*512, vramSlots = 4, ramSlots = 36;
constexpr int start = 2*512*272*2;
// Tercer bufer de pantalla (gu_backend.cpp, frame_pacer.h). Cuesta una hoja de VRAM.
constexpr int thirdFrame = start + vramSlots*pageBytes;
static_assert(thirdFrame == 1605632);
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
constexpr int hudOffset=thirdFrame+512*272*2, hudBytes=32*1024;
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
constexpr int maxTextures=1024;
SDL_Texture textures[maxTextures];
unsigned char uiKeys[maxTextures];
int count;
Slot* bound;
unsigned tick, async_started;
bool predictive=false;
unsigned predicted=0,usedEarly=0,unusedEarly=0;
unsigned candidates=0,budgetSkips=0,cardWarm=0,cardLate=0,decodeCount=0,decodeTime=0;
bool openingActive=false;
bool early[slotCount]{};
SDL_Texture* forecast=nullptr;
int forecastFrom=0,forecastTo=0;
unsigned urgency=0;
struct Header { char magic[4]; uint16_t w,h,tw,th; uint32_t reserved; };
static_assert(sizeof(Header)==16);
#ifdef CUPHEAD_LIVE_ME
#include "tree_unpack.h"
#include "tree_me.h"
#endif
#include "sheet_store.h"
#include "devil_bank.h"
DevilBank devil_bank,playerBank,cardBank;
#include "hd_bank.h"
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
void drop_unfinished();
void close_phases();
void release_stage_bank(){
    drop_unfinished();
    close_phases();
    close_hd_bank();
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
unsigned catalogEpoch;
unsigned retryEpoch=1;
bool lookup(const char* path,Header& h){
    if(!catalogCount && catalogEpoch!=retryEpoch){
        catalogEpoch=retryEpoch;
        FILE* f=fopen("assets/gu.idx","rb");
        if(f){
            char tag[4]; uint32_t n;
            if(fread(tag,4,1,f)==1 && !memcmp(tag,"GUI1",4) && fread(&n,4,1,f)==1
                && readCatalog(f,n)) catalogCount=n;
            else io_report("indice_invalido","assets/gu.idx",0);
#ifdef CUPHEAD_LIVE
            std::printf("GUINDEX loaded=%u\n",catalogCount);
#endif
            fclose(f);
        }else{
            io_report("indice","assets/gu.idx",0);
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
// Lectura desde hd_bank.h: fd es entonces el archivo del banco y no se cierra al terminar.
constexpr unsigned halfBytes=(sizeof(Pending)/2)&~63u;
const HdBank::Entry* bankPage=nullptr;
const unsigned char* readyBlob=nullptr;
unsigned readySize=0;
int readHalf=0;
unsigned char* half_buffer(int k){return reinterpret_cast<unsigned char*>(&pending)+k*halfBytes;}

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

#include "cover_store.h"
#include "palette_tone.h"
unsigned coverSerial=1;
unsigned sliced=0,finishedOnDemand=0;
#include "page_fill.h"
#include "phase_bank.h"
#include "super_bank.h"
#include "pose_bank.h"
void close_phases(){
    // Las hojas del banco viven en su memoria: nadie puede quedarse apuntando a ellas.
    if(phaseBank.sheets)for(int i=0;i<slotCount;++i){
        auto* t=slots[i].owner;
        if(t && t>=phaseBank.sheets && t<phaseBank.sheets+phasePlan.pages)lose_page(i);
    }
    phaseBank.close();
}

// Claims slot i for a page. While a level runs only the source is prepared
// here and the rows follow on demand. Otherwise the page is ready on return.
bool open_page(SDL_Texture& t,int i) {
    auto& slot=slots[i];
    auto& f=fills[i];
    const unsigned bytes=t.tw*t.th;
    const bool inVram=page_in_vram(i);
    const unsigned start=perf::now(),io=perf::frame.io;
    bool packed=true;
    close_fill(i);
    f.have=f.want=0;
    f.order=++fillOrder;
    f.bands=t.th>int(bandRows)?t.th/bandRows:1;
    f.bandBytes=bytes/f.bands;
    if(ready==&t) {
        ++perf::frame.prefetched;
        if(readyBlob){
            if(!f.table.parse(readyBlob,readySize) || bytes%f.table.count || (t.th/f.table.count)%8)return false;
            memcpy(slot.palette,readyBlob,1024);
            f.bands=f.table.count;
            f.bandBytes=bytes/f.bands;
            f.kind=Fill::Bands;
            f.blob=readyBlob;
            halfSlot[readHalf]=i;
        }else{
            memcpy(slot.palette,pending.palette,1024);
            f.kind=Fill::Raw;
            f.blob=pending.image;
            rawSlot=i;
        }
    } else {
        if(stale_bank())return false;
        const unsigned char* blob=nullptr;
        unsigned size=0;
        PageFormat format=PageFormat::Single;
        DevilBank* bank=nullptr;
        DevilBank::Source source{};
        if(const int k=poseBank.index(&t);k>=0){
            blob=poseBank.blob(k);
            size=poseBank.use[k].size;
            format=PageFormat::Bands;
        }else if(const int k=superBank.index(&t);k>=0){
            blob=superBank.cached(k);
            if(!blob){
                if(blockSlot>=0 && !finish_page(blockSlot))lose_page(blockSlot);
                const unsigned before=perf::now();
                blob=superBank.blob(k,DevilBank::scratch());
                perf::frame.io+=perf::now()-before;
                ++cardBands;
                if(!blob)return false;
                blockSlot=i;
            }
            size=superBank.use[k].size;
            format=PageFormat::Bands;
        }else if(t.path[0]=='#'){
            blob=isleDetail.blob(t,size);
            if(!blob)return false;
            format=isleDetail.format;
            ++isleDetail.stats[isleDetail.level].decodes;
        }else if(!strncmp(t.path,"assets/mug/",11)){
            bank=&playerBank;
#ifdef CUPHEAD_LIVE
            if(mapData)bank=&cardBank;
#endif
            if(!bank->find(t,source))bank=nullptr;
            if(bank)++playerHits;else ++playerFallback;
        }else{
            if(devil_bank.find(t,source))bank=&devil_bank;
            else if(cardBank.find(t,source)){bank=&cardBank;++cardHits;cardBytes+=source.size;}
        }
        if(bank){
            blob=source.blob;size=source.size;format=source.format;
            f.offset=source.offset;
        }
        bool whole=false; // The Media Engine already produced every row.
#ifdef CUPHEAD_LIVE_ME
        if(blob && tree_me::ready(&t)){
            auto dst=inVram?transfer:pixels(i);
            whole=tree_me::consume(&t,dst,bytes);
            if(whole){
                if(inVram)copy_pixels(pixels(i),dst,bytes);
                sceKernelDcacheWritebackRange(pixels(i),bytes);
            }
        }
#endif
        if(bank && !blob){
            // Not in RAM. A banded page reads its palette and table now and
            // each row later. Older formats need the whole block.
            if(blockSlot>=0 && !finish_page(blockSlot))lose_page(blockSlot);
            auto* block=DevilBank::scratch();
            // A loading screen wants every row, so a single read is faster.
            const bool banded=format==PageFormat::Bands && lazyRows;
            unsigned want=banded?1024+2+2*page_lz::BandTable::most:size;
            if(want>size)want=size;
            const unsigned before=perf::now();
            const bool ok=want<=DevilBank::blockBytes && bank->fetch(source.offset,block,want);
            const unsigned took=perf::now()-before;
            perf::frame.io+=took;
            perf::frame.bytes+=want;
            if(took>perf::frame.longest_read){
                perf::frame.longest_read=took;
                perf::frame.texture=t.path;
            }
            if(ok){
                blob=block;
                if(banded){f.kind=Fill::Card;f.bank=bank;}
                else blockSlot=i;
            }
        }
        if(!bank && !blob && fd<0)if(const auto* e=hdBank.find(t.path)){
            // Loading screens. During the fight these sheets arrive through queue_page.
            if(blockSlot>=0 && !finish_page(blockSlot))lose_page(blockSlot);
            const unsigned before=perf::now();
            if(e->size<=DevilBank::blockBytes && hdBank.seek(*e) &&
               sceIoRead(hdBank.file,DevilBank::scratch(),e->size)==int(e->size)){
                blob=DevilBank::scratch();size=e->size;format=PageFormat::Bands;
                blockSlot=i;
            }
            perf::frame.io+=perf::now()-before;
            perf::frame.bytes+=e->size;
        }
        // Discard the page if sleep interrupted the copy.
        if(stale_bank()){close_fill(i);return false;}
        bool ok=blob!=nullptr;
        if(ok){
            memcpy(slot.palette,blob,1024);
            if(whole){
            }else if(format==PageFormat::Bands){
                ok=f.table.parse(blob,size) && bytes%f.table.count==0 &&
                    (t.th/f.table.count)%8==0;
                if(ok){
                    f.bands=f.table.count;
                    f.bandBytes=bytes/f.bands;
                    if(f.kind!=Fill::Card)f.kind=Fill::Bands;
                    f.blob=blob;
                }
            }else if(inVram){
                // Matches read earlier rows, so decode in RAM and copy.
                const unsigned before=perf::now();
                ok=page_lz::decode_page(format,blob,size,transfer,bytes) && !stale_bank();
                if(ok){
                    copy_pixels(pixels(i),transfer,bytes);
                    sceKernelDcacheWritebackRange(pixels(i),bytes);
                    ++decodeCount;decodeTime+=perf::now()-before;
                    if(!perf::frame.texture)perf::frame.texture=t.path;
                }
                if(blockSlot==i)blockSlot=-1;
            }else{
                ok=page_lz::open_chain(f.stream,format,blob,size,pixels(i),bytes);
                if(ok)f.kind=Fill::Stream;
            }
        }
        if(!ok){
            close_fill(i);
            // Optional HD tiles have no file of their own.
            if(t.path[0]=='#'){++isleDetail.stats[isleDetail.level].errors;return false;}
            packed=false;
            const unsigned before=perf::now();
            FILE* file=fopen(t.path,"rb");
            if (!file) {io_report("hoja",t.path);perf::frame.io+=perf::now()-before; return false;}
            auto dst=inVram?transfer:pixels(i);
            Header h;
            ok=fread(&h,sizeof h,1,file)==1 && !memcmp(h.magic,"GU01",4)
                && h.tw==t.tw && h.th==t.th && h.w==t.w && h.h==t.h
                && fread(slot.palette,1024,1,file)==1 && fread(dst,bytes,1,file)==1;
            const int readErr=ferror(file)?errno:0;
            fclose(file);
            const unsigned took=perf::now()-before;
            perf::frame.io+=took;
            perf::frame.bytes+=bytes+1040;
            if(took>perf::frame.longest_read){
                perf::frame.longest_read=took;
                perf::frame.texture=t.path;
            }
            if(!ok){io_report("leer_hoja",t.path,readErr);return false;}
            if(inVram)copy_pixels(pixels(i),dst,bytes);
            sceKernelDcacheWritebackRange(pixels(i),bytes);
        }
    }
    if(t.mugman && !mug_native()){ // Sin assets/mug, Cuphead repintado.
        // Same remapping as assets.cpp, applied once to each T8 palette.
        for(auto& c:slot.palette){
            int r=c&255,g=(c>>8)&255,b=(c>>16)&255;
            if((c>>24)>=8 && r>70 && r>g+34 && r>b+34)
                c=(c&0xff000000u)|(b/2+12)|((g+(r-g)/2)<<8)|((r>245?255:r+10)<<16);
        }
    }
    sceKernelDcacheWritebackRange(slot.palette,1024);
    perf::frame.copy+=perf::now()-start-(perf::frame.io-io);
#ifdef CUPHEAD_LIVE
    if(treeLive && packed){
        treeStats.mugDecoded+=treeMug(t.path);
        treeStats.enemyDecoded+=treeEnemy(t.path);
    }
#else
    (void)packed;
#endif
    if(f.kind!=Fill::Done && !f.counted){f.counted=true;++openFills;}
    t.slot=i;
    slot.owner=&t;
    slot.bonus=0;
    if(predictive){
        if(!strncmp(t.path,"assets/weapons_",15))slot.bonus=180;
        else if(!strncmp(t.path,"assets/mug/",11) || !strncmp(t.path,"assets/cuphead_",15) ||
                !strncmp(t.path,"assets/actor_v1_",16) || !strncmp(t.path,"pose/",5) ||
                !strncmp(t.path,"assets/super_fx_atlas_",22))slot.bonus=100;
#ifdef CUPHEAD_PSP_OPT
        // Finite grace for recurring poses, never pin a slot or bypass GE fences.
        if((treeLive || forestLive) && (is_hot_mug_foot(t.path) ||
                        !strcmp(t.path,"assets/actor_v1_0.gu") ||
                        !strcmp(t.path,"assets/actor_v1_1.gu") ||
                        !strcmp(t.path,"assets/cuphead_atlas_1.gu") ||
                        !strcmp(t.path,"assets/cuphead_atlas_2.gu")))
            slot.bonus=720;
        if(treeLive && is_hot_mug_foot(t.path))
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
                        !strcmp(t.path,"assets/actor_v1_0.gu") ||
                        !strcmp(t.path,"assets/actor_v1_1.gu") ||
                        is_hot_mug_foot(t.path)))
            slot.bonus=6000;
#endif
    }
    if(!lazyRows && !finish_page(i)){lose_page(i);return false;}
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

bool resident(SDL_Texture& t,bool drawing) {
    if(drawing){if(t.slot<0) ++perf::frame.misses; else ++perf::frame.hits;}
    if(t.slot<0) {
        const bool tiny=t.tw*t.th<=smallBytes;
        int i=-1;
        auto consider=[&](int j){
            if(i<0 || prefer_slot(slots[j],slots[i]))i=j;
        };
        if(tiny){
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
        // Its own buffers may be needed below, so forget the previous page first.
        close_fill(i);
        if(!open_page(t,i)) { ++perf::frame.errors; ++cache_errors; return false; }
#ifdef CUPHEAD_LIVE
        if(drawing && treeLive && treeStats.count<64 &&
           ((liveX>=1480 && liveX<1700) || (liveX>=8400 && liveX<10580) || (liveX>=19900 && liveX<20100)))
            treeStats.misses[treeStats.count++]={liveX,t.path};
#endif
        if(drawing) ++cache_misses;
    }else if(!lazyRows && !finish_page(t.slot)){
        lose_page(t.slot);
        return false;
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
    if(bankPage){
        const unsigned size=bankPage->size;
        bankPage=nullptr;
        fd=-1;
        perf::frame.async_us+=perf::now()-async_started;
        if(result==0 && bytes==size && requested->slot<0){
            ready=requested;readyBlob=half_buffer(readHalf);readySize=size;
            resident(*requested,false);
            ready=nullptr;readyBlob=nullptr;
            readHalf^=1;
        }
        return true;
    }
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
       tree_me::owner || tree_me::pending || fd>=0)return false;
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
    auto t=sprite.tex?(sprite.tex->source?sprite.tex->source:sprite.tex):nullptr;
    if(!t) return false;
    if(t->slot>=0) {
        if(asyncOpen) slots[t->slot].stamp=++tick;
        return false;
    }
    if(!stale_bank() && devil_bank.cached(t->path)){
#ifdef CUPHEAD_LIVE_ME
        if(boss_submit(t))return true;
#endif
        // Claim at most one anticipated page per frame. pump_fills decodes it.
        resident(*t,false);
        return true;
    }
    // The last asynchronous page still lives in the read buffer.
    if(rawSlot>=0 && !finish_page(rawSlot))lose_page(rawSlot);
    if(const auto* e=stale_bank()?nullptr:hdBank.find(t->path)){
        const int busy=halfSlot[readHalf];
        if(busy>=0 && !finish_page(busy))lose_page(busy);
        async_started=perf::now();
        if(hdBank.seek(*e) && sceIoReadAsync(hdBank.file,half_buffer(readHalf),e->size)>=0){
            fd=hdBank.file;
            bankPage=e;
            requested=t;
            opening=false;
            return true;
        }
    }
    for(int busy:halfSlot)if(busy>=0 && !finish_page(busy))lose_page(busy);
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

bool hd_banked(const char* path){return hdBank.find(path)!=nullptr;}
bool hd_bank_ready(){return hdBank.count!=0;}
void finish_pending_page();
void close_hd_bank(){
    if(bankPage)finish_pending_page();
    hdBank.close();
}
// Banks that do not fit: their sheets come and go (sheet_store.h). `streamed`: "assets/grim", as its sheets begin.
static char streamed[40];
static bool streamed_bank(const char* path){
    streamed[0]=0;
    for(const char* name:{"assets/veggies","assets/flower","assets/frogs","assets/blimp","assets/forest","assets/tree","assets/clown","assets/baroness","assets/grim","assets/bee","assets/wally","assets/pirate","assets/mouse","assets/mermaid","assets/robot","assets/sally","assets/train","assets/circus","assets/funhouse","assets/mountain","assets/harbour","assets/dice_rey","assets/dice_booze","assets/dice_chips","assets/dice_cigar","assets/dice_domino","assets/dice_rabbit","assets/dice_horse","assets/dice_memory","assets/dice_roulette","assets/dice_eightball"}){
        const size_t n=strlen(name);
        if(!strncmp(path,name,n) && !strcmp(path+n,".lz4")){strcpy(streamed,name);return true;}
    }
    return false;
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
    // Prefer the installed row bands. The host bank is the previous experiment.
    devil_bank.open(path);
    if(tryChunks && !devil_bank.banded())
        devil_bank.open(forestLive?"host0:/forest_chunks.lz4":"host0:/tree_chunks.lz4");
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
        if(ptr && capacity>0){
            if(streamed_bank(path)){
                char bands[48];
                snprintf(bands,sizeof bands,"%s.bnd",streamed);
                bytes=devil_bank.open_store(bands,static_cast<unsigned char*>(ptr),capacity,1120*1024);
            }else bytes=devil_bank.preload(static_cast<unsigned char*>(ptr),capacity);
        }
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
        hdBank.open("assets/devil_hd.bnd",halfBytes);
        snprintf(detail,sizeof detail,"devil extra RAM=%u HD=%u",devil_bank.warm_attacks(),hdBank.count);
        boot_log(detail);
    }
    volatileBytes=bytes<unsigned(capacity)?bytes:unsigned(capacity);
    if(bytes && !devil_bank.sheets() && !stale_bank()){
        const char* paths[]={"","","","","","","",""};
        const unsigned startOffset=(bytes+63u)&~63u;
        if(startOffset<=unsigned(capacity)){
            for(unsigned i=0;i<8;++i)if(!strcmp(path,paths[i])){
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
// Sheets of the open bank that this moment of the fight needs, most urgent first. What every fight uses comes before.
void gu_want_sheets(SDL_Texture* const* list,int n,bool results){
    auto* store=devil_bank.sheets();
    if(!store || stale_bank())return;
    uint8_t order[SheetStore::most*2];
    int total=0;
    const auto beam=[](const char* name){return !strncmp(name,"assets/super_fx_atlas_",22) && name[22]<'4';};
    for(int i=0;i<devil_bank.size();++i)
        if(strncmp(devil_bank.name(i),streamed,strlen(streamed)) && strncmp(devil_bank.name(i),"assets/winscreen",16) &&
           (equippedSuper==SUPER_BEAM || !beam(devil_bank.name(i))) &&
           strncmp(devil_bank.name(i),"assets/rg_ui",12)) // los letreros solo se piden al entrar y al salir
            order[total++]=i;
    for(int k=0;k<n && total<int(sizeof order);++k){
        if(!list[k])continue;
        const int i=devil_bank.index_of(*list[k]);
        if(i>=0)order[total++]=i;
    }
    if(results)for(int i=0;i<devil_bank.size() && total<int(sizeof order);++i)
        if(!strncmp(devil_bank.name(i),"assets/winscreen",16))order[total++]=i;
    store->plan(order,total);
}
// One step of the reading, between frames. `wait` brings everything: only behind a loading screen.
void gu_fetch_sheets(bool wait){
    auto* store=devil_bank.sheets();
    if(!store)return;
    auto busy=[](const unsigned char* data){
        for(const auto& f:fills)if(f.kind==Fill::Bands && f.blob==data)return true;
        return false;
    };
    if(wait)for(int i=0;i<slotCount;++i)if(fills[i].kind==Fill::Bands && !finish_page(i))lose_page(i);
    while(!stale_bank() && store->step(wait,busy) && wait){}
}
bool gu_sheet_ready(const SDL_Texture* t){return t && (t->slot>=0 || (!stale_bank() && devil_bank.cached(t->path)));}
// Pocas hojas a la vez: Mugman trae las suyas (playerSlots), o quedo poca memoria al arrancar.
bool gu_tight_cache(){return activeSlots-playerSlots+liveCount<37;}
#include "super_turn.h"
bool stage_in_ram(){return volatileHeld || packedSlots!=0;}

// Abre el banco y llena todos los sitios: lo fijo y, en los dos turnos, las dos primeras fases.
const void* phase_open(const PhasePlan& plan,Sprite* pages){
    phasePlan=plan;
    auto& b=phaseBank;
    char path[64],end[64];
    if(!devil_bank.open_only_bands(plan.bank))return nullptr;
    unsigned need[PhaseBank::turns]{};
    const auto size=[&](const short* range){
        unsigned from=0,bytes=0;
        phase_path(path,range[0]);phase_path(end,range[1]);
        devil_bank.span(path,end,from,bytes);
        return bytes;
    };
    for(int k=0;k<2;++k)need[k]=size(plan.fixed[k]);
    for(int k=0;k<plan.phases;++k){auto& n=need[2+k%2];const unsigned s=size(plan.phase[k]);if(s>n)n=s;}
    loadedEpoch=powerEpoch.load();
    int capacity=0;
    void* ptr=nullptr;
    if(powerReady.load() && sceKernelVolatileMemTryLock(0,&ptr,&capacity)==0)volatileHeld=true;
    b.low=static_cast<unsigned char*>(ptr);
    b.lowSize=volatileHeld && ptr && capacity>0?unsigned(capacity):0;
    unsigned at=0;
    for(int k=0;k<PhaseBank::turns;++k){
        auto& t=b.turn[k];
        t.at=at;t.room=need[k];
        // En la frontera se pierde el final de la primera memoria, menos de una hoja.
        if(at<b.lowSize && at+need[k]>b.lowSize)t.room+=DevilBank::blockBytes;
        at=(at+t.room+63)&~63u;
    }
    const unsigned owners=(plan.pages*sizeof(SDL_Texture)+63)&~63u,sheets=owners+((plan.tableBytes+63)&~63u);
    unsigned extra=at>b.lowSize?at-b.lowSize:0;
    const unsigned available=sceKernelMaxFreeMemSize();
    if(!b.lowSize || extra+sheets+64+plan.keep>available)extra=0;
    b.block=sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER,"gu_phases",PSP_SMEM_Low,extra+sheets+64,nullptr);
    auto* base=b.block>=0?static_cast<unsigned char*>(sceKernelGetBlockHeadAddr(b.block)):nullptr;
    if(!base){release_stage_bank();return nullptr;}
    base+=(64-(uintptr_t(base)&63))&63;
    b.sheets=reinterpret_cast<SDL_Texture*>(base);
    b.high=base+sheets;b.highSize=extra;
    auto* table=base+owners;
    const int f=sceIoOpen(plan.table,PSP_O_RDONLY,0);
    const bool read=f>=0 && sceIoRead(f,table,plan.tableBytes)==int(plan.tableBytes);
    if(f>=0)sceIoClose(f);
    if(!read){release_stage_bank();return nullptr;}
    memset(b.sheets,0,owners);
    for(int i=0;i<plan.pages;++i){
        auto& t=b.sheets[i];
        phase_path(t.path,i);
        // 512 texeles son 1365,33 unidades a 3/8: el tamano es entero y la escala, exacta.
        t.tw=t.th=512;t.w=t.h=512*8/plan.scale[i];
        t.u_scale=t.v_scale=plan.scale[i]/8.f;
        t.crop={0,0,t.w,t.h};t.color={255,255,255,255};
        t.mode=SDL_BLENDMODE_BLEND;t.slot=-1;
        pages[i]={&t,t.w,t.h};
    }
    b.file=sceIoOpen(plan.bank,PSP_O_RDONLY,0);
    hdBank.open(plan.late,halfBytes);
    bool all=extra || at<=b.lowSize;
    if(all){
        for(int k=0;k<2;++k)all=phase_assign(k,0,plan.fixed[k]) && b.finish(k) && all;
        for(int k=0;k<2 && k<plan.phases;++k)all=phase_assign(2+k,k,plan.phase[k]) && b.finish(2+k) && all;
    }
    volatileBytes=b.lowSize;
    char detail[96];
    snprintf(detail,sizeof detail,"%s need=%u low=%u high=%u of %u all=%d late=%u",plan.name,at,b.lowSize,extra,available,int(all),hdBank.count);
    boot_log(detail);
    return table;
}
bool phase_ready(int k,int id){return phaseBank.turn[2+k].id==id && phaseBank.turn[2+k].ready;}
void phase_want(int k,int id){
    if(phaseBank.sheets && phaseBank.turn[2+k].id!=id && !stale_bank())phase_assign(2+k,id,phasePlan.phase[id]);
}
void phase_need(int k,int id){
    if(!phaseBank.sheets || stale_bank())return;
    phase_want(k,id);
    phaseBank.finish(2+k);
}
void phase_pump(){phaseBank.pump();}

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
    static constexpr const char* wakeProbe="assets/hud_atlas.gu";
    bool ready=false;
    int lastRc=-1;
    for(int n=0;n<80 && running;++n){
        int probe=sceIoOpen(wakeProbe,PSP_O_RDONLY,0);
        if(probe>=0){
            char tag[4];
            ready=sceIoRead(probe,tag,4)==4 && !memcmp(tag,"GU01",4);
            sceIoClose(probe);
            if(ready)break;
            lastRc=-1;
        }else{
            lastRc=probe;
        }
        sceKernelDelayThread(50000);
    }
    if(!ready)io_report("almacenamiento_reposo",wakeProbe,lastRc);
    char msg[80];
    snprintf(msg,sizeof msg,"wake: complete=%d storage=%d wait_us=%u",int(resumeComplete.load()),int(ready),perf::now()-began);
    boot_log(msg);
    ++retryEpoch;
    return true;
}

void release_map_pages(){
    for(auto& slot:slots)slot.mapPinned=false;
}
bool protect_map_page(Sprite sprite){
    auto* t=sprite.tex?(sprite.tex->source?sprite.tex->source:sprite.tex):nullptr;
    if(!t || !resident(*t,false))return false;
    slots[t->slot].mapPinned=true;
    return true;
}
void cache_ge_finished(){
    for(auto& s:slots)s.inFlight=false;
    toned.ge_finished();
    bound=nullptr;
}

void finish_pending_page(){
    if(fd>=0) {
        SceInt64 bytes;
        sceIoWaitAsync(fd,&bytes);
        if(!bankPage)sceIoClose(fd);
        bankPage=nullptr;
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
    // A escala nativa 3/8 tanto mm_foot_v1.bnd como mm_plane_v1.bnd caben en 2 ranuras (512 KiB).
    const int n=2;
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
    if(slots[i].owner || slots[i].inFlight || !open_page(*t,i))return;
    --liveCount;
    treeSheet=t;
    std::printf("TREE_BG holes=50 sides=75\n");
}
#endif
void warm_live_foot_poses();
void live_expand_level(unsigned id){
    // Keep extra slots outside the packed banks and the small/GE pools.
    switch(id){
    case LEVEL_FOREST:
        allocate_live_pages(16);
        if(liveCount>=7)warm_live_foot_poses();
        break;
    case LEVEL_TREE:
        allocate_live_pages(16);
        if(liveCount>=7)warm_live_foot_poses();
#ifdef CUPHEAD_LIVE
        load_tree_sheet();
#endif
        break;
    case LEVEL_FROGS:
    case LEVEL_FLOWER:
    case LEVEL_BLIMP:
        allocate_live_pages(16);
        if(id!=LEVEL_BLIMP && liveCount>=7)warm_live_foot_poses();
        break;
    case LEVEL_SLIME: case LEVEL_VEGGIES: case LEVEL_CLOWN: case LEVEL_BARONESS: case LEVEL_DJIMMI: case LEVEL_GRIM: case LEVEL_BEE: case LEVEL_WALLY: case LEVEL_PIRATE: case LEVEL_MOUSE: case LEVEL_MERMAID: case LEVEL_ROBOT: case LEVEL_SALLY: case LEVEL_TRAIN: case LEVEL_CIRCUS: case LEVEL_FUNHOUSE: case LEVEL_MOUNTAIN: case LEVEL_HARBOUR: case LEVEL_KING_DICE: case LEVEL_DICE_BOOZE: case LEVEL_DICE_CHIPS: case LEVEL_DICE_CIGAR: case LEVEL_DICE_DOMINO: case LEVEL_DICE_RABBIT: case LEVEL_DICE_HORSE: case LEVEL_DICE_MEMORY: case LEVEL_DICE_ROULETTE: case LEVEL_DICE_EIGHT_BALL:
        allocate_live_pages(16);
        if(!plane_boss(id) && liveCount>=7)warm_live_foot_poses();
        break;
    case LEVEL_DEVIL: allocate_live_pages(16);break;
    case LEVEL_MAUSOLEUM: case LEVEL_MAUSOLEUM_2: case LEVEL_MAUSOLEUM_3: case LEVEL_SHMUP_TUTORIAL: case LEVEL_DICE_GATE:
        allocate_live_pages(3);break;
    default:return;
    }
#ifdef CUPHEAD_LIVE
    std::printf("CACHE level=%u extra=%d\n",id,liveCount);
#endif
}
// El mapa llenaba los 32 huecos fijos, y con Mugman no cabia: el menu de equipo o las tarjetas se leian al pulsar.
// Solo se conceden si en el monton queda la reserva (live_cache.h). Se devuelven en cache_reset, al salir.
void live_expand_map(){allocate_live_pages(4);}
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
    extern void close_loop_film();
    close_loop_film();
    release_map_pages();
    toned.clear();
    coverStore.close();++coverSerial;
    forestCache=false;
    packedSlots=0;
    playerBank.close();cardBank.close();
    lazyRows=false;
    sliced=finishedOnDemand=bandsNeeded=bandsIdle=bandsLoad=cardBands=0;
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
    superBank.close();
    poseBank.close();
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
    ++retryEpoch;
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
#ifdef CUPHEAD_LIVE
    std::printf("BANDS stage=%u detail=%u need=%u idle=%u load=%u card=%u cost_us=%u\n",
        unsigned(devil_bank.banded()),unsigned(isleDetail.size && isleDetail.format==PageFormat::Bands),
        bandsNeeded,bandsIdle,bandsLoad,cardBands,bandCost);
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
// Desde ahora y hasta otra llamada, `t` se dibuja con la paleta de `tone`; `level` de 0 a 1. Nulo: la suya.
void gu_repaint(SDL_Texture* t,const PaletteTone* tone,float level){
    level=level<0?0:level>1?1:level;
    if(!t || (t->tone==tone && (!tone || t->tone_level==level)))return;
    t->tone=tone;
    t->tone_level=level;
    bound=nullptr;
}
void cache_frame() {
    forecast=nullptr;urgency=0;
    bound=nullptr;

}

// Read the alpha of an already warmed GU_PSM_T8 texel. The swizzle uses
// 16-byte by 8-row blocks (pack.py). Never perform I/O for a mask sample.
bool cache_opaque(const SDL_Texture* t,int u,int v){
    if(!t || t->slot<0 || u<0 || v<0 || u>=t->tw || v>=t->th)return false;
    if(!fill_complete(t->slot) && !finish_page(t->slot))return false;
    const int offset=(v/8)*t->tw*8+(u/16)*128+(v%8)*16+u%16;
    return (slots[t->slot].palette[pixels(t->slot)[offset]]>>24)>=100;
}

void cover_open(unsigned level){coverStore.open(level);++coverSerial;}
bool coverSerial_ready(){return coverStore.count!=0;}
// Al cargar, antes de enlazar la hoja por primera vez.
const Cover* cover_load(SDL_Texture* t){
    if(!t || (t->slot<0 && !resident(*t,false)))return nullptr;
    if(t->coverLevel!=coverSerial){
        t->coverLevel=coverSerial;
        t->cover=coverStore.find(t->path,slots[t->slot].palette);
    }
    return t->cover;
}
const Cover* cover_known(const SDL_Texture* t){return t->coverLevel==coverSerial?t->cover:nullptr;}

#include "player_hold.h"
// Rows y0..y1 are the only ones the caller will sample.
bool cache_bind(SDL_Texture* t,int y0,int y1) {
    if(t==&player_hold::texture){
        const uint32_t* palette=t->tone?toned.of(t,player_hold::palette):player_hold::palette;
        gu_bind(t,player_hold::pixels,palette?palette:player_hold::palette);
        bound=nullptr;
        return true;
    }
    if(t->slot<0)gu_kick();
    if(!resident(*t,true) || !need_rows(t->slot,y0,y1)) return false;
    auto& slot=slots[t->slot];
    slot.inFlight=true;
    if(bound!=&slot) {
        if(t->coverLevel!=coverSerial){
            t->coverLevel=coverSerial;
            t->cover=coverStore.find(t->path,slot.palette);
        }
        const uint32_t* palette=slot.palette;
        if(t->tone && !(palette=toned.of(t,slot.palette))){
            gu_flush();
            slot.inFlight=true;
            palette=toned.of(t,slot.palette);
            if(!palette)palette=slot.palette;
        }
        gu_bind(t,pixels(t->slot),palette);
        bound=&slot;
    }
    return true;
}

// A completed intro can yield its pages to the next read. Keep them resident
// until a replacement actually arrives, including for an immediate retry.
void deprioritize_page(Sprite sprite){
    auto* t=sprite.tex?(sprite.tex->source?sprite.tex->source:sprite.tex):nullptr;
    if(t && t->slot>=0) slots[t->slot].stamp=0;
}

void warm_page(Sprite sprite) {
    auto* t=sprite.tex?(sprite.tex->source?sprite.tex->source:sprite.tex):nullptr;
    if(t) resident(*t,false);
}

#include "map_ui_native_sheets.h"
// Loading screens prepare whole pages. During a fight, rows on demand.
void cache_lazy(bool on){lazyRows=on;}
void cache_idle(bool capped){pump_fills(capped);}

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
    if(!strncmp(name,"assets/map_ui/",14)){
        for(const auto& al:MAP_UI_NAT_ALIASES){
            if(!strcmp(name,al.path)){
                Sprite base=load_sprite(nullptr,MAP_UI_NAT_SHEETS[al.sheet],mode,false);
                if(!base.tex) return {};
                int at=count;
                for(int i=0;i<count;++i)if(!textures[i].path[0]){at=i;break;}
                if(at>=maxTextures) { io_report("sin sitio",name); ++cache_errors; return {}; }
                auto& t=textures[at];
                if(at==count)++count;
                t={};
                strcpy(t.path,name);
                t.w=al.w; t.h=al.h; t.tw=base.tex->tw; t.th=base.tex->th; t.slot=-1;
                t.u_scale=base.tex->u_scale; t.v_scale=base.tex->v_scale;
                t.crop={al.x,al.y,al.w,al.h};
                t.color={255,255,255,255};
                t.mode=mode;
                t.source=base.tex;
                t.mugman=mug;
                return {&t,t.w,t.h};
            }
        }
    }
    int at=count;
    for(int i=0;i<count;++i)if(!textures[i].path[0]){at=i;break;}
    if(at>=maxTextures) { io_report("sin sitio",name); ++cache_errors; return {}; }
    Header h={};
    if(!lookup(name,h) && !devil_bank.header_of(name,h) && !playerBank.header_of(name,h) && !cardBank.header_of(name,h)){
        if(hdBank.find(name)) h={{'G','U','0','1'},512,512,512,512,0};
        else if(FILE* file=fopen(name,"rb")) { if(fread(&h,sizeof h,1,file)!=1) h={}; fclose(file); }
    }
    if(memcmp(h.magic,"GU01",4) || !h.w || !h.h || h.tw>512 || h.th>512 ||
       h.tw<16 || h.th<8 || (h.tw&(h.tw-1)) || (h.th&(h.th-1))) {
        io_report("cabecera_gu",name,0);
        ++cache_errors;
        return {};
    }
    auto& t=textures[at];
    if(at==count)++count;
    t={};
    strcpy(t.path,name);
    t.w=h.w; t.h=h.h; t.tw=h.tw; t.th=h.th; t.slot=-1;
    t.u_scale=(h.w==1365 && h.tw==512)?0.375f:(h.w==1638 && h.tw==512)?0.3125f:float(h.tw)/h.w;
    t.v_scale=(h.h==1365 && h.th==512)?0.375f:(h.h==1638 && h.th==512)?0.3125f:float(h.th)/h.h;
    t.crop={0,0,h.w,h.h};
    t.color={255,255,255,255};
    t.mode=mode;
    t.tone=nullptr;
    t.mugman=mug;
    extern unsigned char menu_group(const char*);
    uiKeys[at]=menu_group(name);
    extern void mug_tag(int,const char*);
    mug_tag(at,name);
    return {&t,t.w,t.h};
}
void free_sprite(Sprite& sprite) { sprite={}; }
// Las hojas de un jefe de las Islas 2 y 3 solo las guarda `art`: al salir de su nivel dejan su sitio en la lista. Las
// demas se quedan, porque varios dibujantes las recuerdan toda la sesion. Tras cache_reset, cuando ninguna se usa.
void forget_sheets(Sprite* pages,int n){
    for(int i=0;i<n;++i){
        auto* t=pages[i].tex;
        if(t>=textures && t<textures+count && t->slot<0)t->path[0]=0;
        pages[i]={};
    }
}
// 00_LOGS/: logs inside the game folder (visible at top of Explorer, deleted with the game).
namespace {
bool logChecked=false, logHasDir=false, logHasError=false;
int logScene=-1, logLevel=-1;
bool logMug=false;
int logLines=0, logSeenCount=0;
uint32_t logSeen[16]{};

uint32_t log_hash(const char* a, const char* b){
    uint32_t h=2166136261u;
    for(const unsigned char* p=(const unsigned char*)a; *p; ++p){ h^=*p; h*=16777619u; }
    h^=0xffu; h*=16777619u;
    for(const unsigned char* p=(const unsigned char*)b; *p; ++p){ h^=*p; h*=16777619u; }
    return h;
}
void write_state_file(){
    char path[64], line[160];
    game_log_file("estado.txt", path);
    const int fd=sceIoOpen(path, PSP_O_WRONLY|PSP_O_CREAT|PSP_O_TRUNC, 0666);
    if(fd<0) return;
    const int n=snprintf(line, sizeof line,
        "escena=%d nivel=%d pj=%s hojas=%d/%d err=%u monton=%u libre=%u reposos=%u\n",
        logScene, logLevel, logMug?"MM":"CH", count, maxTextures, cache_errors,
        unsigned(mallinfo().uordblks), unsigned(sceKernelMaxFreeMemSize()), powerEpoch.load()/2);
    if(n>0) sceIoWrite(fd, line, n<int(sizeof line)?n:int(sizeof line)-1);
    sceIoClose(fd);
}
}
const char* game_log_dir(){
    if(!logChecked){
        logChecked=true;
        sceIoMkdir("00_LOGS", 0777);
        const int d=sceIoDopen("00_LOGS");
        if(d>=0){ sceIoDclose(d); logHasDir=true; }
    }
    return logHasDir?"00_LOGS/":"";
}
const char* game_log_notice(){
    return logHasDir?"00_LOGS/ultimo.log":"ultimo.log";
}
bool game_log_has_error(){ return logHasError; }
unsigned game_io_retry_epoch(){ return retryEpoch; }
void game_log_start(const char* argv0){
    char cur[64], prev[64], line[256];
    game_log_file("ultimo.log", cur);
    game_log_file("anterior.log", prev);
    sceIoRemove(prev);
    sceIoRename(cur, prev);
    logHasError=false;
    logLines=0;
    logSeenCount=0;
    logScene=-1; logLevel=-1; logMug=false;
    const int fd=sceIoOpen(cur, PSP_O_WRONLY|PSP_O_CREAT|PSP_O_TRUNC, 0666);
    if(fd<0) return;
#ifdef CUPHEAD_PSP_DEV
    const char* edition="Dev";
#else
    const char* edition="Casual";
#endif
    const int n=snprintf(line, sizeof line,
        "CupheadRust PSP (%s) | %s | build %s %s\nfw=0x%08x ruta=%s free=%u largest=%u\n",
        edition, boot_tag, __DATE__, __TIME__,
        unsigned(sceKernelDevkitVersion()), argv0?argv0:"?",
        unsigned(sceKernelTotalFreeMemSize()), unsigned(sceKernelMaxFreeMemSize()));
    if(n>0) sceIoWrite(fd, line, n<int(sizeof line)?n:int(sizeof line)-1);
    sceIoClose(fd);
}
void game_log_scene(int scene, bool mug){
    logScene=scene; logMug=mug;
    if(scene!=6) logLevel=-1; // Outside Playing, clear fight level id.
    write_state_file();
}
void game_log_level(int level, bool mug){
    logLevel=level; logMug=mug;
    write_state_file();
}
// ultimo.log: por que no se pudo leer o guardar algo. Deduplica (what, path) y acota lineas por sesion.
// code: errno al guardar; 0 lo averigua abriendo el archivo (error PSP negativo, o 0 si ahora si abre).
void io_report(const char* what,const char* path,int code){
    logHasError=true;
    if(logLines>=32) return;
    const uint32_t key=log_hash(what?what:"?", path?path:"?");
    for(int i=0;i<logSeenCount;++i) if(logSeen[i]==key) return;
    if(logSeenCount<16) logSeen[logSeenCount++]=key;
    if(!code && path && path[0]){
        const int fd=sceIoOpen(path,PSP_O_RDONLY,0);
        if(fd>=0) sceIoClose(fd);
        else code=fd;
    }
    char logPath[64];
    game_log_file("ultimo.log", logPath);
    const int log=sceIoOpen(logPath,PSP_O_WRONLY|PSP_O_CREAT|PSP_O_APPEND,0666);
    if(log<0) return;
    char line[256];
    int size=0;
    if(code<0)
        size=snprintf(line,sizeof line,"%u s [esc=%d lvl=%d %s] %s %s: psp=0x%08x hojas=%d/%d err=%u monton=%u libre=%u reposos=%u\n",
            perf::now()/1000000,logScene,logLevel,logMug?"MM":"CH",what,path,unsigned(code),count,maxTextures,
            cache_errors,unsigned(mallinfo().uordblks),unsigned(sceKernelMaxFreeMemSize()),powerEpoch.load()/2);
    else
        size=snprintf(line,sizeof line,"%u s [esc=%d lvl=%d %s] %s %s: errno=%d hojas=%d/%d err=%u monton=%u libre=%u reposos=%u\n",
            perf::now()/1000000,logScene,logLevel,logMug?"MM":"CH",what,path,code,count,maxTextures,
            cache_errors,unsigned(mallinfo().uordblks),unsigned(sceKernelMaxFreeMemSize()),powerEpoch.load()/2);
    if(size>0) sceIoWrite(log,line,size<int(sizeof line)?size:int(sizeof line)-1);
    sceIoClose(log);
    ++logLines;
}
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
unsigned gu_power_epoch(){return powerEpoch.load();}
unsigned hud_vram_kib(){
    constexpr int grain=48*1024; // film_grain.h, justo detras de la hoja del marcador.
#ifdef CUPHEAD_PSP_OPT
    static_assert(hudOffset+hudBytes+grain<=frogOffset);
    if(frogPool)return (hudOffset+hudBytes+grain+2*frogBytes)/1024;
#endif
    return (hudOffset+grain+(forestCache?hudBytes:0))/1024;
}

// El banco HD de Hilda ya trae la luna y sus transiciones: sus hojas pequenas sobran en la cache.
bool blimp_detail_complete(){return isleDetail.enabled && isleDetail.level==5 && isleDetail.size>=300;}
bool isle_detail_enabled(){return isleDetail.enabled;}
void toggle_isle_detail(){isleDetail.enabled=!isleDetail.enabled;}
// Fondos lejanos del bosque y del arbol (pack_far.py).
void set_far_scenery(bool on){isleDetail.farScenery=on;}
bool far_scenery_ready(){return isleDetail.level>5 && isleDetail.active();}
void warm_far_scenery(){
    if(far_scenery_ready())for(auto& p:isleDetail.sheets)if(p.data)resident(p.tex,false);
}
// The same sprite on its lighter sheet, for scenery that is noted down now and bound later.
SDL_Texture* far_sprite(SDL_Texture* base,SDL_Rect& rect){
    if(!far_scenery_ready() || base->source || stale_bank())return nullptr;
    const auto addr=reinterpret_cast<uintptr_t>(base);
    if(addr<reinterpret_cast<uintptr_t>(textures) || addr>=reinterpret_cast<uintptr_t>(textures+count))return nullptr;
    return isleDetail.find(isleDetail.tags[base-textures],rect);
}
void tag_isle_sprite(SDL_Texture* t,const char* name,int page){
    if(!isleDetail.size || !t)return;
    const char* groups[]={"potato","onion","carrot","slime","frogs","frogs_morph","blimp","flower","blimp_extra","forest","tree"};
    for(unsigned i=0;i<11;++i)if(!strcmp(name,groups[i])){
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
    // rect already points into the page that will be drawn.
    const int y0=detail?rect.y:int(rect.y*t->v_scale);
    const int y1=detail?rect.y+rect.h:int((rect.y+rect.h)*t->v_scale)+1;
    if(t->slot>=0){want_rows(t->slot,y0,y1);return;}
    if(!detail && !devil_bank.cached(t->path))return;
    forecast=t;urgency=priority;++candidates;
    forecastFrom=y0;forecastTo=y1;
}
bool spend_prediction(){
    if(!predictive || fd>=0 || stale_bank() ||
       !allow_prediction(perf::hud_frame_us(),perf::frame.io)){
        if(forecast)++budgetSkips;
        return false;
    }
    if(!forecast || forecast->slot>=0)return true;
#ifdef CUPHEAD_LIVE_ME
    if(boss_submit(forecast))return false;
#endif
    if(resident(*forecast,false)){
        want_rows(forecast->slot,forecastFrom,forecastTo);
        early[forecast->slot]=true;
        ++predicted;
    }
    return false;
}
// Deja listas las filas de un sprite que aparecera pronto. Falso si su hoja aun no esta en la cache.
bool keep_rows(Sprite page,const SpriteFrame& f){
    auto* t=page.tex;
    if(!t || t->slot<0)return false;
    slots[t->slot].stamp=++tick;
    want_rows(t->slot,int(f.y*t->v_scale),int((f.y+f.h)*t->v_scale)+1);
    return true;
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
    if(t->slot>=0){slots[t->slot].stamp=++tick;return fill_complete(t->slot);}
    if(!devil_bank.cached(t->path))return true;
    if(perf::hud_frame_us()>10500)return false;
#ifdef CUPHEAD_LIVE_ME
    if((treeLive || forestLive) && tree_me::active){
        if(devil_bank.waitPrediction(*t))return false;
        if(stale_bank())return false;
    }
#endif
    // Claims the slot. The caller asks again until pump_fills completes it.
    if(resident(*t,false)){early[t->slot]=true;++predicted;}
    return t->slot>=0 && fill_complete(t->slot);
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
bool is_hot_mug_foot(const char* path){
    if(strncmp(path,"assets/mug/",11))return false;
    const size_t plen=strlen(mugPrefix);
    if(strncmp(path+11,mugPrefix,plen))return false;
    const int idx=atoi(path+11+plen);
    for(unsigned char h:mugHotFoot)if(idx==int(h))return true;
    return false;
}
void warm_live_foot_poses(){
    // Refresh the first movement and firing poses only after allocating
    // live pages, so they do not displace the opening card during loading.
    if(!mugActive || !playerSlots)return;
    for(unsigned char i:mugHotFoot)
        if(i<sizeof(mugSheets)/sizeof(*mugSheets))resident(mugSheets[i],false);
}
#endif
SDL_Texture* bind_isle_sprite(SDL_Texture* base,SDL_Rect& rect){
    if(!isleDetail.size || base->source)return nullptr;
    const auto addr=reinterpret_cast<uintptr_t>(base);
    if(addr<reinterpret_cast<uintptr_t>(textures) || addr>=reinterpret_cast<uintptr_t>(textures+count))return nullptr;
    SDL_Rect r=rect;
    auto* t=isleDetail.find(isleDetail.tags[base-textures],r);
    if(!t || !cache_bind(t,r.y,r.y+r.h))return nullptr;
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
    for(unsigned i=0;i<8;++i){
        const auto& a=isleDetail.stats[i];
        if(a.bytes)fprintf(f,"%u,%u,%u,%u,%u,%u,%u,%u,%u\n",i,a.bytes,a.tiles,a.hits,a.decodes,a.errors,a.us,a.moved,a.slots);
    }
    fclose(f);
}

#include "mausoleum_native_sheets.h"
namespace {
struct RoomTabState {
    int id = -1;
    int block = -1;
    const uint16_t *starts = nullptr;
    const uint16_t *counts = nullptr;
    const SpriteFrame *parts = nullptr;
    int n_frames = 0;

    void close() {
        if (block >= 0) sceKernelFreePartitionMemory(block);
        block = -1;
        id = -1;
        starts = counts = nullptr;
        parts = nullptr;
        n_frames = 0;
    }

    void ensure(int room) {
        if (id == room && block >= 0) return;
        close();
        static const struct { const char *path; unsigned bytes; int frames; } META[5] = {
            {"assets/tutorial_nat.tab",  TUTORIAL_NAT_TAB_BYTES,  TUTORIAL_NAT_FRAMES},
            {"assets/shop_nat.tab",      SHOP_NAT_TAB_BYTES,      SHOP_NAT_FRAMES},
            {"assets/mausoleum_nat.tab", MAUS_NAT_TAB_BYTES,      MAUS_NAT_FRAMES},
            {"assets/dice_gate_nat.tab", DICE_GATE_NAT_TAB_BYTES, DICE_GATE_NAT_FRAMES},
            {"assets/shmup_tut_nat.tab", SHMUP_TUT_NAT_TAB_BYTES, SHMUP_TUT_NAT_FRAMES},
        };
        if (room < 0 || room >= 5) return;
        const auto &m = META[room];
        const int f = sceIoOpen(m.path, PSP_O_RDONLY, 0);
        if (f < 0) { boot_log(m.path); return; }
        block = sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER, "room_tab", PSP_SMEM_Low, m.bytes, nullptr);
        auto *d = block >= 0 ? static_cast<unsigned char *>(sceKernelGetBlockHeadAddr(block)) : nullptr;
        const int got = d ? sceIoRead(f, d, m.bytes) : 0;
        sceIoClose(f);
        if (!d || got != int(m.bytes)) { boot_log(m.path); close(); return; }
        id = room;
        starts = reinterpret_cast<const uint16_t *>(d);
        counts = starts + m.frames;
        parts = reinterpret_cast<const SpriteFrame *>(d + m.frames * 4);
        n_frames = m.frames;
    }
};
RoomTabState g_room_tab;
}
void room_tab_close_all() { g_room_tab.close(); }
void room_tab_preload(int room) { g_room_tab.ensure(room); }
int room_tab_count(int room, int fidx) {
    g_room_tab.ensure(room);
    return (fidx >= 0 && fidx < g_room_tab.n_frames && g_room_tab.counts) ? int(g_room_tab.counts[fidx]) : 0;
}
const SpriteFrame *room_tab_parts(int room, int fidx) {
    g_room_tab.ensure(room);
    return (fidx >= 0 && fidx < g_room_tab.n_frames && g_room_tab.starts && g_room_tab.parts)
           ? (g_room_tab.parts + g_room_tab.starts[fidx]) : nullptr;
}
