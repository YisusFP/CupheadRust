#include "island.h"
#include "equip_native.h"
#include "equip_native_sheets.h"
#include <cmath>
#include <cstring>

namespace equip_nat {
namespace {
constexpr float sx=480.f/1280.f,sy=272.f/720.f; // Los de gu_backend.cpp.
Sprite card,icons;
int whole(float v){return int(floorf(v+.5f));}
void put(SDL_Renderer* r,SDL_Texture* t,int u,int v,int w,int h,float px,float py,float pw,float ph){
    const SDL_Rect src={u,v,w,h};
    const SDL_FRect dst={px/sx-r->ox,py/sy-r->oy,pw/sx,ph/sy};
    SDL_RenderCopyF(r,t,&src,&dst);
}
void piece(SDL_Renderer* r,SDL_Texture* t,const EquipPiece& p,float x,float y,SDL_Color c,float zoom=1.f){
    if(!t || !p.w)return;
    const int cx=whole((x+r->ox)*sx),cy=whole((y+r->oy)*sy);
    t->color=c;
    put(r,t,p.u,p.v,p.w,p.h,cx+p.dx*zoom,cy+p.dy*zoom,p.w*zoom,p.h*zoom);
    t->color={255,255,255,255};
}
constexpr SDL_Color plain={255,255,255,255};
const EquipGlyph* find(const EquipFace& f,char c){
    int lo=0,hi=f.count-1;
    while(lo<=hi){
        const int mid=(lo+hi)/2;
        if(f.glyphs[mid].sign==c)return &f.glyphs[mid];
        if(f.glyphs[mid].sign<c)lo=mid+1;else hi=mid-1;
    }
    return nullptr;
}
bool mugman=false;
}
void load(SDL_Renderer* r,bool mug){
    mugman=mug;
    card=load_sprite(r,mug?"assets/equip_card_nat_mm.gu":"assets/equip_card_nat_ch.gu",SDL_BLENDMODE_BLEND);
    icons=load_sprite(r,"assets/equip_icons_nat.gu",SDL_BLENDMODE_BLEND);
}
SDL_Texture* card_sheet(){return card.tex;}
SDL_Texture* icon_sheet(){return icons.tex;}
void part(SDL_Renderer* r,Part p,float x,float y){
    piece(r,card.tex,p<RingSix?EQUIP_NAT_CARD[mugman][p]:EQUIP_NAT_RING[p-RingSix],x,y,plain);
}
void check(SDL_Renderer* r,int id,float x,float y,SDL_Color c){piece(r,card.tex,EQUIP_NAT_CHECK[id],x,y,c);}
void icon(SDL_Renderer* r,int frame,bool back,float x,float y,float zoom,Uint8 alpha){
    const int i=frame-EQUIP_NAT_FIRST;
    if(i>=0 && i<EQUIP_NAT_ICONS)piece(r,icons.tex,EQUIP_NAT_ICON[back][i],x,y,{255,255,255,alpha},zoom);
}
void super_icon(SDL_Renderer* r,int frame,float x,float y,Uint8 alpha){
    piece(r,icons.tex,EQUIP_NAT_SUPER[frame-EQUIP_NAT_SUPER_FIRST],x,y,{255,255,255,alpha});
}
bool text(SDL_Renderer* r,int font,const char* s,float x,float y,float size,SDL_Color c,bool centered){
    const EquipFace* face=nullptr;
    for(const auto& f:EQUIP_NAT_FACES)if(f.font==font && f.size==size)face=&f;
    if(!face || !icons.tex || !s)return false;
    int lines=1;
    for(const char* q=s;*q;++q){
        if(*q=='\n')++lines;
        else if(!find(*face,*q))return false;
    }
    float base=y-(lines-1)*.5f*face->line+face->base;
    auto* t=icons.tex;
    t->color=c;
    for(;;base+=face->line){
        const char* end=strchr(s,'\n');
        if(!end)end=s+strlen(s);
        float wide=0;
        for(const char* q=s;q<end;++q)wide+=find(*face,*q)->advance;
        float pen=(x+r->ox)*sx-(centered?wide*.5f:0.f);
        const int row=whole((base+r->oy)*sy);
        for(;s<end;++s){
            const auto& g=*find(*face,*s);
            const int halves=whole(pen*2.f),k=halves&1;
            if(g.w[k])put(r,t,g.u[k],g.v[k],g.w[k],g.h,(halves>>1)+g.dx[k],row+g.dy,g.w[k],g.h);
            pen+=g.advance;
        }
        if(!*end)break;
        s=end+1;
    }
    t->color={255,255,255,255};
    return true;
}
}
