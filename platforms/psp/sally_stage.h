#pragma once
// Sally Stageplay en PSP: carga de sus hojas (pack_sally.py), cuales hay que tener comprimidas en RAM en cada momento
// (sheet_store.h) y cuales conviene descomprimir antes de que salgan. Solo lo incluye gu_world.cpp. El dibujo es el
// mismo de PC, shared/render_sally*.
#include "../../shared/render_sally_cast.h"
#include "stage_sheets.h"

// Clips que van juntos, de `from` a `to`. Datos y no codigo: el EBOOT comparte memoria con las texturas.
struct SallyClips {uint8_t from,to;};
namespace sally_sets {
#define SET(a,b) {uint8_t(sally_art::a),uint8_t(sally_art::b)}
#define ONE(a) SET(a,a)
static const SallyClips actress[]={SET(Idle,TpEnd),SET(ShadowOut,ShadowIn),SET(Fan,HeartIn)};
static const SallyClips prologue[]={SET(IntroWait,IntroTop)};
static const SallyClips wedding[]={SET(GroomOhNo,GroomYay),ONE(Priest)};
static const SallyClips married[]={ONE(PriestGone),SET(Tada,TadaLoop),SET(Wave,Drive)};
static const SallyClips widow[]={ONE(PriestGone),SET(GroomCrush,GroomShadow),SET(Cry,RunEnd)};
static const SallyClips toys[]={ONE(Intro2),SET(MouseRun,MouseSpin),SET(MouseBreak,MouseGear)};
static const SallyClips babies[]={SET(BabyBoy,Bottle),ONE(BottleSmash),SET(NailDiag,NailUp)};
static const SallyClips nuns[]={SET(Ruler,RulerPink),SET(RulerBreak,RulerPinkBreak),SET(NunBack,NunPink),SET(PriestSide,PriestUp)};
static const SallyClips crying[]={ONE(NailCry)},shaking[]={ONE(PriestShake)};
static const SallyClips fallen[]={SET(Die2Start,Die2Hang)};
static const SallyClips goddess[]={SET(PuppetIdle,PuppetEnd),SET(SignBolt,SignWave)};
static const SallyClips husband[]={SET(HubbyIdle,HubbyEnd)};
static const SallyClips husband_out[]={ONE(HubbyDie)};
static const SallyClips storm[]={SET(BoltA,BoltC)};
static const SallyClips meteor[]={SET(Meteor,StarSpin)};
static const SallyClips parade[]={SET(Wheel,CherubShadow)};
static const SallyClips tide[]={SET(Wave3,WaveShadow)};
static const SallyClips goddess_out[]={ONE(PuppetDie)};
static const SallyClips angel[]={ONE(AngelIdle)};
static const SallyClips encore[]={SET(Rose,RoseStill)};
static const SallyClips defeat[]={ONE(AngelDie),SET(Bird1,Bird5)};
static const SallyClips family[]={SET(BoyEnter,BoyBow),SET(GirlEnter,GirlBow),SET(FianceEnter,FianceBow),SET(PriestEnter,PriestBow)};
static const SallyClips family_out[]={SET(BoyShock,BoyShockBoil),SET(GirlShock,GirlShockBoil),SET(FianceShock,FianceShockBoil),SET(PriestShock,PriestShockBoil)};
static const SallyClips clergy[]={SET(PriestEnter,PriestBow),SET(NunEnter,NunBow)};
static const SallyClips clergy_out[]={SET(PriestShock,PriestShockBoil),SET(NunShock,NunShockBoil)};
static const SallyClips face[]={ONE(Portrait)};
#undef ONE
#undef SET
}

struct SallyStage {
    static constexpr float SHUT=1.7f,HOLD=2.5f; // el telon ya tapa el decorado; empieza a subir
    struct Sheets:SheetList {
        template<int N> void operator+=(const SallyClips (&sets)[N]){for(const auto& s:sets)clips(actors(),s.from,s.to);}
        // Los `n` cuadros que siguen de un clip que va por el segundo `t`.
        void ahead(int clip,float t,int n){frames(actors(),clip,int(t*sally_art::clips[clip].fps),n);}
        void scenery(int from,int to){clips(set(),from,to);}
    };
    static AtlasSheets actors(){return {art.isle2,sally_art::clips,sally_art::first,sally_art::parts};}
    static AtlasSheets set(){return {art.isle2_bg,sally_bg::clips,sally_bg::first,sally_bg::parts};}

