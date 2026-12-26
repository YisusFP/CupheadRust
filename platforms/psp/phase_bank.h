#pragma once
// Un jefe que no cabe entero en memoria (Djimmi: 8,9 MB comprimido). Lo incluye gu_assets.cpp.
//
// El banco trae sus hojas ordenadas por fase. Lo que se usa siempre queda fijo y el resto comparte dos turnos: cuando
// una fase ya no se dibuja, su turno se llena desde la tarjeta con la de despues de la siguiente, a trozos y en segundo
// plano. Si algo se pide antes de tiempo, DevilBank lo lee de la tarjeta como siempre: solo se pierde velocidad.
struct PhaseBank {
    static constexpr int turns=4;      // 0 y 1: lo fijo. 2 y 3: las fases, por turnos.
    static constexpr unsigned chunk=64*1024;
    struct Turn {
        unsigned at=0,room=0;          // Sitio, contando seguidas la memoria volatil y la libre.
        unsigned from=0,size=0,got=0;  // Bytes del archivo que le tocan y los ya leidos.
        unsigned cut=0;                // Cuantos van antes de la frontera entre las dos memorias.
        int id=-1;
        bool ready=false;
    } turn[turns];
    unsigned char *low=nullptr,*high=nullptr;
    unsigned lowSize=0,highSize=0;
    int block=-1,file=-1,busy=-1;      // `busy`: turno con una lectura pendiente.
    unsigned asked=0;
    SDL_Texture* sheets=nullptr;

    unsigned char* place(const Turn& t,unsigned done)const{
        const unsigned at=done<t.cut?t.at+done:(t.at<lowSize && t.cut<t.size?lowSize+(done-t.cut):t.at+done);
        return at<lowSize?low+at:high+(at-lowSize);
    }
    void wait(){
        if(busy>=0){SceInt64 n;sceIoWaitAsync(file,&n);}
        busy=-1;
    }
    void close(){
        wait();
        if(file>=0)sceIoClose(file);
        if(block>=0)sceKernelFreePartitionMemory(block);
        *this=PhaseBank();
    }
    // Ninguna hoja a medio descomprimir puede quedarse leyendo de aqui.
    void vacate(int k){
        auto& t=turn[k];
        if(t.id<0)return;
        for(int p=0;p<2;++p){
            auto& part=devil_bank.parts[2*k+p];
            if(part.data)for(int i=0;i<slotCount;++i)
                if(!fill_complete(i) && fills[i].blob>=part.data && fills[i].blob<part.data+part.size && !finish_page(i))lose_page(i);
            part={};
        }
        t.id=-1;t.ready=false;
    }
    void publish(int k){
        auto& t=turn[k];
        devil_bank.parts[2*k]={t.from,t.cut,place(t,0)};
        if(t.cut<t.size)devil_bank.parts[2*k+1]={t.from+t.cut,t.size-t.cut,place(t,t.cut)};
        t.ready=true;
    }
    bool assign(int k,int id,const char* first,const char* end){
        auto& t=turn[k];
        if(busy==k)wait();
        vacate(k);
        if(!low || !devil_bank.span(first,end,t.from,t.size) || t.size>t.room || t.at+t.room>lowSize+highSize){t.size=0;return false;}
        t.cut=t.at<lowSize?devil_bank.whole_pages(t.from,t.size,lowSize-t.at):t.size;
        // Lo que pasa de la frontera empieza en la memoria libre: el hueco cuenta contra el sitio del turno.
        if(t.cut<t.size && lowSize+(t.size-t.cut)>t.at+t.room){t.size=0;return false;}
        t.got=0;t.id=id;t.ready=false;
        return true;
    }
    unsigned step(const Turn& t)const{
        unsigned n=(t.got<t.cut?t.cut:t.size)-t.got;
        return n<chunk?n:chunk;
    }
    // Con la pantalla de carga puesta.
    bool finish(int k){
        auto& t=turn[k];
        if(t.id<0)return false;
        wait(); // Un trozo a medias se vuelve a pedir.
        while(!t.ready){
            const unsigned end=t.got<t.cut?t.cut:t.size,n=end-t.got;
            if(sceIoLseek32(file,int(t.from+t.got),PSP_SEEK_SET)<0 || sceIoRead(file,place(t,t.got),n)!=int(n) || stale_bank()){
                t.ready=true; // Sin publicar: se queda la lectura directa de la tarjeta.
                return false;
            }
            t.got+=n;
            if(t.got==t.size)publish(k);
        }
        return true;
    }
    // Una vez por cuadro, en la pelea.
    void pump(){
        if(file<0 || stale_bank())return;
        if(busy>=0){
            SceInt64 got=0;
            const int state=sceIoPollAsync(file,&got);
            if(state>0)return;
            auto& t=turn[busy];
            const int k=busy;
            busy=-1;
            if(state<0 || got!=int(asked)){t.ready=true;return;}
            t.got+=asked;
            if(t.got==t.size)publish(k);
        }
        for(int k=2;k<turns;++k){
            auto& t=turn[k];
            if(t.id<0 || t.ready)continue;
            asked=step(t);
            if(sceIoLseek32(file,int(t.from+t.got),PSP_SEEK_SET)>=0 && sceIoReadAsync(file,place(t,t.got),asked)>=0)busy=k;
            else t.ready=true;
            return;
        }
    }
};
PhaseBank phaseBank;
PhasePlan phasePlan;
void phase_path(char (&path)[64],int page){snprintf(path,sizeof path,"assets/%s_atlas_%d.gu",phasePlan.name,page);}
bool phase_assign(int k,int id,const short* pages){
    char first[64],end[64];
    phase_path(first,pages[0]);phase_path(end,pages[1]);
    return phaseBank.assign(k,id,first,end);
}
