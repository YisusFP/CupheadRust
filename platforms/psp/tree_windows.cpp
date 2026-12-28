#include "native.h"
#include "../../shared/render.h"
#include "../../shared/tree_atlas.h"
#include <algorithm>
#include <cmath>

namespace {
// The eleven masks in scene_level_platforming_1_2F are stationary. Keep
// their outlines, not two 1280x720 render targets. Only the forest moves.
struct Window {
    int index,first,end;
    float left,top,width,height;
};
struct Run { uint8_t row,begin,end; };
Window windows[11];
Run runs[1536];
int count;

int rounded(float x){return int(x+0.5f);}
}

void tree_window_load(const Sprite* pages){
    count=0;
    int next=0;
    for(int i=0;i<TREE_DECOR_COUNT;++i){
        const auto& d=TREE_DECOR[i];
        if(d.mat!=1)continue;
        const auto& s=tree_nat_orig(d.spr);
        auto* t=pages[s.page].tex;
        if(!t || t->slot<0 || count>=11){++cache_errors;continue;}
        const int u=rounded(s.x*t->u_scale),v=rounded(s.y*t->v_scale);
        const int w=rounded((s.x+s.w)*t->u_scale)-u;
        const int h=rounded((s.y+s.h)*t->v_scale)-v;
        if(w<=0 || h<=0 || w>255 || h>255){++cache_errors;continue;}
        auto& m=windows[count++];
        m={i,next,next,d.x+(d.sx<0?-s.ox-s.w:s.ox),d.y+s.oy,float(s.w)/w,float(s.h)/h};
        for(int y=0;y<h;++y){
            int begin=-1;
            for(int x=0;x<=w;++x){
                const bool on=x<w && cache_opaque(t,u+(d.sx<0?w-1-x:x),v+y);
                if(on && begin<0)begin=x;
                if(!on && begin>=0){
                    if(next>=1536){++cache_errors;return;}
                    runs[next++]={uint8_t(y),uint8_t(begin),uint8_t(x)};
                    begin=-1;
                }
            }
        }
        m.end=next;
    }
}

void tree_window_draw(SDL_Texture* tex,int index,float wx,float wy){
    const auto& bg=tree_nat_orig(TREE_DECOR[index].spr);
    const float left=wx+bg.ox,top=wy+bg.oy;
    const float right=left+bg.w,bottom=top-bg.h;
    const float z=g_cam_zoom;
    if(to_screen_fx(right)<=0 || to_screen_fx(left)>=1280 ||
       to_screen_fy(bottom)<=0 || to_screen_fy(top)>=720)return;
    float u=bg.x,v=bg.y,du=1.f,dv=1.f;
#ifdef CUPHEAD_LIVE
    extern SDL_Texture* live_tree_sheet();
    const int spr=TREE_DECOR[index].spr;
    if(auto* sheet=live_tree_sheet()){
        if(spr==10 || spr==11 || spr==50){
            tex=sheet;
            u=spr==50?180.f:304.f;
            v=spr==11?66.f:2.f;
            du=(spr==50?114.f:147.f)/bg.w;
            dv=(spr==50?114.f:60.f)/bg.h;
        }
    }
#endif
    GuStrip batch[64];
    int n=0;
    for(int j=0;j<count;++j){
        const auto& m=windows[j];
        // The original pass accumulates only masks already seen in sorting order.
        if(m.index>=index)break;
        const auto& s=tree_nat_orig(TREE_DECOR[m.index].spr);
        if(m.left>=right || m.left+s.w<=left || m.top<=bottom || m.top-s.h>=top)continue;
        const float x=to_screen_fx(m.left),y=to_screen_fy(m.top);
        if(x>=1280 || y>=720 || x+s.w*z<=0 || y+s.h*z<=0)continue;
        for(int k=m.first;k<m.end;++k){
            const auto& r=runs[k];
            const float l=std::max(left,m.left+r.begin*m.width);
            const float b=std::min(right,m.left+r.end*m.width);
            const float t=std::min(top,m.top-r.row*m.height);
            const float a=std::max(bottom,m.top-(r.row+1)*m.height);
            if(l>=b || a>=t)continue;
            batch[n++]={to_screen_fx(l),to_screen_fy(t),to_screen_fx(b),to_screen_fy(a),
                        u+(l-left)*du,v+(top-t)*dv,u+(b-left)*du,v+(top-a)*dv};
            if(n==64){gu_draw_strips(tex,batch,n);n=0;}
        }
    }
    if(n)gu_draw_strips(tex,batch,n);
}
