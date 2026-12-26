#pragma once

// Optional, read-only sidecar. Keep the original GU path for old installations.
class DevilBank {
    struct Entry {
        char path[64];
        Header header;
        unsigned offset, size;
    };
    static_assert(sizeof(Entry)==88);
    static constexpr unsigned most=184;
    Entry entries[most];
    PageFormat format=PageFormat::Single;
    unsigned residentLimit=0; // DLZ3 leaves the rest of the tail to the HD tiles.
    // All synchronous bank reads run on the rendering thread. Async GU I/O
    // uses a separate pending buffer, never this decompression input.
    alignas(64) inline static unsigned char block[144*1024];
    const unsigned char* memory=nullptr;
    unsigned memorySize=0;
    // Optional compressed pages outside the 4 MiB prefix. Never used by the GE.
    struct Extra {unsigned offset,size;unsigned char* data;};
    static constexpr unsigned hotMost=16;
    Extra hot[hotMost]{};
    int hotId=-1;
    // What follows the prefix, in one piece (load_tail).
    unsigned tailFrom=0,tailSize=0;
    const unsigned char* tail=nullptr;
    // Or no prefix at all: sheets that come and go during the fight (sheet_store.h).
    // One for the three banks: only the level's bank streams.
    inline static SheetStore store;
    bool streaming=false;
    const unsigned char* resident(const Entry& e)const{
        if(streaming)return store.at(&e-entries);
#ifdef CUPHEAD_LIVE
        if(mapped){
            unsigned pos=locations[&e-entries];
            if(pos)return memory+pos;
        }else
#endif
        if(memory && e.offset<=memorySize && e.size<=memorySize-e.offset)return memory+e.offset;
        if(tail && e.offset>=tailFrom && e.offset-tailFrom<=tailSize && e.size<=tailSize-(e.offset-tailFrom))
            return tail+(e.offset-tailFrom);
        for(const auto& p:parts)if(p.data && e.offset>=p.from && e.offset-p.from<p.size)return p.data+(e.offset-p.from);
        for(const auto& h:hot)if(h.data && e.offset==h.offset && e.size==h.size)return h.data;
        return nullptr;
    }
    int file=-1;
    unsigned count=0;
#ifdef CUPHEAD_LIVE
    bool segmented=false, devil=false, mapped=false;
    unsigned locations[most];
    // Live can emulate a repacked bank using only the PC index. All payloads,
    // including misses, still come from the original Memory Stick file.
    unsigned loadOrder(unsigned char* dst,unsigned capacity,unsigned length){
        int fd=sceIoOpen("host0:/devil_order.bin",PSP_O_RDONLY,0);
        if(fd<0)return 0;
        const unsigned base=8+count*sizeof(Entry), total=base+count;
        int n=sceIoRead(fd,block,total+1);
        sceIoClose(fd);
        if(n!=int(total) || memcmp(block,"DLZ1",4) || memcmp(block+4,&count,4)
           || memcmp(block+8,entries,base-8) || capacity<base)return 0;
        memset(locations,0,sizeof locations);
        unsigned used=base,pages=0;
        for(unsigned j=0;j<count;){
            unsigned index=block[base+j];
            if(index>=count)return 0;
            unsigned start=entries[index].offset,run=0;
            do{
                index=block[base+j];
                if(index>=count)return 0;
                auto& e=entries[index];
                if(e.offset!=start+run)break;
                if(locations[index] || e.size<=1024 || e.size>sizeof block ||
                   e.offset>length || e.size>length-e.offset)return 0;
                if(e.size>capacity-used-run)break;
                locations[index]=used+run;
                run+=e.size;
                ++j;
            }while(j<count);
            if(!run)break;
            if(sceIoLseek32(file,start,PSP_SEEK_SET)!=int(start) ||
               sceIoRead(file,dst+used,run)!=int(run))return 0;
            used+=run;
            pages=j;
        }
        if(!pages)return 0;
        mapped=true;
        memory=dst;
        memorySize=used;
        std::printf("DEVORDER pages=%u bytes=%u\n",pages,used);
        return used;
    }
#endif
    const Entry* lookup(const SDL_Texture& t)const{
        unsigned lo=0,hi=count;
        while(lo<hi){
            const unsigned mid=(lo+hi)/2;
            const Entry& e=entries[mid];
            const int cmp=strncmp(t.path,e.path,64);
            if(cmp<0){hi=mid;continue;}
            if(cmp>0){lo=mid+1;continue;}
            const auto& h=e.header;
            return !memcmp(h.magic,"GU01",4) && h.tw==t.tw && h.th==t.th && h.w==t.w && h.h==t.h &&
                e.size>1024 && e.offset<=0x7fffffff?&e:nullptr;
        }
        return nullptr;
    }
public:
    // Consecutive pages placed anywhere in memory (phase_bank.h).
    struct Part {unsigned from=0,size=0;const unsigned char* data=nullptr;};
    static constexpr int partMost=8;
    Part parts[partMost];
    // Compressed page. blob is null while it only exists on the Memory Stick.
    struct Source {const unsigned char* blob;unsigned size,offset;PageFormat format;};
    // Position of a sheet in the bank, for sheet_store.h. -1 if it is not here.
    int index_of(const SDL_Texture& t)const{const Entry* e=lookup(t);return e?int(e-entries):-1;}
    int size()const{return int(count);}
    const char* name(int i)const{return entries[i].path;}
    SheetStore* sheets(){return streaming?&store:nullptr;}
    // Takes the volatile block and the free memory, minus `reserve`, and leaves both empty.
    unsigned open_store(const char* path,unsigned char* block,unsigned bytes,unsigned reserve){
        if(file<0 || !count || count>SheetStore::most || !banded() || hotId>=0)return 0;
        const unsigned available=sceKernelMaxFreeMemSize();
        unsigned extra=available>reserve?(available-reserve)&~255u:0;
        unsigned char* more=nullptr;
        if(extra>=64*1024){
            hotId=sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER,"gu_sheets",PSP_SMEM_Low,extra,nullptr);
            if(hotId>=0)more=static_cast<unsigned char*>(sceKernelGetBlockHeadAddr(hotId));
        }
        if(!more)extra=0;
        store.open(path,block,bytes,more,extra);
        for(unsigned i=0;i<count;++i)store.add(entries[i].offset,entries[i].size);
        streaming=store.file>=0;
        return streaming?bytes+extra:0;
    }
    bool find(const SDL_Texture& t,Source& out)const{
        const Entry* e=lookup(t);
        if(!e)return false;
        out={resident(*e),e->size,e->offset,format};
        return out.blob || file>=0;
    }
    const Entry* by_path(const char* path)const{
        unsigned lo=0,hi=count;
        while(lo<hi){
            const unsigned mid=(lo+hi)/2;
            const int cmp=strncmp(path,entries[mid].path,64);
            if(!cmp)return entries+mid;
            if(cmp<0)hi=mid;else lo=mid+1;
        }
        return nullptr;
    }
    // Metadata lookup for sheets omitted from gu.idx because they live in this bank.
    bool header_of(const char* path,Header& out)const{
        const Entry* e=by_path(path);
        if(!e || memcmp(e->header.magic,"GU01",4) || e->size<=1024 || e->offset>0x7fffffff)return false;
        out=e->header;
        return true;
    }
    // Rendering thread only. A failed read never leaves a page marked ready.
    bool fetch(unsigned offset,void* dst,unsigned bytes){
        return file>=0 && sceIoLseek32(file,int(offset),PSP_SEEK_SET)==int(offset) &&
            sceIoRead(file,dst,bytes)==int(bytes);
    }
    static constexpr unsigned blockBytes=sizeof block;
    static unsigned char* scratch(){return block;}
    unsigned warm_attacks(){
        if(!memory || file<0 || hotId>=0)return 0;
        // La particion no se usa en combate: los huecos adicionales salen del monton. Queda 1 MB
        // libre despues de cover.bin (455 KB en este nivel).
        constexpr unsigned reserve=1536*1024;
        unsigned available=sceKernelMaxFreeMemSize();
        if(available<=reserve)return 0;
        unsigned budget=available-reserve;
        // Las hojas que mas se leyeron de la tarjeta en combate (PSP-1000, 23 de diciembre), en orden.
        const char* names[]={"assets/cuphead_atlas_0.gu","assets/weapons_atlas_1.gu",
            "assets/devil_p3_atlas_6.gu","assets/devil_p3_atlas_7.gu","assets/devil_p3_atlas_8.gu",
            "assets/devil_p3_atlas_9.gu","assets/devil_p3_atlas_10.gu","assets/devil_p3_atlas_27.gu",
            "assets/devil_p3_atlas_32.gu","assets/devil_p1_atlas_14.gu","assets/devil_p1_atlas_12.gu",
            "assets/devil_p1_atlas_28.gu","assets/devil_p1_atlas_10.gu","assets/devil_p3_atlas_25.gu",
            "assets/devil_p1_atlas_49.gu","assets/devil_p1_atlas_11.gu"};
        static_assert(sizeof names/sizeof *names<=hotMost);
        const Entry* wanted[hotMost]{};
        unsigned bytes=0,n=0;
        for(auto name:names)for(unsigned i=0;i<count;++i){
            const Entry& e=entries[i];
            if(strncmp(name,e.path,64) || resident(e) || e.size<=1024 || e.size>sizeof(block)
               || e.offset>0x7fffffff || e.size>budget-bytes)continue;
            wanted[n++]=&e;
            bytes+=e.size;
            break;
        }
        if(!bytes)return 0;
        hotId=sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER,"devil_hot",PSP_SMEM_Low,bytes,nullptr);
        if(hotId<0)return 0;
        auto* dst=static_cast<unsigned char*>(sceKernelGetBlockHeadAddr(hotId));
        unsigned used=0;
        if(dst)for(unsigned i=0;i<n;++i){
            const Entry& e=*wanted[i];
            if(sceIoLseek32(file,e.offset,PSP_SEEK_SET)!=int(e.offset) ||
               sceIoRead(file,dst+used,e.size)!=int(e.size))continue;
            hot[i]={e.offset,e.size,dst+used};
            used+=e.size;
        }
        if(!used){sceKernelFreePartitionMemory(hotId);hotId=-1;}
        return used;
    }
    // Free memory takes as many of the pages after the prefix as it can, in file order. The fight then never waits
    // for the card. Leaves `reserve` bytes for the system.
    unsigned load_tail(unsigned reserve){
        if(!memory || file<0 || hotId>=0)return 0;
        const unsigned available=sceKernelMaxFreeMemSize();
        if(available<=reserve)return 0;
        const unsigned room=available-reserve;
        unsigned from=~0u,end=0;
        for(unsigned i=0;i<count;++i)if(!resident(entries[i]) && entries[i].offset<from)from=entries[i].offset;
        for(unsigned i=0;i<count;++i){
            const unsigned stop=entries[i].offset+entries[i].size;
            if(entries[i].offset>=from && stop-from<=room && stop>end)end=stop;
        }
        if(end<=from)return 0;
        hotId=sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER,"gu_tail",PSP_SMEM_Low,end-from,nullptr);
        auto* dst=hotId>=0?static_cast<unsigned char*>(sceKernelGetBlockHeadAddr(hotId)):nullptr;
        if(dst && fetch(from,dst,end-from)){tail=dst;tailFrom=from;tailSize=end-from;return tailSize;}
        if(hotId>=0)sceKernelFreePartitionMemory(hotId);
        hotId=-1;
        return 0;
    }
    // Bytes of the file from page `first` up to page `end`, or up to the last one if `end` is not in the bank.
    bool span(const char* first,const char* end,unsigned& from,unsigned& size)const{
        const Entry *a=by_path(first),*b=by_path(end);
        if(!a)return false;
        unsigned stop=b?b->offset:0;
        for(unsigned i=0;!b && i<count;++i)if(entries[i].offset+entries[i].size>stop)stop=entries[i].offset+entries[i].size;
        if(stop<=a->offset)return false;
        from=a->offset;size=stop-from;
        return true;
    }
    // How many of them, counting whole pages, fit in `room`.
    unsigned whole_pages(unsigned from,unsigned size,unsigned room)const{
        if(size<=room)return size;
        unsigned end=0;
        for(unsigned i=0;i<count;++i){
            const unsigned stop=entries[i].offset+entries[i].size;
            if(entries[i].offset>=from && stop<=from+room && stop-from>end)end=stop-from;
        }
        return end;
    }
    void close(){
        if(streaming)store.close();
        streaming=false;
        for(auto& p:parts)p={};
        tail=nullptr;tailFrom=tailSize=0;
        for(auto& h:hot)h={};
        if(hotId>=0)sceKernelFreePartitionMemory(hotId);
        hotId=-1;
        if(file>=0)sceIoClose(file);
        file=-1;
        count=0;
#ifdef CUPHEAD_LIVE
        segmented=devil=mapped=false;
#endif
        memory=nullptr;
        memorySize=0;
        format=PageFormat::Single;
        residentLimit=0;
    }
