#pragma once
#include "audio_internal.h"
#include "isle3_boss_sfx.h"
#include <bitset>
#include <cmath>

// Solo los seis bancos restantes de Isla 3. Las vistas se muestrean a 60 Hz.
namespace isle3_audio
{
using Mask = std::bitset<80>;
struct Events
{
    Mask play, loops, stop;
    void cue(int id, bool on = true) { if (on) play.set(id); }
    void loop(int id, bool on) { if (on) loops.set(id); }
    bool changed() const { return play.any() || loops.any() || stop.any(); }
};

inline bool crosses(float before, float now, float at) { return before < at && now >= at; }
inline bool beat(float before, float now, int frame, int period)
{
    return now >= frame / 60.f &&
           (before < frame / 60.f || std::floor((now * 60 - frame) / period) > std::floor((before * 60 - frame) / period));
}

template<class View, class Test>
int count(const View &v, int kind, Test test)
{
    int n = 0;
    for (int i = 0; i < v.n_pieces && i < int(sizeof(v.pieces) / sizeof(v.pieces[0])); ++i)
        if (v.pieces[i].kind == kind && test(v.pieces[i])) ++n;
    return n;
}

template<class View> struct Sample
{
    const View &a, &b;
    int number(int kind) const { return count(b, kind, [](const auto &){ return true; }); }
    template<class Test> int delta(int kind, Test test) const { return count(b, kind, test) - count(a, kind, test); }
    int delta(int kind) const { return delta(kind, [](const auto &){ return true; }); }
    bool added(int kind) const { return delta(kind) > 0; }
    bool lost(int kind) const { return delta(kind) < 0; }
};

struct Memory
{
    int level = -1;
    float time = -1;
    Mask loops;
    bool dead = false;
    float armsAt = 0;
    bool heartCracked = false;
    bool angelVoicePending = false;
    int cursor[LEVEL_TRAIN - LEVEL_PIRATE + 1][80] = {};
    const Group *groups = nullptr;
    const Take *takes = nullptr;
    int size = 0;
    template<size_t N> void select(const Group (&g)[N], const Take *t)
    {
        static_assert(N <= 80, "Isle III cue mask overflow");
        groups = g; takes = t; size = int(N);
    }

    void captain(Events &e, const PirateView &a, const PirateView &b)
    {
        using namespace pirate;
        select(pirate::groups, pirate::takes);
        auto frame = [&](int c, unsigned tick) {
            return b.pirate_clip == unsigned(c) && b.pirate_clip_t >= tick &&
                   (time < 0 || a.pirate_clip != b.pirate_clip || a.pirate_clip_t < tick);
        };
        // gunner::P_*, silbido de entrada y dos vueltas.
        e.cue(Laugh, frame(1,0));
        e.cue(GunStart, frame(2,40));
        e.cue(GunShoot, frame(4,15));
        e.cue(GunEnd, frame(5,0));
        e.cue(PirateFoot, frame(6,53));
        e.cue(Whistle, frame(6,68) || frame(6,105));
        e.cue(BarrelDropAttack, b.barrel_stage == 1 && a.barrel_stage != 1);
        e.cue(ShipCannonChew, crosses(a.cannon_t,b.cannon_t,18));
        e.cue(ShipCannonFire, crosses(a.cannon_t,b.cannon_t,88));
        e.cue(PeriscopeWarning, b.scope_t && !a.scope_t);
        e.cue(SharkWarning, b.shark_stage == 1 && a.shark_stage != 1);
        e.cue(SharkAttack, b.shark_stage == 2 && a.shark_stage != 2);
        e.loop(SharkExitNormalLoop, b.shark_stage == 3);
        e.cue(SquidEnter, b.squid_stage == 1 && a.squid_stage != 1);
        e.loop(SquidAttackLoop, b.squid_stage == 2);
        e.cue(SquidExit, b.squid_stage == 3 && a.squid_stage != 3);
        e.cue(SquidDeath, b.squid_stage == 4 && a.squid_stage != 4);
        e.cue(SquidBlackoutScreen, b.ink > 0 && a.ink <= 0);
        for (size_t i=0; i<PIRATE_N_BLOBS; ++i)
            e.cue(SquidAttackPop, b.blobs[i].kind && !a.blobs[i].kind);
        for (size_t i=0; i<PIRATE_N_DOGS; ++i)
        {
            const auto &d=b.dogs[i], &old=a.dogs[i];
            if (old.stage == d.stage) continue;
            e.cue(DogfishJump, d.stage == 1);
            e.cue(DogfishSlide, d.stage == 2);
            e.cue(DogfishDeathPoof, d.stage == 3);
            e.cue(DogfishDeathFlap, d.stage == 3);
        }
        e.cue(FallDeath, a.pirate_present && !b.pirate_present && b.boat_stage);
        e.cue(BoatTransform, !a.boat_stage && b.boat_stage);
        for (size_t i=0; i<PIRATE_N_SHOTS; ++i)
            e.cue(ShipUvulaShoot, b.shots[i].kind && !a.shots[i].kind);
        e.cue(ShipBeamFire, b.boat_stage == 7 && a.boat_stage != 7);
    }

