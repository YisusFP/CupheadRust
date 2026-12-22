#pragma once
#include "render_isle2.h"
#include "clown_atlas.h"
#include "clown_timing.h"

namespace beppi
{
using namespace clown_art;
using isle2::Art;

// Rotate around the muzzle. Clown_Dog_Balloon_Pink uses a different
// collider offset from Clown_Dog_Balloon_Regular, including during Death.
struct DogPose { float x,y,dir,angle; };

inline DogPose dogPose(const ClownPiece &p)
{
    float d=p.vx<0 ? -1.f : 1.f;
    float angle=std::atan2(p.vy,std::abs(p.vx));
    float cs=std::cos(angle),sn=std::sin(angle);
    float dx=p.pink ? 57.7f : 54.2f, dy=p.pink ? 16.62f : 12.4f;
    return {p.x-d*(dx*cs+dy*sn),p.y-dx*sn+dy*cs,d,-d*angle*57.29578f};
}

inline void dog(const Art &a,const ClownPiece &p)
{
    auto pose=dogPose(p);
    float age=std::max(0.f,p.t);
    const bool intro=age<13.f/24;
    int id=intro ? (p.pink ? PinkIntro : DogIntro) : (p.pink ? PinkDog : Dog);
    a.at(id,pose.x,pose.y,pose.dir,intro ? age : age-13.f/24,p.flash,pose.angle);
}

// The FFI removes pieces on impact. Keep the last view to play their short
// exit clips and to time the off-track part of the coaster between passes.
struct Playback
{
    struct Fx { int id; float x,y,start,duration,dir,angle; };
    Fx fx[32]={};
    int next=0;
    float time=-1, left=-100, lit=-100, spit=-100;
    bool train=false, lights=false;
    ClownView last={};

    void effect(int id,float x,float y,float t,float dir=1,float angle=0)
    {
        // Each exit clip ends with a null sprite key on the final sample.
        float duration=(clips[id].count-1)/clips[id].fps;
        fx[next]={id,x,y,t,duration,dir,angle};
        next=(next+1)%32;
    }

    void update(const ClownView &v,int n,float t)
    {
        if (time>t || v.stage<last.stage || t-time>.25f) *this=Playback{};
        if (t==time) return;
        float dt=t-time;
        bool hasTrain=false;
        for (int i=0;i<n;++i)
        {
            const auto &p=v.pieces[i];
            hasTrain |= p.kind==CLOWN_PIECE_TRAIN_ENGINE;
            if (nearMuzzle(v,p) && t-spit>.95f) spit=t;
        }
        if (train && !hasTrain) left=t;
        if (v.train_lights && !lights) lit=t;
        train=hasTrain;
        lights=v.train_lights!=0;
        if (time>=0)
        {
            for (int j=0;j<last.n_pieces;++j)
            {
                const auto &p=last.pieces[j];
                int k=p.kind;
                if (k!=CLOWN_PIECE_DOG && k!=CLOWN_PIECE_BULB && k!=CLOWN_PIECE_PENGUIN &&
                    k!=CLOWN_PIECE_GOLD_SHOE && k!=CLOWN_PIECE_DUCK) continue;
                bool found=false;
                for (int i=0;i<n;++i)
                {
                    const auto &q=v.pieces[i];
                    if (q.kind!=k || std::abs(q.x-p.x)>15+dt*1800 || std::abs(q.y-p.y)>16+dt*1200) continue;
                    if (k==CLOWN_PIECE_GOLD_SHOE && std::abs(q.x-p.x)>1 && p.y<0) continue;
                    if (k==CLOWN_PIECE_DUCK && p.t<=0 && q.t>0)
                        effect(FlashDuck,q.x+1.9f,q.y+150.26f,t);
                    found=true;
                    break;
                }
                if (found || std::abs(p.x)>720) continue;
                if (k==CLOWN_PIECE_DOG)
                {
                    auto pose=dogPose(p);
                    effect(p.pink ? PinkPop : DogPop,pose.x,pose.y,t,pose.dir,pose.angle);
                }
                if (k==CLOWN_PIECE_PENGUIN) effect(PenguinPop,p.x-42.18f,p.y+82.2f,t);
                if (k==CLOWN_PIECE_GOLD_SHOE && p.y<-100) effect(GoldBurst,p.x,-207,t);
                // drop_bomb_cr spawns the explosion at the bulb pivot. Its
                // optional smoke branch tests Random.Range(0,3)==3 (unreachable).
                if (k==CLOWN_PIECE_BULB && p.vy<0 && p.y+dt*p.vy<-190)
                    effect(BulbBurst,p.x+3.08f,p.y+dt*p.vy+7.3f,t);
            }
        }
        last=v;
        last.n_pieces=n;
        time=t;
    }

