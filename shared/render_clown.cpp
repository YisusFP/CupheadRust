#include "render_isle2.h"
#include "clown_atlas.h"
#include "clown_bg_atlas.h"

void draw_clown_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    using namespace clown_art;
    namespace bg = clown_bg;
    isle2::begin(r, s);
    ClownView v = {};
    if (!clown_view(&s, &v)) return;
    const float t = s.world_time;
    isle2::Art a{r, assets.isle2, clips, frames, t};
    isle2::Art b{r, assets.isle2_bg, bg::clips, bg::frames, t};
    b.at(bg::Fair, 0, 0);
    b.glow(bg::Lights,0,0,.55f+.45f*std::cos(t*2));
    b.at(bg::Wheel, 316, 160, 1, -1, false, 9*t);
    for (int j=0; j<8; ++j)
    {
        float angle = (j*45 - 9*t)*0.017453293f;
        b.at(bg::Red+j%3, 316+151*std::cos(angle), 160+151*std::sin(angle));
    }
    b.at(bg::Rim, 316, 160, 1, -1, false, 9*t);
    b.glow(bg::WheelLight,316,160,.55f+.45f*std::sin(t*4),9*t);
    b.at(bg::Rails, 0, 0);
    b.glow(bg::Bulbs,0,0,.5f+.5f*std::sin(t*3));
    b.at(bg::Off,296,-132);
    if (v.train_lights)
    {
        float red=.5f+.5f*std::cos(t*18.9f);
        b.glow(bg::Stop,296,-132,red);
        b.glow(bg::Go,296,-132,1-red);
    }

    const float x=v.x, y=v.y, dir=v.scale<0 ? -1.f : 1.f;
    bool flash=v.hit_flash>0, spit=false, attack=false;
    int n=std::min<int>(v.n_pieces,CLOWN_MAX_PIECES);
    for (int j=0; j<n; ++j)
    {
        int k=v.pieces[j].kind;
        spit |= k==CLOWN_PIECE_GREEN_SHOE || k==CLOWN_PIECE_GOLD_SHOE;
        attack |= k==CLOWN_PIECE_PENGUIN && v.pieces[j].t<.4f;
    }
    // During the last part of stage 0 the view already tracks the rising
    // helium platform. On stage 1 it tracks the moving head instead.
    const bool rising=v.stage==0 && v.transition>0 && v.transition<=5.34f;
    if (v.stage==0 && !rising)
    {
        if (v.transition>0)
        {
            float elapsed=std::max(0.f,7.43f-v.transition);
            a.at(elapsed<.75f ? Crash : Wreck,x,y,dir,elapsed);
        }
        else if (v.phase_t<0)
        {
            float intro=t-1.42f;
            if (intro<0) a.at(Intro,x,y);
            else if (intro<1.625f)
            {
                a.at(Smile,x,y,1,intro);
                if (intro>1 && intro<1.58f) a.at(Sheen,x,y,1,intro);
            }
            else a.at(Ready,x,y);
        }
        else
        {
            const int move[]={Drive,Reverse,Wind,Rush,Brake};
            int clip=move[std::min<int>(4,v.action)];
            float tm=v.anim_t;
            if (v.action==3)
            {
                if (tm<.125f) clip=Launch;
                else tm-=.125f;
            }
            if (v.action==4 && tm<.5f) a.at(Dust,x-88*dir,y+54,dir,tm);
            a.at(clip,x,y,dir,tm,flash);
        }
    }
    else if (rising || v.stage==1)
    {
        const float age=rising ? 1.29f-v.transition : 1.29f+v.phase_t;
        float baseY=rising ? y : 163.f;
        if (!rising && v.transition>0)
        {
            float drop=std::max(0.f,3.55f-v.transition);
            baseY-=drop*(200+180*drop);
        }
        a.at(TankBase,-15,baseY-429);
        a.at(TankL,-188,baseY-214);
        a.at(TankR,173,baseY-231);
        if (age>0)
        {
            int pipe=age<1.04f ? Extend : Pipes;
            a.at(pipe,-484,baseY-40,-1,age);
            a.at(pipe,460,baseY-45,1,age);
        }
        if (age<0) a.at(Deflated,-3,baseY-68);
        else if (age<.875f) a.at(Inflate,-3,baseY-68,1,age);
        else a.at(Body,-3,baseY-68);
        a.at(TankTop,-15,baseY-429);
        if (age>=.875f)
        {
            if (!rising && v.transition>0) a.at(Pop,x,y,1,3.56f-v.transition);
            else if (age<1.29f) a.at(Rise,x,y,1,std::max(0.f,age-.875f),flash);
            else a.at(Head,x,y,1,v.phase_t,flash);
            a.at(Bottom,-4,baseY-68);
        }
    }
    else if (v.stage==2)
    {
        bool green=v.action==1;
        if (v.transition>0)
        {
            // ClownLevelClownHorse.Separate detaches the horse just
            // before the view starts following the falling rider.
            float tm=4.68f-v.transition;
            bool detach=tm>=.66667f;
            float rise=std::max(0.f,tm-.75f);
            float hy=detach ? 860-610*std::exp(-10*rise*rise) : y;
            float hx=detach ? 0 : x;
            if (tm<0)
            {
                a.at(Lower,x,y,dir);
                a.at(green ? LoseGreen : LoseHorse,x,y,dir);
                a.at(Fall,x,y,dir);
                a.at(Tears,x,y,dir);
            }
            else
            {
                a.at(green ? DropGreen : DropHorse,hx,hy,dir,tm);
                if (y>-660)
                {
                    a.at(DropLower,x,y,dir,std::min(tm,.78f));
                    a.at(Drop,x,y,dir,std::min(tm,.78f));
                }
            }
        }
        else
        {
            a.at(Leg,x,y,dir);
            a.at(green ? Green : Horse,x,y,dir);
            a.at(green ? (spit ? GreenSpit : GreenMuzzle) : (spit ? Spit : Muzzle),x,y,dir);
            a.at(Rider,x,y,dir,-1,flash);
        }
    }
    else
    {
        if (v.phase_t>=5.58f) a.at(Back,x,y+24);
        else if (v.phase_t>=5) a.at(OpenBack,x,y+24,1,v.phase_t-5);
        a.at(Base,x,y);
        a.at(v.dead ? Death : attack ? Attack : Face,x,y,1,-1,flash);
        if (!v.dead) a.at(attack ? AttackBrow : Brow,x,y);
        if (attack) a.at(Tongue,x,y);
        a.at(Top,x,y);
        if (v.phase_t<5) a.at(Rising,x,y);
        else if (v.phase_t<5.58f)
        {
            float tm=v.phase_t-5;
            float dip=tm<.5f ? 15*(1-std::cos(6.2831853f*tm)) : 0;
            a.at(Open,x,y-dip,1,tm);
        }
        else a.at(Canopy,x,y);
    }
    float engine=1e5f;
    for (int j=0;j<n;++j)
    {
        const auto &p=v.pieces[j];
        if (p.kind==CLOWN_PIECE_TRAIN_ENGINE) engine=p.x;
    }
    // All wheels and seat backs belong behind the passengers.
    for (int j=0;j<n;++j)
    {
        const auto &p=v.pieces[j];
        if (p.kind!=CLOWN_PIECE_TRAIN_CAR) continue;
        bool first=std::abs(p.x-engine-285)<8;
        a.at(first ? FrontWheel : Wheels,p.x-17.7f+(first ? -2 : 1),p.y-3.1f);
    }
    for (int j=0;j<n;++j)
    {
        const auto &p=v.pieces[j];
        if (p.kind==CLOWN_PIECE_TRAIN_RIDER)
        {
            a.at(ChairBack,p.x+4.7f,p.y+16.5f);
            a.at(BackDummy,p.x+5.3f,p.y+14.8f);
            a.at(Chair,p.x+4.7f,p.y+16.5f);
            a.at(Dummy,p.x,p.y+15);
        }
    }
    int cart=0;
    for (int j=0; j<n; ++j)
    {
        const auto &p=v.pieces[j];
        const float px=p.x, py=p.y;
        switch (p.kind)
        {
        // Invert the offsets in Clown_Coaster_Main / Red. The nose
        // animation shares the locomotive pivot, including its chomp.
        case CLOWN_PIECE_TRAIN_ENGINE: a.at(Engine,px-62.27f,py+22.2f); break;
        case CLOWN_PIECE_TRAIN_NOSE: a.at(Nose,px+11.6f,py-102); break;
        case CLOWN_PIECE_TRAIN_CAR:
        {
            bool first=std::abs(px-engine-285)<8;
            float cx=px-17.7f,cy=py-19.1f;
            a.at(first ? FrontCar : cart%2 ? Blue : Cart,cx,cy);
            ++cart;
            break;
        }
        case CLOWN_PIECE_SEAT:
            a.at(Rod,px+5.2f,py-34.5f);
            a.at(Seat,px-2.8f,py-19.5f);
            break;
        case CLOWN_PIECE_DUCK:
            a.at(p.t>0 ? (p.pink ? PinkSpin : Spin) : (p.pink ? PinkDuck : Duck),px+1.9f,py+150.26f);
            break;
        case CLOWN_PIECE_DUCK_HEAD:
            if (p.t<=0) a.at(p.pink ? PinkBill : Bill,px+33.6f,py+112.48f);
            break;
        case CLOWN_PIECE_BULB: a.center(Bulb,px,py); break;
        case CLOWN_PIECE_DOG:
        {
            float d=p.vx<0 ? -1.f : 1.f;
            a.at(p.pink ? PinkDog : Dog,px-54.2f*d,py+12.4f,d,std::max(0.f,p.t),p.flash);
            break;
        }
        case CLOWN_PIECE_PENGUIN: a.center(py>-150 ? Roll : Penguin,px,py,0,112,px<0,p.flash); break;
        case CLOWN_PIECE_GREEN_SHOE: case CLOWN_PIECE_GOLD_SHOE:
            a.center(p.pink ? Pink : p.kind==CLOWN_PIECE_GREEN_SHOE ? Emerald : Gold,px,py);
            break;
        case CLOWN_PIECE_BASEBALL: a.center(Ball,px,py,68); break;
        }
    }
    isle2::ground(r,s,assets);
    b.at(bg::Signs,0,0);
    b.glow(bg::SignLights,0,0,.5f+.5f*std::sin(t*4));
}
