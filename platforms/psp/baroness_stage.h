#pragma once
// La Baronesa en PSP: carga de sus hojas (pack_baroness.py), cuales hay que tener comprimidas en RAM en cada momento
// (sheet_store.h) y cuales conviene descomprimir antes de que salgan. Solo lo incluye gu_world.cpp. El dibujo es el
// mismo de PC, shared/render_baroness*.
#include "../../shared/baroness_art.h"
#include "../../shared/baroness_ids.h"
#include "stage_sheets.h"
void gu_want_sheets(SDL_Texture* const* list,int n,bool results);
void gu_fetch_sheets(bool wait);
bool gu_sheet_ready(const SDL_Texture* t);
const BaronessView& baroness_drawn(); // render_baroness.cpp

// Clips que van juntos, de `from` a `to`. Datos y no codigo: el EBOOT comparte memoria con las texturas.
struct BaronessClips {bool bg;uint8_t from,to;};
namespace baroness_sets {
#define ACTOR(a,b) {false,uint8_t(baroness_art::a),uint8_t(baroness_art::b)}
#define SET(a,b) {true,uint8_t(baroness_bg::a),uint8_t(baroness_bg::b)}
static const BaronessClips scenery[]={SET(Sky,Wing2)};
static const BaronessClips closed[]={SET(C0_MAIN,C0_BLINK),SET(WallStill,BlackStill)};
static const BaronessClips castle[]={SET(C0_MAIN,C3_BLACK),SET(WallStill,BlackStill),SET(Eyes,EyesTop)};
static const BaronessClips shut[]={SET(C3_MAIN,C3_BLACK)};
static const BaronessClips open[]={SET(C1_MAIN,C2_BOTTOM),SET(Eyes,EyesTop),SET(Lady7,Lady9)};
static const BaronessClips intro[]={SET(Lady1,Lady2)};
static const BaronessClips window[]={SET(Lady3,Lady9)}; // asomada y de rabieta
static const BaronessClips goodbye[]={SET(Lady10,Lady11)};
static const BaronessClips change[]={SET(Lady10,Lady14),SET(Cane,Cane),SET(C4_MAIN,C9_WALL)};
static const BaronessClips change_end[]={SET(C8_MAIN,C9_WALL)};
static const BaronessClips wake[]={SET(C10_MAIN,C11_ARM_R)};
static const BaronessClips lunge[]={SET(C12_MAIN,C12_LADY_TOP),SET(ArmChaseL,ArmChaseR)};
static const BaronessClips chase[]={SET(C12_MAIN,C12_LADY_TOP),SET(ArmChaseL,ArmChaseR),SET(TeethOpen,TeethClose),
                                    ACTOR(Head,MintShadow),SET(C13_LADY,C13_LADY_TOP)};
static const BaronessClips fall[]={SET(C14_MAIN,C14_WALL),SET(Defeat,Defeat),SET(ArmDeathL,ArmDeathR)};
static const BaronessClips easy_fall[]={SET(C15_MAIN,C15_WALL),SET(Lady15,Lady15)};
static const BaronessClips face[]={SET(Portrait,Portrait)};
static const BaronessClips loose[]={ACTOR(Platform,Sweat),ACTOR(Pop0,PopFx2),ACTOR(Bean,PinkBeanDie)};
// Aparte: con el castillo transformandose no sobra ni una hoja, y para entonces ya casi no quedan gomitas.
static const BaronessClips pops[]={ACTOR(BeanDieB,Poof)};
// Por `boss_id`: lo que hace vivo y como se deshace.
static const BaronessClips mini[][3]={{},
    {ACTOR(GumBody0,GumDust),ACTOR(GumSpark,GumSpark),ACTOR(Ball0,BallTrail)},
    {ACTOR(WaffleFlap,WafflePart7),ACTOR(WaffleSplit,WaffleReform),ACTOR(WaffleTrail,WaffleTrailDie)},
    {ACTOR(CornTurnA,CornTurnEnd),ACTOR(TinyAppear,TinyDeath)},
    {ACTOR(CakeStart,CakeHold),ACTOR(SplashA,SplashC)},
    {ACTOR(Jaw,JawTurn),ACTOR(MiniBlue,MiniRedDie2)}};
static const BaronessClips husk[][3]={{},
    {ACTOR(GumBroken,GumBrokenTurn),ACTOR(GumHead,GumHead),ACTOR(GumLegs,GumDust)},
    {ACTOR(WafflePain,WafflePain),ACTOR(WaffleDeadMouth,WaffleDeadMouth),ACTOR(WafflePart0,WafflePart7)},
    {ACTOR(CornDeathStart,CornDeath)},
    {ACTOR(CakeDeath,CakeDeath)},
    {ACTOR(JawDeath,JawGhost)}};
#undef ACTOR
#undef SET
}

