#pragma once
#include "render_isle2.h"
#include "render_blimp_draw.h"

namespace isle2
{
// draw_plane in render_blimp.cpp is local to Hilda. Reuse its public atlas
// renderers, chains and animation IDs without constructing a synthetic BlimpView.
template<class View>
void plane(const Art &art, const Assets &assets, const GameState &s, const View &v,
           float time, bool invulnerable, int first, int bomb, int explosion, int magnet)
{
    auto r=art.r;
    auto a=blimp_main_atlas(assets.blimp,r);
    auto extra=blimp_extra_atlas(assets.blimp_extra,r);
    float now=art.clock;
    bool firing=false;
    for (int i=0;i<MAX_BULLETS;++i)
    {
        auto &b=s.bullets[i];
        if (!b.active) continue;
        firing |= std::abs(b.x-v.plane_x)<140;
        const int variants[]={7,1,2};
        if (v.plane_shrunk)
            blimp_draw_anim(r,extra,(i&1) ? BX_SHRUNK_B : BX_SHRUNK_A,now+i*.04f,b.x,b.y);
        else
            blimp_draw_anim(r,a,BL_BASE_PW+variants[i%3],now+i*.04f,b.x,b.y);
    }
    if (!v.plane_hidden)
    {
        int id=v.plane_anim<33 ? v.plane_anim : 0;
        int anim=BL_BASE_PL+id;
        if (v.plane_shrunk && a.anims[BL_BASE_PLS+id].count) anim=BL_BASE_PLS+id;
        if (!a.anims[anim].count) anim=PL_0_IDLE;
        bool blink=invulnerable && (int(now*12)&1);
        blimp_draw_anim(r,a,anim,time,v.plane_x,v.plane_y,false,0,blink ? 90 : 255);
        if (firing && !v.plane_shrunk)
            blimp_draw_anim(r,a,BSZ_MUZZLE,now,v.plane_x+54,v.plane_y+13);
    }
    for (auto &fx:s.vfx)
        if (fx.active && fx.kind==VFX_PEASHOT_DIE)
            blimp_draw_anim(r,a,BL_BASE_PW+3,fx.anim_time,fx.x,fx.y);
    const int n=std::min<int>(v.n_pieces,sizeof(v.pieces)/sizeof(v.pieces[0]));
    for (int i=0;i<n;++i)
    {
        auto &p=v.pieces[i];
        switch (p.kind-first)
        {
        case 0:
            blimp_draw_chain(r,extra,BX_EX_FIRE_INTRO,BX_EX_FIRE_LOOP,p.t,p.x,p.y);
            blimp_draw_chain(r,extra,BX_EX_INTRO,BX_EX_LOOP,p.t,p.x,p.y);
            break;
        case 1: art.center(bomb,p.x,p.y); break;
        case 2: art.center(explosion,p.x,p.y,std::max(90.f,p.half_w*2),0,false,false,0,p.t); break;
        case 3: art.center(magnet,p.x,p.y); break;
        }
    }
}
}