    void effects(const Art &a) const
    {
        for (auto &f:fx)
        {
            float age=time-f.start;
            if (age<0 || age>=f.duration) continue;
            a.at(f.id,f.x,f.y,f.dir,age,false,f.angle);
        }
    }
};

// Bulbs, dogs and penguins share VFX_BOSS_EXPLO with the actual boss.
// Keep the balloon head burst at the start of its exit and all KO bursts.
inline void ground(SDL_Renderer *r,const GameState &s,const Assets &assets,const ClownView &v)
{
    auto replace=[&](const Vfx &fx)
    {
        if (!fx.active || fx.kind!=VFX_BOSS_EXPLO || v.dead) return false;
        if (v.stage==1 && v.transition>0)
            return std::abs(fx.anim_time-(3.55f-v.transition))>.04f;
        return v.stage!=2;
    };
    for (const auto &candidate:s.vfx)
    {
        if (!replace(candidate)) continue;
        GameState visual=s;
        for (auto &fx:visual.vfx)
            if (replace(fx)) fx.active=false;
        isle2::ground(r,visual,assets);
        return;
    }
    isle2::ground(r,s,assets);
}

// ClownLevelCoaster.BackCoasterSetup. The background journey is decorative.
// Its random delay isn't exported. Use the midpoint until front pieces appear.
inline void distantTrain(const Art &a,const ClownView &v,const Playback &play)
{
    if (play.train || v.dead || !v.difficulty) return;
    const bool expert=v.difficulty==2;
    const int phase=v.stage;
    float distance=distantDistance(v,play.time-play.left);
    if (distance<0) return;
    float cs=.95335f,sn=.30187f;
    auto part=[&](int id,float x,float y)
    {
        float dx=distance-.44f*x;
        float px=-313+cs*dx-sn*.44f*y, py=-205+sn*dx+cs*.44f*y;
        if (px<-750 || px>750) return;
        auto tex=a.pages[a.frame(id,play.time,true).page].tex;
        if (!tex) return;
        SDL_SetTextureColorMod(tex,182,182,182);
        a.at(id,px,py,-.44f,-1,false,-17.57f);
        SDL_SetTextureColorMod(tex,255,255,255);
    };
    for (int i=0;i<=10;++i)
    {
        float x=i ? 590.4f+264.3f*(i-1) : 329.8f,y=-37.8f-.6f*std::max(i-1,0);
        part(!i ? FrontWheel : i==10 ? RearWheel : Wheels,x,y+16);
        bool full=i && i<10 && (phase==3 ? i%2==1 : expert ? i%3==2 : i==3 || i==7);
        if (full)
        {
            part(Dummy,x-42,y+52);
            part(DummyRear,x+77,y+52);
        }
        part(!i ? FrontCar : i==10 ? RearCar : i%2 ? Cart : Blue,x,y);
    }
    part(Engine,0,0);
    part(Nose,0,0);
}

// Both horse exit routines interpolate from the current position each tick.
// Reconstruct them at 60 Hz so the result also holds when rendering skips ticks.
inline float horseExit(float y,float target,float elapsed,int duration,bool sine)
{
    if (elapsed<=0) return y;
    if (elapsed>=duration/60.f) return target;
    int ticks=int(elapsed*60);
    for (int i=1;i<=ticks;++i)
    {
        float u=float(i)/duration;
        if (sine) u=.5f-.5f*std::cos(3.14159265f*u);
        y+=(target-y)*u;
    }
    return y;
}

inline void swings(const Art &a,const ClownView &v,int n,bool front)
{
    // ClownLevelSwings.rotation_cr accelerates each rod by .001 degree
    // per tick. Mirror the visible platforms for the non-colliding row.
    for (int i=0;i<n;++i)
    {
        const auto &p=v.pieces[i];
        if (p.kind!=CLOWN_PIECE_SEAT) continue;
        float x=p.x-2.8f,y=p.y-19.535f;
        float ticks=std::max(0.f,std::min((v.phase_t-5.5f)*60,(x+840)/(v.difficulty==2 ? 6 : 5)));
        float angle=std::max(10.f,40-.0005f*ticks*(ticks-1));
        if (front)
        {
            a.at(Rod,x+8,y-15,1,-1,false,angle);
            a.at(Seat,x,y);
        }
        else
        {
            a.at(RearRod,5.77f-x,y+7.1f,1,-1,false,-angle);
            a.at(RearSeat,-x,y);
        }
    }
}

inline void penguin(const Art &a,const ClownPiece &p,const ClownView &v,int n)
{
    float x=p.x-42.18f,y=p.y+82.2f;
    float settled=landedFor(v,p);
    if (p.t<.65f)
        a.at(RollStart,x,2,1,p.t*.79f/.65f,p.flash);
    else if (settled<.025f)
        a.at(p.t<.97f ? RollGround : Roll,x,y,1,p.t-.65f,p.flash);
    else if (settled<.54f)
        a.at(RollEnd,x,y,1,settled,p.flash);
    else
    {
        // The baseball waits .3s before launch. Recover the issuing
        // penguin from the point of release, even during simultaneous throws.
        for (int i=0;i<n;++i)
        {
            const auto &b=v.pieces[i];
            if (b.kind!=CLOWN_PIECE_BASEBALL || b.t>.24f) continue;
            float dt=std::max(0.f,b.t);
            if (std::abs(b.x-dt*b.vx-p.x)>24 || std::abs(b.y-dt*b.vy-p.y-147)>24) continue;
            float tm=1.05f+b.t;
            a.at(Clap,x,y,1,tm,p.flash);
            if (tm>=.75f && tm<1.1666f) a.at(Spark,x,y+51,1,tm);
            return;
        }
        a.at(Penguin,x,y,1,settled,p.flash);
    }
}
}
