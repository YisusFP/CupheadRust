#pragma once
// Texture pages become drawable by rows. A page takes a slot as soon as it is
// requested, but only the rows of the sprites on screen are decoded at once.
// pump_fills() finishes the rest in frames that have time left. The GE may be
// reading a page meanwhile: it only samples rows that were ready when bound,
// and bands are multiples of the 8-row swizzle blocks.
constexpr unsigned bandRows=64;
struct Fill {
    enum Kind : unsigned char {Done, Stream, Bands, Card, Raw};
    Kind kind=Done;
    bool counted=false;
    unsigned char bands=0,have=0,want=0; // One bit per band.
    unsigned bandBytes=0;
    const unsigned char* blob=nullptr;   // RAM copy (Stream, Bands, Raw).
    unsigned offset=0;                   // Position in the bank file (Card).
    unsigned order=0;                    // Requests are served in turn.
    DevilBank* bank=nullptr;
    page_lz::BandTable table;
    page_lz::Page stream;
    unsigned char all()const{return (1u<<bands)-1;}
};
Fill fills[slotCount];
// Slots whose source is a shared buffer, which cannot be reused until done.
int blockSlot=-1, rawSlot=-1;
// Each half of the read buffer can hold one compressed sheet of hd_bank.h.
int halfSlot[2]={-1,-1};
// Off while loading: pages are then prepared whole, as before.
bool lazyRows=false;
unsigned bandCost=0,fillOrder=0,openFills=0;
unsigned bandsNeeded=0,bandsIdle=0,bandsLoad=0,cardBands=0;

bool page_in_vram(int i){
    return i<vramSlots || i==hudSlot
#ifdef CUPHEAD_PSP_OPT
        || (i>=frogFirst && i<liveBase)
#endif
        ;
}
void close_fill(int i){
    fills[i].kind=Fill::Done;
    if(fills[i].counted){fills[i].counted=false;--openFills;}
    if(blockSlot==i)blockSlot=-1;
    if(rawSlot==i)rawSlot=-1;
    for(int& half:halfSlot)if(half==i)half=-1;
}
bool fill_complete(int i){return fills[i].kind==Fill::Done;}
void lose_page(int i){
    auto& s=slots[i];
    close_fill(i);
    if(s.owner)s.owner->slot=-1;
    s.owner=nullptr;
    s.stamp=0;
    if(bound==&s)bound=nullptr;
}
// The banks may live in volatile memory that is about to be given back.
void drop_unfinished(){
    for(int i=0;i<slotCount;++i)if(!fill_complete(i))lose_page(i);
}
unsigned band_mask(const SDL_Texture& t,unsigned bands,int y0,int y1){
    if(y0<0)y0=0;
    if(y1>t.th)y1=t.th;
    if(y1<=y0)return 0;
    const int rows=t.th/int(bands);
    const unsigned first=y0/rows,last=(y1-1)/rows;
    return ((2u<<last)-1)&~((1u<<first)-1);
}
bool finish_page(int i);

