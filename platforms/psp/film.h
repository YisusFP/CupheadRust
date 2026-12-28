#pragma once
// Rollo de cuadros completos de 480x272 (pack_film.py): el logo del arranque y el libro de partida nueva.
// Antes eran 34 y 25 hojas sueltas de 256 KB: no cabian a la vez en la cache y cada una costaba ~184 ms de
// tarjeta a media animacion. Aqui el archivo ya esta abierto y los cuadros van seguidos: 13 ms por cuadro,
// en segundo plano, con ocho de adelanto. Lo incluye campaign.cpp y solo lo usa el hilo del juego.
#include <pspiofilemgr.h>
#include <pspkernel.h>
#include <cstdio>
#include <cstring>
#include "boot_log.h"

void gu_film_frame(const unsigned char* data,int alpha);

struct Film {
    static constexpr int head=512, bytes=1024+480*272, most=8, least=4;
    // Lo que se deja libre para lo demas. Con 1 MB el rollo no cabia si la build crecia un poco, y sin decir nada el logo
    // y el libro salian con las hojas viejas: borrosas y a tirones. El titulo y el libro no piden nada mas mientras duran.
    static constexpr int reserve=384*1024;
    struct Cell {int frame;};
    Cell cells[most];
    unsigned char* data=nullptr;
    SceUID block=-1;
    char name[16]{};
    int room=0, total=0, perFile=0;
    int files[2]={-1,-1};
    int next=0;       // Siguiente cuadro por pedir.
    int reading=-1;   // Celda que se esta llenando.
    int position=-1;  // Cuadro donde quedo el archivo.
    int faults=0;
    int playhead=0, shown=-1;
    bool tried=false;

    bool active()const{return room>0;}
    bool part(int i){
        char path[40];
        snprintf(path,sizeof path,"assets/film_%s_%d.bin",name,i);
        const int f=sceIoOpen(path,PSP_O_RDONLY,0);
        if(f<0)return false;
        alignas(64) unsigned h[4];
        const bool ok=sceIoRead(f,h,16)==16 && !memcmp(h,"FLM1",4) && h[1]>0 && h[1]<2000 && h[3]>0 &&
            h[2]==unsigned(i*(i?perFile:0)) &&
            sceIoLseek32(f,0,PSP_SEEK_END)==int(head+h[3]*bytes);
        if(!ok){sceIoClose(f);return false;}
        if(!i){total=int(h[1]);perFile=int(h[3]);}
        files[i]=f;
        return true;
    }
    // Un solo intento por escena: sin el archivo, la escena se dibuja con sus hojas de siempre.
    bool open(const char* which){
        if(active() || tried)return active();
        tried=true;
        snprintf(name,sizeof name,"%s",which);
        if(!part(0) || (total>perFile && (total>2*perFile || !part(1)))){close_files();total=0;boot_log("film: falta el archivo, hojas viejas");return false;}
        for(int n=most;n>=least;--n){
            if(sceKernelMaxFreeMemSize()<SceSize(n*bytes+reserve))continue;
            block=sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER,"film",PSP_SMEM_Low,n*bytes+64,nullptr);
            if(block<0)continue;
            data=static_cast<unsigned char*>(sceKernelGetBlockHeadAddr(block));
            data+=(64-(uintptr_t(data)&63))&63;
            room=n;
            break;
        }
        if(!room){close_files();total=0;boot_log("film: sin memoria, hojas viejas");return false;}
        for(auto& c:cells)c={-1};
        next=0;reading=-1;position=-1;faults=0;playhead=0;shown=-1;
        return true;
    }
    void close_files(){
        for(int& f:files){if(f>=0)sceIoClose(f);f=-1;}
        position=-1;
    }
    // gu_present espera al GE en cada cuadro, asi que entre cuadros nadie lee ya estas celdas.
    void close(){
        if(reading>=0){SceInt64 n;sceIoWaitAsync(files[file_of(cells[reading].frame)],&n);reading=-1;}
        close_files();
        if(block>=0)sceKernelFreePartitionMemory(block);
        block=-1;data=nullptr;room=total=0;
    }
    void rewind_scene(){close();tried=false;}
    int file_of(int frame)const{return frame>=perFile;}
    int ahead()const{
        int n=0;
        for(int i=0;i<room;++i)if(i!=reading && cells[i].frame>playhead)++n;
        return n;
    }
    // Con cuatro cuadros de margen (166 ms) cabe otra lectura de la tarjeta sin que se note.
    bool relaxed()const{return !active() || next>=total || ahead()>=4;}

    // Tras un reposo los archivos quedan cerrados: se abren otra vez y se repite el cuadro.
    bool recover(){
        reading=-1;
        close_files();
        if(++faults<=30 && part(0) && (total<=perFile || part(1)))return true;
        close();
        return false;
    }
    // Llena el adelanto completo. Solo bajo la pantalla de carga.
    void fill(){
        while(active() && (reading>=0 || next<(total<room?total:room))){
            pump();
            if(reading>=0)sceKernelDelayThread(1000);
        }
    }
    void pump(){
        if(!active())return;
        if(reading>=0){
            SceInt64 got=0;
            const int f=files[file_of(cells[reading].frame)];
            const int state=sceIoPollAsync(f,&got);
            if(state>0)return;
            auto& c=cells[reading];
            if(state==0 && got==bytes){
                sceKernelDcacheWritebackRange(data+reading*bytes,bytes);
                position=c.frame+1;
                faults=0;
            }else{
                next=c.frame;
                c.frame=-1;
                if(!recover())return;
            }
            reading=-1;
        }
        if(next<playhead)next=playhead; // Si se atraso, no gastar lectura en cuadros que ya pasaron.
        if(next>=total)return;
        int cell=-1;
        for(int i=0;i<room;++i){
            const auto& c=cells[i];
            if(c.frame<0 || (c.frame<playhead && c.frame!=shown)){cell=i;break;}
        }
        if(cell<0)return;
        const int part_=file_of(next),f=files[part_],local=next-part_*perFile;
        const int at=head+local*bytes;
        if(((position!=next || local==0) && sceIoLseek32(f,at,PSP_SEEK_SET)!=at) ||
           sceIoReadAsync(f,data+cell*bytes,bytes)<0){recover();return;}
        cells[cell].frame=next++;
        reading=cell;
    }
    // Dibuja el cuadro pedido o, si aun no llega, el anterior mas cercano.
    bool draw(int frame,int alpha=255){
        if(!active())return false;
        if(frame>=total)frame=total-1;
        if(frame>playhead)playhead=frame;
        int best=-1;
        for(int i=0;i<room;++i){
            if(i==reading || cells[i].frame<0 || cells[i].frame>frame)continue;
            if(best<0 || cells[i].frame>cells[best].frame)best=i;
        }
        if(best<0)return true;
        shown=cells[best].frame;
        gu_film_frame(data+best*bytes,alpha);
        return true;
    }
};
