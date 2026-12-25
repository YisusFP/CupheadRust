#pragma once
// Wally Warbles en PSP: carga de sus hojas (pack_wally.py), cuales hay que tener comprimidas en RAM en cada momento
// (sheet_store.h) y cuales conviene descomprimir antes de que salgan. Solo lo incluye gu_world.cpp. El dibujo es el
// mismo de PC, shared/render_wally*.
#include "../../shared/wally_art.h"
#include "stage_sheets.h"
const WallyView& wally_drawn(); // render_wally.cpp

// Clips que van juntos, de `from` a `to`. Datos y no codigo: el EBOOT comparte memoria con las texturas.
struct WallyClips {uint8_t from,to;};
namespace wally_sets {
#define SET(a,b) {uint8_t(wally_art::a),uint8_t(wally_art::b)}
#define ONE(a) SET(a,a)
static const WallyClips always[]={SET(PuffA,ParrySpark)};
static const WallyClips intro[]={SET(IntroLoopFeet,IntroHead),ONE(IntroLoopTop)};
static const WallyClips calm[]={SET(IdleFeet,BlinkHead)};
static const WallyClips eggs[]={SET(SpitFeet,SpitHead),ONE(SpitTop),SET(EggA,ShellC)};
static const WallyClips lasers[]={SET(LasersFeet,LasersHead),ONE(Cannon),ONE(CannonDust)};
static const WallyClips whistle[]={SET(WhistleFeet,WhistleHead)};
static const WallyClips flock[]={SET(Bird,PinkPop)};
static const WallyClips feathers[]={SET(FeathersInHead,FeathersOutHead),ONE(Feather)};
static const WallyClips pant[]={SET(PantFeet,PantOutHead)};
static const WallyClips fall[]={SET(Death,DeathRight),SET(SmokeBack,SmokeFront)};
static const WallyClips son[]={SET(Son,SonShoot),ONE(OrbitEgg),ONE(SonLaser)};
static const WallyClips son_end[]={SET(SonDie,SonDead),ONE(OrbitPop)};
static const WallyClips bed[]={SET(NurseL,NurseSpit),SET(NurseLThrow,NurseRThrow),SET(BedIdleHead,BedEndHead),SET(Pill,DarkHalf)};
static const WallyClips dump[]={SET(DumpInHead,DumpOutHead),SET(Apple,PinkBoot)};
static const WallyClips heart_in[]={ONE(HeartInHead)};
static const WallyClips heart[]={SET(HeartLoopHead,HeartOutHead),SET(HeartSpit,MouthAttack),SET(HeartShot,HeartPuff)};
static const WallyClips defeat[]={SET(BedDeathHead,Pepper)};
#undef ONE
#undef SET
}

struct WallyStage {
    struct Sheets:SheetList {
        template<int N> void operator+=(const WallyClips (&sets)[N]){for(const auto& s:sets)clips(actors(),s.from,s.to);}
        void range(int from,int to){for(;from<to;++from)add(art.isle2[from]);}
        void scenery(){for(int i=0;i<wally_bg::pages;++i)add(art.isle2_bg[i]);}
        // El avion: lo comun y las poses del jugador elegido.
        void plane(){
            namespace p=wally_plane;
            range(p::common,p::cuphead);
            if(mugman)range(p::mugman,p::super);else range(p::cuphead,p::mugman);
        }
    };
    static AtlasSheets actors(){return {art.isle2,wally_art::clips,wally_art::first,wally_art::parts};}

