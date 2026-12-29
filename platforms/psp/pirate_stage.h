#pragma once
// Captain Brineybeard en PSP: carga de sus hojas (pack_pirate.py), cuales hay que tener comprimidas en RAM en cada
// momento (sheet_store.h) y cuales conviene descomprimir antes de que salgan. Solo lo incluye gu_world.cpp. El dibujo es
// el mismo de PC, shared/render_pirate*.
#include "../../shared/pirate_art.h"
#include "stage_sheets.h"

// Clips que van juntos, de `from` a `to`. Datos y no codigo: el EBOOT comparte memoria con las texturas.
struct PirateClips {uint8_t from,to;};
namespace pirate_sets {
#define SET(a,b) {uint8_t(pirate_art::a),uint8_t(pirate_art::b)}
static const PirateClips captain[]={SET(BoatIdle,BoatBlink),SET(Idle,IdleP)};
static const PirateClips barrel[]={SET(Barrel,ChipsB)};
static const PirateClips laugh[]={SET(Laugh,Laugh)};
static const PirateClips gun[]={SET(GunStart,GunEndTop),SET(MuzzleA,MuzzleB),SET(PinkA,PeaADie),SET(PinkB,PeaBDie),SET(PinkC,PeaCDie)};
static const PirateClips whistle[]={SET(WhistleStart,WhistleEnd),SET(WhistleA,WhistleA),SET(WhistleB,WhistleB),SET(WhistleC,WhistleC)};
static const PirateClips cannon[]={SET(Cannon,Cannon),SET(Cannonball,SmokeB)};
static const PirateClips squid[]={SET(SquidEnter,SquidAttack),SET(SquidSplashA,BlobDie),SET(SquidDie,SquidExit)};
static const PirateClips ink[]={SET(SplatLargeA,InkScreen)};
static const PirateClips shark[]={SET(Fin,SharkSplash)};
static const PirateClips dogs[]={SET(DogJump,Scope)};
static const PirateClips change[]={SET(WinceStart,TransformSplash)};
static const PirateClips whale[]={SET(Whale,UvulaShoot),SET(BubbleGrow,BubbleDie),SET(Fall,FallSplash)};
static const PirateClips beam[]={SET(BeamCharge,BeamClose),SET(BeamGrow,BeamFade)};
static const PirateClips defeat[]={SET(WhaleDeath,WhaleDeath)};
static const PirateClips easy[]={SET(Knockout,Knockout),SET(EasyDeath,EasyDeath)};
static const PirateClips face[]={SET(Portrait,Portrait)};
#undef SET
}

struct PirateStage {
    struct Sheets:SheetList {
        template<int N> void operator+=(const PirateClips (&sets)[N]){
            for(const auto& s:sets)clips(actors(),s.from,s.to);
        }
    };
    static AtlasSheets actors(){return {art.isle2,pirate_art::clips,pirate_art::first,pirate_art::parts};}
    static AtlasSheets scenery(){return {art.isle2_bg,pirate_bg::clips,pirate_bg::first,pirate_bg::parts};}
    enum {Squid=1,Shark,Dogs,Boat,Grin}; // PirateView::coming

