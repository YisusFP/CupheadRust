#include "fight_audio.h"
#include "../pc/baroness_audio.h"
#include "../pc/clown_audio.h"
#include <cstdlib>
#include <cstdio>

namespace {
struct Entry { uint32_t bytes; uint16_t gain,volume; };
static_assert(sizeof(Entry)==8);
SoundClip samples[64];
float volume[64];
uint8_t* data;
uint64_t loops;
uint8_t super_phase;

void play(AudioEngine& a,int i,bool repeat=false) {
    audio_play_sfx_unlocked(&a,&samples[i],volume[i],repeat);
}
}

void reset_fight_audio() {
    loops=0;
    super_phase=0;
}

// Llamar siempre despues de detener las voces del combate.
void close_fight_audio() {
    free(data);
    data=nullptr;
    for(auto& s:samples) s={};
    reset_fight_audio();
}

bool open_fight_audio(uint8_t level) {
    close_fight_audio();
    if(level==LEVEL_VEGGIES || (level>=LEVEL_MAUSOLEUM && level!=LEVEL_CLOWN && level!=LEVEL_BARONESS)) return true;
    char path[48];
    snprintf(path,sizeof path,"assets/audio/fight%d.bin",level);
    FILE* f=fopen(path,"rb");
    if(!f) return false;
    Entry table[64]={};
    bool ok=fread(table,sizeof table,1,f)==1;
    uint32_t total=0;
    for(auto e:table) {
        if(e.bytes%2 || e.bytes>5*1024*1024-total || e.gain>896 || e.volume>1024) {
            ok=false;
            break;
        }
        total+=e.bytes;
    }
    if(ok && total) data=(uint8_t*)malloc(total);
    ok=data && fread(data,1,total,f)==total;
    fclose(f);
    if(!ok) { close_fight_audio(); return false; }
    uint32_t pos=0;
    for(int i=0;i<64;i++) {
        const auto& e=table[i];
        if(e.bytes) samples[i]={data+pos,e.bytes,e.gain};
        volume[i]=e.volume/256.f;
        pos+=e.bytes;
    }
    return true;
}

uint32_t forest_enemies_tick(const GameState&);
uint32_t tree_enemies_tick(const GameState&,uint32_t*);
void tick_fight_audio(AudioEngine& a,const GameState& state) {
    uint64_t events=0, next=0;
    switch(state.level_id) {
    case LEVEL_FOREST:
        events=forest_enemies_tick(state);
        break;
    case LEVEL_TREE: {
        uint32_t active=0;
        events=tree_enemies_tick(state,&active);
        next=active;
        break;
    }
    case LEVEL_SLIME:
        events=state.slime.sfx_flags;
        if(state.slime.mode==SLIME_MODE_BIG)
            events=(events&~uint64_t(28))|((events&28)<<30);
        break;
    case LEVEL_FROGS: {
        FrogsView v;
        if(!frogs_view(&state,&v)) return;
        events=v.sfx;
        next=uint64_t(v.loops)<<32;
        break;
    }
    case LEVEL_FLOWER: {
        FlowerView v;
        if(!flower_view(&state,&v)) return;
        events=v.sfx;
        next=loops;
        for(int i=0;i<2;i++) {
            uint64_t mask=1ull<<(32+i);
            if(events&(1u<<(5+10*i))) next&=~mask;
            else if(events&(1u<<(4+10*i))) next|=mask;
        }
        break;
    }
    case LEVEL_BLIMP: {
        BlimpView v;
        if(!blimp_view(&state,&v)) return;
        events=(v.sfx & ~v.loops)|(uint64_t(v.psfx)<<40);
        next=v.loops|(1ull<<32);
        if(v.ploops&1) next|=1ull<<33;
        else if(loops&(1ull<<33)) events|=1ull<<34;
        if(v.super_phase==1 && !super_phase) events|=1ull<<35;
        if(v.super_phase==2) next|=1ull<<36;
        if(v.super_phase==3 && super_phase==2) events|=1ull<<37;
        super_phase=v.super_phase;
        break;
    }
    case LEVEL_CLOWN: {
        uint32_t flags=state.sfx_flags;
        const auto cues=beppi::sounds(state,flags);
        events=cues.play;
        next=(loops|cues.start)&~uint64_t(cues.stop);
        break;
    }
    case LEVEL_BARONESS: {
        const auto cues=bonbon::sounds(state);
        events=cues.play;
        next=(loops|cues.start)&~uint64_t(cues.stop);
        break;
    }
    case LEVEL_DEVIL:
        events=state.devil.sfx_flags|(uint64_t(state.devil.sfx_p3_flags)<<32);
        break;
    default: return;
    }
    uint64_t changed=events|(loops^next);
    if(!changed) return;
    audio_lock(&a);
    for(int i=0;changed;i++,changed>>=1) {
        if(!(changed&1)) continue;
        uint64_t bit=1ull<<i;
        if((loops&bit) && !(next&bit)) audio_stop_clip(&a,&samples[i]);
        if((next&bit) && !(loops&bit)) play(a,i,true);
        if(events&bit) play(a,i);
    }
    audio_unlock(&a);
    loops=next;
}