    // Las tablas de cuadros viven solo durante este nivel.
    void close(){
        table.close();
        sally_art::frames=nullptr;
    }
    void load(){
        if(const auto* data=table.open("assets/sally.tab",sally_tab::bytes))sally_tab::use(data);
        else{++cache_errors;return;}
        open_stage_bank("assets/sally.lz4");
        static_assert(sally_art::pages<=int(sizeof(art.isle2)/sizeof(*art.isle2)));
        static_assert(sally_bg::pages<=int(sizeof(art.isle2_bg)/sizeof(*art.isle2_bg)));
        group(art.isle2,"sally",0,sally_art::pages);
        group(art.isle2_bg,"sally_bg",0,sally_bg::pages);
        // 512 texeles son 1365.33 unidades y la cabecera solo guarda enteros.
        for(auto& page:art.isle2)if(page.tex)page.tex->u_scale=page.tex->v_scale=.375f;
        for(auto& page:art.isle2_bg)if(page.tex)page.tex->u_scale=page.tex->v_scale=.375f;
    }

    // Los decorados, en el orden de `set_of`.
    static void backdrop(Sheets& s,int which){
        using namespace sally_bg;
        static const uint8_t span[][2]={{Church0,Church15},{House0,House2},{Nunnery0,Nunnery3},{Purgatory0,Purgatory13},{Finale0,Finale2}};
        s.scenery(span[which][0],span[which][1]);
        if(!which)s.scenery(Cloud1,CloudShade3);
    }
    static int home(const SallyView& v){return v.secret?2:1;}
    // Segundos desde que empezo a bajar el telon; -1: no hay cambio de decorado (scene_of, render_sally.cpp).
    static float closing(const SallyView& v){
        if(v.stage==1)return v.moved?HOLD-v.curtain:-1.f;
        return v.stage==2?v.stage_t-2.f:v.stage==3?v.stage_t:-1.f;
    }

    // Antes de levantar el telon, tambien al reintentar.
    void opening(const GameState* state){
        if(!sally_art::frames)return;
        key=moment=-1;
        SallyView v{};
        if(state)sally_view(state,&v);
        store(v,false,true);
        Sheets first;
        first.scenery(sally_bg::Curtain0,sally_bg::Lights0);
        backdrop(first,0);
        first.scenery(sally_bg::CupidLeft,sally_bg::Chandelier);
        first.scenery(sally_bg::Crowd0,sally_bg::Crowd4);
        first+=sally_sets::prologue;
        first+=sally_sets::wedding;
        // Lo ultimo en entrar es lo que seguro queda: el telon y la iglesia se ven desde el primer cuadro.
        warm_page(art.explo[0]);
        for(auto page:art.ui)warm_page(page);
        for(auto page:art.cuphead)warm_page(page);
        warm_page(art.hud);
        for(int i=first.count;i--;)warm(first.list[i]);
    }
    static void warm(SDL_Texture* t){Sprite s{};s.tex=t;warm_page(s);}

