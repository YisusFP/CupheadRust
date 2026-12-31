#pragma once
// Lineas de velocidad y destellos blancos de los Super Arts II y III, sin textura: super_format.h. Lo incluye
// gu_backend.cpp. Con hojas gastarian ocho de las 52 que caben; asi el GE solo pinta lo que se ve.
#include "super_format.h"
namespace super_shapes {
// Una tira de triangulos que salta lo que queda fuera de la pantalla.
struct Strip {
    Solid* out;
    int n=0;
    bool open=false;
    static bool hidden(float x0,float x1,float x2,float x3,float y0,float y1,float y2,float y3){
        return std::max(std::max(x0,x1),std::max(x2,x3))<0 || std::min(std::min(x0,x1),std::min(x2,x3))>480 ||
               std::max(std::max(y0,y1),std::max(y2,y3))<0 || std::min(std::min(y0,y1),std::min(y2,y3))>272;
    }
    void pair(const Solid& a,const Solid& b){out[n++]=a;out[n++]=b;}
    void quad(const Solid& a,const Solid& b,const Solid& c,const Solid& d){
        if(hidden(a.x,b.x,c.x,d.x,a.y,b.y,c.y,d.y)){open=false;return;}
        if(!open){
            if(n){out[n]=out[n-1];++n;out[n++]=a;}
            pair(a,b);
            open=true;
        }
        pair(c,d);
    }
};
// Borde: distancia al contorno en pixeles y parte de la opacidad que queda ahi. Medido en los originales a 3/8.
// Empieza un poco dentro: las filas del relleno se redondean y si no quedaria algun pixel sin pintar entre los dos.
struct Ring {float at,left;};
constexpr Ring glow[]={{-.2f,.78f},{1.3f,.43f},{3.2f,.18f},{6,0}};
constexpr Ring edge[]={{-.1f,.6f},{.9f,0}};
// Con la camara inclinada (gu_tilt), un vertice que ya va en pixeles de la consola.
static Solid lean_panel(const SDL_Renderer* r,Solid v){
    if(!r->tilt)return v;
    float x=v.x/sx,y=v.y/sy;
    lean(r,x,y);
    v.x=x*sx;v.y=y*sy;
    return v;
}
}
void psp_super_shapes(SDL_Renderer* r,const SuperFrame& f,float x,float y,float kx,float ky,float alpha){
    using namespace super_shapes;
    if(alpha<=.01f || !f.count)return;
    PERF_PROF(PROF_PRIM);
    const SuperTables& t=psp_super_tables();
    if(r->upside_down){y=720-y;ky=-ky;}
    const float ax=kx*sx*.25f,ay=ky*sy*.25f,bx=(x+r->ox)*sx,by=(y+r->oy)*sy;
    const float ux=(kx<0?-1.f:1.f)/60,uy=(ky<0?-1.f:1.f)/60;
    // Lo mas que puede ocupar: cada fila salta como mucho una vez.
    const bool lines=t.shapes[f.first].a<255;
    const Ring* rings=lines?edge:glow;
    const int bands=lines?1:3;
    int most=0;
    for(int k=0;k<f.count;++k){
        const auto& s=t.shapes[f.first+k];
        for(int i=0;i<s.strips;++i)most+=3*t.strips[s.strip+i].count+2;
        for(int i=0;i<s.loops;++i)most+=bands*(3*t.loops[s.loop+i].count+5);
    }
    if(occ::mode==occ::Group)occ::flush();
    if(sceGuCheckList()>int(sizeof(commands)-2048-most*sizeof(Solid)))gu_flush();
    Strip strip{(Solid*)sceGuGetMemory(most*sizeof(Solid))};
    for(int k=0;k<f.count;++k){
        const auto& s=t.shapes[f.first+k];
        const float a=s.a*alpha;
        const uint32_t rgb=GU_RGBA(s.r,s.g,s.b,0),full=rgb|uint32_t(a)<<24;
        for(int i=0;i<s.strips;++i){
            const auto& run=t.strips[s.strip+i];
            const SuperRow* row=t.rows+run.first;
            const auto side=[&](int j,int v)->Solid{return lean_panel(r,{full,bx+v*ax,by+row[j].y*ay,0});};
            Solid p=side(0,row[0].left),q=side(0,row[0].right);
            strip.open=false;
            for(int j=1;j<run.count;++j){
                const Solid c=side(j,row[j].left),d=side(j,row[j].right);
                strip.quad(p,q,c,d);
                p=c;q=d;
            }
        }
        for(int i=0;i<s.loops;++i){
            const auto& run=t.loops[s.loop+i];
            const SuperPoint* at=t.points+run.first;
            for(int b=0;b<bands;++b){
                const Ring in=rings[b],out=rings[b+1];
                const uint32_t c0=rgb|uint32_t(a*in.left)<<24,c1=rgb|uint32_t(a*out.left)<<24;
                const auto spot=[&](const SuperPoint& p,float d,uint32_t c)->Solid{
                    return lean_panel(r,{c,bx+p.x*ax+p.nx*ux*d,by+p.y*ay+p.ny*uy*d,0});
                };
                Solid p=spot(at[run.count-1],in.at,c0),q=spot(at[run.count-1],out.at,c1);
                strip.open=false;
                for(int j=0;j<run.count;++j){
                    const Solid c=spot(at[j],in.at,c0),d=spot(at[j],out.at,c1);
                    strip.quad(p,q,c,d);
                    p=c;q=d;
                }
            }
        }
    }
    if(!strip.n)return;
    blend(SDL_BLENDMODE_BLEND);
    sceGuDisable(GU_TEXTURE_2D);
    ++perf::frame.calls;
    sceGuDrawArray(GU_TRIANGLE_STRIP,GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,strip.n,nullptr,strip.out);
    sceGuEnable(GU_TEXTURE_2D);
}
