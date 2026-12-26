#include "weapon_audio.h"
#include "boot_log.h"
#include <cerrno>
#include <cstdlib>
#include <cstring>

namespace {
// WSP1 rows use the bit positions from core/src/weapons/sfx.rs.
constexpr int rows=18, variants=16;
constexpr uint32_t eventsMask=(1u<<14)-1;
static_assert(WSFX_LOOP_SPREAD==(1u<<16) && WSFX_LOOP_HOMING==(1u<<17));
struct Entry { uint32_t bytes; uint16_t gain,volume; };
static_assert(sizeof(Entry)==8);
struct Group {
    SoundClip clips[variants];
    float volume;
    int count, next;
};
Group sounds[rows];
uint8_t* data;

uint32_t needed(uint8_t weapon){
    switch(weapon){
    case WEAPON_SPREAD: return WSFX_LOOP_SPREAD|WSFX_SPREAD_EX;
    case WEAPON_HOMING: return WSFX_LOOP_HOMING|WSFX_HOMING_START|WSFX_HOMING_IMPACT;
    case WEAPON_BOUNCER: return WSFX_BOUNCER|WSFX_BOUNCER_EX_EXPLODE;
    case WEAPON_CHARGE: return WSFX_CHARGE_START|WSFX_CHARGE_READY|WSFX_CHARGE_SMALL|
                               WSFX_CHARGE_FULL|WSFX_CHARGE_IMPACT;
    case WEAPON_BOOMERANG: return WSFX_BOOMERANG;
    default: return 0;
    }
}

bool read_groups(FILE* f,uint32_t mask) {
    char tag[4];
    Entry table[rows][variants];
    if(fread(tag,1,4,f)!=4 || memcmp(tag,"WSP1",4) ||
       fread(table,1,sizeof table,f)!=sizeof table) return false;
    uint32_t total=0, offsets[rows+1]={};
    for(int i=0;i<rows;++i){
        uint32_t bytes=0;
        for(auto e:table[i]){
            if(e.bytes%2 || e.bytes>2*1024*1024-offsets[i]-bytes ||
               e.gain>896 || e.volume>256) return false;
            bytes+=e.bytes;
        }
        offsets[i+1]=offsets[i]+bytes;
        if(mask&(1u<<i)){
            if(!bytes) return false;
            total+=bytes;
        }
    }
    data=static_cast<uint8_t*>(malloc(total));
    if(!data) return false;
    uint32_t pos=0;
    for(int i=0;i<rows;++i){
        if(!(mask&(1u<<i))) continue;
        uint32_t bytes=offsets[i+1]-offsets[i];
        if(fseek(f,4+sizeof table+offsets[i],SEEK_SET) ||
           fread(data+pos,1,bytes,f)!=bytes) return false;
        auto& g=sounds[i];
        for(auto e:table[i]){
            if(!e.bytes) continue;
            g.clips[g.count++]={data+pos,e.bytes,e.gain};
            g.volume=e.volume/256.f;
            pos+=e.bytes;
        }
    }
    return true;
}
}

// Stop all voices before releasing their backing storage.
void close_weapon_audio(){
    free(data);
    data=nullptr;
    for(auto& g:sounds) g={};
}

bool open_weapon_audio(const GameState& s){
    close_weapon_audio();
    if(s.level_id==LEVEL_BLIMP || plane_boss(s.level_id) || (s.level_id>=LEVEL_MAUSOLEUM && !isle2_boss(s.level_id))) return true;
    uint32_t mask=needed(s.weapon_primary)|needed(s.weapon_secondary);
    if(!mask) return true;
    FILE* f=fopen("assets/audio/weapons.bin","rb");
    if(!f) { io_report("audio_armas_abrir","assets/audio/weapons.bin",errno); return false; }
    bool ok=read_groups(f,mask|WSFX_SHOOT_HIT|WSFX_MISS|WSFX_EX_IMPACT);
    const int readErr=ok?0:(ferror(f)?errno:0);
    fclose(f);
    if(!ok) { io_report("audio_armas_leer","assets/audio/weapons.bin",readErr); close_weapon_audio(); }
    return ok;
}

WeaponTick weapon_tick(const GameState& s,const SoundBank& bank){
    if(s.level_id==LEVEL_BLIMP || plane_boss(s.level_id)) return {};
    const auto mask=game_weapon_sfx(&s);
    WeaponTick tick={nullptr,0.f,mask&eventsMask};
    if(s.hp<=0 || s.level_won) return tick;
    const auto id=s.weapon_slot==1 && s.weapon_secondary!=WEAPON_NONE ?
                  s.weapon_secondary:s.weapon_primary;
    if(id==WEAPON_PEASHOT && s.is_shooting) {
        tick.loop=&bank.sfx_shoot_loop;
        tick.volume=.20f;
    }else if(mask&(WSFX_LOOP_SPREAD|WSFX_LOOP_HOMING)){
        auto& g=sounds[(mask&WSFX_LOOP_SPREAD)?16:17];
        if(g.count){ tick.loop=&g.clips[0]; tick.volume=g.volume; }
    }
    return tick;
}

void play_weapon_tick(AudioEngine& audio,const SoundBank& bank,const WeaponTick& tick,
                      const SoundClip*& previous){
    if(previous!=tick.loop){
        audio.voices[0]={};
        if(tick.loop==&bank.sfx_shoot_loop)
            audio_play_sfx_unlocked(&audio,&bank.sfx_shoot,.22f);
        if(tick.loop) audio_set_shoot_loop_unlocked(&audio,tick.loop,true,tick.volume);
        previous=tick.loop;
    }
    for(uint32_t bits=tick.events;bits;bits&=bits-1){
        auto& g=sounds[__builtin_ctz(bits)];
        if(!g.count) continue;
        audio_play_sfx_unlocked(&audio,&g.clips[g.next],g.volume);
        if(++g.next==g.count) g.next=0;
    }
}
