#include "fight_audio.h"
#include "boot_log.h"
#include <cerrno>
#include "../../shared/blimp_sfx_table.h"
#include "../../shared/circus_sfx_table.h"
#include "../../shared/mountain_fx.h"
#include "../../shared/mountain_sfx_table.h"
#include "../../shared/harbour_fx.h"
#include "../pc/baroness_audio.h"
#include "../pc/clown_audio.h"
#include "../pc/djimmi_audio.h"
#include "djimmi_voices.h"
#include "../pc/grim_audio.h"
#include "../pc/wally_audio.h"
#include "wally_voices.h"
#include "../pc/bee_audio.h"
#include "../pc/pirate_audio.h"
#include "../pc/mouse_audio.h"
#include "../pc/train_audio.h"
#include "../pc/mermaid_audio.h"
#include "mermaid_voices.h"
#include "../pc/robot_audio.h"
#include "robot_voices.h"
#include "../pc/sally_audio.h"
#include <cstdlib>
#include <cstdio>
#include <cstring>

namespace {
struct Entry { uint32_t bytes; uint16_t gain,volume; };
static_assert(sizeof(Entry)==8);
constexpr int most=128; // Los de avion llevan unos cien clips en IMA; los demas bancos, 64 como mucho.
SoundClip samples[most];
float volume[most];
uint8_t* data;
uint8_t* more;             // Las tomas de mas de los jefes de la Isla 1 (extra_takes de pack_sfx.py): samples[64] en adelante.
uint8_t firstTake[64],takes[64],turn[64]; // De cada sonido: donde empiezan, cuantas son y cual toca.
uint64_t loops;
uint8_t super_phase;
bool small_plane; // tutorial de avion: iba encogido
grim_audio::Heard dragon;
bee_audio::Heard hive;
pirate_audio::Heard captain;
mouse_audio::Heard can_rat;
sally_audio::Heard actress;
train_audio::Heard phantom;

void play(AudioEngine& a,int i,bool repeat=false) {
    const int take=turn[i];
    audio_play_sfx_unlocked(&a,&samples[take?firstTake[i]+take-1:i],volume[i],repeat);
    if(takes[i])turn[i]=uint8_t(take<takes[i]?take+1:0);
}
void stop(AudioEngine& a,int i) {
    audio_stop_clip(&a,&samples[i]);
    for(int k=0;k<takes[i];++k)audio_stop_clip(&a,&samples[firstTake[i]+k]);
}

// La segunda tabla del banco, si la trae. Sin ella, o sin memoria, cada sonido se queda con su primera toma.
void open_takes(FILE* f) {
    Entry table[64];
    if(fread(table,sizeof table,1,f)!=1)return;
    uint32_t total=0;
    for(const auto& e:table){
        if(e.bytes>1024*1024-total || e.gain>896 || e.volume>=64)return;
        total+=e.bytes;
    }
    more=total?(uint8_t*)malloc(total):nullptr;
    if(!more)return;
    if(fread(more,1,total,f)!=total){free(more);more=nullptr;return;}
    uint32_t pos=0;
    for(int k=0;k<64 && table[k].bytes;++k){
        const auto& e=table[k];
        samples[64+k]={more+pos,e.bytes,e.gain,true};
        if(!takes[e.volume]++)firstTake[e.volume]=uint8_t(64+k);
        pos+=e.bytes;
    }
}

// Los jefes que se pelean en avion: los avisos de su version de PC y, como en Hilda, los del avion.
struct PlaneFight {
    const VoiceTakes* list;
    int boss;       // sonidos del jefe; detras van los del avion
    uint8_t take[80];
    uint8_t super;
    bool on,shrunk,firing,ticking;