    void werner(Events &e, const MouseView &a, const MouseView &b)
    {
        using namespace mouse;
        select(mouse::groups, mouse::takes);
        Sample<MouseView> p{a,b};
        const bool action = a.can_action != b.can_action;
        const bool stage = a.stage != b.stage;
        e.cue(CanIntro,time < 0);
        e.cue(CanCatapultGlug,action && b.can_action == 1);
        e.cue(CanCatapultShoot,p.added(13));
        e.cue(CanCannonEnd,action && b.can_action == 2);
        e.cue(CanCannonShoot,p.added(10));
        e.cue(CannonBombExplode,p.added(11));
        e.cue(CanSpringboardShoot,p.added(9));
        e.cue(CanSpringboardLand,p.delta(9,[](const MousePiece &x){return x.pink != 0;})>0);
        e.cue(ChargeVoice,b.can_action == 5 && crosses(a.can_t,b.can_t,100/60.f));
        e.cue(CanDashStart,b.can_action == 5 && crosses(a.can_t,b.can_t,147/60.f));
        e.loop(CanDashLoop,b.can_action == 6);
        e.cue(CanDashStop,a.can_action == 6 && action);
        e.cue(CanDashEnd,b.can_action == 7 && action);
        e.cue(CanExplodePre,action && b.can_action == 10);
        e.cue(CanExplode,b.can_action == 10 && crosses(a.can_t,b.can_t,2));
        e.cue(Phase2BackgroundShelfDrop,b.shelf && !a.shelf);
        e.cue(BrokenCanStartUp,stage && b.stage == 2);
        e.cue(SnarkyVoice,stage && b.stage == 2);
        e.cue(BrokenCanScissorGoingUp,b.stage == 2 && b.tijera_up && !a.tijera_up);
        e.cue(BrokenCanScissorGoingDown,b.stage == 2 && !b.tijera_up && a.tijera_up);
        e.cue(Flamethrower,p.added(4));
        e.cue(BuzzsawSmall,p.added(5));
        e.cue(BuzzsawWall,p.number(5)>=6 && p.added(5));
        e.cue(ScreamDeathVoice,stage && b.stage == 3);
        e.cue(CatIntro,stage && b.stage == 4);
        e.cue(CatPawAttack,p.added(7));
        e.cue(CatMeowVoice,p.added(7));
        e.cue(CatClawEnd,p.lost(7));
        e.cue(DebrisSmash,p.lost(16));
        e.cue(GhostMouseWail,p.added(8));
        e.cue(GhostMouseLaugh,p.delta(8,[](const MousePiece &x){return x.variant == 3 && x.pink;})>0);
        e.cue(GhostAttack,p.added(14));
        e.cue(GhostDeathStart,p.delta(8,[](const MousePiece &x){return x.variant == 4;})>0);
        e.cue(GhostDeath,p.lost(8));
        e.cue(CatJailEnd,b.dead && !a.dead && b.stage == 4);
    }