    // Las tablas de cuadros viven solo durante este nivel.
    void close(){
        if(table>=0)sceKernelFreePartitionMemory(table);
        table=-1;
        wally_art::frames=nullptr;
    }
    bool open_table(){
        const int f=sceIoOpen("assets/wally.tab",PSP_O_RDONLY,0);
        if(f<0)return false;
        table=sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER,"gu_table",PSP_SMEM_Low,wally_tab::bytes,nullptr);
        auto* data=table>=0?static_cast<unsigned char*>(sceKernelGetBlockHeadAddr(table)):nullptr;
        const bool read=data && sceIoRead(f,data,wally_tab::bytes)==int(wally_tab::bytes);
        sceIoClose(f);
        if(read)wally_tab::use(data);else close();
        return read;
    }
    void load(){
        if(!open_table()){++cache_errors;return;}
        open_stage_bank("assets/wally.lz4");
        static_assert(wally_art::pages<=int(sizeof(art.isle2)/sizeof(*art.isle2)));
        static_assert(wally_bg::pages<=int(sizeof(art.isle2_bg)/sizeof(*art.isle2_bg)));
        group(art.isle2,"wally",0,wally_art::pages);
        group(art.isle2_bg,"wally_bg",0,wally_bg::pages);
        // 512 texeles son 1365.33 unidades y la cabecera solo guarda enteros. El humo del super va a 1/4.
        for(int i=0;i<wally_art::pages;++i)scale(art.isle2[i],i<wally_plane::super?.375f:.25f);
        for(auto& page:art.isle2_bg)scale(page,.375f);
    }
    static void scale(Sprite& page,float k){if(page.tex)page.tex->u_scale=page.tex->v_scale=k;}

    // Antes de levantar el telon, tambien al reintentar.
    void opening(const GameState* state){
        if(!wally_art::frames)return;
        key=moment=-1;
        WallyView v{};
        if(state)wally_view(state,&v);
        store(v,false,false,true);
        Sheets first;
        first.scenery();
        first.plane();
        first+=wally_sets::intro;
        for(int i=0;i<first.count;++i)warm(first.list[i]);
        for(auto page:art.ui)warm_page(page);
        warm_page(art.explo[0]);
        warm_page(art.hud);
    }
    static void warm(SDL_Texture* t){Sprite s{};s.tex=t;warm_page(s);}

    // Que hojas tener comprimidas en RAM: lo de ahora, lo que sigue y, mientras quepa, lo demas.
    // `charged`: el super puede salir en cualquier momento.
    void store(const WallyView& v,bool charged,bool lost,bool wait){
        const int now=(lost?100:v.dead?101:v.form)*2+charged;
        if(now==moment)return;
        moment=now;
        using namespace wally_sets;
        Sheets s;
        s.scenery(); // trae tambien la cara de la tarjeta de derrota
        s.plane();
        s+=always;
        if(charged)s.range(wally_plane::super,wally_art::pages);
        if(lost){s+=intro;s+=calm;s+=eggs;s+=lasers;s+=flock;}
        else if(v.dead){
            if(v.form>=WALLY_REVIVING)s+=defeat;else s+=son_end;
        }else switch(v.form){
        case WALLY_HOUSE:s+=calm;s+=eggs;s+=lasers;s+=flock;s+=whistle;s+=feathers;s+=pant;s+=intro;[[fallthrough]];
        case WALLY_FALLING:s+=fall;[[fallthrough]];
        case WALLY_GONE:s+=son;s+=son_end;[[fallthrough]];
        default:s+=bed;s+=dump;s+=heart_in;s+=heart;s+=defeat;
        }
        s.range(wally_plane::super,wally_art::pages);
        gu_want_sheets(s.list,s.count,v.dead);
        if(wait)gu_fetch_sheets(true);
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState& state,bool spare){
        if(!wally_art::frames)return;
        const WallyView& v=wally_drawn();
        store(v,state.super_meter>=40 || v.plane.super_phase,state.hp<=0,false);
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
        const bool boom=v.plane.super_phase==1 || v.plane.super_phase==2;
        const int now=v.dead*4096+v.clip*32+v.son*4+boom+nearly(v)*2;
        if(now!=key){
            key=now;next=0;soon.count=0;
            if(boom)soon.range(wally_plane::super,wally_art::pages);
            plan(v);
        }
        for(;next<soon.count;++next){
            Sprite page{};
            page.tex=soon.list[next];
            if(gu_sheet_ready(page.tex) && queue_page(page,true)){++next;return;}
        }
    }
    // A punto de cambiar de fase o de caer.
    static bool nearly(const WallyView& v){
        static const float FALL[3]={.25f,.52f,.5f},REVIVE[3]={0,.29f,.31f};
        const int mode=v.difficulty<2?v.difficulty:2;
        const float left=v.max_hp>0?v.hp/v.max_hp:1,edge=v.form==WALLY_HOUSE?FALL[mode]:v.form==WALLY_GONE?REVIVE[mode]:0;
        return left<edge+.06f;
    }
    void plan(const WallyView& v){
        using namespace wally_sets;
        soon+=always;
        if(nearly(v)){ // Explosiones y, si es la ultima fase, el letrero del K.O.
            soon.add(art.explo[0]);
            if(v.form==WALLY_STRETCHER || (v.form==WALLY_GONE && !v.difficulty))for(int k:{1,2,3})soon.add(art.ui[k]);
        }
        if(v.dead){
            if(v.form>=WALLY_REVIVING)soon+=defeat;else soon+=son_end;
            return;
        }
        switch(v.clip){
        case WALLY_INTRO_LOOP: case WALLY_INTRO:soon+=intro;soon+=calm;soon+=eggs;return;
        case WALLY_IDLE: case WALLY_BLINK: case WALLY_SPIT: case WALLY_LASERS: case WALLY_PANT_OUT:
            soon+=calm;soon+=flock;
            if(nearly(v)){soon+=fall;soon+=son;return;}
            if(v.stage<2){soon+=eggs;soon+=lasers;}
            soon+=whistle;soon+=feathers;
            return;
        case WALLY_WHISTLE: case WALLY_FEATHERS_IN: case WALLY_FEATHERS: case WALLY_FEATHERS_OUT: case WALLY_PANT:
            soon+=whistle;soon+=feathers;soon+=pant;soon+=calm;
            if(nearly(v)){soon+=fall;soon+=son;}
            return;
        }
        if(v.form==WALLY_FALLING || v.son || v.form==WALLY_GONE){
            if(v.form==WALLY_FALLING)soon+=fall;
            soon+=son;
            if(nearly(v)){soon+=son_end;soon+=bed;}
            return;
        }
        soon+=bed;
        switch(v.clip){
        case WALLY_HEART_IN: case WALLY_HEART_LOOP: case WALLY_HEART_OUT:soon+=heart_in;soon+=heart;break;
        default:soon+=dump;soon+=heart_in;soon+=heart;
        }
        if(nearly(v))soon+=defeat;
    }
    int key=-1,moment=-1,next=0,table=-1;
    unsigned frame=0;
    Sheets soon;
};
static WallyStage wally_stage;