    void hit(AudioEngine& a,int i,bool repeat=false){
        const auto& v=list[i];
        if(!v.count)return;
        audio_play_sfx_unlocked(&a,&samples[v.first+take[i]],v.volume,repeat);
        if(++take[i]>=v.count)take[i]=0;
    }
    void stop(AudioEngine& a,int i){
        const auto& v=list[i];
        for(int k=0;k<v.count;++k)audio_stop_clip(&a,&samples[v.first+k]);
    }
    void loop(AudioEngine& a,int i,bool want,bool& was){
        if(want!=was)want?hit(a,i,true):stop(a,i);
        was=want;
    }
    // Un cuadro. Mascaras del jefe: lo que suena una vez, lo que se calla y los bucles que empiezan.
    void tick(AudioEngine& a,uint64_t play,uint64_t cut,uint64_t start,const PlaneView* p){
        audio_lock(&a);
        for(int i=0;i<boss;++i){
            const uint64_t bit=1ull<<i;
            if(cut&bit)stop(a,i);
            if(play&bit)hit(a,i);
            if(start&bit)hit(a,i,true);
        }
        if(p){
            const bool small=p->flags&PLANE_SHRUNK,fire=p->flags&PLANE_FIRING;
            if(!on)hit(a,boss+Engine,true);
            else if(small!=shrunk)hit(a,boss+(small?Shrink:Expand));
            if(!fire && firing)hit(a,boss+FireEnd);
            loop(a,boss+FireLoop,fire,firing);
            loop(a,boss+TickTock,p->super_phase==2,ticking);
            if(p->super_phase==1 && !super)hit(a,boss+SuperStart);
            if(p->super_phase==3 && super==2)hit(a,boss+Explosion);
            super=p->super_phase;shrunk=small;
            for(int i=0;i<BLIMP_PLAYER_COUNT;++i)if(p->psfx>>i&1)hit(a,boss+Player+i);
            on=true;
        }
        audio_unlock(&a);
    }
} plane_fight;
static_assert(sizeof djimmi_voices::list/sizeof(VoiceTakes)<=sizeof plane_fight.take);
static_assert(sizeof wally_voices::list/sizeof(VoiceTakes)<=sizeof plane_fight.take);
static_assert(sizeof mermaid_voices::list/sizeof(VoiceTakes)<=sizeof plane_fight.take);
static_assert(sizeof robot_voices::list/sizeof(VoiceTakes)<=sizeof plane_fight.take);
djinni::Heard genie;
mermaid_audio::Heard siren;
aviary::Heard aviary_heard;
robot_audio::Heard junkyard;

bool plane_loops_cut = false;
void djimmi_tick(AudioEngine& a,const GameState& s){
    static DjimmiView v;
    const bool valid=djimmi_view(&s,&v)!=0,first=!plane_fight.list,was=plane_fight.on;
    if(first)plane_fight.list=djimmi_voices::list,plane_fight.boss=djimmi_voices::boss;
    const uint64_t before=(was && !plane_loops_cut)?genie.loops:0;
    plane_loops_cut=false;
    const auto out=genie.tick(valid?&v:nullptr,first,s.world_time);
    plane_fight.tick(a,out.play,out.stop,out.loops&~before,valid?&v.plane:nullptr);
}

void wally_tick(AudioEngine& a,const GameState& s){
    static WallyView v;
    const bool valid=wally_view(&s,&v)!=0,first=!plane_fight.list,was=plane_fight.on;
    if(first)plane_fight.list=wally_voices::list,plane_fight.boss=wally_voices::boss;
    const auto before=(was && !plane_loops_cut)?aviary_heard.loop:aviary::SoundCount;
    plane_loops_cut=false;
    const auto out=aviary_heard.tick(valid?&v:nullptr,first,s.win_timer);
    uint64_t cut=0,start=0;
    if(out.stop!=aviary::SoundCount)cut|=1ull<<out.stop;
    if(out.stopPant)cut|=1ull<<aviary::Pant;
    if(out.loop!=aviary::SoundCount && out.loop!=before)start|=1ull<<out.loop;
    plane_fight.tick(a,out.play,cut,start,valid?&v.plane:nullptr);
}

void mermaid_tick(AudioEngine& a,const GameState& s){
    const bool was=plane_fight.on;
    if(!plane_fight.list)plane_fight.list=mermaid_voices::list,plane_fight.boss=mermaid_voices::boss;
    const uint64_t before=(was && !plane_loops_cut)?siren.loops:0;
    plane_loops_cut=false;
    const auto out=siren.tick(s);
    plane_fight.tick(a,out.play,out.stop,out.loops&~before,siren.time>=0?&siren.was.plane:nullptr);
}

void robot_tick(AudioEngine& a,const GameState& s){
    static RobotView v;
    const bool valid=robot_view(&s,&v)!=0,was=plane_fight.on;
    if(!plane_fight.list)plane_fight.list=robot_voices::list,plane_fight.boss=robot_voices::boss;
    const uint64_t before=(was && !plane_loops_cut)?junkyard.loops:0;
    plane_loops_cut=false;
    const auto out=junkyard.tick(valid?&v:nullptr,s);
    plane_fight.tick(a,out.play,out.stop,out.loops&~before,valid?&v.plane:nullptr);
}
}