    // Que hojas tener comprimidas en RAM: lo de ahora, lo que sigue y, mientras quepa, lo de despues.
    void store(const SallyView& v,bool lost,bool wait){
        // Un acto se parte en dos: con el decorado viejo aun a la vista y ya con el nuevo.
        const bool changed=closing(v)>=SHUT+.4f;
        const int now=v.stage*8+(changed?1:0)+(v.secret?2:0)+(v.dead?4:0)+(lost?32:0);
        if(now==moment)return;
        moment=now;
        using namespace sally_sets;
        Sheets s;
        if(lost)s+=face; // la tarjeta de derrota
        s.scenery(sally_bg::Curtain0,sally_bg::Lights0);
        s.scenery(sally_bg::Crowd0,sally_bg::Crowd4);
        const int act=v.stage;
        if(!changed){
            const int before=act==0?0:act==1?0:act==2?home(v):3;
            backdrop(s,before);
            if(!before)s.scenery(sally_bg::CupidLeft,sally_bg::Car);
        }
        if(act)backdrop(s,act==1?home(v):act+1);
        const auto house=[&](bool secret){if(secret)s+=nuns;else s+=babies;s+=toys;};
        switch(act){
        case 0:
            s+=actress;s+=prologue;s+=wedding;
            if(v.secret)s+=widow;else s+=married;
            backdrop(s,home(v));
            if(!v.secret)s+=widow;
            house(v.secret);
            break;
        case 1:
            s+=actress;
            if(!changed){if(v.secret)s+=widow;else{s+=married;s+=wedding;}}
            house(v.secret);
            s+=fallen;
            if(v.secret){s+=shaking;s+=husband;}else s+=crying;
            backdrop(s,3);s+=goddess;s+=storm;s+=meteor;s+=tide;s+=parade;
            break;
        case 2:
            if(!changed){s+=fallen;if(v.secret)s+=shaking;else s+=crying;}
            s+=goddess;s+=storm;s+=meteor;s+=tide;s+=parade;
            s+=goddess_out;
            if(v.secret){s+=husband;s+=husband_out;} // el novio solo sube al cielo si lo aplasto el candelabro
            s+=angel;s+=encore;
            backdrop(s,4);
            if(v.secret)s+=clergy;else s+=family;
            break;
        default:
            if(!v.dead){
                if(!changed){s+=goddess_out;if(v.secret)s+=husband_out;}
                s+=angel;s+=encore;
            }
            s+=defeat;
            if(v.secret){s+=clergy;s+=clergy_out;}else{s+=family;s+=family_out;}
            s+=meteor;s+=tide;s+=parade;s+=storm;
            break;
        }
        gu_want_sheets(s.list,s.count,v.dead);
        if(wait)gu_fetch_sheets(true);
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState& state,bool spare){
        SallyView v{};
        if(!sally_art::frames || !sally_view(&state,&v))return;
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
        const int now=int((state.world_time+state.win_timer)*7.5f);
        const int what=v.stage+v.clip*4+v.angel_attack*128+v.groom*256+v.dead*2048+v.secret*4096+(now<<13);
        if(what!=key){
            key=what;next=0;soon.count=0;
            plan(v,state.win_timer,state.world_time+state.win_timer);
        }
        for(;next<soon.count;++next){
            Sprite page{};
            page.tex=soon.list[next];
            if(gu_sheet_ready(page.tex) && queue_page(page,true)){++next;return;}
        }
    }

    // Lo que se vera en el proximo medio segundo, primero lo mas cercano.
    void plan(const SallyView& v,float ko,float clock){
        using namespace sally_art;
        if(v.dead){
            soon.ahead(v.stage==2?PuppetDie:AngelDie,ko,14);
            for(int bird=Bird1;bird<=Bird5;++bird)soon.ahead(bird,ko,10);
            return;
        }
        curtain_ahead(v);
        if(v.stage<2)sally_ahead(v);
        if(v.stage==0)church_ahead(v);
        else if(v.stage==1)house_ahead(v,clock);
        else goddess_ahead(v);
    }

    // Los cambios de acto: detras del telon hay tiempo para preparar el decorado y quien sale en el.
    void curtain_ahead(const SallyView& v){
        using namespace sally_art;
        const float t=closing(v);
        if(t<-1.f || (v.stage==1 && !v.moved))return;
        if(t<0){soon.scenery(sally_bg::Curtain0,sally_bg::Curtain0);soon.scenery(sally_bg::Crowd0,sally_bg::Crowd4);return;}
        if(t>HOLD+1.5f)return;
        if(t>=SHUT-.4f){
            backdrop(soon,v.stage==1?home(v):v.stage+1);
            if(v.stage==1)soon.ahead(Intro2,0,20);
            else if(v.stage==2){soon.ahead(PuppetIdle,0,16);if(v.husband_on)soon.ahead(HubbyIdle,0,12);}
        }
        if(v.stage==3){
            if(t<3.f){soon.ahead(PuppetDie,0,30);if(v.secret)soon.ahead(HubbyDie,0,12);}
            soon.ahead(AngelIdle,0,14);
            if(t<HOLD-.4f)return;
            const float in=t-HOLD;
            const int cast[][2]={{PriestEnter,1},{NunEnter,v.secret},{BoyEnter,!v.secret},{FianceEnter,!v.secret},{GirlEnter,!v.secret}};
            for(const auto& c:cast)if(c[1])soon.ahead(c[0],in>0?in:0,14);
        }
    }

