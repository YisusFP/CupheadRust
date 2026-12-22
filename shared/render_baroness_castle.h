#pragma once
#include "render_isle2.h"
#include "baroness_atlas.h"
#include "baroness_bg_atlas.h"
#include "baroness_timing.h"

namespace bonbon
{
using isle2::Art;
using namespace baroness_art;
namespace bg=baroness_bg;

inline void landscape(const Art &b,float chase)
{
    // scene_level_baroness, BaronessLevelBackgroundChange.speed and b_offset.
    auto tile=[&](int id,float x,float y,float speed,float gap=0)
    {
        auto &f=b.frame(id,0,false);
        float w=f.w+gap;
        x=std::fmod(x+speed*chase,w);
        for (int i=-2;i<=2;++i) b.at(id,x+w*i,y);
    };
    auto cloud=[&](int id,float x,float y,float speed,float gap)
    {
        float period=b.frame(id,0,false).w+gap;
        x=std::fmod(x+speed*b.clock,period);
        for (int i=-2;i<=2;++i) b.at(id,x+period*i,y);
    };
    tile(bg::Sky,-85,123,20);
    cloud(bg::Low,-446,79,30,699);
    cloud(bg::Mid,967,114,30,418);
    tile(bg::Far,-771,59,60);
    cloud(bg::Cloud1,614,297,40,814);
    cloud(bg::Cloud2,-996,311,50,601);
    tile(bg::Near,-473,79,125);
    cloud(bg::Cloud3,-1419,261,60,314);
    for (int i=-1;i<=1;++i)
    {
        float x=std::fmod(170*chase,2279.f)-736+2279*i;
        b.at(bg::HillsA,x,89);
        b.at(bg::HillsB,x,89);
    }
    cloud(bg::Cloud4,-272,265,70,709);
    cloud(bg::Cloud5,175,273,80,420);
    tile(bg::Fence,-661,-142,200);
    b.at(bg::FenceEnd,46+200*chase,-146);
    b.at(bg::Ground,-282+200*chase,-267);
}

inline void floorLayer(const Art &b,float chase)
{
    float w=b.frame(bg::Floor,0,false).w-2.f;
    float dx=200*chase;
    b.at(bg::FloorFix,297+dx,-263);
    b.at(bg::FloorEnd,519+dx,-263);
    b.at(bg::Border,383+dx,-243);
    b.at(bg::Border,829+dx,-335);
    float first=-1617+dx;
    for (float x=first;x>-1310;x-=w)
        if (x<1310) b.at(bg::Floor,x,-269);
}

// PauseScroll events on castle_phase_2_arms stop scenery between keys 7 and 11.
inline float scrollTime(float t)
{
    float frames=t*24;
    return t-(4*std::floor(frames/23)+std::min(4.f,std::max(0.f,std::fmod(frames,23.f)-7)))/24;
}

inline void foreground(const Art &b,float t)
{
    // Scene originals leave once. Repeat the supplied candies in fixed order
    // because the foreground spawner's random choices aren't in BaronessView.
    float d=std::fmod(250*t,2980.f);
    for (int i=-1;i<=1;++i)
    {
        float dx=d+i*2980;
        b.at(bg::Candy2,395+dx,-388);
        b.at(bg::Candy1,-586+dx,-386);
        b.at(bg::Candy3,-1178+dx,-390);
        b.at(bg::Candy4,-1882+dx,-384);
    }
    b.at(bg::Lantern,-580+std::fmod(350*t+300,3300.f)-300,-395);
    b.at(bg::Wing1,564+190*t,307);
    b.at(bg::Wing2,-397+190*t,335);
}

inline void stillCastle(const Art &a,const Art &b,float x,float y)
{
    a.at(Wall,x+2,y-10);
    a.at(Black,x+1,y-1.8f);
    a.at(Castle,x,y);
    a.at(Top,x,y);
    b.at(bg::Blink,x,y);
}

// BaronessLevelCastle.chase_intro_cr uses animator counters. Fit the holds
// to the 5.5 seconds of stage 2, then play each numbered track at source fps.
inline void transformation(const Art &a,const Art &b,float x,float y,float t)
{
    if (t<change)
    {
        float u=t-change;
        stillCastle(a,b,x,y);
        if (t<14.f/24) b.at(bg::Return,186,20,1,t);
        else if (u<-32.f/24) b.at(bg::Idle,186,20,1,t-14.f/24);
        else if (u<-26.f/24) b.at(bg::Grab,186,20,1,u+32.f/24);
        else if (u<-8.f/24) b.at(bg::Pull,186,20,1,std::fmod(u+26.f/24,.25f));
        else
        {
            b.at(bg::Break,186,20,1,u+8.f/24);
            b.at(bg::Cane,186,20,1,u+8.f/24);
        }
        floorLayer(b,0);
        return;
    }
    const int tower[]={bg::Tower4,bg::Tower5,bg::Tower6,bg::Tower7,bg::Tower8,bg::Tower9,bg::Tower10,bg::Tower11};
    const int lady[]={bg::Lady4,bg::Lady5,bg::Lady6,bg::Lady7,bg::Lady8,bg::Lady9,bg::Lady10,bg::Lady11};
    const int wall[]={-1,bg::Wall5,bg::Wall6,bg::Wall7,bg::Wall8,bg::Wall9,bg::Wall10,-1};
    float u=t-change;
    int i=0;
    while (i<7)
    {
        auto &clip=bg::clips[tower[i]];
        float len=clip.count/clip.fps;
        if (u<len) break;
        u-=len;
        ++i;
    }
    if (wall[i]>=0) b.at(wall[i],x+2,y-10,1,u);
    if (i>=6) floorLayer(b,0);
    if (i>=6) b.at(i==6 ? bg::Back10 : bg::Back11,x,y,1,u);
    b.at(lady[i],x,y,1,u);
    b.at(tower[i],x,y,1,u);
    if (i==2) b.at(bg::Cover6,x,y,1,u);
    if (i>=6)
    {
        b.at(i==6 ? bg::Cover10 : bg::Cover11,x,y,1,u);
        b.at(i==6 ? bg::Front10 : bg::Front11,x,y,1,u);
    }
    else floorLayer(b,0);
}

inline void chaseCastle(const Art &a,const Art &b,const BaronessView &v,
                        const Timing &play,float x,float y,float win)
{
    floorLayer(b,scrollTime(v.chase_t));
    b.at(bg::WallFix,x,v.dead ? -45.f : y-30);
    if (v.dead)
    {
        b.at(bg::RuinsWall,x+2,-45,1,win);
        b.at(bg::DeadBack,x,y,1,win);
        b.at(bg::Defeat,x+240.4f,y+88.2f,1,win);
        b.at(bg::Ruins,x,y,1,win);
        b.at(bg::DeadFront,x,y,1,win);
        return;
    }
    float u=v.chase_t,age=play.time-play.toss;
    bool throwing=age<23.f/24;
    float release=19.f/24+age;
    b.at(bg::ChaseWall,x+2,y-10,1,u);
    a.at(Arms,x,y,1,u);
    a.at(ChaseBottom,x,y,1,u);
    if (throwing) b.at(bg::Toss,x,y,1,release,v.hit_flash>0);
    else a.at(Lady,x,y,1,u,v.hit_flash>0);
    a.at(Mouth,x+1,y-1.8f,1,u);
    a.at(Chase,x,y,1,u);
    a.at(ChaseTop,x,y,1,u);
    if (throwing) b.at(bg::TossHat,x,y,1,release,v.hit_flash>0);
    else a.at(Hat,x,y,1,u,v.hit_flash>0);
    float jaw=play.time-play.jaw;
    if (v.teeth==2 || v.teeth==3)
        b.at(bg::TeethOpen,x-3.3f,y-3,1,v.teeth==3 ? .24f : std::min(.24f,jaw));
    else if (jaw<5.f/24 && !v.teeth) b.at(bg::TeethClose,x-3.3f,y-3,1,jaw);
    else a.at(Teeth,x-3.3f,y-3,1,u);
    a.at(Front,x,y,1,u);
}
}
