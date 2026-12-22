#pragma once
#include "ffi_core.h"
#include <algorithm>
#include <cmath>

namespace bonbon
{
// Both consumers sample the same view, at render and at fixed update rates.
constexpr float change=3.46f, roar=change+9.f/24, point=change+23.f/24;
struct Timing
{
    float time=-1, platform=0, toss=-100, jaw=-100, lid=-100, shut=-100;
    int stage=-1,teeth=0,heads=0;
    float split=-100, reform=-100, land=-100, cakeX=0;
    bool flat=false;
    struct Bean { float x,y,t; bool pink; };
    Bean beans[BARONESS_MAX_PIECES]={};
    int beanCount=0;
    Bean burst={0,0,-100,false};
    bool apart=false, running=false;
    bool left=false, open=false;
    void update(const BaronessView &v,float now)
    {
        if (now<time || stage>v.stage || now-time>.5f) *this=Timing{};
        if (time==now) return;
        int count=0, colliders=0;
        bool pressed=false;
        // A bean disappearing through the left edge is not a hit. Match
        // surviving beans by age even when a replacement spawns this tick.
        for (int j=0;j<beanCount;++j)
        {
            const auto &old=beans[j];
            if (std::abs(old.x)>700 || v.dead) continue;
            bool found=false;
            for (int i=0;i<std::min<int>(v.n_pieces,BARONESS_MAX_PIECES);++i)
            {
                const auto &p=v.pieces[i];
                if (p.kind==9 && std::abs(p.t-old.t-(now-time))<.05f) found=true;
            }
            if (!found) burst={old.x,old.y,now,old.pink};
        }
        beanCount=0;
        running=v.boss_id==1;
        float shot=99;
        for (int i=0;i<std::min<int>(v.n_pieces,BARONESS_MAX_PIECES);++i)
        {
            const auto &p=v.pieces[i];
            if (p.kind==1)
            {
                if (time>=0 && p.x!=platform) left=p.x<platform;
                platform=p.x;
            }
            if (p.kind==5 && p.variant==1) running=true;
            if (p.kind==6)
            {
                ++colliders;
                if (v.boss_id==4 && p.half_w>=120 && p.y<v.boss_y)
                {
                    pressed=true;
                    cakeX=p.x;
                }
            }
            if (p.kind==9) beans[beanCount++]={p.x,p.y,p.t,p.pink!=0};
            if (p.kind==11) shot=std::min(shot,p.t);
            if (p.kind==13) ++count;
        }
        // Slam_Flat and Slam_Up each play a sound once. The three
        // pairs spawned by splash_cr are independent of these edges.
        if (pressed && !flat) land=now;
        flat=pressed;
        bool pieces=v.boss_id==2 && colliders>2;
        if (pieces && !apart) split=now;
        if (!pieces && apart && v.boss_id==2) reform=now;
        apart=pieces;
        if (v.boss_id==1 && shot<.3f)
        {
            if (!open) lid=now-shot;
            open=true;
        }
        else if (open) { shut=now; open=false; }
        if (v.teeth!=teeth) jaw=now;
        if (count>heads) toss=now;
        stage=v.stage;
        teeth=v.teeth;
        heads=count;
        time=now;
    }
};
}
