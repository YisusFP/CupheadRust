#include "render_isle2.h"
#include "grim_atlas.h"
#include "grim_bg_atlas.h"

void draw_grim_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    using namespace grim_art;
    namespace bg = grim_bg;
    isle2::begin(r, s);
    GrimView v = {};
    if (!grim_view(&s, &v)) return;
    const float t = s.fight_time;
    isle2::Art a{r, assets.isle2, clips, frames, t};
    isle2::Art b{r, assets.isle2_bg, bg::clips, bg::frames, t};
    const float x=v.x,y=v.y;
    bool storm=v.stage==2, flash=v.hit_flash>0;
    b.at(storm ? bg::Night : bg::Day,0,0);
    b.at(storm ? bg::Dark : bg::Spire,0,-45);
    if (storm) b.at(bg::Rain,0,0);
    if (!v.stage && v.transition>=2.5f && v.transition<3.8f)
        a.at(Fly,1040-1800*(v.transition-2.5f),21);
    int n=std::min<int>(v.n_pieces,GRIM_MAX_PIECES);
    bool rings=false,meteor=false,torch=false;
    for (int i=0;i<n;++i)
    {
        auto &p=v.pieces[i];
        rings |= p.kind==4;
        meteor |= p.kind==3 && p.t<0.38f;
        torch |= p.kind==10 && !p.warning;
        if (p.kind==2)
            a.center(p.half_w<90 ? CloudB : p.half_w>103 ? CloudC : Cloud,p.x,p.y-13,2*p.half_w+12);
    }
    if (v.dead) a.at(Dead,x,y);
    else if (v.stage==0)
    {
        if (s.world_time<3.24f) a.at(Intro,x,y,1,std::max(0.f,s.world_time-1.16f));
        else a.at(meteor ? Attack : rings ? Eyes : Idle,x,y,1,-1,flash);
    }
    else if (v.stage==1)
    {
        // transition is elapsed across both halves of a phase change.
        const float tr=v.transition;
        if (tr>4 && tr<5.85f) a.at(LeftIntro,x,y);
        else if (tr>=5.85f)
        {
            float tm=tr-5.85f;
            a.at(LeftOpen,x,y,1,tm);
            if (tm>=.31f) a.at(Extend,x+552,y-196,1,tm-.31f);
            if (tm>=.45f) a.at(LeftLip,x,y,1,tm);
        }
        else if (tr>=1.05f) a.at(Transform,x,y,1,tr-1.05f);
        else
        {
            a.at(Left,x,y,1,-1,flash);
            float tm=tr>0 ? .916f-tr : .33f+v.phase_t;
            if (tm>=0) a.at(tm<.916f ? Extend : Tongue,x+552,y-196,1,tm);
            a.at(Lip,x,y,1,-1,flash);
        }
    }
    else
    {
        a.at(Body,x,y);
        a.at(HeadC,x,y,1,-1,flash);
        a.at(torch ? Blow : v.head_windup==2 ? Warn : HeadB,x,y,1,-1,flash);
        a.at(HeadA,x,y,1,-1,flash);
    }

    for (int i=0;i<n;++i)
    {
        const auto &p=v.pieces[i];
        float px=p.x,py=p.y;
        switch (p.kind)
        {
        case 3: a.at(Meteor,px,py); break;
        case 4: a.center(p.pink ? Pink : Ring,px,py); break;
        case 5: a.center(Tail,px,py); break;
        case 6:
            a.center(Walk+std::min<int>(p.state,3),px,py+(p.state==3 ? 0 : 25),0,0,p.vx<0);
            break;
        case 7:
            if (p.warning) a.center(Fire,px,py,0,125);
            else a.at(Fire,x-18,y+264,1,std::max(0.f,p.t));
            break;
        case 8: a.center(Ball,px,py,std::max(39.f,2*p.half_w+30)); break;
        case 9: a.center(Spit,px,py,0,0,p.vx<0); break;
        case 10:
            if (!p.warning) a.center(Torch,px,py,2*p.half_w+70);
            break;
        }
    }
    isle2::ground(r,s,assets);
}