void reset_fight_audio() {
    loops=0;
    super_phase=0;
    small_plane=false;
    plane_loops_cut=false;
    plane_fight={};
    beppi::reset();
    bonbon::reset();
    genie={};
    aviary_heard={};
    junkyard={};
    dragon={};
    hive={};
    captain={};
    can_rat={};
    actress={};
    phantom={};
    siren={};
}

void silence_fight_loops(AudioEngine& a) {
    beppi::reset_loops();
    bonbon::reset_loops();
    plane_loops_cut=true;
    if(!loops && !plane_fight.on && !plane_fight.firing && !plane_fight.ticking) return;
    audio_lock(&a);
    for(int i=0;i<most;++i)
        if(samples[i].data) audio_stop_clip(&a,&samples[i]);
    audio_unlock(&a);
    loops=0;
    plane_fight.on=plane_fight.firing=plane_fight.ticking=false;
}

// Llamar siempre despues de detener las voces del combate.
void close_fight_audio() {
    free(data);
    free(more);
    data=more=nullptr;
    for(auto& s:samples) s={};
    memset(takes,0,sizeof takes);
    memset(turn,0,sizeof turn);
    reset_fight_audio();
}

bool open_fight_audio(uint8_t level) {
    close_fight_audio();
    if(level==LEVEL_SHMUP_TUTORIAL)level=LEVEL_BLIMP; // el avion suena con el banco de Hilda
    if(level==LEVEL_VEGGIES || level==LEVEL_FUNHOUSE || level==LEVEL_HARBOUR || (level>=LEVEL_MAUSOLEUM && !isle2_boss(level))) return true;
    char path[48];
    snprintf(path,sizeof path,"assets/audio/fight%d.bin",level);
    FILE* f=fopen(path,"rb");
    if(!f) { io_report("audio_jefe_abrir",path,errno); return false; }
    const bool ima=true; // Todos los fight*.bin del juego estan en IMA ADPCM.
    const int count=plane_boss(level)?most:64;
    Entry table[most]={};
    bool ok=fread(table,sizeof(Entry)*count,1,f)==1;
    int headErr=ok?0:(ferror(f)?errno:0);
    uint32_t total=0;
    if(ok) for(auto e:table) {
        if((e.bytes%2 && !ima) || e.bytes>5*1024*1024-total || e.gain>896 || e.volume>1024) {
            ok=false;
            headErr=0;
            break;
        }
        total+=e.bytes;
    }
    if(!ok) {
        io_report("audio_jefe_cabecera",path,headErr);
    } else if(!total) {
        io_report("audio_jefe_cabecera",path,0);
        ok=false;
    } else {
        data=(uint8_t*)malloc(total);
        if(!data) { io_report("audio_jefe_mem",path,errno); ok=false; }
        else if(fread(data,1,total,f)!=total) { io_report("audio_jefe_leer",path,ferror(f)?errno:0); ok=false; }
        else if(level==LEVEL_SLIME || level==LEVEL_FROGS || level==LEVEL_BLIMP) open_takes(f);
    }
    fclose(f);
    if(!ok) { close_fight_audio(); return false; }
    uint32_t pos=0;
    for(int i=0;i<count;i++) {
        const auto& e=table[i];
        if(e.bytes) samples[i]={data+pos,e.bytes,e.gain,ima};
        volume[i]=e.volume/256.f;
        pos+=e.bytes;
    }
    return true;
}

