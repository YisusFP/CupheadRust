#include "render_isle2.h"
#include "wally_atlas.h"
#include "wally_bg_atlas.h"
#include "render_isle2_plane.h"
void draw_wally_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    using namespace wally_art;
    namespace bg = wally_bg;
    isle2::begin(r, s);
    WallyView v = {};
    if (!wally_view(&s, &v)) return;
    const float t = s.fight_time;
    isle2::Art a{r, assets.isle2, clips, frames, t};
    isle2::Art b{r, assets.isle2_bg, bg::clips, bg::frames, t};
    g_cam_x=s.shake_x;
    auto layer = [&](int id, float speed)
    {
        const auto &left=b.frame(id,0,false);
        float w=left.w+b.frame(id+1,0,false).w-2.f;
        float x=-std::fmod(t*speed,w);
        for (int k=-1;k<=2;++k)
        {
            float u=std::round(x+k*w);
            if (u+left.ox>700 || u+left.ox+w<-700) continue;
            b.at(id,u,0);
            b.at(id+1,u,0);
        }
    };
    layer(bg::L8A,9);
    layer(bg::L7A,24);
    layer(bg::L6A,46);
    layer(bg::L5A,80);
    layer(bg::L4A,112);
    float x=v.x, y=v.y;
    bool flash=v.hit_flash>0;
    float egg=1;
    bool feathers=false, garbage=false;
    for (int j=0;j<v.n_pieces && j<WALLY_MAX_PIECES;++j)
    {
        const auto &p=v.pieces[j];
        if (p.kind==1) egg=std::min(egg,p.t);
        feathers |= p.kind==3;
        garbage |= p.kind>=10 && p.kind<=13;
    }
    if (v.form==0)
    {
        if (!v.act && t<1.4166f)
        {
            float tm=t>0 ? t : s.world_time;
            a.at(t>0 ? IntroFeet : Pendulum,x,y,1,tm);
            a.at(House,x,y,1,tm);
            a.at(t>0 ? Intro : Clock,x,y,1,tm);
        }
        else if (v.act==5 && (v.act_t<.6f || feathers))
            a.at(v.act_t<.416f ? Flap : Mad,x,y,1,v.act_t,flash);
        else
        {
            // FireEgg is an animation event on frame 5. act_t covers
            // the whole volley, including the waits between eggs.
            bool spit=v.act==2 && egg<.5f;
            int head=spit ? Spit : v.act==3 && v.act_t<2.125f ? Gun :
                     v.act==4 && v.act_t<2.125f ? Steam : v.act==5 ? Pant : Head;
            float tm=spit ? egg+5.f/24 : v.act_t;
            a.at(spit ? Barf : Feet,x,y,1,tm);
            a.at(House,x,y,1,v.act_t,flash);
            a.at(head,x,y,1,tm,flash);
        }
    }
    else if (v.form==1)
    {
        float tm=std::min(v.act_t,2.37f);
        a.at(Crash,x,y-228,1,tm,flash);
        // bird_death enables these tracks on frame 46. Each part
        // has its own position keys relative to the Death transform.
        if (tm>=46.f/24)
        {
            auto debris=[&](int id,float dx,float dy,int frame)
            {
                float u=std::min(1.f,(tm*24-46)/(frame-46));
                u=u+u*u*(1-u);
                a.at(id,x+dx*u,y-133+(dy-95)*u,1,tm);
            };
            debris(Back,912,0,52);
            debris(Bottom,12,-794,54);
            debris(Left,-798,745,57);
            debris(Right,773,-690,56);
            debris(Roof,0,814,55);
            debris(Front,-1414,0,57);
        }
    }
    else if (v.form==2)
    {
        float d=v.son_faces_right ? -1.f : 1.f;
        bool shooting=v.son_shoot_t>0 && v.son_shoot_t<.85f;
        a.at(shooting ? Shoot : Son,v.son_x,v.son_y,d,shooting ? v.son_shoot_t : v.son_t,flash);
    }
    else
    {
        bool attack=v.nurse_t>=0 && v.nurse_t<.92f;
        a.at(attack && !v.nurse_right ? ThrowA : NurseA,x,y,1,v.nurse_t);
        a.at(attack && v.nurse_right ? ThrowB : NurseB,x,y,1,v.nurse_t);
        int bed=Bed;
        if (v.dead) bed=Dead;
        else if (v.act==1) bed=garbage ? Junk : StartJunk;
        else if (v.act==2) bed=v.heart_on ? Vomit : StartVomit;
        a.at(bed,x,y,1,-1,flash);
        if (v.dead)
        {
            a.at(Salt,x-166,y-8);
            a.at(Pepper,x+137,y+5);
        }
        if (v.heart_on)
        {
            float d=(v.heart_faces_right ? -1.f : 1.f)*std::max(.1f,std::abs(v.heart_scale));
            a.at(Heart,v.heart_x,v.heart_y,d,-1,flash);
            a.at(Mouth,v.heart_x,v.heart_y,d);
        }
        if (bed==Vomit || bed==Junk) a.at(bed==Vomit ? VomitTop : JunkTop,x,y,1,-1,flash);
    }

    for (int j=0;j<v.n_pieces && j<WALLY_MAX_PIECES;++j)
    {
        const auto &p=v.pieces[j];
        float px=p.x,py=p.y, angle=std::atan2(p.vy,-p.vx)*57.29578f;
        switch (p.kind)
        {
        case 1: a.center(Egg,px,py); break;
        case 2: a.center(p.vy>50 ? Shell : p.vy<-50 ? ShellC : ShellB,px,py); break;
        case 3: a.center(p.pink ? Rose : Feather,px,py,141,0,false,false,angle); break;
        case 4: a.center(BulletArt,px,py,155,0,false,false,angle); break;
        case 5: a.center(Laser,px,py,115,0,false,false,angle); break;
        case 6: case 7: a.center(p.pink ? PinkPill : Pill,px,py); break;
        case 8: case 9: a.center(p.pink ? PinkHalf : Half,px,py); break;
        case 10: case 11: case 12: case 13:
            a.center(p.pink ? PinkBoot : Apple+(p.kind-10)%3,px,py,0,0,false,false,p.t*240);
            break;
        case 14: a.center(BulletArt,px,py,79,0,false,false,angle); break;
        case 32: a.center(p.pink ? Pink : Bird,px,py,117,0,p.vx>0,p.flash); break;
        case 33: a.center(Orbit,px,py,90); break;
        }
    }
    isle2::plane(a,assets,s,v,t,s.invuln_timer>0,34,Bomb,Boom,Magnet);
    layer(bg::L3A,166);
    layer(bg::L2A,210);
    layer(bg::L1A,260);
}