struct BaronessStage {
    // Hojas sin repetir, en el orden en que se piden.
    struct Sheets {
        SDL_Texture* list[baroness_art::pages+baroness_bg::pages];
        int count=0;
        void add(const Sprite& page){
            for(int i=0;i<count;++i)if(list[i]==page.tex)return;
            if(page.tex)list[count++]=page.tex;
        }
        // `most`: solo los primeros cuadros de cada clip.
        __attribute__((noinline)) void clips(const BaronessClips* sets,int n,int most){
            for(;n--;++sets){
                // Los clips del ultimo hueco de la tabla son {0,0,0}: GumBody0, que nunca va solo.
                if(!sets->bg && !sets->from && !sets->to)continue;
                const Sprite* pages=sets->bg?art.isle2_bg:art.isle2;
                const auto* table=sets->bg?baroness_bg::clips:baroness_art::clips;
                const auto* first=sets->bg?baroness_bg::first:baroness_art::first;
                const auto* parts=sets->bg?baroness_bg::parts:baroness_art::parts;
                for(int id=sets->from;id<=sets->to;++id){
                    const auto& a=table[id];
                    int last=-1;
                    for(int k=a.start;k<a.start+(a.count<most?a.count:most);++k){
                        if(first[k]==last)continue;
                        last=first[k];
                        for(const auto* p=parts+last;;++p){
                            if(p->w)add(pages[p->page]);
                            if(!p->more)break;
                        }
                    }
                }
            }
        }
        template<int N> void operator+=(const BaronessClips (&sets)[N]){clips(sets,N,1<<15);}
        // La persecucion estrena seis capas y dos brazos en el mismo cuadro: esas hojas, antes que el resto.
        void lunge(){clips(baroness_sets::lunge,2,2);}
        void chase(){lunge();*this+=baroness_sets::chase;}
    };

    // Las tablas de cuadros viven solo durante este nivel.
    void close(){
        table.close();
        baroness_art::frames=nullptr;
        baroness_bg::frames=nullptr;
    }
    void load(){
        if(const auto* data=table.open("assets/baroness.tab",baroness_tab::bytes))baroness_tab::use(data);
        else{++cache_errors;return;}
        open_stage_bank("assets/baroness.lz4");
        static_assert(baroness_art::pages<=int(sizeof(art.isle2)/sizeof(*art.isle2)));
        static_assert(baroness_bg::pages<=int(sizeof(art.isle2_bg)/sizeof(*art.isle2_bg)));
        group(art.isle2,"baroness",0,baroness_art::pages);
        group(art.isle2_bg,"baroness_bg",0,baroness_bg::pages);
        // 512 texeles son 1365.33 unidades y la cabecera solo guarda enteros.
        for(auto& page:art.isle2)exact(page);
        for(auto& page:art.isle2_bg)exact(page);
    }
    static void exact(Sprite& page){if(page.tex)page.tex->u_scale=page.tex->v_scale=.375f;}

    // Antes de levantar el telon, tambien al reintentar.
    void opening(const GameState* state){
        if(!baroness_art::frames)return;
        key=moment=-1;
        past=out=0;
        BaronessView v;
        if(state && baroness_view(state,&v))store(v,false,true);
        Sheets first;
        first+=baroness_sets::scenery;
        first+=baroness_sets::intro;
        first+=baroness_sets::closed;
        first+=baroness_sets::loose;
        for(int i=0;i<first.count;++i)warm(first.list[i]);
        for(auto page:art.cuphead)warm_page(page);
        for(auto page:art.ui)warm_page(page);
        warm_page(art.explo[0]);
        warm_page(art.hud);
    }
    static void warm(SDL_Texture* t){Sprite s{};s.tex=t;warm_page(s);}