uint32_t forest_enemies_tick(const GameState&);
uint32_t tree_enemies_tick(const GameState&,uint32_t*);
uint32_t circus_fx_tick(const GameState&,uint32_t&); // shared/circus_fx.cpp: bits de circus_sfx_table.h
void tick_fight_audio(AudioEngine& a,const GameState& state) {
    if(state.hp<=0){
        if(plane_fight.on && plane_boss(state.level_id)){
            const PlaneView* p=nullptr;
            static DjimmiView dv; static WallyView wv; static MermaidView mv; static RobotView rv;
            if(state.level_id==LEVEL_DJIMMI && djimmi_view(&state,&dv)) p=&dv.plane;
            else if(state.level_id==LEVEL_WALLY && wally_view(&state,&wv)) p=&wv.plane;
            else if(state.level_id==LEVEL_MERMAID && mermaid_view(&state,&mv)) p=&mv.plane;
            else if(state.level_id==LEVEL_ROBOT && robot_view(&state,&rv)) p=&rv.plane;
            if(p && p->psfx){
                audio_lock(&a);
                for(int i=0;i<BLIMP_PLAYER_COUNT;++i)
                    if(p->psfx>>i&1) plane_fight.hit(a,plane_fight.boss+Player+i);
                audio_unlock(&a);
            }
        }
        silence_fight_loops(a);
        return;
    }
    uint64_t events=0, next=0, cut=0; // cut: tomas sueltas que se callan antes de acabar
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
    case LEVEL_CIRCUS: {
        uint32_t active=0;
        events=circus_fx_tick(state,active);
        next=active;
        if(events&(1u<<CIRCUS_SFX_HOTDOG_DEATH))cut=1u<<CIRCUS_SFX_HOTDOG_DANCE; // HotDogDeathSFX corta el baile
        break;
    }
    case LEVEL_MOUNTAIN: {
        uint32_t active=0;
        events=mountain_fx_tick(state,active);
        next=active;
        if(g_mountain_fx.hush)cut=1u<<MOUNTAIN_SFX_SCALE_UP|1u<<MOUNTAIN_SFX_SCALE_DOWN; // la balanza llega y se calla
        break;
    }
    case LEVEL_HARBOUR: // aun sin banco de sonidos, tampoco en PC: solo avanza su estado visual
        harbour_fx_tick(state);
        break;
    case LEVEL_SLIME:
        events=state.slime.sfx_flags;
        if(state.slime.mode==SLIME_MODE_BIG)
            events=(events&~uint64_t(28))|((events&28)<<30);
        if(events&SLIME_SFX_INTRO)events|=1u<<13; // slime_tiphat, a la vez
        if(events&SLIME_SFX_TOMB_SPLAT){          // Smash_Pre_Hold: calla el arrastre y suena tambien splat_start
            events|=1u<<14;
            cut=SLIME_SFX_TOMB_SLIDE;
        }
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
    case LEVEL_SHMUP_TUTORIAL: { // los mismos huecos del banco de Hilda, solo los del avion
        static ShmupTutView v;
        if(!shmup_tutorial_view(&state,&v)) return;
        const PlaneView& p=v.plane;
        const bool small=p.flags&PLANE_SHRUNK;
        events=uint64_t(p.psfx)<<40;
        if(small!=small_plane) events|=1ull<<(small?28:30); // plane_shrink y plane_expand
        small_plane=small;
        next=1ull<<32;
        if(p.flags&PLANE_FIRING) next|=1ull<<33;
        else if(loops&(1ull<<33)) events|=1ull<<34;
        if(p.super_phase==1 && !super_phase) events|=1ull<<35;
        if(p.super_phase==2) next|=1ull<<36;
        if(p.super_phase==3 && super_phase==2) events|=1ull<<37;
        super_phase=p.super_phase;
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
    case LEVEL_DJIMMI:
        djimmi_tick(a,state);
        return;
    case LEVEL_WALLY:
        wally_tick(a,state);
        return;
    case LEVEL_MERMAID:
        mermaid_tick(a,state);
        return;
    case LEVEL_ROBOT:
        robot_tick(a,state);
        return;
    case LEVEL_GRIM: {
        static GrimView v;
        if(!grim_view(&state,&v))return;
        const auto cues=dragon.tick(&v,false,state.world_time);
        events=cues.play;
        next=cues.loops;
        cut=cues.stop;
        break;
    }
    case LEVEL_BEE: {
        const auto cues=hive.tick(state);
        events=cues.play;
        next=cues.loops;
        cut=cues.stop;
        break;
    }
    case LEVEL_PIRATE: {
        const auto cues=captain.tick(state);
        events=cues.play;
        next=cues.loops;
        cut=cues.stop;
        break;
    }
    case LEVEL_MOUSE: {
        const auto cues=can_rat.tick(state);
        events=cues.play;
        next=cues.loops;
        cut=cues.stop;
        break;
    }
    case LEVEL_SALLY: {
        const auto cues=actress.tick(state);
        events=cues.play;
        next=cues.loops;
        cut=cues.stop;
        break;
    }
    case LEVEL_TRAIN: {
        const auto cues=phantom.tick(state);
        events=cues.play;
        next=cues.loops;
        cut=cues.stop;
        break;
    }
    case LEVEL_DEVIL:
        events=state.devil.sfx_flags|(uint64_t(state.devil.sfx_p3_flags)<<32);
        break;
    default: return;
    }
    uint64_t changed=events|cut|(loops^next);
    if(!changed) return;
    audio_lock(&a);
    for(int i=0;changed;i++,changed>>=1) {
        if(!(changed&1)) continue;
        uint64_t bit=1ull<<i;
        if(((loops|cut)&bit) && !(next&bit)) stop(a,i);
        if((next&bit) && !(loops&bit)) play(a,i,true);
        if(events&bit) play(a,i);
    }
    audio_unlock(&a);
    loops=next;
}
