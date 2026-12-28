#pragma once
// Beppi en PSP: carga de sus hojas (pack_clown.py), cuales hay que tener comprimidas en RAM en cada fase
// (sheet_store.h) y cuales conviene descomprimir antes de que salgan. Solo lo incluye gu_world.cpp.
// El dibujo es el mismo de PC, shared/render_clown*.
#include "../../shared/atlas_types.h"
#include "clown_sheets.h"
#include "../../shared/clown_timing.h"
#include "stage_sheets.h"
void gu_want_sheets(SDL_Texture* const* list,int n,bool results);
void gu_fetch_sheets(bool wait);
bool gu_sheet_ready(const SDL_Texture* t);

namespace clown_sets {
using namespace clown_art;
static const uint8_t intro[]={Intro,Smile,Sheen,Ready};
static const uint8_t car[]={Drive,Reverse,Wind,Hold,FinalHold,Launch,Rush,Brake,Dust,Duck,Bill,Spin,PinkDuck,PinkBill,PinkSpin,Bulb,FlashDuck,BulbBurst,Crash,Wreck};
static const uint8_t rising[]={Deflated,Extend,Inflate,Rise,TankBase,TankTop,TankL,TankR,Bottom,Pipes,Body,Head};
static const uint8_t train[]={Engine,Nose,Cart,Blue,Wheels,FrontCar,FrontWheel,RearCar,RearWheel,Dummy,DummyRear,BackDummy,BackRear,Chair,ChairBack};
static const uint8_t balloon[]={Body,Head,Bottom,Pipes,PuffA,PuffB,PuffC,TankPuff,DogIntro,PinkIntro,Dog,PinkDog,DogPop,PinkPop,Pop};
static const uint8_t mount[]={Horse,Leg,Rider,Muzzle,Spit,SpitLoop,Gold,SprayA,SprayB};
static const uint8_t horse[]={Leg,Rider,Green,GreenMuzzle,GreenSpit,GreenLoop,Emerald,Pink,GoldTop,GoldDown,GoldBurst,ShoePuff,Lower,Fall,Tears,LoseHorse,LoseGreen,DropLower,Drop,DropHorse,DropGreen};
static const uint8_t umbrella[]={Rising,Base,Top,Face,Open,OpenBack};
static const uint8_t swing[]={Canopy,Back,Face,Base,Top,Rod,Seat,RearRod,RearSeat,FaceStart,BrowStart,Attack,AttackBrow,Tongue,RollStart,RollGround,Roll,RollEnd,Penguin,Clap,Spark,Ball,BallShoot,BallFx,PenguinPop,FaceEnd,BrowEnd,Death,CanopyDead,BackDead};
}

struct ClownStage {
    struct Sheets {
        SDL_Texture* list[clown_art::pages+clown_bg::pages];
        int count=0;
        void add(const Sprite& page){
            if(!page.tex)return;
            for(int i=0;i<count;++i)if(list[i]==page.tex)return;
            if(count<int(sizeof(list)/sizeof(*list)))list[count++]=page.tex;
        }
        void scenery(){for(int k=0;k<clown_bg::pages;++k)add(art.isle2_bg[k]);}
        void clips(const uint8_t* ids,int n){
            for(int i=0;i<n;++i){
                const auto& c=clown_art::clips[ids[i]];
                for(int k=0;k<c.count;++k)add(art.isle2[clown_art::frames[c.start+k].page]);
            }
        }
        template<int N> void operator+=(const uint8_t (&ids)[N]){clips(ids,N);}
    };

    // Las tablas de cuadros viven solo durante este nivel.
    void close(){
        table.close();
        clown_art::frames=nullptr;
        clown_bg::frames=nullptr;
    }
    void load(){
        if(const auto* data=table.open("assets/clown.tab",clown_tab::bytes))clown_tab::use(data);
        else{++cache_errors;return;}
        open_stage_bank("assets/clown.lz4");
        static_assert(clown_art::pages<=int(sizeof(art.isle2)/sizeof(*art.isle2)));
        static_assert(clown_bg::pages<=int(sizeof(art.isle2_bg)/sizeof(*art.isle2_bg)));
        group(art.isle2,"clown",0,clown_art::pages);
        group(art.isle2_bg,"clown_bg",0,clown_bg::pages);
        for(auto& page:art.isle2)exact(page);
        for(auto& page:art.isle2_bg)exact(page);
    }
    // 512 texeles son 1365.33 unidades y la cabecera solo guarda enteros.
    static void exact(Sprite& page){
        if(!page.tex)return;
        if(page.tex->w==1365)page.tex->u_scale=.375f;
        if(page.tex->h==1365)page.tex->v_scale=.375f;
    }
    static void warm(SDL_Texture* t){Sprite s{};s.tex=t;warm_page(s);}

