#pragma once
// El desierto de Djimmi (pack_djimmi_dunes.py): 288 cuadros a 24 por segundo que giran sin parar. No caben en memoria,
// asi que se leen de la tarjeta en segundo plano, unos cuantos por delante: 60 KB por cuadro, 1,4 MB por segundo. Es
// lo mismo que hace film.h con el logo, pero en bucle y en DXT. Lo incluye djimmi_stage.h.
#include <pspiofilemgr.h>
#include <pspkernel.h>
#include <cstring>

void gu_dune_frame(const unsigned char* data,int top,int soft,int solid,const unsigned char* lost,float shade);

struct DuneFilm {
    static constexpr int head=512,bytes=61440,total=288,most=8,least=3;
    static constexpr int top=72,soft=56,solid=144;
    int number[most];     // Cuadro que hay en cada celda, contando vueltas; -1, ninguno.
    unsigned char* data=nullptr;
    SceUID block=-1;
    int file=-1,room=0;
    int now=0,next=0;     // El que toca y el siguiente por pedir.
    int reading=-1;       // Celda que se esta llenando.
    int position=-1;      // Cuadro de la pelicula donde quedo el archivo.
    int shown=-1,faults=0;
    unsigned late=0;      // Cuadros que se vieron repetidos (para medir).

    // `keep`: memoria que debe quedar libre despues.
    void open(unsigned keep,int first){
        close();
        alignas(64) unsigned h[3];
        file=sceIoOpen("assets/djimmi_dunes.bin",PSP_O_RDONLY,0);
        if(file<0 || sceIoRead(file,h,sizeof h)!=int(sizeof h) || memcmp(h,"DUN1",4) || h[1]!=total || h[2]!=bytes){
            close();
            return;
        }
        for(room=most;room>=least;--room){
            if(sceKernelMaxFreeMemSize()<unsigned(room*bytes+64)+keep)continue;
            block=sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER,"dunes",PSP_SMEM_Low,room*bytes+64,nullptr);
            if(block>=0)break;
        }
        if(block<0){close();return;}
        data=static_cast<unsigned char*>(sceKernelGetBlockHeadAddr(block));
        data+=(64-(uintptr_t(data)&63))&63;
        rewind(first);
    }
    // El GE ya no lee ninguna celda: gu_present lo espera en cada cuadro.
    void close(){
        settle();
        if(file>=0)sceIoClose(file);
        if(block>=0)sceKernelFreePartitionMemory(block);
        file=block=-1;data=nullptr;room=0;
    }
    void settle(){
        if(reading>=0){SceInt64 n;sceIoWaitAsync(file,&n);}
        reading=-1;position=-1;
    }
    // Al empezar un intento, con la pantalla tapada: los primeros cuadros quedan listos.
    void rewind(int first){
        if(!data)return;
        settle();
        for(int& n:number)n=-1;
        now=next=first;faults=0;shown=-1;
        for(int i=0;i<least;++i){pump();land(true);}
    }
    void land(bool wait){
        if(reading<0)return;
        SceInt64 got=0;
        const int state=wait?sceIoWaitAsync(file,&got):sceIoPollAsync(file,&got);
        if(!wait && state>0)return;
        if(got==bytes){
            sceKernelDcacheWritebackRange(data+reading*bytes,bytes);
            position=number[reading]%total+1;
            faults=0;
        }else{
            next=number[reading];
            number[reading]=-1;
            position=-1;
            if(++faults>30){reading=-1;close();return;}
        }
        reading=-1;
    }
    // Una lectura a la vez. Si se atraso, no gasta tarjeta en cuadros que ya pasaron.
    void pump(){
        if(!data)return;
        land(false);
        if(!data || reading>=0)return;
        if(next<now)next=now;
        if(next>=now+room)return; // Esa celda aun guarda uno que falta por ver.
        const int cell=next%room;
        const int frame=next%total,at=head+frame*bytes;
        if((position!=frame && sceIoLseek32(file,at,PSP_SEEK_SET)!=at) ||
           sceIoReadAsync(file,data+cell*bytes,bytes)<0){position=-1;if(++faults>30)close();return;}
        number[cell]=next++;
        reading=cell;
    }
    void draw(const unsigned char* lost,float shade){
        if(!data)return;
        int best=-1;
        for(int i=0;i<room;++i)
            if(i!=reading && number[i]>=0 && number[i]<=now && (best<0 || number[i]>number[best]))best=i;
        if(best<0)return;
        shown=number[best];
        late+=shown!=now;
        gu_dune_frame(data+best*bytes,top,soft,solid,lost,shade);
    }
};
