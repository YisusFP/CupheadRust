#pragma once
#include "render_clown_parts.h"
#include "clown_bg_atlas.h"

namespace beppi
{
namespace bg = clown_bg;

// Cubic Unity AnimationCurve keys. Slopes are in world units per second.
template<size_t N>
inline SDL_FPoint position(const bg::PosKey (&keys)[N],float t)
{
    t=std::fmod(t,keys[N-1].t);
    size_t i=1;
    while (i+1<N && keys[i].t<t) ++i;
    const auto &p=keys[i-1], &q=keys[i];
    float dt=q.t-p.t,u=(t-p.t)/dt,f=u*u*(3-2*u);
    float out=dt*u*(1-u)*(1-u),in=dt*u*u*(u-1);
    return {p.x+(q.x-p.x)*f+p.ox*out+q.ix*in,
            p.y+(q.y-p.y)*f+p.oy*out+q.iy*in};
}

inline void mist(const Art &b,int id,float x,float y,float speed)
{
    // ScrollingSprite moves left. Clip the overlap to avoid a bright seam.
    auto f=b.frame(id,0,false);
    f.x+=22;
    f.w-=44;
    float left=x+f.ox+22-std::fmod(speed*b.clock,float(f.w));
    for (int i=0;i<2;++i)
        b.draw(f,left+i*f.w,y-f.oy,f.w,f.h,false,0,false,0,0);
}

inline void fair(const Art &a,const Art &b,const ClownView &v,const Playback &play)
{
    float t=b.clock, slow=std::floor(t*12)/12, fast=std::floor(t*24)/24;
    float angle=std::fmod(slow,10.f)*36,rad=angle*.017453293f;
    float cs=std::cos(rad),sn=std::sin(rad);
    float glow=.55f+.45f*std::sin(t*4);
    b.at(bg::Fair,0,0);
    b.at(bg::Wheel,316,160,1,-1,false,angle);
    b.glow(bg::LightRim,316,160,glow,angle);
    b.glow(bg::Lights,0,0,.55f+.45f*std::cos(t*2));
    auto drift=[&](int id,SDL_FPoint p) { b.at(id,p.x-54,p.y-6); };
    drift(bg::Moon,position(bg::moon,fast));
    drift(bg::CloudB,position(bg::cloud_2,fast));
    b.at(bg::BaseBack,321,140);
    drift(bg::CloudC,position(bg::cloud_3,fast));
    drift(bg::CloudA,position(bg::cloud_1,fast));
    float head=std::fmod(slow,5.5f);
    b.at(bg::Gazebo,-2,-39+position(bg::head,head<2.0833f ? head : 0).y);
    b.at(bg::Roof,-2,-39);
    b.glow(bg::LightBack,321,140,glow);

    // Carts counter-rotate to hang upright as their parent turns.
    auto cart=[&](int id,SDL_FPoint p)
    {
        p.x-=12;
        p.y+=27;
        b.at(id,316+p.x*cs-p.y*sn,160+p.x*sn+p.y*cs);
    };
    cart(bg::Blue,position(bg::Blue_1,slow));
    cart(bg::Red,position(bg::Red_2,slow));
    cart(bg::Yellow,position(bg::Yellow_3,slow));
    cart(bg::Blue,position(bg::Blue_4,slow));
    cart(bg::Red,position(bg::Red_5,slow));
    cart(bg::Yellow,position(bg::Yellow_6,slow));
    cart(bg::Blue,position(bg::Blue_7,slow));
    cart(bg::Yellow,position(bg::Yellow_8,slow));
    b.at(bg::Rim,316,160,1,-1,false,angle);
    b.glow(bg::WheelLight,316,161,glow,angle);
    b.at(bg::BaseFront,321,140);
    b.glow(bg::LightFront,321,140,glow);

    // ClownLevelAnimationManager.balloon_loop_cr alternates two circles.
    bool invert=int(t/6.2831853f)%2!=0;
    float bx=73+(invert ? -40.f : 0.f)+std::cos(t)*(invert ? 20.f : -20.f);
    float by=258+20*std::sin(t);
    b.at(bg::Balloon,bx,by);
    b.glow(bg::BalloonLight,bx,by,.5f+.5f*std::cos(3*t));
    b.at(bg::Rails,0,0);
    b.glow(bg::Bulbs,-620,-116,.5f+.5f*std::sin(t*3));
    distantTrain(a,v,play);
    b.at(bg::RailTop,100,-10);
    mist(b,bg::MistA,-27,148,10);
    mist(b,bg::MistB,-27,222,8);
    b.at(bg::Close,648,-18);
}

// scene_level_clown: the track hides the tank and swing supports.
// The thin rail in front of the wheels belongs to a separate layer.
inline void deck(const Art &b,const ClownView &v,const Playback &play)
{
    float t=b.clock;
    b.at(bg::Off,296,-132);
    b.at(bg::Deck,-14,-36);
    if (v.train_lights)
    {
        float u=std::fmod((t-play.lit)/.083f,4.f);
        float red=std::min(1.f,std::max(0.f,std::abs(u-1.5f)-.5f));
        b.glow(bg::Stop,296,-132,red);
        b.glow(bg::Go,296,-132,1-red);
    }
}

inline void foreground(const Art &b)
{
    b.at(bg::Shade,-48,4,1.1124917f,-1,false,0,1);
    mist(b,bg::MistB,-25,-20,15);
    mist(b,bg::MistA,-25,-55,10);
    b.at(bg::Signs,0,0);
    b.glow(bg::SignLights,0,0,.5f+.5f*std::sin(b.clock*4));
}
}
