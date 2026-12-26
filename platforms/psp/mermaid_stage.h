#pragma once
// Cala Maria en PSP: carga de sus hojas (pack_mermaid.py), cuales hay que tener comprimidas en RAM en cada forma
// (sheet_store.h) y cuales conviene descomprimir antes de que salgan. Solo lo incluye gu_world.cpp. El dibujo es el
// mismo de PC, shared/render_mermaid*.
#include "../../shared/mermaid_art.h"
#include "stage_sheets.h"
const MermaidView& mermaid_drawn(); // render_mermaid.cpp

// Clips que van juntos, de `from` a `to`. Datos y no codigo: el EBOOT comparte memoria con las texturas.
struct MermaidClips {uint8_t from,to;};
namespace mermaid_sets {
#define SET(a,b) {uint8_t(mermaid_art::a),uint8_t(mermaid_art::b)}
#define ONE(a) SET(a,a)
static const MermaidClips always[]={SET(SplashSmallA,Wake),SET(PuffA,ParrySpark)};
static const MermaidClips face[]={ONE(Portrait)};
static const MermaidClips intro[]={ONE(Intro),SET(MediumBottom1,MediumTop2)};
static const MermaidClips calm[]={ONE(Idle),ONE(Blink)};
static const MermaidClips yell[]={SET(YellStart,YellEnd),ONE(YellTop),SET(YellWave,GhostTail)};
static const MermaidClips summon[]={SET(SummonStart,SummonEnd)};
static const MermaidClips arrivals[]={SET(SeaIntro,SeaIntroLoop),ONE(PufferB),ONE(TurtleIntroLoop)};
static const MermaidClips horse[]={SET(SeaIntro,SprayHitC)};
static const MermaidClips puffers[]={SET(PufferA,PufferPoof)};
static const MermaidClips turtle[]={SET(TurtleIntro,SpiralFlame)};
static const MermaidClips tuck[]={ONE(Tuckdown),ONE(TuckdownLoop),SET(LargeBottom1,LargeTop3)};
static const MermaidClips spread[]={SET(SpreadIdle,SpreadLaunchTop),ONE(FishBody),ONE(SpitFx),SET(SpreadA,SpreadFxB),ONE(JumpSpread),SET(MediumBottom1,MediumTop2)};
static const MermaidClips homer[]={SET(HomerIdle,FishBody),ONE(SpitFx),SET(HomerSlow,HomerSpark),ONE(JumpHomer),SET(MediumBottom1,MediumTop2)};
static const MermaidClips change[]={ONE(Transform),SET(TransformLeft,SinkRight)};
static const MermaidClips medusa[]={SET(MerdusaIntro,Beam),ONE(MerdusaBlink),ONE(BeamBottom)};
static const MermaidClips eels[]={SET(EelIntro,EelSparkPink)};
static const MermaidClips stone[]={SET(StoneCuphead,StoneBreakTop)};
static const MermaidClips easy[]={ONE(MerdusaEasyDeath)};
static const MermaidClips head[]={SET(HeadIdle,PillarSingle)};
#undef ONE
#undef SET
}

struct MermaidStage {
    struct Sheets:SheetList {
        template<int N> void operator+=(const MermaidClips (&sets)[N]){for(const auto& s:sets)clips(actors(),s.from,s.to);}
        void range(int from,int to){for(;from<to;++from)add(art.isle2[from]);}
        void sea(){clips(scenery(),mermaid_bg::Sky,mermaid_bg::ForeRocks);}
        void cave(){clips(scenery(),mermaid_bg::CaveWall,mermaid_bg::Coral);}
        // El avion: lo comun y las poses del jugador elegido.
        void plane(){
            namespace p=mermaid_plane;
            range(p::common,p::cuphead);
            if(mugman)range(p::mugman,p::super);else range(p::cuphead,p::mugman);
        }
    };
    static AtlasSheets actors(){return {art.isle2,mermaid_art::clips,mermaid_art::first,mermaid_art::parts};}
    static AtlasSheets scenery(){return {art.isle2_bg,mermaid_bg::clips,mermaid_bg::first,mermaid_bg::parts};}
    enum Form {Queen,Changing,Medusa,Head};
    static Form form(const MermaidView& v){
        return v.head_act?Head:v.merdusa_act?Medusa:v.queen_act==5?Changing:Queen; // 5: `queen::TRANSFORM`
    }

