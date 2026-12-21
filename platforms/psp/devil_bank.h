#pragma once
#include <lz4.h>

// Optional, read-only sidecar. Keep the original GU path for old installations.
class DevilBank {
    struct Entry {
        char path[64];
        Header header;
        unsigned offset, size;
    };
    static_assert(sizeof(Entry)==88);
    Entry entries[136];
    // All synchronous bank reads run on the rendering thread. Async GU I/O
    // uses a separate pending buffer, never this decompression input.
    alignas(64) inline static unsigned char block[144*1024];
    const unsigned char* memory=nullptr;
    unsigned memorySize=0;
    // Optional compressed pages outside the 4 MiB prefix. Never used by the GE.
    struct Extra {unsigned offset,size;unsigned char* data;};
    Extra hot[3]{};
    int hotId=-1;
    const unsigned char* resident(const Entry& e)const{
#ifdef CUPHEAD_LIVE
        if(mapped){
            unsigned pos=locations[&e-entries];
            if(pos)return memory+pos;
        }else
#endif
        if(memory && e.offset<=memorySize && e.size<=memorySize-e.offset)return memory+e.offset;
        for(const auto& h:hot)if(h.data && e.offset==h.offset && e.size==h.size)return h.data;
        return nullptr;
    }
    int file=-1;
    unsigned count=0;
#ifdef CUPHEAD_LIVE
    bool segmented=false, devil=false, mapped=false;
    unsigned locations[136];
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
    const Entry* findChunk(const SDL_Texture& t)const{
        if(!memory)return nullptr;
        for(unsigned i=0;i<count;++i){
            const auto& e=entries[i];
            if(strncmp(t.path,e.path,64))continue;
            auto& h=e.header;
            return h.tw==t.tw && h.th==t.th && h.w==t.w && h.h==t.h &&
                !memcmp(h.magic,"GU01",4) && resident(e)?&e:nullptr;
        }
        return nullptr;
    }
#endif
public:
    unsigned warm_attacks(){
        if(!memory || file<0 || hotId>=0)return 0;
        constexpr unsigned reserve=2*1024*1024;
        unsigned available=sceKernelMaxFreeMemSize();
        if(available<=reserve)return 0;
        unsigned budget=available-reserve;
        if(budget>212*1024)budget=212*1024;
        const char* names[]={"assets/devil_p1_atlas_13.gu","assets/devil_p1_atlas_11.gu","assets/devil_p1_atlas_18.gu"};
        const Entry* wanted[3]{};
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
        if(dst && sceKernelMaxFreeMemSize()>=reserve)for(unsigned i=0;i<n;++i){
            const Entry& e=*wanted[i];
            if(sceIoLseek32(file,e.offset,PSP_SEEK_SET)!=int(e.offset) ||
               sceIoRead(file,dst+used,e.size)!=int(e.size))continue;
            hot[i]={e.offset,e.size,dst+used};
            used+=e.size;
        }
        if(!used){sceKernelFreePartitionMemory(hotId);hotId=-1;}
        return used;
    }
    void close(){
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
        const auto* e=findChunk(t);
        return e && tree_me::predict(&t,resident(*e),e->size,t.tw*t.th,segmented?tree_me::RunChunks:tree_me::RawLz4);
    }
#endif
    bool chunked()const{return segmented && memory;}
    bool chunk(const SDL_Texture& t,unsigned char* dst,unsigned index)const{
        const auto* e=findChunk(t);
        return segmented && e && unpack_tree(resident(*e),e->size,dst,t.tw*t.th,index,index+1);
    }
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
        if(segmented)magic="DLZ2";
#endif
        if(memcmp(tag,magic,4) || tag[1]>136 ||
           sceIoRead(file,entries,tag[1]*sizeof(Entry))!=int(tag[1]*sizeof(Entry))){
            close();
            return;
        }
        count=tag[1];
    }
    // Oversized banks keep their descriptor for pages beyond the cached prefix.
    bool cached(const char* path)const{
        if(!memory)return false;
        for(unsigned i=0;i<count;++i){
            const auto& e=entries[i];
            if(!strncmp(path,e.path,64))return resident(e)!=nullptr;
        }
        return false;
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
        const unsigned bytes=unsigned(length)<capacity?unsigned(length):capacity;
        if(
           sceIoLseek32(file,0,PSP_SEEK_SET)!=0 ||
           sceIoRead(file,dst,bytes)!=int(bytes))return 0;
        memory=dst;
        memorySize=bytes;
        if(bytes==unsigned(length)){sceIoClose(file);file=-1;}
        return memorySize;
    }
    bool read(const SDL_Texture& t,void* palette,unsigned char* dst,unsigned& size,unsigned& decode,unsigned first=0){
        unsigned lo=0,hi=count;
        while(lo<hi){
            unsigned mid=(lo+hi)/2;
            const Entry& e=entries[mid];
            int cmp=strncmp(t.path,e.path,64);
            if(cmp<0){hi=mid;continue;}
            if(cmp>0){lo=mid+1;continue;}
            const auto& h=e.header;
            if(memcmp(h.magic,"GU01",4)||h.tw!=t.tw||h.th!=t.th||h.w!=t.w||h.h!=t.h||
               e.size<=1024||e.offset>0x7fffffff)return false;
            const unsigned char* src=resident(e);
            if(!src){
                if(e.size>sizeof(block) || file<0 || sceIoLseek32(file,e.offset,PSP_SEEK_SET)!=int(e.offset) ||
                   sceIoRead(file,block,e.size)!=int(e.size))return false;
                src=block;
            }
            const unsigned start=perf::now();
#ifdef CUPHEAD_LIVE_ME
            if(!tree_me::consume(&t,dst,t.tw*t.th))
#endif
            {
#ifdef CUPHEAD_LIVE
            if(segmented){
                unsigned bytes=t.tw*t.th;
                if(!unpack_tree(src,e.size,dst,bytes,first,(bytes+16383)/16384))return false;
            }else
#endif
            {
            int n=LZ4_decompress_safe((const char*)src+1024,(char*)dst,e.size-1024,t.tw*t.th);
            if(n!=t.tw*t.th)return false;
            }
            }
            memcpy(palette,src,1024);
            decode=perf::now()-start;
            size=src==block?e.size:0;
            return true;
        }
        return false;
    }
};