    // Que hojas tener comprimidas en RAM: lo de ahora, lo que sigue y, mientras quepa, lo de despues.
    void store(const BaronessView& v,bool lost,bool wait){
        // `past`: cuantos minijefes han caido. `out`: el ultimo que salio.
        if(v.boss_id){
            out=v.boss_id;
            for(past=0;past<2 && v.order[past]!=out;++past){}
        }else if(out){
            for(past=0;past<3 && v.order[past]!=out;++past){}
            ++past;
        }
        const int turn=past;
        const int now=v.dead?100:v.stage*20+turn*2+(v.boss_id?1:0)+(lost?200:0);
        if(now==moment)return;
        moment=now;
        using namespace baroness_sets;
        Sheets s;
        if(lost)s+=face; // la tarjeta de derrota
        s+=scenery;
        const bool simple=v.difficulty==0;
        if(v.dead){
            if(simple)s+=easy_fall;else s+=fall;
            s+=loose;
        }else if(v.stage>=2){
            if(v.stage==2){s+=closed;s+=change;s+=wake;}
            s.chase();
            s+=fall;
            s+=loose;
        }else{
            s+=castle;
            s+=loose;
            s+=pops;
            if(!past && !v.boss_id)s+=intro;
            // El que se acaba de vencer sigue un rato en pantalla.
            if(!v.boss_id && out)s+=husk[out];
            for(int i=turn;i<3;++i){
                s+=mini[v.order[i]];
                s+=husk[v.order[i]];
                if(i==turn)s+=window;
            }
            s+=window;
            if(simple)s+=easy_fall;else{s+=change;s+=wake;s.chase();s+=fall;}
        }
        gu_want_sheets(s.list,s.count,v.dead);
        if(wait)gu_fetch_sheets(true);
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState& state,bool spare){
        if(!baroness_art::frames)return;
        const BaronessView& v=baroness_drawn();
        store(v,state.hp<=0,false);
        gu_fetch_sheets(false);
        if(!spare || v.dead || state.hp<=0)return;
        // Con poca vida, lo que abre la caida: siete hojas de golpe se notan.
        const bool nearly=v.stage && v.hp<.07f*v.max_hp;
        const int now=nearly*32768+v.stage*4096+v.castle.clip*64+v.boss_id*8+v.gate;
        if(now!=key){
            key=now;next=0;soon.count=0;
            if(nearly){if(v.difficulty)soon+=baroness_sets::fall;else soon+=baroness_sets::easy_fall;}
            plan(v);
        }
        for(;next<soon.count;++next){
            Sprite page{};
            page.tex=soon.list[next];
            if(gu_sheet_ready(page.tex) && queue_page(page,true)){++next;return;}
        }
        // Ya preparadas, que no las desaloje quien llegue despues mientras esperan su turno.
        extern void live_touch(Sprite);
        if(++rest%8==0)for(int i=0;i<soon.count;++i){
            Sprite page{};
            page.tex=soon.list[i];
            live_touch(page);
        }
    }
    void plan(const BaronessView& v){
        using namespace baroness_sets;
        using namespace bonbon;
        if(v.stage>=2){
            // Seis segundos de transformacion con cuarenta hojas: solo lo que viene enseguida.
            switch(v.castle.clip){
            case C_CHASE: case C_TOSS:soon.chase();return;
            case C_TR11:soon.chase();return;
            case C_TR10:soon+=wake;soon.lunge();return;
            case 8: case 9:soon+=change_end;soon+=wake;return;
            case C_TR4: case 5: case 6: case 7:soon+=change;soon+=wake;return;
            default:soon+=change;return;
            }
        }
        if(v.stage==1){soon+=castle;soon+=window;soon+=easy_fall;return;}
        const int turn=past;
        if(v.boss_id){
            soon+=shut;
            soon+=mini[v.boss_id];
            soon+=closed;
            if(turn)soon+=window;
            soon+=husk[v.boss_id];
        }else if(turn<3){
            soon+=open;
            soon+=mini[v.order[turn]];
        }else if(v.difficulty)soon+=goodbye; // ya no quedan: empieza la transformacion
    }
    int key=-1,moment=-1,next=0,past=0,out=0;
    StageTable table;
    unsigned rest=0;
    Sheets soon;
};
static BaronessStage baroness_stage;
