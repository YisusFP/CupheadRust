#pragma once
// La misma hoja con otros colores: solo cambia su paleta de 256 entradas (PaletteTone, shared/atlas_types.h). Evita
// guardar, descomprimir y dibujar una segunda version (la torre de noche de Grim, sus nubes bajo un relampago).
// Solo lo incluye gu_assets.cpp.
struct TonedPalettes {
    static constexpr int most=10,steps=32;
    struct Entry {
        const SDL_Texture* owner;
        const PaletteTone* tone;
        int level;
        unsigned stamp;
        bool inFlight; // El GE la lee hasta que termina la lista.
    };
    Entry entries[most]{};
    alignas(64) uint32_t colours[most][256];
    unsigned clock=0;

    void clear(){for(auto& e:entries)e={};}
    void ge_finished(){for(auto& e:entries)e.inFlight=false;}
    static uint32_t repaint(uint32_t c,const float (&m)[3][4]){
        const float r=c&255,g=c>>8&255,b=c>>16&255;
        uint32_t out=c&0xff000000u;
        for(int k=0;k<3;++k){
            const float v=m[k][0]*r+m[k][1]*g+m[k][2]*b+m[k][3];
            out|=uint32_t(v<=0?0:v>=255?255:int(v+.5f))<<(8*k);
        }
        return out;
    }
    // La paleta `source` a medio camino (0 a 1) de su otro color. Nulo si todas estan en uso: que se vacie la lista.
    const uint32_t* of(const SDL_Texture* t,const uint32_t* source){
        const int level=int(t->tone_level*steps+.5f);
        if(level<=0)return source;
        int pick=-1;
        for(int i=0;i<most;++i){
            auto& e=entries[i];
            if(e.owner==t && e.tone==t->tone && e.level==level){
                e.stamp=++clock;e.inFlight=true;
                return colours[i];
            }
            if(!e.inFlight && (pick<0 || e.stamp<entries[pick].stamp))pick=i;
        }
        if(pick<0)return nullptr;
        const float k=float(level)/steps;
        float m[3][4];
        for(int a=0;a<3;++a)for(int b=0;b<4;++b)m[a][b]=t->tone->m[a][b]*k+(a==b?1-k:0);
        for(int i=0;i<256;++i)colours[pick][i]=repaint(source[i],m);
        sceKernelDcacheWritebackRange(colours[pick],sizeof colours[pick]);
        entries[pick]={t,t->tone,level,++clock,true};
        return colours[pick];
    }
};
TonedPalettes toned;