    void kahl(Events &e, const RobotView &a, const RobotView &b, const GameState &s)
    {
        using namespace robot;
        select(robot::groups, robot::takes);
        Sample<RobotView> p{a,b};
        e.cue(Intro,time < 0);
        e.cue(VocalsLaugh,crosses(time,s.world_time,INTRO_CARD_START+.17f) || (b.laser_on && !a.laser_on));
        e.cue(RaygunCharge,b.laser_warn && !a.laser_warn);
        e.cue(RaygunShoot,b.laser_on && !a.laser_on);
        e.cue(HeadAntennaeDestroyed,a.head_alive && !b.head_alive);
        e.cue(UpperChestPortDestroyed,a.chest_alive && !b.chest_alive);
        e.cue(LowerChestPortDestroyed,a.hatch_alive && !b.hatch_alive);
        e.cue(VocalsAngry,a.stage == 0 && (a.head_alive>b.head_alive || a.chest_alive>b.chest_alive || a.hatch_alive>b.hatch_alive));
        e.cue(HeadShoot,p.added(1) || p.added(2));
        e.cue(ShotbotShoot,p.added(6));
        // La trayectoria normal termina por encima del borde superior.
        e.cue(ShotbotDeath,b.stage==0 && p.lost(6) &&
              !count(a,6,[](const RobotPiece &x){return x.y>440.f;}));
        e.cue(BombbotDeath,p.added(5));
        e.cue(OrbSparkStart,p.added(7));
        e.loop(OrbSparkLoop,p.number(8)>0);
        e.cue(OrbDeath,p.lost(7));
        if (a.arms != b.arms) armsAt=s.world_time;
        e.cue(ArmsExtendAppear,b.arms == 1 && a.arms != 1);
        e.cue(ArmsExtendAcross,b.arms == 1 && crosses(time,s.world_time,armsAt+.5f));
        e.cue(ArmsHandShoot,p.added(3));
        e.cue(ArmsExtendBack,a.arms == 1 && b.arms != 1);
        e.cue(MagnetArmsStart,b.arms == 2 && a.arms != 2);
        e.loop(MagnetArmsLoop,b.arms == 2);
        e.cue(MagnetArmsEnd,a.arms == 2 && b.arms != 2);
        e.cue(HeartSpringOut,b.heart_out && !a.heart_out);
        // LevelProperties.Heart cambia al 35%. La barra incluye las fases siguientes.
        const float heartHP = s.difficulty==0 ? 500.f : s.difficulty==1 ? 225.f : 300.f;
        const float partsHP = s.difficulty==0 ? 750.f : s.difficulty==1 ? 450.f : 540.f;
        if (b.heart_out && !heartCracked && s.enemy.max_hp-s.enemy.hp >= partsHP+.65f*heartHP)
        {
            heartCracked = true;
            e.cue(HeartSpringCracked);
        }
        e.cue(HeartSpringDestroyed,a.stage == 0 && b.stage == 1);
        e.cue(Headspin,b.heli_on && !a.heli_on);
        e.cue(HeadTransform,b.stage == 3 && a.stage != 3);
        const bool gem=b.stage == 3 && (b.inventor_step == 3 || b.inventor_step == 4);
        e.cue(DiamondAttackStart,gem && !loops[DiamondAttackLoop]);
        e.loop(DiamondAttackLoop,gem);
        e.cue(DiamondAttackEnd,!gem && loops[DiamondAttackLoop] && !s.level_won);
        e.cue(VocalsDying,s.level_won && !dead);
    }

