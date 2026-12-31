#pragma once
// Dr. Kahl's Robot en PSP: carga de sus hojas (pack_robot.py), cuales hay que tener comprimidas en RAM en cada momento
// (sheet_store.h) y cuales conviene descomprimir antes de que salgan. Solo lo incluye gu_world.cpp. El dibujo es el
// mismo de PC, shared/render_robot*.
#include "../../shared/robot_art.h"
#include "stage_sheets.h"
const RobotView& robot_drawn(); // render_robot.cpp

// Clips que van juntos, de `from` a `to`. Datos y no codigo: el EBOOT comparte memoria con las texturas.
struct RobotClips {uint8_t from,to;};
namespace robot_sets {
#define SET(a,b) {uint8_t(robot_art::a),uint8_t(robot_art::b)}
#define ONE(a) SET(a,a)
static const RobotClips always[]={SET(PuffA,ParrySpark),ONE(HitTop),ONE(HitLow)};
static const RobotClips intro[]={SET(BoilA,ManHide)};
static const RobotClips walk[]={SET(WalkWaist,WalkTorsoTop)};
static const RobotClips head[]={SET(WalkHose,WalkHeadTop),SET(BeamWarnStart,BeamFade)};
static const RobotClips arms_on[]={ONE(FrWalk),ONE(BkWalk)};
static const RobotClips port[]={SET(PortIdle,PortOpen),SET(OrbBack,OrbLaserB)};
static const RobotClips hatch[]={SET(HatchOpen,HatchC),SET(Bot,BotPieceC)};
static const RobotClips broken[]={SET(SmokeA,SmokeB),SET(PortDamTop,PortDam),SET(HatchDamTop,HatchDam)};
static const RobotClips arms_off[]={SET(FrTrans,FrFast),SET(BkTrans,BkFast)};
static const RobotClips twisty[]={SET(TwistEnter,TwistyShot)};
static const RobotClips magnet[]={SET(Magnet,MagnetLines)};
static const RobotClips cannon[]={SET(HeadAngry,HeadShoot),SET(CannonSmoke,CannonSmokeBack),SET(Bolt,Nut)};
static const RobotClips heart[]={SET(HeartIntro,HeartBreak)};
static const RobotClips fall[]={ONE(HeadDeath),SET(DeathDance,HeliSmall)};
static const RobotClips heli[]={ONE(Heli),SET(Bomb,BombBlast)};
static const RobotClips small[]={ONE(HeliSmall)};
static const RobotClips kahl_in[]={SET(InvIntro,InvIntroEnd)};
static const RobotClips doctor[]={ONE(InvIdle),ONE(InvAttack),SET(RedStart,RedGem),SET(BlueStart,BlueGem),SET(ShotRed,ShotPink),SET(Wall,WallZap)};
static const RobotClips glow[]={SET(RedFxIntro,RedFxEnd),SET(BlueFxIntro,BlueFxEnd)};
static const RobotClips defeat[]={SET(InvDeath,InvDeathLoop)};
#undef ONE
#undef SET
}

struct JunkyardStage { // `RobotStage` ya es la fase de la pelea (ffi_core.h)
    struct Sheets:SheetList {
        template<int N> void operator+=(const RobotClips (&sets)[N]){for(const auto& s:sets)clips(actors(),s.from,s.to);}
        void range(int from,int to){for(;from<to;++from)add(art.isle2[from]);}
        void scenery(){for(int i=0;i<robot_bg::pages;++i)add(art.isle2_bg[i]);}
        // El avion: lo comun y las poses del jugador elegido.
        void plane(){
            namespace p=robot_plane;
            range(p::common,p::cuphead);
            if(mugman)range(p::mugman,p::super);else range(p::cuphead,p::mugman);
        }
    };
    static AtlasSheets actors(){return {art.isle2,robot_art::clips,robot_art::first,robot_art::parts};}
    static constexpr unsigned never=~0u;

