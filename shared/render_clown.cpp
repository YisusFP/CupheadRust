#include "render_clown_fair.h"

void draw_clown_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    using namespace clown_art;
    namespace bg = clown_bg;
    isle2::begin(r, s);
    ClownView v = {};
    if (!clown_view(&s, &v)) return;
    // The simulation clock stops on KO. Unity keeps the defeat clips running.
    const float t = s.world_time + (v.dead ? s.win_timer : 0.f);
    isle2::Art a{r, assets.isle2, clips, frames, t};
    isle2::Art b{r, assets.isle2_bg, bg::clips, bg::frames, t};
    const int n=std::min<int>(v.n_pieces,CLOWN_MAX_PIECES);
    static beppi::Playback play;
    play.update(v,n,t);
    beppi::fair(a,b,v,play);

    const float x=v.x, y=v.y, dir=v.scale<0 ? -1.f : 1.f;
    const bool flash=v.hit_flash>0;
    const float fallTime=4.68f-v.transition;
    const float openTime=v.phase_t-5.5f;
    // During the last part of stage 0 the view already tracks the rising
    // helium platform. On stage 1 it tracks the moving head instead.
    const bool rising=v.stage==0 && v.transition>0 && v.transition<=5.34f;
    // SwitchLayer on bumper_death moves the wreck behind the track.
    const bool behindTrack=v.stage==1 || v.stage==3 ||
        (v.stage==0 && v.transition>0 && beppi::bumperAge(v)>=11.f/24);
    if (!behindTrack) beppi::deck(b,v,play);
    if (v.stage==0 && !rising)
    {
        if (v.transition>0)
        {
            const float elapsed=std::max(0.f,beppi::bumperAge(v));
            // The view holds the car for one second. Start the visual fall
            // at the clip event, then subtract the motion already in the view.
            const int tick=int(elapsed*60+.5f);
            const int oldTicks=std::max(0,tick-60);
            const int ticks=std::max(0,tick-43);
            float fx=x-5.f*(ticks-oldTicks);
            float fy=y-(100.f/120)*(ticks*(ticks-1)-oldTicks*(oldTicks+1));
            if (fy>-660)
                a.at(elapsed<.75f ? Crash : Wreck,fx,fy,dir,elapsed<.75f ? elapsed : elapsed-.75f);
        }
        else if (v.phase_t<0)
        {
            float intro=t-1.42f;
            if (intro<0) a.at(Intro,x,y);
            else if (intro<1.625f)
            {
                a.at(Smile,x,y,1,intro);
                if (intro>=26.f/24 && intro<38.f/24) a.at(Sheen,x,y,1,intro);
            }
            else a.at(Ready,x,y);
        }
        else
        {
            const int move[]={Drive,Reverse,Wind,Rush,Brake};
            int clip=move[std::min<int>(4,v.action)];
            float tm=v.anim_t;
            if (v.action==2 && tm>=10.f/24)
            {
                clip=tm<.9f ? Hold : FinalHold;
                tm=std::max(0.f,tm-.9f);
            }
            if (v.action==3)
            {
                if (tm<.125f) clip=Launch;
                else tm-=.125f;
            }
            if (v.action==4 && tm>=2.f/24 && tm<.5f) a.at(Dust,x-88*dir,y+54,dir,tm);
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
            baseY-=drop*(207.5f+450*drop);
        }
        // HeliumBottom_6, HeliumClown_Head_5 and HeliumBody_1 form
        // a sandwich. The string enters the opening behind the front rim.
        if (age>=.875f) a.at(Bottom,-4,baseY-68);
        if (age>=.875f)
        {
            if (!rising && v.transition>0) a.at(Pop,x,y,1,3.56f-v.transition);
            else if (age<1.29f) a.at(Rise,x,y,1,std::max(0.f,age-.875f),flash);
            else a.at(Head,x,y,1,v.phase_t,flash);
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
    }
    else if (v.stage==2)
    {
        bool green=v.action==1;
        if (v.transition>0 || v.dead)
        {
            // ClownLevelClownHorse.Separate detaches the horse just
            // before the view starts following the falling rider.
            if (v.dead || fallTime<0)
            {
                float hy=v.dead ? beppi::horseExit(y,250,s.win_timer-.2f,60,true) : y;
                a.at(Lower,x,hy,dir);
                a.at(green ? LoseGreen : LoseHorse,x,hy,dir);
                a.at(Fall,x,hy,dir);
                a.at(Tears,x,hy,dir);
            }
            else
            {
                bool detach=fallTime>=16.f/24;
                float hy=detach ? beppi::horseExit(250,860,fallTime-.75f,180,false) : y;
                // ClownHorseRiderBottom has a null sprite key at Separate.
                if (!detach) a.at(DropLower,x,y,dir,fallTime);
                a.at(green ? DropGreen : DropHorse,detach ? 0 : x,hy,dir,fallTime);
            }
        }
        else
        {
            a.at(Leg,x,y,dir);
            a.at(green ? Green : Horse,x,y,dir);
            float age=t-play.spit;
            if (age<(green ? (v.difficulty==2 ? .90f : .60f) : .60f))
            {
                bool start=age<1.f/6;
                int id=green ? (start ? GreenSpit : GreenLoop) : (start ? Spit : SpitLoop);
                a.at(id,x,y,dir,start ? age : age-1.f/6);
                if (!start)
                {
                    float u=age-1.f/6;
                    a.at(int(u*6)%2 ? SprayB : SprayA,x-283.2f*dir,y-183.6f,dir,std::fmod(u,1.f/6));
                }
            }
            else a.at(green ? GreenMuzzle : Muzzle,x,y,dir);
            a.at(Rider,x,y,dir,-1,flash);
        }
    }
    else
    {
        if (openTime>=14.f/24) a.at(v.dead ? BackDead : Back,x,y+24);
        else if (openTime>=1.f/24) a.at(OpenBack,x,y+24,1,openTime);
        beppi::swings(a,v,n,false);
        a.at(Base,x,y);
        float youngest=100;
        for (int j=0;j<n;++j)
            if (v.pieces[j].kind==CLOWN_PIECE_PENGUIN)
                youngest=std::min(youngest,v.pieces[j].t);
        float sinceTrain=t-play.left;
        float interval=beppi::penguinInterval(v);
        if (v.dead) a.at(Death,x,y,1,s.win_timer);
        else if (sinceTrain<1.47f && youngest>1.47f)
        {
            float u=std::min(.995f,sinceTrain/1.47f);
            a.at(FaceStart,x,y,1,u,flash);
            a.at(BrowStart,x,y,1,u);
        }
        else if (youngest<interval+.03f)
        {
            a.at(Attack,x,y,1,-1,flash);
            a.at(Tongue,x,y);
            a.at(AttackBrow,x,y);
        }
        else if (youngest<interval+.44f)
        {
            float u=youngest-interval-.03f;
            a.at(FaceEnd,x,y,1,u,flash);
            a.at(BrowEnd,x,y,1,u);
        }
        else
        {
            a.at(Face,x,y,1,-1,flash);
            int frame=int(t*24)%16;
            if ((frame>=1 && frame<=3) || (frame>=8 && frame<=10)) a.at(Brow,x,y);
        }
        a.at(Top,x,y);
        if (openTime<0)
        {
            float dip=15*(1-std::cos(6.2831853f*std::max(0.f,v.phase_t-5)));
            a.at(Rising,x,y-dip);
        }
        beppi::swings(a,v,n,true);
    }
    if (behindTrack) beppi::deck(b,v,play);

    float engine=1e5f;
    const ClownPiece *tail=nullptr;
    for (int j=0;j<n;++j)
    {
        const auto &p=v.pieces[j];
        if (p.kind==CLOWN_PIECE_TRAIN_ENGINE) engine=p.x;
        if (p.kind==CLOWN_PIECE_TRAIN_CAR && (!tail || p.x>tail->x)) tail=&p;
    }
    // ClownLevelCoasterHandler attaches the tail at the last newPieceRoot.
    if (tail)
    {
        float tx=tail->x-17.7f+264.3f,ty=tail->y-19.1f-.6f;
        a.at(RearWheel,tx-2.275f,ty+13.6f);
        a.at(RearCar,tx,ty);
    }
    // All wheels and seat backs belong behind the passengers.
    for (int j=0;j<n;++j)
    {
        const auto &p=v.pieces[j];
        if (p.kind!=CLOWN_PIECE_TRAIN_CAR) continue;
        bool first=std::abs(p.x-engine-285)<8;
        a.at(first ? FrontWheel : Wheels,p.x-17.7f+(first ? -2 : 1),p.y-3.1f);
    }
    int rider=0;
    for (int j=0;j<n;++j)
    {
        const auto &p=v.pieces[j];
        if (p.kind==CLOWN_PIECE_TRAIN_RIDER)
        {
            a.at(ChairBack,p.x+4.7f,p.y+16.5f);
            a.at(rider%2 ? BackRear : BackDummy,p.x+5.3f,p.y+14.8f);
            a.at(Chair,p.x+4.7f,p.y+16.5f);
            a.at(rider%2 ? DummyRear : Dummy,p.x,p.y+15);
            ++rider;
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
            a.at(first ? FrontCar : cart%2 ? Cart : Blue,cx,cy);
            ++cart;
            break;
        }
        case CLOWN_PIECE_DUCK:
            a.at(p.t>0 ? (p.pink ? PinkSpin : Spin) : (p.pink ? PinkDuck : Duck),px+1.9f,py+150.26f);
            break;
        case CLOWN_PIECE_DUCK_HEAD:
            if (p.t<=0) a.at(p.pink ? PinkBill : Bill,px+33.6f,py+112.48f);
            break;
        case CLOWN_PIECE_BULB:
            a.at(Bulb,px+3.08f,py+7.3f,1,p.vy<0 ? p.t : 0.f);
            break;
        case CLOWN_PIECE_DOG: beppi::dog(a,p); break;
        case CLOWN_PIECE_PENGUIN: beppi::penguin(a,p,v,n); break;
        case CLOWN_PIECE_GREEN_SHOE:
            a.at(p.pink ? Pink : Emerald,px,py,p.vx<0 ? -1.f : 1.f);
            break;
        case CLOWN_PIECE_GOLD_SHOE:
        {
            // The drop volley has no velocity in ClownView. Horizontal
            // flight is level with the muzzle and ends at the upper rail.
            bool flying=std::abs(py-y+180.1f)<1 && std::abs(x)<500;
            a.at(py>=259.9f ? GoldTop : flying ? Gold : GoldDown,px,py,dir);
            break;
        }
        case CLOWN_PIECE_BASEBALL:
        {
            float angle=-std::atan2(p.vy,p.vx)*57.29578f;
            a.at(p.t<0 ? BallShoot : Ball,px,py,1,std::max(0.f,p.t<0 ? p.t+.3f : p.t),false,angle);
            if (p.t>=0 && p.t<11.f/24)
                a.at(BallFx,px-p.vx*p.t,py-p.vy*p.t,1,p.t,false,angle+90);
            break;
        }
        }
    }
    play.effects(a);
    beppi::ground(r,s,assets,v);
    b.at(bg::TrackLip,0,-36);
    // The rider at Fall and the umbrella at Continue switch to Player
    // order 200, above the front rail (100) in the Unity scene.
    if (v.stage==2 && v.transition>0 && !v.dead && fallTime>=0 && y>-660)
        a.at(Drop,x,y,dir,fallTime);
    if (v.stage==3 && openTime>=0)
    {
        if (openTime<14.f/24) a.at(Open,x,y,1,openTime);
        else a.at(v.dead ? CanopyDead : Canopy,x,y);
    }
    beppi::foreground(b);
}
