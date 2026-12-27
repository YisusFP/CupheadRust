#pragma once
// Werner Werman en PSP: carga de sus hojas (pack_mouse.py), cuales hay que tener comprimidas en RAM en cada momento
// (sheet_store.h) y cuales conviene descomprimir antes de que salgan. Solo lo incluye gu_world.cpp. El dibujo es el
// mismo de PC, shared/render_mouse*.
#include "../../shared/render_mouse_cat.h"
#include "stage_sheets.h"

// Clips que van juntos, de `from` a `to`. Datos y no codigo: el EBOOT comparte memoria con las texturas.
struct MouseClips {uint8_t from,to;};
namespace mouse_sets {
#define SET(a,b) {uint8_t(mouse_art::a),uint8_t(mouse_art::b)}
#define ONE(a) SET(a,a)
static const MouseClips can[]={SET(CanUp,MoveShade),ONE(Wheels)};
static const MouseClips intro[]={ONE(Intro)};
static const MouseClips cannon[]={SET(CannonStart,CannonEnd),SET(Cherry,FireRight),ONE(Cloud)};
static const MouseClips catapult[]={SET(Catapult,PumpShoot),SET(BallBolt,BallCoin)};
static const MouseClips dash[]={SET(Dash,DashEndShade)};
static const MouseClips springs[]={SET(Puff,SpringDeath)};
static const MouseClips burst[]={SET(Swell,Boom)};
static const MouseClips peek[]={ONE(Peek)};
static const MouseClips tank[]={SET(Cart,FlameEnd)};
static const MouseClips swallowed[]={SET(Cart,Cannon),ONE(ScissorDown),ONE(RatDying),ONE(FlameEnd)};
static const MouseClips saws[]={SET(SawA,StickH)};
static const MouseClips rise[]={ONE(CatRise)};
static const MouseClips entrance[]={SET(CatEnter,WallPiecesR)};
static const MouseClips cat[]={SET(Body,BlinkBack),SET(TailIdle,TailSwitch)};
static const MouseClips behind[]={SET(Body,ArmR),SET(TailIdle,TailSwitch)};
static const MouseClips claw[]={SET(ClawStart,ClawEnd),SET(PawRaise,PawLeave),SET(WoodA,WoodDeathC),ONE(Puff)};
static const MouseClips jail[]={SET(JailStart,JailEnd)};
static const MouseClips ghosts[]={SET(GhostIntro,PinkBallDeath)};
static const MouseClips defeat[]={SET(DeadBody,DeadLoop)};
static const MouseClips face[]={SET(MugMain,MugCat)};
#undef ONE
#undef SET
}

struct MouseStage {
    static constexpr int CAN_GONE=126; // `cat_t` en que la lata deja de dibujarse (Tank::on)
    struct Sheets:SheetList {
        template<int N> void operator+=(const MouseClips (&sets)[N]){for(const auto& s:sets)clips(actors(),s.from,s.to);}
        // Los `n` cuadros que siguen de un clip que va por el cuadro `t` de la pelea.
        void ahead(int clip,int t,int n){frames(actors(),clip,t*2/5,n);}
        void scenery(int from,int to){clips(set(),from,to);}
    };
    static AtlasSheets actors(){return {art.isle2,mouse_art::clips,mouse_art::first,mouse_art::parts};}
    static AtlasSheets set(){return {art.isle2_bg,mouse_bg::clips,mouse_bg::first,mouse_bg::parts};}

    // Las tablas de cuadros viven solo durante este nivel.
    void close(){
        table.close();
        mouse_art::frames=nullptr;
    }
    void load(){
        if(const auto* data=table.open("assets/mouse.tab",mouse_tab::bytes))mouse_tab::use(data);
        else{++cache_errors;return;}
        open_stage_bank("assets/mouse.lz4");
        static_assert(mouse_art::pages<=int(sizeof(art.isle2)/sizeof(*art.isle2)));
        static_assert(mouse_bg::pages<=int(sizeof(art.isle2_bg)/sizeof(*art.isle2_bg)));
        group(art.isle2,"mouse",0,mouse_art::pages);
        group(art.isle2_bg,"mouse_bg",0,mouse_bg::pages);
        // 512 texeles son 1365.33 unidades y la cabecera solo guarda enteros.
        for(auto& page:art.isle2)if(page.tex)page.tex->u_scale=page.tex->v_scale=.375f;
        for(auto& page:art.isle2_bg)if(page.tex)page.tex->u_scale=page.tex->v_scale=.375f;
    }

    // Antes de levantar el telon, tambien al reintentar.
    void opening(const GameState* state){
        if(!mouse_art::frames)return;
        key=moment=-1;
        MouseView v{};
        if(state)mouse_view(state,&v);
        store(v,false,true);
        Sheets first;
        first.scenery(mouse_bg::Room,mouse_bg::Wall1);
        first.scenery(mouse_bg::FloorFront,mouse_bg::FrontB2);
        first.scenery(mouse_bg::BulletA,mouse_bg::RedSpool);
        first+=mouse_sets::can;
        first.frames(actors(),mouse_art::Intro,0,24);
        // Lo ultimo en entrar es lo que seguro queda: el escenario y la lata se ven desde el primer cuadro.
        warm_page(art.explo[0]);
        for(auto page:art.ui)warm_page(page);
        for(auto page:art.cuphead)warm_page(page);
        warm_page(art.hud);
        for(int i=first.count;i--;)warm(first.list[i]);
    }
    static void warm(SDL_Texture* t){Sprite s{};s.tex=t;warm_page(s);}