    void sally_ahead(const SallyView& v){
        using namespace sally_art;
        const float t=v.clip_t;
        switch(v.clip){ // los clips de sally_cast::Cast::sally
        case 20:soon.ahead(Intro1,0,14);soon.ahead(IntroTop,0,14);return;
        case 21:soon.ahead(Intro1,t,14);soon.ahead(IntroTop,t,14);if(t>.7f)soon.ahead(Idle,0,12);return;
        case 19:soon.ahead(Intro2,t,16);if(t>1.6f)soon.ahead(Idle,0,12);return;
        case 1:case 2:
            soon.ahead(Up,0,8);soon.ahead(ShadowOut,0,7);soon.ahead(DiveStart,0,3);soon.ahead(Dive,0,4);
            soon.ahead(RollTrans,0,5);soon.ahead(Roll,0,8);
            return;
        case 3:soon.ahead(Roll,0,15);soon.ahead(Fan,0,8);return;
        case 4:soon.ahead(Roll,0,15);soon.ahead(Fan,0,8);soon.ahead(Fall,0,6);return;
        case 5:case 8:land_ahead();return;
        case 9:soon.ahead(Kiss,t,14);soon.ahead(HeartIn,0,8);soon.ahead(Heart,0,12);if(t>.4f)soon.ahead(Idle,0,12);return;
        case 10:
            soon.ahead(UmbIntro,t,9);
            soon.ahead(TpOut,0,8);
            if(v.stage==1)soon.ahead(UmbStart,0,5);
            return;
        case 11:case 12:
            soon.ahead(UmbSpin,0,8);
            soon.ahead(MouseTrans,0,16);soon.ahead(MouseRun,0,16);
            if(v.clip==12)soon.ahead(UmbEnd,0,8);
            return;
        case 13:soon.ahead(UmbEnd,t,8);soon.ahead(Idle,0,12);return;
        case 14:case 18:soon.ahead(TpOut,t,12);if(t>.5f){soon.ahead(TpIn,0,8);soon.ahead(TpLoop,0,3);}return;
        case 15:case 16:soon.ahead(TpIn,0,8);soon.ahead(TpLoop,0,3);soon.ahead(TpEnd,0,12);return;
        case 17:soon.ahead(TpEnd,t,14);land_ahead();return;
        case 6:case 7:soon.ahead(v.clip==6?Land:LandTurn,t,7);
        }
        // En el suelo: el principio de lo que puede venir.
        soon.ahead(Idle,0,12);
        soon.ahead(TakeOff,0,5);
        soon.ahead(Up,0,4);
        soon.ahead(Kiss,0,8);
        soon.ahead(UmbIntro,0,9);
        soon.ahead(FanStick,0,8);
    }
    void land_ahead(){
        using namespace sally_art;
        soon.ahead(Land,0,7);soon.ahead(LandTurn,0,7);soon.ahead(ShadowIn,0,6);soon.ahead(FanStick,0,8);soon.ahead(Idle,0,6);
    }