// One band. The caller handles the time counters.
bool fill_band(int i,unsigned k){
    auto& f=fills[i];
    if(f.kind!=Fill::Raw && stale_bank())return false;
    unsigned char* const dst=pixels(i)+k*f.bandBytes;
    unsigned first=k,end=k+1;
    if(f.kind==Fill::Stream){
        // Compressed rows only decode in order. Never placed in VRAM.
        const unsigned before=f.stream.ready();
        if(!f.stream.decode((k+1)*f.bandBytes))return false;
        first=before/f.bandBytes;
        end=f.stream.ready()/f.bandBytes;
    }else if(f.kind==Fill::Raw)copy_pixels(dst,f.blob+k*f.bandBytes,f.bandBytes);
    else{
        const unsigned size=f.table.size[k];
        const unsigned char* src=f.blob+f.table.start[k];
        if(f.kind==Fill::Card){
            if(blockSlot>=0 && blockSlot!=i && !finish_page(blockSlot))lose_page(blockSlot);
            if(size>DevilBank::blockBytes)return false;
            const unsigned start=perf::now();
            const bool ok=f.bank->fetch(f.offset+f.table.start[k],DevilBank::scratch(),size);
            const unsigned took=perf::now()-start;
            perf::frame.io+=took;
            perf::frame.bytes+=size;
            if(took>perf::frame.longest_read){
                perf::frame.longest_read=took;
                perf::frame.texture=slots[i].owner->path;
            }
            if(!ok)return false;
            src=DevilBank::scratch();
            ++cardBands;
        }
        auto* out=page_in_vram(i)?transfer:dst;
        if(!page_lz::decode_block(src,size,out,f.bandBytes))return false;
        if(out!=dst)copy_pixels(dst,out,f.bandBytes);
    }
    // Volatile data can vanish under the decoder when the console sleeps.
    if(f.kind!=Fill::Raw && stale_bank())return false;
    for(unsigned j=first;j<end;++j)f.have|=1u<<j;
    if(end>first)sceKernelDcacheWritebackRange(pixels(i)+first*f.bandBytes,(end-first)*f.bandBytes);
    // Drop texels that the GE cached from this page before.
    if(bound==&slots[i])bound=nullptr;
    if(f.have==f.all())close_fill(i);
    return true;
}
bool fill_bands(int i,unsigned mask,unsigned& counter){
    auto& f=fills[i];
    if(f.kind==Fill::Done)return true;
    mask&=f.all();
    if(!(mask&~f.have))return true;
    const unsigned start=perf::now(),io=perf::frame.io;
    bool ok=true;
    unsigned done=0;
    for(unsigned k=0;ok && k<f.bands && f.kind!=Fill::Done;++k)
        if((mask>>k&1) && !(f.have>>k&1)){ok=fill_band(i,k);++done;}
    const unsigned cost=perf::now()-start-(perf::frame.io-io);
    perf::frame.copy+=cost;
    ++decodeCount;decodeTime+=cost;
    if(!perf::frame.texture && slots[i].owner)perf::frame.texture=slots[i].owner->path;
    if(!ok){++perf::frame.errors;return false;}
    counter+=done;
    if(done)bandCost=bandCost?(3*bandCost+cost/done)/4:cost/done;
    return true;
}
bool finish_page(int i){
    unsigned& counter=lazyRows?bandsNeeded:bandsLoad;
    return fill_bands(i,~0u,counter);
}
// Rows y0..y1 of the page, plus the neighbours that the bilinear filter reads.
bool need_rows(int i,int y0,int y1){
    auto& f=fills[i];
    if(f.kind==Fill::Done)return true;
    const unsigned mask=band_mask(*slots[i].owner,f.bands,y0-1,y1+1);
    if(!(mask&~f.have))return true;
    if(f.have)++finishedOnDemand;
    gu_kick(); // Descomprimir mientras el GE pinta lo anterior.
    if(fill_bands(i,mask,bandsNeeded))return true;
    lose_page(i);
    ++cache_errors;
    return false;
}
void want_rows(int i,int y0,int y1){
    auto& f=fills[i];
    if(f.kind!=Fill::Done)f.want|=band_mask(*slots[i].owner,f.bands,y0-1,y1+1);
}
// Announced rows, then the shared buffers, then pages already on screen (the
// next pose is often on the same sheet), then new requests in turn.
unsigned fill_rank(int i){
    const auto& f=fills[i];
    if(f.kind==Fill::Done || !slots[i].owner)return 0;
    if(f.want&~f.have)return 4;
    if(f.kind==Fill::Card)return 0;
    if(i==rawSlot || i==blockSlot || i==halfSlot[0] || i==halfSlot[1])return 3;
    return f.have?2:1;
}
// Between the last draw and the swap. Rows that are still on the card are read
// ahead only when announced, because a read can stall.
void pump_fills(bool capped){
    if(!openFills || !lazyRows || stale_bank())return;
    for(unsigned steps=0;steps<(capped?8u:1u);++steps){
        const unsigned cost=bandCost?bandCost:2000;
        if(perf::hud_frame_us()+cost>11000)return;
        int best=-1;
        unsigned rank=0;
        for(int i=0;i<slotCount;++i){
            const unsigned r=fill_rank(i);
            if(!r || r<rank)continue;
            if(r>rank || (r==1?int(fills[i].order-fills[best].order)<0:slots[i].stamp>slots[best].stamp)){
                best=i;rank=r;
            }
        }
        if(best<0)return;
        auto& f=fills[best];
        const unsigned todo=(rank==4?f.want:f.all())&~f.have;
        if(!fill_bands(best,todo&-todo,bandsIdle)){lose_page(best);return;}
        ++sliced;
    }
}