    // Que hojas tener comprimidas en RAM: la feria (incluye retratos de derrota), la fase actual y la siguiente.
    void store(const ClownView& v,bool lost,bool wait){
        const int act=v.dead?7:(v.stage>=beppi::SWING?6:v.stage*2+(v.transition>0));
        const int now=act*2+(lost?1:0);
        if(now==moment)return;
        moment=now;
        using namespace clown_sets;
        Sheets s;
        s.scenery();
        if(v.dead){
            s+=swing;s+=horse;s+=balloon;s+=train;
        }else switch(act){
        case 0:s+=intro;s+=car;s+=rising;s+=balloon;s+=train;s+=mount;s+=horse;s+=umbrella;s+=swing;break;
        case 1:s+=car;s+=rising;s+=balloon;s+=train;s+=mount;s+=horse;s+=umbrella;s+=swing;break;
        case 2:s+=balloon;s+=train;s+=rising;s+=mount;s+=horse;s+=umbrella;s+=swing;break;
        case 3:s+=balloon;s+=train;s+=mount;s+=horse;s+=umbrella;s+=swing;break;
        case 4:s+=mount;s+=horse;s+=train;s+=umbrella;s+=swing;break;
        case 5:s+=horse;s+=train;s+=umbrella;s+=swing;break;
        default:s+=swing;s+=umbrella;s+=train;s+=horse;break;
        }
        gu_want_sheets(s.list,s.count,v.dead);
        if(wait)gu_fetch_sheets(true);
    }

    // Lo que se ve al abrir el telon, tambien al reintentar.
    void opening(const GameState* state){
        if(!clown_art::frames)return;
        key=moment=-1;
        next=0;soon.count=0;
        ClownView v{};
        if(state)clown_view(state,&v);
        store(v,false,true);
        Sheets first;
        first.scenery();
        first+=clown_sets::intro;
        static const uint8_t start_car[]={clown_art::Drive,clown_art::Reverse};
        first+=start_car;
        for(int i=0;i<first.count;++i)warm(first.list[i]);
        for(auto page:art.cuphead)warm_page(page);
        for(auto page:art.ui)warm_page(page);
        warm_page(art.explo[0]);
        warm_page(art.hud);
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState& s,bool spare){
        if(!clown_art::frames)return;
        ClownView v{};
        if(!clown_view(&s,&v))return;
        store(v,s.hp<=0,false);
        gu_fetch_sheets(false);
        if(s.hp<=0)return;
        extern void live_touch(Sprite);
        if(++frame%8==0)for(int i=soon.count;i--;){
            Sprite page{};
            page.tex=soon.list[i];
            live_touch(page);
        }
        if(!spare || v.dead)return;
        const int now=v.stage>=beppi::SWING?6:v.stage*2+(v.transition>0);
        if(now!=key){
            key=now;next=0;soon.count=0;
            using namespace clown_sets;
            switch(now){
            case 0:soon+=car;soon+=rising;break;
            case 1:soon+=rising;soon+=balloon;soon+=train;break;
            case 2:soon+=balloon;soon+=train;soon+=mount;break;
            case 3:soon+=mount;soon+=horse;soon+=train;break;
            case 4:soon+=mount;soon+=horse;soon+=train;soon+=umbrella;break;
            case 5:soon+=umbrella;soon+=swing;soon+=train;break;
            default:soon+=swing;soon+=train;break;
            }
        }
        for(;next<soon.count;++next){
            Sprite page{};
            page.tex=soon.list[next];
            if(gu_sheet_ready(page.tex) && queue_page(page,true)){++next;return;}
        }
    }
    int key=-1,moment=-1,next=0;
    unsigned frame=0;
    StageTable table;
    Sheets soon;
};
static ClownStage clown_stage;