    void church_ahead(const SallyView& v){
        using namespace sally_art;
        if(v.chandelier_t>=0){
            soon.ahead(GroomCrush,v.chandelier_t,14);
            soon.ahead(Crushed,0,10);soon.ahead(Poof,0,10);
            return;
        }
        soon.ahead(GroomMove,0,19);soon.ahead(GroomOhNo,0,10);soon.ahead(GroomYay,0,8);soon.ahead(Priest,0,22);
        if(v.warn_t>=0)soon.ahead(GroomCrush,0,14);
        else if(v.hp<v.max_hp*(v.thresholds[0]+.03f)){soon.ahead(Tada,0,12);soon.ahead(TpOut,0,8);}
    }
    void house_ahead(const SallyView& v,float clock){
        using namespace sally_art;
        const float left=v.moved?v.curtain-HOLD:99.f; // hasta que baja el telon
        if(left>0){
            if(v.secret){
                soon.ahead(Poof,0,28);soon.ahead(Crushed,0,28);
                const float run=sally_art::clips[Run].count/sally_art::clips[Run].fps+sally_art::clips[RunEnd].count/sally_art::clips[RunEnd].fps-left;
                if(run>-.6f){soon.ahead(Run,run>0?run:0,14);soon.ahead(PriestGone,0,19);}
                if(run>1.f){soon.ahead(RunEnd,0,10);soon.ahead(Cry,0,8);}
            }else{
                soon.ahead(Tada,0,12);soon.ahead(TadaLoop,0,3);
                soon.scenery(sally_bg::Car,sally_bg::Car);
                soon.ahead(Wave,0,6);soon.ahead(PriestGone,0,19);soon.ahead(Drive,0,11);
            }
            return;
        }
        if(v.secret){
            soon.ahead(NunBack,0,30);soon.ahead(NunFront,0,30);soon.ahead(NunPink,0,30);
            soon.ahead(Ruler,0,8);soon.ahead(RulerPink,0,8);soon.ahead(RulerBreak,0,6);
        }else{
            soon.ahead(BabyBoy,0,30);soon.ahead(BabyGirl,0,30);
            soon.ahead(Bottle,0,8);soon.ahead(BottleSmash,0,13);
        }
        const bool last=v.hp<v.max_hp*(v.thresholds[1]+.03f);
        if(last){soon.ahead(Die2Start,0,10);soon.ahead(Die2Ropes,0,10);soon.ahead(v.secret?PriestShake:NailCry,clock,24);}
        const float peeks=std::fmod(clock,14.f)-10.f; // cada tanto se asoma alguien (peek, render_sally.cpp)
        if(peeks>-1.f)for(int c:{int(v.secret?PriestSide:NailDiag),int(v.secret?PriestUp:NailUp)})soon.ahead(c,peeks>0?peeks:0,14);
    }
    void goddess_ahead(const SallyView& v){
        using namespace sally_art;
        if(v.stage==2){
            if(v.stage_t<2.f){soon.ahead(Die2,0,8);soon.ahead(Die2Hang,0,8);}
            if(v.stage_t<4.f){
                if(v.stage_t>1.f)soon.ahead(PuppetIdle,0,16);
                if(v.stage_t>1.f && v.secret)soon.ahead(HubbyIdle,0,12);
                return;
            }
            soon.ahead(PuppetIdle,0,16);
            for(int c=SignBolt;c<=SignWave;++c)soon.ahead(c,0,3);
            soon.ahead(PuppetStart,0,8);soon.ahead(PuppetAttack,0,8);
            if(v.husband_on){soon.ahead(HubbyIdle,0,12);soon.ahead(HubbyStart,0,10);soon.ahead(HubbyAttack,0,8);}
            // el letrero dice que ataque viene
            if(v.sign=='L')soon+=sally_sets::storm;
            else if(v.sign=='M'){soon+=sally_sets::meteor;}
            else soon+=sally_sets::tide;
            if(v.angel_attack)soon.ahead(PuppetEnd,0,8);
            if(v.hp<v.max_hp*(v.thresholds[2]+.03f)){soon.ahead(PuppetDie,0,8);if(v.husband_on)soon.ahead(HubbyDie,0,8);}
            return;
        }
        if(v.stage_t<3.f)return;
        soon.ahead(AngelIdle,v.stage_t-3.f,16);
        soon.ahead(RoseThrow,0,8);soon.ahead(RoseThrown,0,8);soon.ahead(Rose,0,8);soon.ahead(RoseFloor,0,8);
        soon.ahead(Brolly,0,8);soon.ahead(BrollyFloor,0,8);
        if(v.hp<v.max_hp*.04f){ // el K.O. ensena de golpe varios dibujos nuevos
            soon.ahead(AngelDie,0,8);
            for(int bird=Bird1;bird<=Bird5;++bird)soon.ahead(bird,0,4);
            for(int c:{int(PriestShock),int(v.secret?NunShock:BoyShock)})soon.ahead(c,0,6);
            if(!v.secret){soon.ahead(FianceShock,0,6);soon.ahead(GirlShock,0,6);}
            soon.add(art.explo[0]);
        }
    }
    int key=-1,moment=-1,next=0;
    unsigned frame=0;
    Sheets soon;
    StageTable table;
};
static SallyStage sally_stage;
