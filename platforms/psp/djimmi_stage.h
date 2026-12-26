#pragma once
// Djimmi en PSP: carga de sus hojas por fases (pack_djimmi.py, phase_bank.h), su desierto (dune_film.h) y lo que conviene
// tener descomprimido antes de que salga. Solo lo incluye gu_world.cpp. El dibujo es el mismo de PC,
// shared/render_djimmi*.
#include "../../shared/atlas_types.h"
#include "djimmi_sheets.h"
#include "phase_plan.h"
#include "dune_film.h"

static DuneFilm dunes;
void gu_dunes(float shade){dunes.draw(djimmi_bg::gradient,shade);}
bool gu_mugman(){return mugman;}

struct DjimmiArt {
    static constexpr unsigned FREE=576*1024; // Lo que queda en la particion para hilos y para cover.bin.
    // El reloj de BackgroundShade y del desierto: 0,667 s por delante del que lleva el nivel (render_djimmi.cpp).
    static int film(const GameState* s){
        const float clock=s?s->world_time+std::max(0.f,s->win_timer-WIN_KO_LEN):0.f;
        return int((clock+.667f)*24);
    }
    static void load(){
        using namespace djimmi_art;
        static_assert(pages<=int(sizeof(art.isle2)/sizeof(*art.isle2)));
        constexpr auto first=[](int k){return short(segment_first[k]);};
        PhasePlan plan={"djimmi","assets/djimmi.bnd","assets/djimmi_super.bnd",pages,page_scale,
            {{first(SegScenery),first(SegCuphead)},{first(SegCuphead),first(SegMugman)}},
            {{first(SegChest),first(SegCoffin)},{first(SegCoffin),first(SegPuppet)},
             {first(SegPuppet),first(SegGiant)},{first(SegGiant),first(SegSuper)}},4,
            FREE+DuneFilm::least*DuneFilm::bytes,
            "assets/djimmi.tab",frame_count*sizeof(SpriteFrame)+tomb_parts*sizeof *TombHoleParts};
        if(mugman){plan.fixed[1][0]=first(SegMugman);plan.fixed[1][1]=first(SegChest);}
        frames=static_cast<const SpriteFrame*>(phase_open(plan,art.isle2));
        if(!frames){io_report("tabla","assets/djimmi.tab",0);for(auto& page:art.isle2)page={};++cache_errors;return;}
        TombHoleParts=reinterpret_cast<const int16_t(*)[6]>(frames+frame_count);
        dunes.open(FREE,film(nullptr));
    }
    // Lo que se ve al abrir el telon, tambien al reintentar.
    void opening(){
        using namespace djimmi_art;
        if(!frames)return;
        phase_need(0,0);
        phase_need(1,1);
        dunes.rewind(film(nullptr));
        current=-1;
        for(int k=segment_first[SegScenery];k<segment_first[SegCuphead];++k)warm_page(art.isle2[k]);
        const int plane=mugman?SegMugman:SegCuphead;
        for(int k=segment_first[plane];k<segment_first[plane+1];++k)warm_page(art.isle2[k]);
        warm_page(art.explo[0]);
        warm_page(art.hud);
        for(int id:{Carpet,WaitBody,AppearBody,AppearEndBody,Puff})
            for(int k=0;k<clips[id].count;++k)warm_page(art.isle2[frames[clips[id].start+k].page]);
    }