    void stageplay(Events &e, const SallyView &a, const SallyView &b)
    {
        using namespace sally;
        select(sally::groups,sally::takes);
        Sample<SallyView> p{a,b};
        const bool scene=b.stage!=a.stage;
        const auto entered=[&](int c){return b.clip==c && a.clip!=c;};
        const auto state=[&](int k,int st){return p.delta(k,[&](const SallyPiece &x){return x.state==st;})>0;};
        e.cue(SallyIntroPhase1,time<0);
        e.cue(BgChurchFianceIntro,time<0);
        e.cue(BgStageCurtainRaise,time<0 || (a.curtain>0 && b.curtain<=0));
        e.cue(BgStageCurtainLower,a.curtain<=0 && b.curtain>0);
        e.cue(BgStageResetPhase1,scene && b.stage==1);
        e.cue(BgStageResetPhase2,scene && b.stage==2);
        e.cue(BgStageResetPhase3,scene && b.stage==3);
        e.cue(AudienceApplause,scene && b.stage<3);
        e.cue(BgChurchFianceYay,scene && b.stage==1 && !b.secret);
        e.cue(BgChurchFianceOhno,b.secret && !a.secret);
        e.cue(ChandelierWarning,b.chandelier_t>=0 && (time<0 || a.chandelier_t<0));
        e.cue(ChandelierImpact,crosses(a.chandelier_t,b.chandelier_t,1.f));
        e.cue(PlatformCherubFullTravel,a.cupid_y[0]>b.cupid_y[0] && b.cupid_y[0]<-200 && a.cupid_y[0]>=-200);
        e.cue(Ph1BgCarEnter,b.curtain>0 && a.curtain<=0 && !b.secret);
        e.loop(Ph1BgCarLoop,b.curtain>0 && !b.secret);
        e.cue(Ph1BgCarExit,a.curtain>0 && b.curtain<=0 && !b.secret);
        e.cue(SallyIntroPhase2,entered(19));
        e.cue(VoxPainGrowl,entered(19));
        e.cue(VoxAttackQuick,entered(1));
        e.loop(DoubleJumpRollLoop,b.clip==4);
        e.cue(SallyLand,entered(6)||entered(7));
        e.cue(DivekickLoop,entered(8));
        e.cue(SallyKiss,entered(9));
        e.cue(VoxAttackMmmYoh,entered(9));
        e.cue(SallyUmbrellaIntro,entered(10));
        e.cue(VoxLaughBig,entered(11));
        e.cue(UmbrellaSpin,entered(12));
        e.cue(UmbrellaSpinShoot,p.added(3));
        e.cue(UmbrellaSpinEnd,entered(13));
        e.cue(SallyTeleportOut,entered(14));
        e.cue(SallyTeleportEnd,entered(17));
        e.cue(VoxLaughSmall,entered(17));
        e.cue(FanShoot,p.added(1));
        e.loop(FanShootLoop,count(b,1,[](const SallyPiece &x){return !x.state;})>0);
        e.cue(FanStick,state(1,1));
        e.cue(FanDissappear,p.lost(1));
        e.cue(BabyBoy,state(14,1));
        e.cue(BabyGirl,state(14,2));
        e.cue(BottleSmash,p.lost(4));
        e.cue(Cry,p.delta(14,[](const SallyPiece &x){return x.warning;})>0);
        e.cue(VoxDeathCry,scene && b.stage==2);
        e.cue(VoxManiacal,b.angel_phase==1 && a.angel_phase!=1);
        e.cue(FianceEnter,b.husband_on && !a.husband_on);
        e.cue(AngelIdle,b.angel_phase==2 && a.angel_phase!=2);
        e.cue(Thunder,p.added(6));
        e.loop(SallyLightningMoveLoop,p.number(6)>0);
        e.cue(ThunderImpact,state(6,1));
        e.cue(ThunderEnd,p.lost(6));
        e.cue(MeteorAscendDecend,p.added(8) || p.lost(8));
        e.cue(MeteorOpen,p.added(9));
        e.cue(Wave,p.added(10));
        e.cue(WaveSweet,p.delta(10,[](const SallyPiece &x){return x.t>=1.f/3;})>0);
        e.cue(CherubVocalWheelin,p.added(11));
        e.cue(CherubFirepropMove,p.added(12));
        e.loop(AudienceApplausePh4Loop,b.stage==3);
        e.loop(UmbrellaFall,count(b,13,[](const SallyPiece &x){return x.state==0;})>0);
        e.loop(UmbrellaSpinLoop,count(b,13,[](const SallyPiece &x){return x.state!=0;})>0);
        e.cue(UmbrellaChangeDirection,state(13,1));
        e.cue(AngelDeath,b.dead && !a.dead);
        angelVoicePending = b.dead && !a.dead && b.stage==3;
    }