    // Que hojas tener comprimidas en RAM: lo de ahora, lo que sigue y, mientras quepa, lo de despues.
    void store(const MouseView& v,bool lost,bool wait){
        // La entrada del gato va en tres tramos: se come la lata, rompe la pared y ya esta dentro.
        const bool inside=v.stage==4 && v.cat_t>=mouse_stage::CAT_READY;
        const int act=v.stage<4?v.stage:inside?6:v.cat_t>=CAN_GONE?5:4;
        const int now=act*4+(lost?1:0)+(v.dead?2:0);
        if(now==moment)return;
        moment=now;
        using namespace mouse_sets;
        namespace bg=mouse_bg;
        Sheets s;
        if(lost)s+=face; // la tarjeta de derrota
        if(act<4)s.scenery(bg::Room,act?bg::Wall2:bg::Wall1);
        else{
            s.scenery(bg::Room,bg::Room);
            if(!inside)s.scenery(bg::Wall2,bg::Wall3B);else s.scenery(bg::Wall3B,bg::Wall3B);
        }
        if(!inside){s.scenery(bg::FloorFront,bg::FrontB2);s.scenery(bg::BulletA,bg::RedSpool);}
        if(act>=3)s.scenery(bg::Broken3A,bg::Broken3B2);
        if(v.dead){
            if(act>=4)s+=defeat;else{s+=tank;s+=saws;}
            s+=ghosts;
        }else switch(act){
        case 0:
            s+=can;s+=intro;s+=springs;s+=cannon;s+=catapult;s+=dash;s+=peek;s+=burst;
            s.scenery(bg::Wall2,bg::Wall2);s.scenery(bg::Shelf,bg::Shelf);s+=tank;s+=saws;
            break;
        case 1:
            s+=burst;s.scenery(bg::Shelf,bg::Shelf);s+=springs;s+=cannon;s+=tank;s+=saws;s+=peek;
            break;
        case 2:
            s+=tank;s+=saws;s.scenery(bg::Shelf,bg::Shelf);s+=springs;s+=peek;s+=rise;s+=behind;s+=entrance;
            s.scenery(bg::Wall3A,bg::Wall3B);s+=cat;
            break;
        case 3:
            s+=tank;s+=saws;s.scenery(bg::Shelf,bg::Shelf);s+=rise;s+=behind;
            // Es la animacion mas larga del nivel (2 MB): el final termina de llegar mientras se come la lata.
            s+=entrance;s.scenery(bg::Wall3A,bg::Wall3B);s+=cat;s+=claw;
            break;
        case 4:s.scenery(bg::Shelf,bg::Shelf);s+=swallowed;s+=rise;s+=behind;s+=entrance;s+=cat;s+=claw;break;
        case 5:s.scenery(bg::Shelf,bg::Shelf);s+=behind;s+=entrance;s+=cat;s+=claw;s+=jail;break;
        case 6:s+=cat;s+=claw;s+=jail;s+=ghosts;s+=defeat;break;
        }
        gu_want_sheets(s.list,s.count,v.dead);
        if(wait)gu_fetch_sheets(true);
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState& state,bool spare){
        MouseView v{};
        if(!mouse_art::frames || !mouse_view(&state,&v))return;
        store(v,state.hp<=0,false);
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
        const int now=(v.clock+v.ko_t+int(state.intro_timer*60))/8;
        const int what=v.stage*512+v.can_clip*64+v.top_clip+v.rat_clip*4096+v.head_clip*65536+v.dead*(1<<20)+(now<<21);
        if(what!=key){
            key=what;next=0;soon.count=0;
            plan(v);
        }
        for(;next<soon.count;++next){
            Sprite page{};
            page.tex=soon.list[next];
            if(gu_sheet_ready(page.tex) && queue_page(page,true)){++next;return;}
        }
    }
    // Lo que se vera en el proximo medio segundo, primero lo mas cercano.
    void plan(const MouseView& v){
        using namespace mouse_art;
        namespace c=mouse_cast;
        if(v.dead){
            if(v.stage==4)for(int clip:{DeadHead,DeadFront,DeadDust,DeadBody,DeadLoop})soon.ahead(clip,v.ko_t,14);
            return;
        }
        if(v.stage==4 && v.hp<v.max_hp*.04f){ // el K.O. ensena de golpe cuatro dibujos nuevos
            for(int clip:{DeadHead,DeadFront,DeadDust,DeadBody})soon.ahead(clip,0,3);
            soon.add(art.explo[0]);
        }
        ghosts_ahead(v);
        if(v.peek_t!=MOUSE_NEVER)soon.ahead(Peek,v.peek_t,14);
        switch(v.stage){
        case 0:case 1:can_ahead(v);break;
        case 2:case 3:tank_ahead(v);break;
        case 4:cat_ahead(v);break;
        }
    }
    void can_ahead(const MouseView& v){
        using namespace mouse_art;
        namespace c=mouse_cast;
        const int t=v.can_t,top=v.top_t;
        switch(v.can_clip){
        case c::UP:soon.ahead(Intro,v.top_clip==c::INTRO?top:0,16);soon.ahead(Drop,0,3);return;
        case c::DASH:
            soon.ahead(Dash,t,14);soon.ahead(DashFist,t,14);
            if(t>110)soon.ahead(DashLoop,0,4);
            return;
        case c::DASH_LOOP:soon.ahead(DashLoop,0,4);soon.ahead(DashEnd,0,12);return;
        case c::DASH_END:soon.ahead(DashEnd,t,14);return;
        case c::EXPLODE:
            if(t<30)soon+=mouse_sets::saws; // ya van entrando
            soon.ahead(SwellRat,t,14);soon.ahead(Boom,t,14);
            if(t>70)soon.scenery(mouse_bg::Shelf,mouse_bg::Shelf),soon.scenery(mouse_bg::Wall2,mouse_bg::Wall2);
            if(t>110)soon+=mouse_sets::tank;
            return;
        default:break;
        }
        switch(v.top_clip){
        case c::CANNON_START:case c::CANNON_IDLE:case c::CANNON_SHOOT:case c::CANNON_END:
            soon+=mouse_sets::cannon;return;
        case c::CATAPULT_IDLE:case c::CATAPULT_PUMP:case c::CATAPULT_LOOP:case c::CATAPULT_SHOOT:
            soon+=mouse_sets::catapult;return;
        default:break;
        }
        // Entre ataques: el principio de los tres.
        if(v.stage==0 && v.hp<v.max_hp*(v.thresholds[0]+.02f))soon+=mouse_sets::saws;
        soon+=mouse_sets::springs;
        soon.ahead(Dash,0,8);
        soon.ahead(CannonStart,0,16);
        soon+=mouse_sets::catapult;
    }
    void tank_ahead(const MouseView& v){
        soon+=mouse_sets::tank;
        soon+=mouse_sets::saws;
        if(v.stage==3){
            soon.ahead(mouse_art::CatRise,0,9);
            soon+=mouse_sets::behind; // el cuerpo aparece de golpe con `Intro`
            soon.ahead(mouse_art::CatEnter,0,8);
        }
    }
    void cat_ahead(const MouseView& v){
        using namespace mouse_art;
        namespace c=mouse_cast;
        if(v.cat_t<mouse_stage::CAT_READY){
            if(v.cat_t<113)soon.ahead(CatRise,v.cat_t<90?0:v.cat_t-90,9);
            soon+=mouse_sets::behind;
            const int t=v.cat_t<113?0:v.cat_t-113;
            soon.ahead(CatEnter,t,12);
            for(int clip=CatBreakL;clip<=WallPiecesR;++clip)soon.ahead(clip,t,12);
            soon.scenery(mouse_bg::Wall3A,mouse_bg::Wall3B);
            if(v.cat_t>200){soon+=mouse_sets::cat;soon.scenery(mouse_bg::Broken3A,mouse_bg::Broken3B2);}
            return;
        }
        soon+=mouse_sets::cat;
        switch(v.head_clip){
        case c::CLAW_START:case c::CLAW:case c::CLAW_END:soon+=mouse_sets::claw;return;
        case c::JAIL_START:case c::JAIL:case c::JAIL_END:soon+=mouse_sets::jail;soon.ahead(GhostIntro,0,12);return;
        default:break;
        }
        soon.ahead(ClawStart,0,10);
        soon.ahead(PawRaise,0,6);
        soon.ahead(JailStart,0,12);
    }
    void ghosts_ahead(const MouseView& v){
        using namespace mouse_art;
        namespace c=mouse_cast;
        bool idle=false;
        for(int i=0;i<v.n_sprites;++i){
            const auto& s=v.sprites[i];
            if(s.kind!=MOUSE_GHOST)continue;
            const int blue=s.pink?PinkStart:BlueStart;
            switch(s.state){
            case c::GHOST_INTRO:soon.ahead(GhostIntro,s.t,12);idle=true;break;
            case c::GHOST_DEATH:soon.ahead(GhostDeath,s.t,14);break;
            case c::GHOST_IDLE_A:case c::GHOST_IDLE_B:idle=true;break;
            default:soon.clips(actors(),blue,blue+5);break;
            }
        }
        if(!idle)return;
        soon.clips(actors(),GhostIdleA,GhostIdleB);
        soon.frames(actors(),GhostDeath,0,6);
        soon.frames(actors(),PinkStart,0,5);
        soon.frames(actors(),BlueStart,0,5);
    }
    int key=-1,moment=-1,next=0;
    unsigned frame=0;
    Sheets soon;
    StageTable table;
};
static MouseStage mouse_stage_psp;