    // Antes de dibujar: cambia de fase los dos turnos de memoria y pide el desierto.
    void pump(const GameState& s){
        if(!djimmi_art::frames)return;
        dunes.now=film(&s);
        dunes.pump();
        DjimmiView v;
        if(!djimmi_view(&s,&v))return;
        bool chest=v.clip>=DJIMMI_WAIT && v.clip<=DJIMMI_MEDITATE, coffin=v.tomb || v.goop;
        chest|=v.smoke_t>=0 && v.smoke_t<8;
        for(const auto& c:v.columns)coffin|=c.on;
        for(int i=0;i<v.n_pieces;++i)switch(v.pieces[i].kind){
        case DJIMMI_SWORD: case DJIMMI_SPHINX: case DJIMMI_HALF: case DJIMMI_GEM: case DJIMMI_GEM_BIG:
        case DJIMMI_CAT: case DJIMMI_SKULL: chest=true;break;
        case DJIMMI_HEAD_POP: case DJIMMI_EYE: case DJIMMI_MUMMY: case DJIMMI_MUMMY_POP: coffin=true;break;
        }
        const bool puppet=v.clip>=DJIMMI_HEAD_TURN && v.clip<=DJIMMI_HAND_PUPPET_LOOP, giant=v.clip>=DJIMMI_GIANT_IN;
        if(s.hp<=0){ // Durante la tarjeta de derrota: el principio, para el reintento.
            if(!puppet && !v.tiny_on)phase_want(0,0);
            if(!giant)phase_want(1,1);
        }else if(!s.level_won){
            if(v.stage>=DJIMMI_PILLARS && !chest)phase_want(0,2);
            if(v.stage>=DJIMMI_TO_PUPPET && !coffin)phase_want(1,3);
        }
        phase_pump();
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro de lo que puede salir ahora. page_fill.h la descomprime
    // por franjas.
    void anticipate(const GameState& s){
        using namespace djimmi_art;
        DjimmiView v;
        if(!frames || !djimmi_view(&s,&v))return;
        if(v.plane.super_phase==1 || v.plane.super_phase==2){
            for(int k=segment_first[SegSuper];k<pages;++k)if(queue_page(art.isle2[k],true))return;
            return;
        }
        struct List {uint8_t id;int8_t phase;uint8_t clip[13];};
        static const List lists[]={
            {DJIMMI_WAIT,0,{AppearEndBody,AppearEndTop,Puff,PuffLoop,IdleBody}},
            {DJIMMI_APPEAR,0,{AppearEndBody,AppearEndTop,Puff,PuffLoop,IdleBody}},
            {DJIMMI_APPEAR_END,0,{IdleBody,PuffLoop,ChestInBody,ChestInBox,ChestInLid}},
            {DJIMMI_IDLE,0,{ChestInBody,ChestInBox,ChestInLid,MeditateBody}},
            {DJIMMI_CHEST_IN,0,{ChestIdleBody,ChestBox,ChestLid,SwordBoil,SwordBoilPink,SwordSpin,Gems,Blue,Sphinx,Cat,SkullBody}},
            {DJIMMI_CHEST_IDLE,0,{SwordAttack,SwordFx,SkullBody,SkullIn,SkullFlames,IdleBody}},
            {DJIMMI_SKULL_SPIT,0,{SkullBody,SkullIn,SkullInFlames,Skull,SkullFlames}},
            {DJIMMI_CHEST_OUT,0,{IdleBody,MeditateBody,Puff}},
            {DJIMMI_MEDITATE,1,{BaseA,BlockA,BlockB,BlockC,BlockD,BlockE,Saw,HeadPop}},
            {DJIMMI_HEAD_TURN,2,{HeadRollBody,Spiral,MorphBody}},
            {DJIMMI_HEAD_ROLL,2,{MorphBody,MorphTop,MorphUnder,PuppetInBody}},
            {DJIMMI_MORPHING,2,{MorphBody,PuppetInBody,PuppetIdleBody}},
            {DJIMMI_PUPPET_IN,2,{PuppetIdleBody,HatIdle,HatIn,AimInBody}},
            {DJIMMI_PUPPET_IDLE,2,{HatIdle,HatIn,HatAttack,Ghost,AimInBody,AimBody,AimOutBody}},
            {DJIMMI_AIM_IN,2,{AimBody,Spark,Stream,AimOutBody}},
            {DJIMMI_AIM,2,{AimOutBody,PuppetIdleBody}},
            {DJIMMI_AIM_OUT,2,{PuppetIdleBody,PuppetDeathBody}},
            {DJIMMI_PUPPET_DEATH,3,{HandBack,HandFront,GiantInBody}},
            {DJIMMI_HAND_PUPPET,2,{HandPuppetLoopBody,StringA,Dino,Robot,Rock,TinyIn,TinyDance}},
            {DJIMMI_HAND_PUPPET_LOOP,2,{TinyDance,TinyWarnUp,TinyWarnDown,TinyBoil,TinyShoot0,TinyDeath}},
            {DJIMMI_GIANT_IN,3,{GiantInBody,GiantSettleBody,GiantIdleBody,PyramidIdle}},
            {DJIMMI_GIANT_SETTLE,3,{GiantIdleBody,PyramidIdle,PyramidOpen,PyramidWarn,GiantAttackBody}},
            {DJIMMI_GIANT_IDLE,3,{GiantAttackBody,PyramidOpen,PyramidWarn,PyramidShoot,Laser,StoneIn,Stone,Space1,Space2,Space3}},
            {DJIMMI_GIANT_ATTACK,3,{GiantAttackBody,StoneIn,Stone,GiantIdleBody}},
        };
        // Mientras no hay cuerpo a la vista manda la etapa: columnas y sarcofago.
        static const List pillars={0,1,{BaseA,BlockA,BlockB,BlockC,BlockD,BlockE,Saw,HeadPop}};
        static const List falling={0,1,{TombIn,TombInUnder,TombOpen,Space1,Space2,Space3,TombHole,GoopIn,Classic}};
        static const List open={0,1,{Space1,Space2,Space3,TombHole,Goop,GoopAttack,Classic,EyeTop,TombClose}};
        static const List closing={0,1,{TombClose,TombCry}};
        static const List returning={0,2,{HeadTurnBody,HeadRollBody,Spiral,MorphBody}};
        static const List entering={0,3,{GiantInBody,HandBack,HandFront,GiantSettleBody}};
        static const List leaving={0,3,{GiantDeathBody,GiantPuff}};
        const List* list=nullptr;
        if(v.stage==DJIMMI_GIANT && v.max_hp>0 && v.hp<v.max_hp*.04f)list=&leaving;
        else if(v.stage==DJIMMI_PUPPET_LEAVE || (v.stage==DJIMMI_GIANT_INTRO && v.clip<DJIMMI_GIANT_IN))list=&entering;
        else if((v.stage==DJIMMI_COFFIN_EXIT || v.stage==DJIMMI_TO_PUPPET) && !v.tomb && v.clip<DJIMMI_HEAD_TURN)list=&returning;
        else if(v.tomb==DJIMMI_TOMB_CLOSE || v.tomb==DJIMMI_TOMB_CRY)list=&closing;
        else if(v.tomb>=DJIMMI_TOMB_OPEN)list=&open;
        else if(v.tomb || v.stage==DJIMMI_COFFIN)list=&falling;
        else if(v.stage==DJIMMI_PILLARS && v.clip!=DJIMMI_MEDITATE)list=&pillars;
        else for(const auto& l:lists)if(l.id==v.clip){list=&l;break;}
        if(!list || !phase_ready(list->phase&1,list->phase))return;
        const int key=int(list-(list>=lists && list<lists+sizeof lists/sizeof *lists?lists:&pillars-64));
        // Al acabar la lista se repasa cada segundo y medio: lo que siga en memoria solo se refresca.
        if(key!=current || (next>=done && ++idle>90)){current=key;next=frame=idle=0;done=99;}
        for(;next<int(sizeof list->clip) && (list->clip[next] || !next);++next,frame=0){
            const auto& clip=clips[list->clip[next]];
            while(frame<clip.count){
                const Sprite& page=art.isle2[frames[clip.start+frame++].page];
                // Lo que no este en memoria se queda para cuando se dibuje: buscarlo suelto en la tarjeta cuesta 110 ms.
                if(gu_sheet_ready(page.tex) && queue_page(page,true))return;
            }
        }
        done=next;
    }
    int current=-1,next=0,frame=0,done=99,idle=0;
};
static DjimmiArt djimmi_loader;