    // Las tablas de cuadros viven solo durante este nivel.
    void close(){
        if(table>=0)sceKernelFreePartitionMemory(table);
        table=-1;
        pirate_art::frames=nullptr;
    }
    bool open_table(){
        const int f=sceIoOpen("assets/pirate.tab",PSP_O_RDONLY,0);
        if(f<0){io_report("tabla","assets/pirate.tab",f);return false;}
        table=sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER,"gu_table",PSP_SMEM_Low,pirate_tab::bytes,nullptr);
        auto* data=table>=0?static_cast<unsigned char*>(sceKernelGetBlockHeadAddr(table)):nullptr;
        const int got=data?sceIoRead(f,data,pirate_tab::bytes):0;
        const bool read=data && got==int(pirate_tab::bytes);
        sceIoClose(f);
        if(read)pirate_tab::use(data);else{io_report("tabla","assets/pirate.tab",table<0?table:(got<0?got:-1));close();}
        return read;
    }
    void load(){
        if(!open_table()){++cache_errors;return;}
        open_stage_bank("assets/pirate.lz4");
        static_assert(pirate_art::pages<=int(sizeof(art.isle2)/sizeof(*art.isle2)));
        static_assert(pirate_bg::pages<=int(sizeof(art.isle2_bg)/sizeof(*art.isle2_bg)));
        group(art.isle2,"pirate",0,pirate_art::pages);
        group(art.isle2_bg,"pirate_bg",0,pirate_bg::pages);
        // 512 texeles son 1365.33 unidades (2730.67 la hoja a la mitad) y la cabecera solo guarda enteros.
        for(int i=0;i<pirate_art::pages;++i)
            if(SDL_Texture* t=art.isle2[i].tex)t->u_scale=t->v_scale=i<pirate_art::half_pages?.375f:.1875f;
        for(auto& page:art.isle2_bg)if(page.tex)page.tex->u_scale=page.tex->v_scale=.375f;
    }

    // Antes de levantar el telon, tambien al reintentar.
    void opening(const GameState* state){
        if(!pirate_art::frames)return;
        key=moment=-1;
        fires=false;
        PirateView v{};
        if(state)pirate_view(state,&v);
        store(v,false,false,true);
        Sheets first;
        first.clips(scenery(),pirate_bg::CloudA,pirate_bg::SailFast);
        waves(first,state?clock(*state):0,16);
        first+=pirate_sets::captain;
        first+=pirate_sets::laugh;
        first.frames(actors(),pirate_art::Barrel,0,1<<15);
        for(int i=0;i<first.count;++i)warm(first.list[i]);
        for(auto page:art.cuphead)warm_page(page);
        for(auto page:art.ui)warm_page(page);
        warm_page(art.explo[0]);
        warm_page(art.hud);
    }
    static void warm(SDL_Texture* t){Sprite s{};s.tex=t;warm_page(s);}
    // Las olas avanzan solas y las tres van juntas: los proximos `n` cuadros.
    static void waves(Sheets& s,float now,int n){
        const auto& c=pirate_bg::clips[pirate_bg::WaterA];
        const int at=int(now*c.fps);
        for(int clip:{int(pirate_bg::WaterD),int(pirate_bg::WaterB),int(pirate_bg::WaterA)})s.frames(scenery(),clip,at,n);
    }

    // El reloj del dibujo (render_pirate.cpp): sigue despues del K.O.
    static float clock(const GameState& s){return s.world_time+(s.win_timer>WIN_KO_LEN?s.win_timer-WIN_KO_LEN:0);}

    // Que hojas tener comprimidas en RAM: lo de ahora, lo que sigue y, mientras quepa, lo de despues.
    void store(const PirateView& v,bool last,bool lost,bool wait){ // `last`: en Simple, al pirata le queda poco
        const int visit=v.squid_stage?Squid:v.shark_stage?Shark:v.dogs[0].stage || (v.scope_t && v.scope_t<125)?Dogs:0;
        const bool flown=v.fly_t && !v.pirate_present;
        const bool inked=v.ink>.01f || v.squid_stage;
        const int now=int(v.coming)|visit<<3|(v.boat_stage?1:0)<<5|flown<<6|inked<<7|(v.ko?1:0)<<8|lost<<9
            |(v.pirate_clip==1?1:0)<<10|last<<11;
        if(now==moment)return;
        moment=now;
        using namespace pirate_sets;
        Sheets s;
        if(lost)s+=face; // la tarjeta de derrota
        s.clips(scenery(),pirate_bg::CloudA,pirate_bg::WaterD);
        s+=barrel;
        if(!flown)s+=captain;
        auto creature=[&](int who){
            if(who==Squid){s+=squid;s+=ink;}
            else if(who==Shark)s+=shark;
            else if(who==Dogs)s+=dogs;
            else if(who==Boat){s+=change;s+=whale;}
        };
        if(v.ko){
            if(v.fly_t){s+=defeat;s+=whale;}else s+=easy; // las burbujas siguen volando hasta OnLevelEnd
            creature(visit);
        }else if(v.boat_stage){
            if(!flown)s+=change;
            s+=whale;s+=beam;s+=defeat;
        }else{
            creature(visit);
            if(last)s+=easy;
            if(inked)s+=ink;
            if(v.pirate_clip==1 || v.coming==Grin)s+=laugh;
            s+=cannon; // dispara tambien con visita; la pistola y el silbido, no
            if(v.coming!=Boat || !visit){s+=gun;s+=whistle;}
            creature(v.coming);
            // y las demas, por si caben
            for(int who=Squid;who<=Dogs;++who)creature(who);
        }
        gu_want_sheets(s.list,s.count,v.ko);
        if(wait)gu_fetch_sheets(true);
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState& state,bool spare){
        PirateView v{};
        if(!pirate_art::frames || !pirate_view(&state,&v))return;
        store(v,!state.difficulty && state.enemy.hp<state.enemy.max_hp*.15f,state.hp<=0,false);
        gu_fetch_sheets(false);
        if(state.hp<=0)return;
        // Lo preparado espera su turno: que no lo desaloje quien llegue despues.
        extern void live_touch(Sprite);
        if(++frame%8==0)for(int i=soon.count;i--;){
            Sprite page{};
            page.tex=soon.list[i];
            live_touch(page);
        }
        if(!spare)return;
        const int now=int(v.pirate_clip|v.barrel_stage<<4|v.boat_stage<<7|v.shark_stage<<11|v.squid_stage<<13|(v.coming<<16))
            +(int(clock(state)*6)<<19);
        if(now!=key){
            key=now;next=0;soon.count=0;
            plan(v,clock(state),state.intro_state!=INTRO_STATE_FIGHT);
        }
        for(;next<soon.count;++next){
            Sprite page{};
            page.tex=soon.list[next];
            if(gu_sheet_ready(page.tex) && queue_page(page,true)){++next;return;}
        }
    }
    // Lo que se vera en el proximo medio segundo, primero lo mas urgente.
    void ahead(int clip,unsigned ticks,int n=12){soon.frames(actors(),clip,int(ticks*pirate_art::clips[clip].fps/60),n);}
    void plan(const PirateView& v,float now,bool intro){
        using namespace pirate_art;
        waves(soon,now,14);
        if(!v.boat_stage && v.cannon_t){fires=true;ahead(Cannon,v.cannon_t,14);if(v.cannon_t>50)ahead(SmokeA,0);}
        if(v.coming==Grin)ahead(Laugh,0);
        switch(v.pirate_present?v.pirate_clip:~0u){
        case 1:ahead(Laugh,v.pirate_clip_t);break;
        case 2:ahead(GunStart,v.pirate_clip_t);ahead(GunStartTop,v.pirate_clip_t);ahead(Gun,0);ahead(GunTop,0);break;
        case 3:case 4:ahead(Shoot,v.pirate_clip==4?v.pirate_clip_t:0);ahead(ShootTop,0);ahead(Gun,0);ahead(MuzzleA,0);ahead(PeaA,0);ahead(GunEnd,0,5);ahead(GunEndTop,0,5);break;
        case 5:ahead(GunEnd,v.pirate_clip_t);ahead(GunEndTop,v.pirate_clip_t);break;
        case 6:
            if(v.pirate_clip_t<68)ahead(WhistleStart,v.pirate_clip_t);
            if(v.pirate_clip_t<105)ahead(WhistleLoop,0);
            ahead(WhistleEnd,v.pirate_clip_t<105?0:v.pirate_clip_t-105);
            break;
        }
        if(!v.boat_stage){
            if(v.pirate_present && v.pirate_clip!=6)ahead(Idle,0,17);
        }
        // El barril cae cuando quiere: siempre a mano
        if(v.barrel_stage==0 || v.barrel_stage==1){ahead(BarrelFall,0,6);ahead(BarrelSmash,0);ahead(BarrelDown,0);}
        if(v.barrel_stage==1 || v.barrel_stage==2){ahead(DustA,0,8);ahead(ChipsA,0,8);ahead(DustB,0,8);ahead(ChipsB,0,8);ahead(BarrelUp,0);ahead(BarrelRise,0);}
        if(v.barrel_stage==3){ahead(BarrelSafe,0);}
        if(fires && !v.boat_stage && !v.cannon_t)ahead(Cannon,0,8); // el proximo canonazo
        if(v.pirate_present && v.pirate_clip==0){ahead(IdleB,0,17);ahead(IdleP,0,17);}
        if(intro)return;
        if(v.shark_stage==1){ahead(Bite,0);ahead(SharkSplash,0);}
        if(v.shark_stage==2){ahead(Bite,v.shark_t);ahead(SharkSplash,v.shark_t>7?v.shark_t-7:0);ahead(BiteEnd,0);ahead(Leave,0);}
        if(v.shark_stage==3){ahead(LeaveHurt,0);}
        if(v.squid_stage==1){ahead(SquidEnter,v.squid_t);ahead(SquidSplashA,v.squid_t);ahead(SquidSplashB,v.squid_t);ahead(SquidStart,0);ahead(SquidAttack,0);}
        if(v.squid_stage==2){ahead(SquidAttack,v.squid_t);ahead(SplatLargeA,0);ahead(InkScreen,0);ahead(SquidDie,0,6);}
        if(v.squid_stage==3)ahead(SquidExit,v.squid_t);
        if(v.squid_stage==4)ahead(SquidDie,v.squid_t);
        // La criatura que ya esta anunciada
        if(v.pirate_clip==6)switch(v.coming){
        case Squid:ahead(SquidEnter,0);ahead(SquidSplashA,0,6);ahead(SquidSplashB,0,6);break;
        case Shark:ahead(Fin,0);break;
        case Dogs:ahead(Scope,0);ahead(DogJump,0,23);ahead(DogSplashA,0);ahead(DogSplashB,0);break;
        }
        switch(v.boat_stage){
        case 1:ahead(WinceStart,0);ahead(Wince,0);break;
        case 2:ahead(Transform,0);ahead(TransformSplash,0);break;
        case 3:ahead(Transform,v.fly_t,20);ahead(TransformSplash,v.fly_t);ahead(Whale,0);ahead(Jaw,0);ahead(Uvula,0);break;
        case 4:case 5:case 8:
            ahead(Whale,unsigned(now*60),16);ahead(Jaw,unsigned(now*60),16);ahead(Uvula,unsigned(now*60),16);ahead(UvulaShoot,v.uvula_t);
            ahead(BubbleGrow,0);ahead(Bubble,0,13);
            if(v.boat_stage==5)ahead(BeamCharge,0);
            break;
        case 6:ahead(BeamCharge,v.boat_t);ahead(BeamDelay,0);ahead(BeamOpen,0);ahead(BeamGrow,0);ahead(Beam,0);break;
        case 7:ahead(BeamOpen,v.boat_t);ahead(BeamHold,0);ahead(Beam,0);ahead(BeamFade,0);ahead(BeamClose,0);ahead(Whale,unsigned(now*60),8);break;
        }
    }
    int key=-1,moment=-1,next=0,table=-1;
    unsigned frame=0;
    bool fires=false; // el canon ya disparo alguna vez
    Sheets soon;
};
static PirateStage pirate_stage;
