#include "super_audio.h"
#include "boot_log.h"
#include "../../shared/super_arts_cues.h"
#include <pspkernel.h>
#include <cerrno>
#include <cstdlib>
#include <cstring>

namespace {
// supers.bin (pack_sfx.build_supers): el vaso, el fantasma, sus cuatro voces y el giro.
enum {Cup,Ghost,Voice1,Spin=Voice1+4,Count};
struct Entry {uint32_t bytes;uint16_t gain,volume;};
static_assert(sizeof(Entry)==8);
uint8_t* data;
SoundClip clips[Count];
float volume[Count];
int voice=Voice1;
SuperArtsCues cues;

bool read(FILE* f,uint32_t wanted){
    char tag[4];
    Entry table[Count];
    if(fread(tag,1,4,f)!=4 || memcmp(tag,"SUA1",4) || fread(table,1,sizeof table,f)!=sizeof table)return false;
    uint32_t total=0;
    for(int i=0;i<Count;++i){
        if(!table[i].bytes || table[i].bytes>512*1024 || table[i].gain>896 || table[i].volume>256)return false;
        if(wanted>>i&1)total+=table[i].bytes;
    }
    data=static_cast<uint8_t*>(malloc(total));
    if(!data)return false;
    uint32_t at=0;
    long from=4+sizeof table;
    for(int i=0;i<Count;from+=table[i++].bytes){
        if(!(wanted>>i&1))continue;
        if(fseek(f,from,SEEK_SET) || fread(data+at,1,table[i].bytes,f)!=table[i].bytes)return false;
        clips[i]={data+at,table[i].bytes,table[i].gain,true};
        volume[i]=table[i].volume/256.f;
        at+=table[i].bytes;
    }
    return true;
}
void play(AudioEngine& audio,int i){audio_play_sfx_unlocked(&audio,&clips[i],volume[i]);}
}

// Con las voces ya calladas.
void close_super_audio(){
    free(data);
    data=nullptr;
    for(auto& c:clips)c={};
    cues={};
}

bool open_super_audio(const GameState& s){
    close_super_audio();
    SuperArtsView v;
    game_super_arts_view(&s,&v);
    if(s.level_id==LEVEL_BLIMP || s.level_id==LEVEL_SHMUP_TUTORIAL || plane_boss(s.level_id) ||
       (v.equipped!=SUPER_INVINCIBLE && v.equipped!=SUPER_GHOST))return true;
    // Una voz por carga: las cuatro serian 200 KB.
    voice=Voice1+int(sceKernelGetSystemTimeLow()>>4&3);
    FILE* f=fopen("assets/audio/supers.bin","rb");
    if(!f){io_report("audio_supers_abrir","assets/audio/supers.bin",errno);return false;}
    const bool ok=read(f,v.equipped==SUPER_INVINCIBLE?1u<<Cup:1u<<Ghost|1u<<voice|1u<<Spin);
    fclose(f);
    if(!ok){io_report("audio_supers_leer","assets/audio/supers.bin",0);close_super_audio();}
    return ok;
}

void super_audio_tick(AudioEngine& audio,const GameState& state){
    if(state.world_time<.08f)cues={};
    const int now=cues.step(state);
    if(!now && cues.seconds<=0)return;
    audio_lock(&audio);
    if(cues.seconds>0)music_ramp_pitch(&audio,cues.pitch,cues.seconds);
    if(now&SUPER_CUE_CUP)play(audio,Cup);
    if(now&SUPER_CUE_GHOST)play(audio,Ghost);
    if(now&SUPER_CUE_RELEASE){play(audio,voice);play(audio,Spin);}
    audio_unlock(&audio);
}