    void cala(Events &e, const MermaidView &a, const MermaidView &b)
    {
        using namespace mermaid;
        select(mermaid::groups,mermaid::takes);
        Sample<MermaidView> p{a,b};
        const bool act=b.queen_act!=a.queen_act;
        const auto eel=[&](int st){return p.delta(33,[&](const MermaidPiece &x){return x.variant==st;})>0;};
        e.cue(Intro,time<0);
        e.cue(YellStart,b.queen_act==2 && crosses(a.act_t,b.act_t,1.f/3));
        e.cue(YellAttack,p.added(1));
        e.cue(SummonLoopStart,act && b.queen_act==3);
        e.loop(SummonLoop,b.queen_act==3 && b.act_t>=.5f && b.act_t<1.55f);
        e.cue(SummonLoopEnd,loops[SummonLoop] && !e.loops[SummonLoop]);
        e.cue(MerdusaPufferFishBubbleUp,p.added(32) && !count(a,32,[](const MermaidPiece &){return true;}));
        e.cue(MerdusaPufferFishHit,p.delta(32,[](const MermaidPiece &x){return x.flash;})>0);
        e.cue(SeahorseIntro,!a.seahorse_st && b.seahorse_st);
        e.cue(SeahorseSpit,b.spray_on && !a.spray_on);
        e.cue(SeahorseDeath,b.seahorse_st==5 && a.seahorse_st!=5);
        e.cue(TurtleEnter,!a.turtle_st && b.turtle_st);
        e.cue(TurtleShellPop,b.turtle_shooting && !a.turtle_shooting);
        e.cue(TurtleCannon,p.added(5));
        e.cue(TurtlePostCannon,!b.turtle_shooting && a.turtle_shooting);
        e.cue(TurtleFlag,b.turtle_st==5 && a.turtle_st!=5);
        e.cue(TuckdownLaugh,b.queen_act==4 && crosses(a.act_t,b.act_t,.8f));
        e.cue(FishAttack,act && b.queen_act==4);
        e.cue(FishLaunch,p.added(4));
        e.cue(Transform,act && b.queen_act==5);
        e.cue(MerdusaCackle,b.merdusa_act==1 && a.merdusa_act!=1);
        e.cue(EelIntro,eel(1));
        e.cue(EelAttackStart,eel(4));
        e.cue(EelAttackEnd,eel(5));
        e.cue(EelAttackLeave,eel(6));
        e.cue(MerdusaZapLoopStart,b.merdusa_act==3 && a.merdusa_act!=3);
        e.loop(MerdusaZapLoop,b.merdusa_act==4);
        e.cue(MerdusaZapLoopEnd,loops[MerdusaZapLoop] && !e.loops[MerdusaZapLoop]);
        e.cue(MerdusaFallapartTurnstone,a.merdusa_act!=0 && !a.head_act && b.head_act==1);
        e.cue(MerdusaFallapartBreak,a.body_on && !b.body_on);
        e.cue(Phase3Ghostshoot,p.added(8));
        e.cue(Phase3Snakeshoot,p.added(9));
    }

    void express(Events &e, const TrainView &a, const TrainView &b)
    {
        using namespace train;
        select(train::groups,train::takes);
        Sample<TrainView> p{a,b};
        const auto step=[&](int kind,int st){return p.delta(kind,[&](const TrainPiece &x){return x.state==st;})>0;};
        e.cue(BlindspecterIntro,time<0);
        e.cue(HandCarValvesSpin,a.valves_on && !b.valves_on);
        e.cue(BlindspectorAttack,p.added(2));
        e.cue(BlindspectorEyeBounce,p.delta(2,[](const TrainPiece &x){return x.state>0;})>0);
        e.cue(PumpkinDie,step(3,1));
        e.cue(BlindspectorDeath,step(1,5));
        e.cue(TopExplode,b.between && !a.between && (b.stage==0 || b.stage==2));
        e.cue(PassengerCarExplode,a.stage!=b.stage && b.stage==1);
        e.cue(SkeletonUp,step(5,1));
        e.cue(SkeletonHandOut,step(5,3));
        e.cue(SkeletonHandSlap,p.delta(6,[](const TrainPiece &x){return !x.warning;})>0);
        e.cue(SkeletonHandDeath,step(5,4));
        e.cue(LollipopGhoulIntro,p.added(7));
        e.cue(LollipopGhoulAttackStart,step(7,2));
        e.loop(LollipopGhoulAttackLoop,count(b,7,[](const TrainPiece &x){return x.state>=3 && x.state<=5;})>0);
        e.cue(LollipopGhoulAttackEnd,step(7,6));
        e.cue(LollipopGhoulDie,step(7,7));
        e.cue(CannonShoot,p.added(9));
        e.cue(LollipopCannonGhostDeath,step(9,3));
        e.cue(EngineCarRageLoop,b.stage==3 && a.stage!=3);
        e.cue(EngineBossRunStart,b.engine_on && !a.engine_on);
        e.loop(EngineBossRunLoop,b.engine_on);
        e.loop(EngineBossFireIdle,b.engine_on);
        e.cue(EngineBossAttack,p.added(14));
        e.cue(EngineBossDoor,step(11,2));
        e.cue(EngineBossDoorShut,step(11,3));
        e.cue(EngineStep,b.engine_on && (beat(a.clock,b.clock,3,40)||beat(a.clock,b.clock,18,40)));
        e.cue(EngineBossDie,b.dead && !a.dead && b.engine_on);
    }