    // Las tablas de cuadros viven solo durante este nivel.
    void close(){
        if(table>=0)sceKernelFreePartitionMemory(table);
        table=-1;
        mermaid_art::frames=nullptr;
    }
    bool open_table(){
        const int f=sceIoOpen("assets/mermaid.tab",PSP_O_RDONLY,0);
        if(f<0){io_report("tabla","assets/mermaid.tab",f);return false;}
        table=sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER,"gu_table",PSP_SMEM_Low,mermaid_tab::bytes,nullptr);
        auto* data=table>=0?static_cast<unsigned char*>(sceKernelGetBlockHeadAddr(table)):nullptr;
        const int got=data?sceIoRead(f,data,mermaid_tab::bytes):0;
        const bool read=data && got==int(mermaid_tab::bytes);
        sceIoClose(f);
        if(read)mermaid_tab::use(data);else{io_report("tabla","assets/mermaid.tab",table<0?table:(got<0?got:-1));close();}
        return read;
    }
    void load(){
        if(!open_table()){++cache_errors;return;}
        open_stage_bank("assets/mermaid.lz4");
        static_assert(mermaid_art::pages<=int(sizeof(art.isle2)/sizeof(*art.isle2)));
        static_assert(mermaid_bg::pages<=int(sizeof(art.isle2_bg)/sizeof(*art.isle2_bg)));
        group(art.isle2,"mermaid",0,mermaid_art::pages);
        group(art.isle2_bg,"mermaid_bg",0,mermaid_bg::pages);
        // 512 texeles son 1365.33 unidades y la cabecera solo guarda enteros. El rayo va a la mitad y el super, a 1/4.
        for(int i=0;i<mermaid_art::pages;++i)
            scale(art.isle2[i],i>=mermaid_plane::super?.25f:i>=mermaid_art::half_pages && i<mermaid_art::boss_pages?.1875f:.375f);
        for(auto& page:art.isle2_bg)scale(page,.375f);
    }
    static void scale(Sprite& page,float k){if(page.tex)page.tex->u_scale=page.tex->v_scale=k;}

    // Antes de levantar el telon, tambien al reintentar.
    void opening(const GameState* state){
        if(!mermaid_art::frames)return;
        key=moment=-1;
        last_fish=0;
        static MermaidView v; // 4 KB
        v={};
        if(state)mermaid_view(state,&v);
        store(v,false,false,true);
        warm_page(art.explo[0]);
        // Lo del primer cuadro, al final: si no caben todas, sale la que se preparo antes.
        Sheets first;
        first.frames(actors(),mermaid_art::Intro,0,24);
        first+=mermaid_sets::always;
        first.plane();
        for(auto page:art.ui)first.add(page);
        first.add(art.hud);
        first.sea();
        for(int i=0;i<first.count;++i)warm(first.list[i]);
    }
    static void warm(SDL_Texture* t){Sprite s{};s.tex=t;warm_page(s);}

    // Que hojas tener comprimidas en RAM: lo de ahora, lo que sigue y, mientras quepa, lo demas.
    // `charged`: el super ya empezo; su explosion tarda mas de un segundo en salir, y da tiempo de traerla.
    void store(const MermaidView& v,bool charged,bool lost,bool wait){
        const Form now_form=form(v);
        const bool opened=v.queen_act!=0; // ya paso la entrada
        const int now=int(now_form)|charged<<2|lost<<3|(v.dead?1:0)<<4|opened<<5|(v.fish&3)<<6|(v.turtle_st?1:0)<<8|(v.seahorse_st?1:0)<<9;
        if(now==moment)return;
        moment=now;
        using namespace mermaid_sets;
        Sheets s;
        s.sea();
        s.plane();
        s+=always;
        s+=face;
        if(charged)s.range(mermaid_plane::super,mermaid_art::pages);
        if(lost || !opened)s+=intro; // al perder se puede reintentar
        switch(now_form){
        case Queen:
            // Los dos peces se alternan: el que tiene en las manos y, si no, el que toca despues.
            if(v.fish)last_fish=v.fish;
            if(v.fish)s+=tuck;
            if(v.fish==1)s+=spread;else if(v.fish==2)s+=homer;
            s+=calm;
            if(v.turtle_st)s+=turtle;
            if(v.seahorse_st)s+=horse;
            s+=summon;s+=arrivals;s+=yell;s+=tuck;
            if(!v.fish && last_fish==1)s+=homer;else if(!v.fish && last_fish==2)s+=spread;
            s+=puffers;s+=turtle;s+=horse;s+=spread;s+=homer;
            [[fallthrough]];
        case Changing:
            s+=change;
            if(v.turtle_st)s+=turtle;
            if(v.seahorse_st)s+=horse;
            [[fallthrough]];
        case Medusa:
            s+=medusa;s+=eels;s+=stone;
            if(!v.difficulty){s+=easy;break;}
            [[fallthrough]];
        case Head:s.cave();s+=head;break;
        }
        if(lost){s+=calm;s+=summon;s+=yell;}
        s.range(mermaid_plane::super,mermaid_art::pages);
        gu_want_sheets(s.list,s.count,v.dead);
        if(wait)gu_fetch_sheets(true);
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState& state,bool spare){
        if(!mermaid_art::frames)return;
        const MermaidView& v=mermaid_drawn();
        store(v,v.plane.super_phase!=0,state.hp<=0,false);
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
        const int now=(v.queen_act|v.queen_phase<<3|v.merdusa_act<<7|v.head_act<<10|v.seahorse_st<<13|v.turtle_st<<16|
                       v.zapping<<19|boom<<21|(v.stage&3)<<22)^(int(state.world_time*6)<<24);
        if(now!=key){
            key=now;next=0;soon.count=0;
            if(boom)soon.range(mermaid_plane::super,mermaid_art::pages);
            plan(v);
        }
        for(;next<soon.count;++next){
            Sprite page{};
            page.tex=soon.list[next];
            if(gu_sheet_ready(page.tex) && queue_page(page,true)){++next;return;}
        }
    }
    // Lo que se vera en el proximo medio segundo, primero lo mas urgente.
    void ahead(int clip,float t=0,int n=12){soon.frames(actors(),clip,int(t*mermaid_art::clips[clip].fps),n);}
    void plan(const MermaidView& v){
        using namespace mermaid_art;
        // Cuanta vida queda sobre el cambio que viene: el K.O. y la Medusacabeza partida no avisan.
        const float left=v.max_hp>0?v.hp/v.max_hp:1;
        switch(form(v)){
        case Queen:queen(v);critters(v);break;
        case Changing:
            ahead(Transform,v.act_t,20);ahead(TransformLeft,v.act_t,20);
            if(v.act_t>4){ahead(SinkLeft);ahead(MerdusaIntro);ahead(MerdusaIdle);}
            critters(v);
            break;
        case Medusa:
            switch(v.merdusa_act){
            case 1:ahead(MerdusaIntro,v.merdusa_t);ahead(MerdusaIdle,0,20);break;
            case 2:ahead(MerdusaIdle,v.merdusa_t,20);ahead(MerdusaBlink);ahead(ZapStart,0,15);if(v.zapping){ahead(ZapLoop);ahead(BeamBottom,0,20);ahead(Beam,0,20);}break;
            case 3:ahead(ZapStart,v.merdusa_t);ahead(ZapLoop);ahead(BeamBottom,0,20);ahead(Beam,0,20);ahead(StoneFlash);ahead(StoneCuphead);break;
            case 4:ahead(ZapLoop);ahead(BeamBottom,v.merdusa_t,20);ahead(Beam,v.merdusa_t,20);ahead(ZapEnd);ahead(StoneFlash);ahead(StonePoofA);break;
            case 5:ahead(ZapEnd,v.merdusa_t);ahead(MerdusaIdle,0,20);break;
            }
            if(v.stone>0)ahead(StoneBreakTop,0,24);
            ahead(EelRise);ahead(EelIdle,0,16);
            if(!v.difficulty){if(left<.1f)ahead(MerdusaEasyDeath);}
            else if(left<.38f){ahead(Body);ahead(RightArm);ahead(HeadIdle,0,16);}
            break;
        case Head:
            ahead(HeadIdle,0,16);
            if(v.head_act==1)soon.cave();
            if(v.head_act==3){
                const int clip=v.head_attack==0?HeadSkull:v.head_attack==1?HeadBlastAttack:HeadBoth;
                ahead(clip,v.head_t,16);
            }else{ // en Experto salen los dos juntos
                if(v.difficulty>1)ahead(HeadBoth,0,15);
                ahead(HeadSkull);ahead(HeadBlastAttack);
            }
            ahead(Skull);ahead(BlastStart);ahead(Blast);ahead(PillarPlain);
            if(left<.06f){ahead(HeadDeath);ahead(HeadDeathLoop);}
            break;
        }
        if(left<.04f)for(int k:{1,2,3})soon.add(art.ui[k]); // el letrero del K.O.
    }
    void queen(const MermaidView& v){
        using namespace mermaid_art;
        const float pt=v.queen_pt;
        const bool homer=v.fish==2;
        switch(v.queen_act){
        case 0:ahead(Intro,v.act_t,20);if(v.act_t<1.3f){ahead(MediumTop1);ahead(MediumTop2);}if(v.act_t>1.6f)ahead(Idle,0,32);break;
        case 1: // el ataque empieza al acabar la vuelta del reposo
            ahead(Idle,v.act_t,16);
            if(v.difficulty?v.stage==1:v.stage==2){ahead(Transform,0,20);ahead(TransformLeft,0,20);break;}
            ahead(SummonStart);ahead(YellStart);ahead(Tuckdown);
            break;
        case 2:
            if(v.queen_phase==0)ahead(YellStart,pt);
            if(v.queen_phase<5){ahead(AnticipationEnd);ahead(YellAttack);ahead(YellWave);ahead(GhostFlyA);ahead(GhostA);}
            if(v.queen_phase>=3)ahead(YellEnd,v.queen_phase==5?pt:0,14);
            break;
        case 3:
            ahead(SummonLoop);ahead(SummonEnd);
            if(v.queen_phase<2){ahead(PufferA);ahead(PufferB);ahead(TurtleIntroLoop);ahead(SeaIntroLoop);}
            else ahead(Idle,0,16);
            break;
        case 4:
            switch(v.queen_phase){
            case 0:case 1:case 2:
                if(v.queen_phase==0)ahead(Tuckdown,pt);
                ahead(TuckdownLoop);ahead(LargeTop1,0,20);ahead(LargeTop2,0,20);
                // se alternan: despues de uno viene el otro
                if(v.queen_phase==2?!homer:true)ahead(SpreadIdle);
                if(v.queen_phase==2?homer:true)ahead(HomerIdle);
                break;
            case 3:case 4:case 5:
                ahead(homer?HomerStart:SpreadStart);ahead(homer?HomerRepeat:SpreadRepeat);ahead(SpitFx,0,20);
                ahead(homer?HomerSlow:SpreadA);if(homer)ahead(HomerTurn);
                if(pt>.5f)ahead(homer?HomerLaunchLoop:SpreadLaunchLoop);
                break;
            case 7:ahead(homer?HomerLaunchLoop:SpreadLaunchLoop);ahead(homer?HomerLaunch:SpreadLaunch,0,42);ahead(FishBody,0,42);ahead(homer?JumpHomer:JumpSpread);break;
            case 8:ahead(homer?HomerLaunch:SpreadLaunch,pt,42);ahead(FishBody,pt,42);ahead(homer?JumpHomer:JumpSpread);ahead(MediumTop1);ahead(Idle,0,16);break;
            }
            break;
        }
    }
    void critters(const MermaidView& v){
        using namespace mermaid_art;
        if(v.seahorse_st==1 || v.seahorse_st==2){ahead(SeaIntro,v.seahorse_st==2?v.seahorse_t:0);ahead(SeaSpitStart);ahead(SprayStart);ahead(Spray);ahead(SprayHitA);}
        if(v.seahorse_st==3){ahead(SeaSpit);ahead(Spray);ahead(SprayEnd);}
        if(v.turtle_st==1 || v.turtle_st==2){ahead(TurtleIntro);ahead(TurtleIdle);}
        if(v.turtle_st==3){ahead(TurtleShootA);ahead(TurtleShootB,0,17);ahead(ShootFxFront);ahead(Cannonball);ahead(CannonBoom);ahead(Spiral);}
    }
    int key=-1,moment=-1,next=0,table=-1;
    uint8_t last_fish=0;
    unsigned frame=0;
    Sheets soon;
};
static MermaidStage mermaid_stage;
