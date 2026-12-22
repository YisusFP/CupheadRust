#include "render_baroness_castle.h"

void draw_baroness_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    using namespace baroness_art;
    namespace bg = baroness_bg;
    isle2::begin(r, s);
    BaronessView v = {};
    if (!baroness_view(&s, &v)) return;
    const float t=s.world_time+(v.dead ? s.win_timer : 0.f);
    static bonbon::Timing play;
    play.update(v,t);
    isle2::Art a{r, assets.isle2, clips, frames, t};
    isle2::Art b{r, assets.isle2_bg, bg::clips, bg::frames, t};
    float chase=v.stage==3 ? bonbon::scrollTime(v.chase_t) : 0;
    bonbon::landscape(b,chase);
    int n=std::min<int>(v.n_pieces,BARONESS_MAX_PIECES);
    bool flash=v.hit_flash>0;
    float x=186,y=11;
    int miniCount=0;
    for (int j=0;j<n;++j)
    {
        if (v.pieces[j].kind==4) x=v.pieces[j].x-358;
        if (v.pieces[j].kind==6) ++miniCount;
    }
    // The jawbreaker's sprite faces the player independently of its trajectory.
    static float turn=-100, oldTime=-1, huskX=0, runDir=1;
    static bool left=true;
    if (oldTime>t || v.boss_id!=5) { left=true; turn=-100; }
    if (v.boss_id==5 && t-turn>=10.f/24 && left!=(s.x<v.boss_x))
    {
        turn=t;
        left=!left;
    }
    oldTime=t;
    bool drawn=false;
    if (v.stage==3) bonbon::chaseCastle(a,b,v,play,x,y,s.win_timer);
    else if (v.stage==2) bonbon::transformation(a,b,x,y,v.chase_t);
    else if (v.dead)
    {
        b.at(bg::EasyWall,x+2,y-10,1,s.win_timer);
        b.at(bg::EasyDead,x,y,1,s.win_timer);
        a.at(Dead,474,197,1,s.win_timer);
        bonbon::floorLayer(b,0);
    }
    else
    {
        // open_cr opens the gate BEFORE the tantrum, then waits to spawn.
        float opening=v.gate==2 ? v.gate_t : s.world_time-3.48f;
        bool preparing=v.gate==2 || !v.gate;
        if (v.gate==1 || (preparing && opening<0))
            bonbon::stillCastle(a,b,x,y);
        else
        {
            a.at(Wall,x+2,y-10);
            if (v.gate==4 || (preparing && opening<10.f/24))
            {
                float tm=v.gate==4 ? v.gate_t : opening;
                a.at(v.gate==4 ? CloseBlack : OpeningBlack,x+1,y-1.8f,1,tm);
                a.at(v.gate==4 ? Close : Opening,x,y,1,tm);
                a.at(Top,x,y);
            }
            else
            {
                a.at(Gate,x,y);
                a.at(Door,x+1,y-1.8f);
                a.at(Open,x,y);
                a.at(Roof,x,y);
            }
        }
        if (!v.gate)
        {
            float tm=s.world_time-.97f;
            a.at(tm<0 ? Start : Intro,x,20,1,std::max(0.f,tm));
        }
        if (v.gate==2 && v.gate_t>=10.f/24 && v.gate_t<2.79f)
        {
            float tm=v.gate_t-10.f/24;
            a.at(tm<.54f ? Angry : tm<1.87f ? AngryLoop : Calm,403,-117,1,
                 tm<1.87f ? tm : tm-1.87f);
        }
        bonbon::floorLayer(b,0);
    }
    for (int j=0;j<n;++j)
    {
        const auto &p=v.pieces[j];
        const float px=p.x,py=p.y;
        switch (p.kind)
        {
        case 1:
            a.at(Platform,px,py-10);
            if (v.stage==3 && play.left)
            {
                b.at(bg::LeftFast,px,py-10);
                b.at(bg::RightFast,px,py-10);
                float u=std::fmod(v.chase_t,1.5f);
                if (u<10.f/24) b.at(bg::Sweat,px,py-10,1,u);
            }
            else
            {
                a.at(Wing,px,py-10);
                a.at(Right,px,py-10);
            }
            break;
        case 2:
            if (v.dead) break;
            a.at(v.action==1 ? PopUp : v.action==2 && v.baroness_t<.416f ? Shoot : v.action==3 ? Leave : Queen,
                 px,py,1,v.baroness_t,flash);
            break;
        case 5:
        {
            if (p.variant==1)
            {
                // Gumball.move_cr keeps running after HeadExplode.
                if (p.t<.025f) runDir=v.boss_scale<0 ? -1.f : 1.f;
                else if (std::abs(px-huskX)>.1f) runDir=px>huskX ? -1.f : 1.f;
                huskX=px;
                b.at(bg::Shadow,px,py,runDir);
                a.at(Legs,px,py,runDir);
                b.at(bg::BrokenGum,px,py,runDir,p.t);
                if (p.t<19.f/24) a.at(HuskGum,px,py+90,runDir,p.t);
                break;
            }
            if (p.variant==2)
            {
                b.at(bg::WaffleDead,px,py,1,p.t);
                b.at(bg::WaffleMouth,px,py,1,p.t);
                break;
            }
            const int husk[]={HuskGum,HuskGum,WaffleCore,HuskCorn,HuskCake,HuskJaw};
            a.center(husk[std::min<int>(p.variant,5)],px,py,0,0,false,false,0,p.t);
            break;
        }
        case 6:
        {
            const float d=v.boss_scale<0 ? -1.f : 1.f;
            // Multiple colliders on one minion share a single sprite.
            // Only an exploded waffle has independently moving parts.
            int type=v.boss_id ? v.boss_id : p.variant;
            if (type==2 && miniCount>2)
            {
                float dx=px-v.boss_x,dy=py-v.boss_y+29;
                int id=WaffleCore;
                if (p.half_w<44)
                {
                    if (std::abs(dx)<.35f*std::abs(dy)) id=dy>0 ? PartUp : PartDown;
                    else if (std::abs(dy)<.35f*std::abs(dx)) id=dx<0 ? PartLeft : PartRight;
                    else if (dy>0) id=dx<0 ? EyeL : EyeR;
                    else id=dx<0 ? PartL : PartR;
                }
                a.center(id,px,py,0,0,false,flash);
                break;
            }
            if (drawn) break;
            drawn=true;
            if (type==1)
            {
                b.at(bg::Shadow,v.boss_x,v.boss_y,d);
                a.at(Legs,v.boss_x,v.boss_y,d);
                if (v.gate==3 && v.gate_t<.22f) break;
                a.at(Gum,v.boss_x,v.boss_y,d,-1,flash);
                float age=t-(play.open ? play.lid : play.shut);
                if (age<.125f) b.at(play.open ? bg::Lift : bg::Lower,v.boss_x,v.boss_y,d,age);
                else if (play.open) a.at(Lid,v.boss_x,v.boss_y,d);
                else b.at(bg::Closed,v.boss_x,v.boss_y,d);
            }
            else if (type==2) a.at(Waffle,v.boss_x,v.boss_y,d,-1,flash);
            else if (type==3)
            {
                // animator_level_baroness_candycorn.controller cycles all
                // four clips independently of the movement direction.
                float age=v.gate_t+(v.gate==4 ? 1.f : v.gate==1 ? 1.42f : 0.f);
                float frame=std::fmod(age*24,50.f);
                int id=frame<32 ? Corn : frame<39 ? Between : frame<43 ? TurnB : TurnEnd;
                float start=id==Corn ? 0.f : id==Between ? 32.f : id==TurnB ? 39.f : 43.f;
                a.at(id,v.boss_x,v.boss_y,d,(frame-start)/24,flash);
            }
            else if (type==4)
            {
                // Match the animated BoxCollider offset in cupcake_slam_*.
                float dx=(v.boss_x-px)*d,dy=py-v.boss_y;
                int id=Curl;
                float f=0;
                if (dy<0 && p.half_w>=120)
                {
                    f=(t-play.land)*24;
                    id=f<6 ? Flat : Hold;
                }
                else if (dy<90) { id=Flat; f=dy<0 ? 3 : 1; }
                else if (p.half_w>105)
                {
                    id=dx<75 ? Spring : Cake;
                    f=dx<75 ? 1 : dx<84 ? 3 : dx<90 ? 1 : 7;
                }
                else if (dy<190) { id=Drop; f=dy<145 ? 4 : 2; }
                else f=p.half_w>80 ? 0 : p.half_h>60 ? 2 :
                        dx>169 ? 5 : dx>158 ? 8 : dy>225 ? 12 : 15;
                a.at(id,v.boss_x,v.boss_y,d,f/24,flash);
            }
            else
            {
                float age=t-turn;
                float face=(left!=(age<5.f/24)) ? 1.f : -1.f;
                if (age<10.f/24) b.at(bg::JawTurn,px,py,face,age,flash);
                else a.at(Jaw,px,py,face,-1,flash);
            }
            break;
        }
        case 7: a.center(p.variant%2 ? RedMini : Mini,px,py); break;
        case 8: a.center(Tiny,px,py); break;
        case 9:
            if (p.t>.4f && py>-230)
                b.at(p.pink ? bg::pink_jump_up_loop : bg::green_jump_up_loop,px+55.6f,py+46);
            else a.at(p.pink ? Pink : Bean,px+55.6f,py+46,1,p.t);
            break;
        case 10:
            // Popcorn grows from the muzzle. Its three colliders expand individually.
            a.center(p.variant==0 ? BluePop : p.variant==1 ? Pop : PinkPop,px,py,
                     std::max(1.f,p.half_w*2.1f),0,false,false,0,p.t);
            break;
        case 11: a.center(p.pink ? PinkPop : BallA+p.variant%7,px,py,34); break;
        case 12:
        {
            // Cupcake.splash_cr mirrors the right-hand trio. Invert
            // the splash prefab's (13,15.8) collider offset.
            bool right=px>play.cakeX;
            float dir=right ? -1.f : 1.f;
            int wave=std::max(0,std::min(2,int(std::round((t-play.land-p.t)/.4f))));
            int type=right ? wave : (wave+2)%3;
            if (!type) a.at(Splash,px-dir*13,py-15.8f,dir,p.t);
            else b.at(type==1 ? bg::SplashB : bg::SplashC,px-dir*13,py-15.8f,dir,p.t);
            break;
        }
        case 13:
        {
            constexpr float scale=.66373307f; // Baroness_Follow_Projectile
            a.at(Head,px-4.15f*scale,py+10.06f*scale,scale);
            break;
        }
        case 14:
            b.at(bg::MintShadow,px+3.68f,py-6.1f);
            a.at(Mint,px+3.68f,py-6.1f);
            b.at(bg::Shine,px+3.68f,py-6.1f);
            break;
        }
    }
    if (v.boss_id==2)
    {
        if (t-play.split<11.f/24) b.at(bg::Split,v.boss_x,v.boss_y,1,t-play.split);
        if (t-play.reform<13.f/24) b.at(bg::Reform,v.boss_x,v.boss_y,1,t-play.reform);
    }
    const auto &bean=play.burst;
    if (t-bean.t<4.f/24)
        b.at(bean.pink ? bg::pink_death_a : bg::green_death_a,bean.x+55.6f,bean.y+46,1,t-bean.t);
    isle2::ground(r,s,assets);
    bonbon::foreground(b,chase);
}
