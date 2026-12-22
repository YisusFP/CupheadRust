#include "render_isle2.h"
#include "baroness_atlas.h"
#include "baroness_bg_atlas.h"

void draw_baroness_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    using namespace baroness_art;
    namespace bg = baroness_bg;
    isle2::begin(r, s);
    BaronessView v = {};
    if (!baroness_view(&s, &v)) return;
    const float t = s.fight_time;
    isle2::Art a{r, assets.isle2, clips, frames, t};
    isle2::Art b{r, assets.isle2_bg, bg::clips, bg::frames, t};
    const float scroll = v.stage>=2 ? v.chase_t*180 : 0;
    auto tile = [&](int id,float x,float y,float speed)
    {
        float w=b.frame(id,0,false).w-2.f;
        x=std::fmod(x+speed*scroll,w);
        for (int j=-2;j<=2;++j) b.at(id,x+j*w,y);
    };
    tile(bg::Sky,-85,123,0.05f);
    b.at(bg::Clouds,0,0);
    tile(bg::Far,-771,59,0.12f);
    tile(bg::Near,-473,79,0.23f);
    for (int j=-1;j<=1;++j)
    {
        float hx=std::fmod(scroll*0.4f,2279.f)-736+2279*j;
        b.at(bg::HillsA,hx,89);
        b.at(bg::HillsB,hx,89);
    }
    tile(bg::Fence,-661,-142,0.8f);
    int n=std::min<int>(v.n_pieces,BARONESS_MAX_PIECES);
    bool flash=v.hit_flash>0;
    float x=186,y=11;
    int miniCount=0;
    for (int j=0;j<n;++j)
    {
        if (v.pieces[j].kind==4) x=v.pieces[j].x-358;
        if (v.pieces[j].kind==6) ++miniCount;
    }
    bool drawn=false;
    if (v.stage>=2) tile(bg::Floor,-1617,-269,1);
    if (v.stage>=2)
    {
        a.at(Arms,x,y);
        a.at(Mouth,x,y);
        a.at(ChaseBottom,x,y);
        a.at(Chase,x,y);
        a.at(Teeth,x,y);
        a.at(ChaseTop,x,y);
        if (!v.dead)
        {
            a.at(Lady,x,y,1,-1,flash);
            a.at(Hat,x,y,1,-1,flash);
        }
        else a.center(Dead,x+250,168);
        a.at(Front,x,y);
    }
    else
    {
        bool open=v.gate==3;
        // The long preparation includes the queen's tantrum. Only the
        // final ten frames belong to the opening gate.
        float opening=v.gate==2 ? v.gate_t-3.4f : s.world_time-3.48f;
        bool openingNow=(v.gate==2 || !v.gate) && opening>=0;
        a.at(Wall,x,y);
        if (openingNow || v.gate==4)
        {
            float tm=std::min(.405f,openingNow ? opening : v.gate_t);
            a.at(openingNow ? OpeningBlack : CloseBlack,x,y,1,tm);
            a.at(openingNow ? Opening : Close,x,y,1,tm);
        }
        else
        {
            a.at(open ? Door : Black,x,y);
            if (open) a.at(Gate,x,y);
            a.at(open ? Open : Castle,x,y);
        }
        a.at(open ? Roof : Top,x,y);
        if (!v.gate)
        {
            float tm=s.world_time-.97f;
            a.at(tm<0 ? Start : Intro,x,20,1,std::max(0.f,tm));
        }
        if (v.action==4)
        {
            float tm=v.baroness_t;
            a.at(tm<.54f ? Angry : tm<1.87f ? AngryLoop : Calm,403,-117,1,
                 tm<1.87f ? tm : tm-1.87f);
        }
        tile(bg::Floor,-1617,-269,1);
    }
    for (int j=0;j<n;++j)
    {
        const auto &p=v.pieces[j];
        const float px=p.x,py=p.y;
        switch (p.kind)
        {
        case 1:
            a.at(Platform,px,py-10);
            a.at(Wing,px,py-10);
            a.at(Right,px,py-10);
            break;
        case 2:
            a.at(v.action==1 ? PopUp : v.action==2 && v.baroness_t<.416f ? Shoot : v.action==3 ? Leave : Queen,
                 px,py,1,v.baroness_t,flash);
            break;
        case 5:
        {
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
                a.at(Legs,v.boss_x,v.boss_y,d);
                a.at(Gum,v.boss_x,v.boss_y,d,-1,flash);
                a.at(Lid,v.boss_x,v.boss_y,d);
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
                if (dy<0 && p.half_w>=120) { id=Hold; f=t*24; }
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
            else a.center(Jaw,px,py,0,0,d<0,flash);
            break;
        }
        case 7: a.center(p.variant%2 ? RedMini : Mini,px,py); break;
        case 8: a.center(Tiny,px,py); break;
        case 9: a.center(p.pink ? Pink : Bean,px,py); break;
        case 10: a.center(p.pink ? PinkPop : p.variant%2 ? BluePop : Pop,px,py); break;
        case 11: a.center(p.pink ? PinkPop : BallA+p.variant%7,px,py,34); break;
        case 12: a.center(Splash,px,py); break;
        case 13: a.center(Head,px,py); break;
        case 14: a.center(Mint,px,py,231,0,false,false,p.t*140); break;
        }
    }
    isle2::ground(r,s,assets);
    b.at(bg::Front,0,0);
}