    // Las tablas de cuadros viven solo durante este nivel.
    void close(){
        if(table>=0)sceKernelFreePartitionMemory(table);
        table=-1;
        robot_art::frames=nullptr;
    }
    bool open_table(){
        const int f=sceIoOpen("assets/robot.tab",PSP_O_RDONLY,0);
        if(f<0){io_report("tabla","assets/robot.tab",f);return false;}
        table=sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER,"gu_table",PSP_SMEM_Low,robot_tab::bytes,nullptr);
        auto* data=table>=0?static_cast<unsigned char*>(sceKernelGetBlockHeadAddr(table)):nullptr;
        const int got=data?sceIoRead(f,data,robot_tab::bytes):0;
        const bool read=data && got==int(robot_tab::bytes);
        sceIoClose(f);
        if(read)robot_tab::use(data);else{io_report("tabla","assets/robot.tab",table<0?table:(got<0?got:-1));close();}
        return read;
    }
    void load(){
        if(!open_table()){++cache_errors;return;}
        open_stage_bank("assets/robot.lz4");
        static_assert(robot_art::pages<=int(sizeof(art.isle2)/sizeof(*art.isle2)));
        static_assert(robot_bg::pages<=int(sizeof(art.isle2_bg)/sizeof(*art.isle2_bg)));
        group(art.isle2,"robot",0,robot_art::pages);
        group(art.isle2_bg,"robot_bg",0,robot_bg::pages);
        // 512 texeles son 1365.33 unidades y la cabecera solo guarda enteros. Lo suave va a la mitad; el humo del
        // super, a 1/4.
        for(int i=0;i<robot_art::pages;++i)
            scale(art.isle2[i],i<robot_art::half_pages?.375f:i<robot_plane::common?.1875f:i<robot_plane::super?.375f:.25f);
        for(int i=0;i<robot_bg::pages;++i)scale(art.isle2_bg[i],i<robot_bg::half_pages?.375f:.1875f);
    }
    static void scale(Sprite& page,float k){if(page.tex)page.tex->u_scale=page.tex->v_scale=k;}

    // Antes de levantar el telon, tambien al reintentar.
    void opening(const GameState* state){
        if(!robot_art::frames)return;
        key=moment=-1;
        static RobotView v;
        v={};
        if(state)robot_view(state,&v);
        store(v,false,false,true);
        Sheets first;
        first.scenery();
        first.plane();
        first+=robot_sets::intro;
        for(int i=0;i<first.count;++i)warm(first.list[i]);
        for(auto page:art.ui)warm_page(page);
        warm_page(art.explo[0]);
        warm_page(art.hud);
    }
    static void warm(SDL_Texture* t){Sprite s{};s.tex=t;warm_page(s);}

    // Que hojas tener comprimidas en RAM: lo de ahora, lo que sigue y, mientras quepa, lo demas.
    // `charged`: el super puede salir en cualquier momento.
    void store(const RobotView& v,bool charged,bool lost,bool wait){
        const bool begun=v.frame>=60;
        const int now=int(v.stage)|(v.head_alive?0:4)|(v.chest_alive?0:8)|(v.hatch_alive?0:16)|v.arms<<5|(v.dead_t?128:0)
            |charged<<8|lost<<9|begun<<10|(v.inventor_step>2?1:0)<<11;
        if(now==moment)return;
        moment=now;
        using namespace robot_sets;
        Sheets s;
        s.scenery(); // trae tambien la cara de la tarjeta de derrota
        s.plane();
        s+=always;
        if(charged)s.range(robot_plane::super,robot_art::pages);
        if(lost)s+=intro;
        switch(v.stage){
        case ROBOT_GIANT:
            if(!begun)s+=intro;
            s+=walk;
            if(v.head_alive){s+=head;}else s+=cannon;
            if(v.chest_alive){s+=arms_on;s+=port;}
            if(v.hatch_alive)s+=hatch;
            s+=broken;
            s+=arms_off;
            if(!v.chest_alive){if(v.arms==1){s+=twisty;s+=magnet;}else{s+=magnet;s+=twisty;}}
            s+=cannon;
            s+=heart;
            if(v.chest_alive){s+=magnet;s+=twisty;}
            [[fallthrough]];
        case ROBOT_FALLING:
            if(v.stage==ROBOT_FALLING && v.arms){if(v.arms==1)s+=twisty;else s+=magnet;} // Lo suelto no cae con el robot.
            s+=fall;
            [[fallthrough]];
        case ROBOT_HELI:
            s+=heli;s+=kahl_in;
            [[fallthrough]];
        default:
            if(v.stage==ROBOT_INVENTOR && v.inventor_step<3){if(v.heli_on==2)s+=small;s+=heli;s+=kahl_in;}
            if(v.dead_t)s+=defeat;
            s+=doctor;s+=glow;s+=defeat;
        }
        s.range(robot_plane::super,robot_art::pages);
        gu_want_sheets(s.list,s.count,v.dead_t);
        if(wait)gu_fetch_sheets(true);
    }

    // Despues de dibujar, si sobra tiempo: una hoja por cuadro; page_fill.h la descomprime por franjas.
    void anticipate(const GameState& state,bool spare){
        if(!robot_art::frames)return;
        const RobotView& v=robot_drawn();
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
        const int now=int(v.frame/10)*2+boom+(v.dead_t/10<<16);
        if(now!=key){
            key=now;next=0;soon.count=0;
            if(boom)soon.range(robot_plane::super,robot_art::pages);
            plan(v,state);
        }
        for(;next<soon.count;++next){
            Sprite page{};
            page.tex=soon.list[next];
            if(gu_sheet_ready(page.tex) && queue_page(page,true)){++next;return;}
        }
    }

    // Lo que se vera en el proximo medio segundo, primero lo mas urgente.
    void ahead(int clip,unsigned ticks,int n=12){soon.frames(actors(),clip,int(ticks*robot_art::clips[clip].fps/60),n);}
    void several(int from,int to,unsigned ticks,int n=12){for(;from<=to;++from)ahead(from,ticks,n);}
    void plan(const RobotView& v,const GameState& s){
        using namespace robot_art;
        if(v.stage==ROBOT_GIANT)giant(v,s);
        else if(v.stage==ROBOT_FALLING){
            if(v.t<162){ahead(HeadDeath,v.t);ahead(DeathDance,0);}
            if(v.t>120){ahead(DeathFall,v.t>162?v.t-162:0,14);ahead(HeliSmall,v.frame,16);}
            if(v.t>162){ahead(Heli,v.frame,16);ahead(Bomb,0);}
        }else if(v.stage==ROBOT_HELI || v.inventor_step<2){
            ahead(v.heli_on==2?HeliSmall:Heli,v.frame,16);
            ahead(Bomb,0);ahead(BombBlast,0);
            if(v.stage==ROBOT_INVENTOR){several(InvIntro,InvIntroEnd,0,16);ahead(InvIdle,0);}
        }else kahl(v);
        if(v.arms==1){ahead(TwistEnter,v.frame);if(v.arms_step>=3){ahead(TwistShootA,0);ahead(TwistyShot,0);}}
        if(v.arms==2){ahead(Magnet,v.arms_t);ahead(MagnetLines,v.arms_t);}
        soon+=robot_sets::always;
        soon.plane();
        if(v.stage==ROBOT_GIANT && !v.dead_t){ // Cualquier pieza se puede romper en el cuadro siguiente.
            soon+=robot_sets::broken;
            if(v.chest_alive){ahead(FrTrans,0);ahead(BkTrans,0);ahead(FrPanic,0);}
            if(!v.hatch_alive){ahead(Bomb,0);ahead(BombBlast,0);}
        }
        if(v.stage!=ROBOT_GIANT || v.dead_t || v.heart_t)soon.add(art.explo[0]);
        // El letrero del K.O.
        if(s.enemy.hp<s.enemy.max_hp*.06f)for(int k:{1,2,3})soon.add(art.ui[k]);
    }
    void giant(const RobotView& v,const GameState& s){
        using namespace robot_art;
        const unsigned now=v.frame;
        if(v.dead_t){ahead(HeadDeath,0);ahead(DeathDance,0);return;}
        if(now<44){
            if(!now && s.intro_timer<1.5f){several(BoilA,BoilB,0);several(ManBrow,ManHide,0,28);}
            several(Ignition,Gum,0);
            ahead(Gum,28,4);
            if(!now)return;
        }
        const unsigned from=now<44?44:now;
        ahead(WalkTorso,from);
        ahead(WalkWaist,0);
        if(v.head_alive){several(WalkHose,WalkHeadTop,from);}
        else if(v.cannon_t!=never){ahead(HeadIdle,0);ahead(HeadShoot,0,7);ahead(CannonSmoke,0,17);ahead(CannonSmokeBack,0,17);ahead(Bolt,0,16);ahead(Nut,0);}
        else{
            if(v.head_dead_t<88)ahead(HeadAngry,v.head_dead_t);
            if(v.head_dead_t<98)ahead(HeadTrans,0);
            ahead(HeadIdle,0);
        }
        if(v.chest_alive){
            ahead(WalkTorsoTop,from);ahead(FrWalk,from);ahead(BkWalk,from);
            ahead(PortIdle,from);
            if(v.orb_in<50){ahead(PortOpen,0);ahead(OrbBack,0,16);ahead(OrbTop,0,16);ahead(OrbPinkBack,0,16);ahead(OrbPinkTop,0,16);}
        }else{
            const unsigned t=v.chest_dead_t;
            ahead(PortDam,from);ahead(PortDamTop,from);
            if(t<128){several(FrTrans,FrPanic,0,4);several(BkTrans,BkPanic,0,4);}
            if(t>70 && t<148){ahead(FrExtend,0);ahead(BkExtend,0);}
            if(t>100){ahead(v.arms?FrFast:FrSlow,0);ahead(v.arms?BkFast:BkSlow,0);}
        }
        if(v.hatch_alive){
            const bool open=v.hatch_open_t!=never && (v.hatch_close_t>=v.hatch_open_t || v.hatch_close_t<48);
            if(open){several(HatchA,HatchC,from);ahead(HatchClose,0);}
            else if(v.hatch_in<40){ahead(HatchOpen,0);several(HatchA,HatchC,from+v.hatch_in);}
            if(open || v.hatch_in<40)ahead(Bot,0);
        }else{ahead(HatchDam,from);ahead(HatchDamTop,from);}
        if(v.laser_warn){
            ahead(v.laser_t<12?BeamWarnStart:BeamWarn,0);
            if(v.laser_t>40){ahead(BeamStart,0);ahead(Beam,0,8);ahead(BeamFade,0,24);}
        }else if(v.laser_on)ahead(Beam,v.laser_t>8?v.laser_t-8:0,10);
        else if(v.head_alive)ahead(BeamWarnStart,0);
        if(v.heart_t!=never){
            if(v.heart_t<60)ahead(HeartIntro,v.heart_t,16);
            ahead(v.heart_broken?HeartBreak:Heart,now);
            if(v.heart_broken){ahead(HeartBreak,now+30);ahead(HeadDeath,0);ahead(DeathDance,0);}
        }
    }
    // Cada paso del Dr. Kahl y el que sigue.
    void kahl(const RobotView& v){
        using namespace robot_art;
        if(v.dead_t){
            ahead(InvDeath,v.dead_t,14);ahead(InvDeathGem,v.dead_t,14);
            if(v.dead_t>30)ahead(InvDeathLoop,0);
            return;
        }
        const bool red=v.gem_color!=0;
        const int start=red?RedStart:BlueStart,fx=red?RedFxIntro:BlueFxIntro;
        ahead(Wall,0);ahead(WallFlame,v.frame,18);ahead(WallZap,v.frame,18);
        switch(v.inventor_step){
        case 2:several(InvIntro,InvIntroEnd,0,16);ahead(InvIdle,0,16);ahead(start,0);break;
        case 3:ahead(start,v.inv_t);ahead(InvAttack,0);ahead(red?RedGem:BlueGem,0);several(fx,fx+1,0);several(ShotRed,ShotPink,0,20);break;
        case 4:
            ahead(InvAttack,2*v.inv_t);ahead(red?RedGem:BlueGem,0);ahead(fx+1,v.inv_t);
            several(ShotRed,ShotPink,0,20);ahead(red?RedEnd:BlueEnd,0,6);
            break;
        default:ahead(red?BlueEnd:RedEnd,v.inv_t);ahead(red?BlueFxEnd:RedFxEnd,0);ahead(InvIdle,v.inv_t,16);ahead(start,0);
        }
        if(v.frame%64<10)ahead(InvDeath,0,3);
    }
    int key=-1,moment=-1,next=0,table=-1;
    unsigned frame=0;
    Sheets soon;
};
static JunkyardStage robot_stage;
