#pragma once
// Hojas comprimidas que entran y salen de la RAM durante la pelea. Solo lo incluye gu_assets.cpp.
// Para jefes cuyo banco no cabe entero (la Baronesa: 7,9 MB en 5,6). Quien dibuja dice que hojas quiere, en orden de
// urgencia (gu_want_sheets); las que quepan se leen de la tarjeta de una en una, sin parar el juego, y ocupan el sitio
// de las que ya nadie pide. Si una hace falta antes de llegar, se lee en el acto como siempre (Fill::Card).
struct SheetStore {
    static constexpr int most=136;
    struct Sheet {unsigned offset,size;unsigned char* data;bool wanted;uint8_t rank;}; // rank: 0 es la mas urgente
    struct Region {unsigned char* base;unsigned bytes;};
    Sheet sheets[most];
    Region regions[2];
    int count=0;
    int file=-1;          // Descriptor propio: el del banco sigue libre para las lecturas en el acto.
    int coming=-1;        // La que se esta leyendo.
    unsigned char* landing=nullptr;
    uint8_t queue[most];
    int queued=0,next=0;
    unsigned reads=0,failed=0;

    void open(const char* path,unsigned char* a,unsigned na,unsigned char* b,unsigned nb){
        close();
        file=sceIoOpen(path,PSP_O_RDONLY,0);
        regions[0]={a,na};
        regions[1]={b,nb};
    }
    void add(unsigned offset,unsigned size){if(count<most)sheets[count++]={offset,size,nullptr,false,0};}
    void close(){
        if(coming>=0){SceInt64 n;sceIoWaitAsync(file,&n);}
        if(file>=0)sceIoClose(file);
        file=coming=-1;
        landing=nullptr;
        count=queued=next=0;
        reads=failed=0;
    }
    const unsigned char* at(int i)const{return (i>=0 && i<count)?sheets[i].data:nullptr;}
    unsigned room()const{return regions[0].bytes+regions[1].bytes;}

    // Hojas en orden de urgencia. Las que no caben juntas quedan para otra llamada.
    void plan(const uint8_t* order,int n){
        for(int i=0;i<count;++i)sheets[i].wanted=false;
        // Los huecos entre hojas nunca se aprovechan del todo.
        const unsigned limit=room()-room()/24;
        unsigned used=0;
        queued=next=0;
        for(int k=0;k<n;++k){
            if(order[k]>=count)continue;
            Sheet& s=sheets[order[k]];
            if(s.wanted)continue;
            if(used+s.size>limit)break;
            used+=s.size;
            s.wanted=true;
            s.rank=uint8_t(k<255?k:255);
            if(!s.data)queue[queued++]=order[k];
        }
    }
    // El hueco de `bytes` que menos hojas sobrantes desaloja. `busy`: una franja se esta descomprimiendo de ahi.
    // Tambien puede quitar las pedidas menos urgentes que `rank`: con la RAM casi llena quedan huecos sueltos donde
    // no cabe ninguna.
    template<typename Busy> unsigned char* find_room(unsigned bytes,Busy busy,int rank=255){
        unsigned char* best=nullptr;
        unsigned price=~0u;
        auto stays=[&](int i){return (sheets[i].wanted && sheets[i].rank<=rank) || busy(sheets[i].data);};
        auto consider=[&](unsigned char* from,const Region& r){
            if(from<r.base || from+bytes>r.base+r.bytes)return;
            unsigned cost=0;
            for(int i=0;i<count;++i){
                const Sheet& s=sheets[i];
                if(!s.data || s.data>=from+bytes || s.data+s.size<=from)continue;
                if(stays(i))return;
                cost+=s.size;
            }
            if(cost<price){price=cost;best=from;}
        };
        for(const auto& r:regions){
            if(!r.bytes)continue;
            consider(r.base,r);
            for(int i=0;i<count && price;++i)if(sheets[i].data){
                consider(sheets[i].data,r);
                consider(sheets[i].data+((sheets[i].size+63)&~63u),r);
            }
        }
        return best;
    }
    // Desalojada por otra mas urgente: vuelve a la cola. Nunca quita a una mas urgente que ella, asi que esto termina.
    void again(int k){
        if(queued==most){
            memmove(queue,queue+next,queued-next);
            queued-=next;next=0;
        }
        if(queued<most)queue[queued++]=uint8_t(k);
    }
    // Un paso: recoge la lectura terminada y pide la siguiente. `wait` es para las pantallas de carga.
    // Falso cuando ya no queda nada por traer.
    template<typename Busy> bool step(bool wait,Busy busy){
        if(file<0)return false;
        if(coming>=0){
            SceInt64 n=0;
            const int rc=wait?sceIoWaitAsync(file,&n):sceIoPollAsync(file,&n);
            if(rc>0)return true;
            Sheet& s=sheets[coming];
            if(rc==0 && n==SceInt64(s.size)){s.data=landing;++reads;}else ++failed;
            coming=-1;
        }
        while(next<queued && (sheets[queue[next]].data || !sheets[queue[next]].wanted))++next;
        if(next>=queued)return false;
        const int i=queue[next];
        Sheet& s=sheets[i];
        landing=find_room(s.size,busy);
        if(!landing)landing=find_room(s.size,busy,s.rank);
        if(!landing){
            // Si solo estorba una que se esta usando, se espera. Si los huecos no dan, se leera cuando haga falta.
            if(!find_room(s.size,[](const unsigned char*){return false;},s.rank)){s.wanted=false;++next;}
            return true;
        }
        for(int k=0;k<count;++k){
            Sheet& old=sheets[k];
            if(!old.data || old.data>=landing+s.size || old.data+old.size<=landing)continue;
            old.data=nullptr;
            if(old.wanted)again(k);
        }
        ++next;
        if(sceIoLseek32(file,int(s.offset),PSP_SEEK_SET)!=int(s.offset) || sceIoReadAsync(file,landing,s.size)<0){
            ++failed;
            return next<queued;
        }
        coming=i;
        return true;
    }
};
