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
        if(memory && e.offset<=memorySize && e.size<=memorySize-e.offset)return memory+e.offset;
        for(const auto& h:hot)if(h.data && e.offset==h.offset && e.size==h.size)return h.data;
        return nullptr;
    }
    int file=-1;
    unsigned count=0;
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
        memory=nullptr;
        memorySize=0;
    }
    void open(const char* path="assets/devil.lz4"){
        close();
        file=sceIoOpen(path,PSP_O_RDONLY,0);
        if(file<0)return;
        unsigned tag[2];
        if(sceIoRead(file,tag,8)!=8 || memcmp(tag,"DLZ1",4) || tag[1]>136 ||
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
        const unsigned bytes=unsigned(length)<capacity?unsigned(length):capacity;
        if(
           sceIoLseek32(file,0,PSP_SEEK_SET)!=0 ||
           sceIoRead(file,dst,bytes)!=int(bytes))return 0;
        memory=dst;
        memorySize=bytes;
        if(bytes==unsigned(length)){sceIoClose(file);file=-1;}
        return memorySize;
    }
    bool read(const SDL_Texture& t,void* palette,unsigned char* dst,unsigned& size,unsigned& decode){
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
            int n=LZ4_decompress_safe((const char*)src+1024,(char*)dst,e.size-1024,t.tw*t.th);
            if(n!=t.tw*t.th)return false;
            memcpy(palette,src,1024);
            decode=perf::now()-start;
            size=src==block?e.size:0;
            return true;
        }
        return false;
    }
};