    bool shrunk = false;
    unsigned psfx = 0;
    template<class V, class Read, class Emit>
    void sample(const GameState &s, Read read, Emit emit)
    {
        static V prev{};
        if (time < 0) prev = {};
        V next{};
        if (read(&s, &next)) emit(prev, next);
        prev = next;
    }

    Events tick(const GameState &s, const SoundBank &bank)
    {
        Events e;
        if (s.level_id != level || s.world_time < time)
        {
            if (bank.isle3_sound_level == level) e.stop = loops;
            level = s.level_id;
            time = -1;
            dead = false;
            loops.reset();
            shrunk = false;
            psfx = 0;
            armsAt = 0;
            heartCracked = false;
            angelVoicePending = false;
        }
        if (level < LEVEL_PIRATE || level > LEVEL_TRAIN || bank.isle3_sound_level != level) return e;
        if (angelVoicePending && s.win_timer >= 1.5f)
        {
            e.cue(sally::P4AngelDeathVox);
            angelVoicePending = false;
        }
        if (dead || (time == s.world_time && !s.level_won))
        {
            e.loops = loops;
            return e;
        }
        bool won=s.level_won;
        switch (level)
        {
        case LEVEL_PIRATE:
            sample<PirateView>(s,pirate_view,[&](auto &a,auto &b){captain(e,a,b); won |= b.ko!=0;});
            break;
        case LEVEL_MOUSE:
            sample<MouseView>(s,mouse_view,[&](auto &a,auto &b){werner(e,a,b); won |= b.dead!=0;});
            break;
        case LEVEL_ROBOT:
            sample<RobotView>(s,robot_view,[&](auto &a,auto &b){kahl(e,a,b,s);});
            break;
        case LEVEL_SALLY:
            sample<SallyView>(s,sally_view,[&](auto &a,auto &b){stageplay(e,a,b); won |= b.dead!=0;});
            break;
        case LEVEL_MERMAID:
            sample<MermaidView>(s,mermaid_view,[&](auto &a,auto &b){
                cala(e,a,b); won |= b.dead!=0; shrunk=b.plane_shrunk!=0; psfx=b.psfx;
            });
            break;
        case LEVEL_TRAIN:
            sample<TrainView>(s,train_view,[&](auto &a,auto &b){express(e,a,b); won |= b.dead!=0;});
            break;
        }
        if (won || s.hp<=0) e.loops.reset();
        e.stop |= loops & ~e.loops;
        loops=e.loops;
        time=s.world_time;
        dead=won;
        return e;
    }

    // El llamador ya tiene el bloqueo SDL. La pausa puede haber vaciado voces.
    void dispatch(AudioEngine &audio, const SoundBank &bank, const Events &e)
    {
        const auto *fx=bank.isle3_boss;
        for (int i=0; i<size; ++i)
        {
            if (!e.stop[i] && !e.play[i] && !e.loops[i]) continue;
            const auto &g=groups[i];
            const auto *variants=takes+g.first;
            int &index=cursor[bank.isle3_sound_level-LEVEL_PIRATE][i];
            if (e.stop[i])
            {
                for (int j=0;j<g.count;++j) audio_stop_clip(&audio,fx+variants[j].index);
                index=(index+1)%g.count;
            }
            const auto &take=variants[index];
            const auto *clip=fx+take.index;
            const float volume=.65f*take.volume;
            if (e.play[i])
            {
                play_clip(audio,*clip,volume);
                index=(index+1)%g.count;
            }
            if (e.loops[i])
            {
                bool active=false;
                for (const auto &voice:audio.voices)
                    active |= voice.active && voice.loop && voice.clip==clip;
                if (!active) audio_play_sfx_loop_unlocked(&audio,clip,volume);
            }
        }
    }
};
}
