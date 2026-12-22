#include "render_isle2.h"
#include "djimmi_atlas.h"
#include "djimmi_bg_atlas.h"
#include "render_isle2_plane.h"
void draw_djimmi_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    using namespace djimmi_art;
    namespace bg = djimmi_bg;
    isle2::begin(r, s);
    DjimmiView v = {};
    if (!djimmi_view(&s, &v)) return;
    const float t = s.fight_time;
    isle2::Art a{r, assets.isle2, clips, frames, t};
    isle2::Art b{r, assets.isle2_bg, bg::clips, bg::frames, t};
    g_cam_x=s.shake_x;
    b.at(bg::Sky,0,0);
    b.at(bg::Dunes,-6,-60,2);
    if (v.stage==4 || v.stage==5) b.at(bg::Space,0,0,1.25f);
    int n=std::min<int>(v.n_pieces,DJIMMI_MAX_PIECES);
    if (v.stage==12) a.at(Dead,v.boss_x,v.boss_y,1,v.stage_t);
    for (int j=0;j<n;++j)
    {
        auto &p=v.pieces[j];
        float x=p.x,y=p.y,angle=-p.angle*57.29578f;
        switch (p.kind)
        {
        case 1:
            if (v.stage==0 && s.world_time<4.f)
            {
                float tm=s.world_time-1.3f;
                if (tm<0) a.at(Start,x,y);
                else if (tm<1.25f) a.at(Intro,x,y,1,tm);
                else a.at(Appear,x,y,1,std::min(1.40f,tm-1.25f));
                break;
            }
            a.at(Carpet,x,y);
            a.at(Genie,x,y,1,-1,p.flash);
            if (v.stage==1)
            {
                a.at(Chest,x,y);
                a.at(Lid,x,y);
            }
            break;
        case 2:
            if (v.stage==4 && p.t<1.08f) a.at(Casket,x,y,1,std::max(0.f,p.t));
            else a.at(Coffin,x,y);
            break;
        case 3: a.center(Goop,x,y,327,0,false,p.flash); break;
        case 4:
            if (v.stage==7 && p.t<.95f) a.at(Strings,x,y-53,1,std::max(0.f,p.t));
            else a.at(Puppet,x,y-53,1,-1,p.flash);
            break;
        case 5:
        {
            // Giant_Intro fires IntroHands at .5s. During the slide the
            // stage timer is unavailable, so recover it from the linear X.
            float age=v.stage==10 ? (818.f-x)/488.f : 1+v.stage_t;
            float hand=age-.5f;
            bool show=hand>=0 && hand<3.3f;
            float hy=y-145-400*std::max(0.f,std::max(1.25f-hand,hand-2.05f));
            if (show) a.at(Hands,x-604,hy,1,hand);
            float attack=1;
            for (int i=0;i<n;++i)
                if (v.pieces[i].kind==26) attack=std::min(attack,.292f+v.pieces[i].t);
            if (age<1.125f) a.at(Enter,x,y,1,std::max(0.f,age),p.flash);
            else if (attack<1) a.at(Attack,x,y,1,std::max(0.f,attack),p.flash);
            else a.at(Giant,x,y,1,-1,p.flash);
            if (show) a.at(Fingers,x-604,hy,1,hand);
            break;
        }
        case 6: a.center(p.pink ? PinkSword : Sword,x,y,0,0,false,false,angle); break;
        case 7: case 8: a.center(p.pink ? Rose : Gem+p.variant%3,x,y); break;
        case 9: a.center(Cat,x,y); break;
        case 10: a.center(Half,x,y,0,0,p.variant!=0); break;
        case 11: a.center(p.pink ? ScarabPink : Scarab,x,y); break;
        case 12:
            a.center(Flames,x+110,y,310);
            a.center(Skull,x,y,109);
            break;
        case 13: case 14:
            a.center(p.kind==14 ? Face : Block,x,y,2*p.half_w+8,2*p.half_h+30,false,p.flash);
            break;
        case 15: a.at(Saw,x,y,1,-1,false,angle); break;
        case 16: a.center(Mummy,x,y,170,0,false,p.flash,angle); break;
        case 17: a.center(Eye,x,y,57,0,false,false,angle); break;
        case 18: a.center(Hat,x,y); break;
        case 19: case 20: case 21:
            a.center(p.pink ? PinkGhost : Ghost,x,y,0,0,false,false,angle);
            break;
        case 22: a.at(Tiny,x,y); break;
        case 23: a.center(p.pink ? PinkShot : Shot,x,y); break;
        case 24:
        {
            // The four rays originate just inside their own pyramid.
            int id=Pyramid;
            for (int i=0;i<n;++i)
            {
                const auto &ray=v.pieces[i];
                if (ray.kind!=25 || std::abs(ray.x-x)>50 || std::abs(ray.y-y)>50) continue;
                id=ray.variant ? Firing : Warning;
                break;
            }
            a.at(id,x,y,.8f,-1,false,angle);
            break;
        }
        case 25:
            a.center(Laser,x+std::cos(p.angle)*p.half_w*.5f,y+std::sin(p.angle)*p.half_w*.5f,
                     p.half_w,p.variant ? std::max(44.f,p.half_h*2) : 12.f,false,false,angle);
            break;
        case 26: a.center(p.pink ? PinkRing : Ring,x,y); break;
        }
    }
    isle2::plane(a,assets,s,v,v.plane_anim_t,v.plane_invulnerable,27,Bomb,Boom,Magnet);
}