#ifdef CUPHEAD_LIVE
#ifdef CUPHEAD_LIVE_ME
    bool checkFinishPages(unsigned char* dst)const{
        unsigned checked=0;
        for(unsigned i=0;i<count;++i){
            const auto& e=entries[i];
            if(strncmp(e.path,"assets/rg_ui_atlas_10.gu",64) &&
               strncmp(e.path,"assets/rg_ui_atlas_11.gu",64) &&
               strncmp(e.path,"assets/cuphead_atlas_2.gu",64))continue;
            unsigned bytes=unsigned(e.header.tw)*e.header.th;
            if(!resident(e) || !bytes || bytes>262144 ||
               !unpack_tree(resident(e),e.size,dst,bytes,0,(bytes+16383)/16384))return false;
            ++checked;
        }
        return checked==3;
    }
    bool waitPrediction(const SDL_Texture& t)const{
        const auto* e=lookup(t);
        return e && resident(*e) && tree_me::predict(&t,resident(*e),e->size,t.tw*t.th,format);
    }
#endif
    bool chunked()const{return segmented && memory;}
#endif
    void open(const char* path="assets/devil.lz4"){
        close();
        file=sceIoOpen(path,PSP_O_RDONLY,0);
        if(file<0)return;
        unsigned tag[2];
        if(sceIoRead(file,tag,8)!=8){close();return;}
        const char* magic="DLZ1";
#ifdef CUPHEAD_LIVE
        devil=!strcmp(path,"assets/devil.lz4");
        segmented=!strcmp(path,"host0:/tree_chunks.lz4") || !strcmp(path,"host0:/forest_chunks.lz4");
        if(segmented){magic="DLZ2";format=PageFormat::Chain16;}
#endif
        if(memcmp(tag,magic,4) || tag[1]>most ||
           sceIoRead(file,entries,tag[1]*sizeof(Entry))!=int(tag[1]*sizeof(Entry))){
            close();
            return;
        }
        count=tag[1];
        openBands(path);
    }
    // A bank with no .lz4 beside it: it was written in this format from the start (pack_djimmi.py).
    bool open_only_bands(const char* path){
        close();
        file=sceIoOpen(path,PSP_O_RDONLY,0);
        unsigned h[5];
        if(file<0 || sceIoRead(file,h,sizeof h)!=int(sizeof h) || memcmp(h,"DLZ3",4) || !h[1] || h[1]>most ||
           sceIoRead(file,entries,h[1]*sizeof(Entry))!=int(h[1]*sizeof(Entry))){close();return false;}
        count=h[1];
        format=PageFormat::Bands;
        return true;
    }
    // Same pages, split into rows that decode on their own (pack_bands.py).
    // Accept them only if they were made from the bank that is installed.
    void openBands(const char* path){
        char name[64];
        const char* dot=strrchr(path,'.');
        if(!dot || dot-path>48 || !count)return;
        snprintf(name,sizeof name,"%.*s.bnd",int(dot-path),path);
        const int f=sceIoOpen(name,PSP_O_RDONLY,0);
        if(f<0)return;
        unsigned h[5]; // magic, count, source bytes, source directory hash, resident bytes
        const unsigned size=count*sizeof(Entry);
        const bool ok=sceIoRead(f,h,sizeof h)==int(sizeof h) && !memcmp(h,"DLZ3",4) && h[1]==count &&
            h[2]==unsigned(sceIoLseek32(file,0,PSP_SEEK_END)) && h[3]==bank_hash(entries,size);
        if(ok && sceIoRead(f,entries,size)==int(size)){
            sceIoClose(file);
            file=f;
            format=PageFormat::Bands;
            residentLimit=h[4];
#ifdef CUPHEAD_LIVE
            devil=segmented=false;
#endif
            return;
        }
        sceIoClose(f);
        if(ok)close(); // The directory was overwritten halfway.
    }
    bool banded()const{return format==PageFormat::Bands;}
    // Oversized banks keep their descriptor for pages beyond the cached prefix.
    bool cached(const char* path)const{
        const Entry* e=by_path(path);
        return e && resident(*e);
    }
    unsigned preload(unsigned char* dst,unsigned capacity){
        if(file<0 || !count)return 0;
        int length=sceIoLseek32(file,0,PSP_SEEK_END);
        if(length<=0 || !capacity)return 0;
#ifdef CUPHEAD_LIVE
        if(devil && capacity==4194304 && unsigned(length)>capacity){
            unsigned used=loadOrder(dst,capacity,length);
            if(used)return used;
        }
        if(segmented && unsigned(length)>capacity)return 0;
#endif
        unsigned bytes=unsigned(length)<capacity?unsigned(length):capacity;
        if(residentLimit && bytes>residentLimit)bytes=residentLimit;
        if(
           sceIoLseek32(file,0,PSP_SEEK_SET)!=0 ||
           sceIoRead(file,dst,bytes)!=int(bytes))return 0;
        memory=dst;
        memorySize=bytes;
        if(bytes==unsigned(length)){sceIoClose(file);file=-1;}
        return memorySize;
    }
};
