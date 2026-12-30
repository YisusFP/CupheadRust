// GE por software: sprites y tiras con T8 en bloques, bilineal, mezcla del PSP. Cuenta pixeles por tipo.
#include <pspgu.h>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <vector>
#include "ge.h"
uint32_t fb[272][512];Cost cost,bySprite;
static unsigned char pool[1<<22];static size_t used;
void* sceGuGetMemory(int n){used=(used+15)&~15ul;void*p=pool+used;used+=n;if(used>sizeof pool)abort();return p;}
int sceGuCheckList(){return 0;}int sceGuFinish(){return 0;}int sceGuSync(int,int){return 0;}void sceGuStart(int,void*){used=0;}
static bool blendOn=true,texOn=true;static int src=2,dstf=3,psm=5,fx=0,tcc=1;static uint32_t clearC;static const uint32_t*clut;static const unsigned char*tex;static int tw,th,tbw;
void sceGuEnable(int k){if(k==GU_BLEND)blendOn=true;if(k==GU_TEXTURE_2D)texOn=true;}
void sceGuDisable(int k){if(k==GU_BLEND)blendOn=false;if(k==GU_TEXTURE_2D)texOn=false;}
void sceGuBlendFunc(int,int s,int d,unsigned,unsigned){src=s;dstf=d;}
void sceGuTexMode(int p,int,int,int){psm=p;}void sceGuTexFunc(int f,int t){fx=f;tcc=t;}
void sceGuClutLoad(int,const void*p){clut=(const uint32_t*)p;}
#include <map>
#include <string>
static std::map<const void*,std::string> names;void ge_name(const void*p,const char*n,bool c){names[p]=std::string(c?"+ ":"- ")+n;}
extern const char* curTex;
void sceGuTexImage(int,int w,int h,int b,const void*p){tex=(const unsigned char*)p;tw=w;th=h;tbw=b;static std::map<std::string,int> keepn;curTex=keepn.emplace(names[p],0).first->first.c_str();}
void sceGuClearColor(unsigned c){clearC=c;}void sceGuClear(int){if(keep)for(auto&r:fb)for(int i=0;i<480;i++)r[i]=clearC;}
void* sceGuSwapBuffers(){return nullptr;}
// cache de texturas aproximada: 64 lineas de 128 B (bloques de 16x8), LRU.
static uintptr_t line[64];static unsigned st[64],tk;
static inline void touch(const void*p){uintptr_t a=(uintptr_t)p>>7;static uintptr_t last,l2;if(a==last)return;if(a==l2){l2=last;last=a;return;}l2=last;last=a;int o=0;for(int i=0;i<64;i++){if(line[i]==a){st[i]=++tk;return;}if(st[i]<st[o])o=i;}line[o]=a;st[o]=++tk;++cost.texblocks;}
static bool cerca=false;void sceGuTexFilter(int a,int){cerca=a==GU_NEAREST;}
// DXT con el orden del GE: primero los indices y luego los dos colores (y en DXT5, detras, el alfa igual).
static uint32_t dxt(const unsigned char*b,int x,int y,bool alfa){
 unsigned a=b[4]|b[5]<<8,c=b[6]|b[7]<<8;int k=b[y]>>(2*x)&3;auto ex=[](unsigned v,int n){return n==0?(v>>8&0xf8):n==1?(v>>3&0xfc):(v<<3&0xf8);};
 uint32_t o=0;for(int n=0;n<3;++n){int p=ex(a,n),q=ex(c,n);int v=k==0?p:k==1?q:a>c?(k==2?(2*p+q)/3:(2*q+p)/3):(k==2?(p+q)/2:0);o|=(uint32_t)v<<(8*n);}
 int A=255;if(!alfa){if(a<=c&&k==3)A=0;}else{uint64_t d=0;memcpy(&d,b+8,6);int i=d>>(3*(4*y+x))&7,h=b[14],l=b[15];A=i==0?h:i==1?l:h>l?((8-i)*h+(i-1)*l)/7:i<6?((6-i)*h+(i-1)*l)/5:i==6?0:255;}
 return o|(uint32_t)A<<24;}
static bool repite=false;void sceGuTexWrap(int a,int){repite=a==GU_REPEAT;}
static inline uint32_t texel(int x,int y){if(repite){x&=tw-1;y&=th-1;}x=std::clamp(x,0,tw-1);y=std::clamp(y,0,th-1);
 if(psm==GU_PSM_T4){auto*p=tex+(y/8)*tbw*4+(x/32)*128+(y%8)*16+x%32/2;touch(p);return clut[x&1?*p>>4:*p&15];}
 if(psm==GU_PSM_DXT1||psm==GU_PSM_DXT5){int n=psm==GU_PSM_DXT5?16:8;auto*p=tex+(y/4*(tbw/4)+x/4)*n;touch(p);return dxt(p,x&3,y&3,n==16);}
 if(psm==GU_PSM_8888){auto*p=(const uint32_t*)tex+y*tbw+x;touch(p);return *p;}
 auto*p=tex+(y/8)*tbw*8+(x/16)*128+(y%8)*16+x%16;touch(p);return clut[*p];}
static uint32_t sample(float u,float v){if(cerca)return texel((int)floorf(u),(int)floorf(v));int U=(int)floorf(u*16-8+.004f),V=(int)floorf(v*16-8+.004f);int x=U>>4,y=V>>4,a=U&15,b=V&15;
 uint32_t c[4]={texel(x,y),texel(x+1,y),texel(x,y+1),texel(x+1,y+1)};uint32_t o=0;for(int k=0;k<32;k+=8){int q[4];for(int i=0;i<4;i++)q[i]=(c[i]>>k)&255;
 int t=(q[0]*(16-a)+q[1]*a),w=(q[2]*(16-a)+q[3]*a);o|=(uint32_t)((t*(16-b)+w*b)>>8)<<k;}return o;}
std::vector<std::vector<unsigned char>> maps;bool wantMaps=false;
// PANTALLA565=1: el bufer guarda 5, 6 y 5 bits, como el del juego. Sin eso, los degradados se ven mejor de lo que son.
static const bool c565=getenv("PANTALLA565");
static uint32_t guarda(uint32_t c){if(!c565)return c;unsigned r=c>>3&31,g=c>>10&63,b=c>>19&31;return 0xff000000|(r<<3|r>>2)|(g<<2|g>>4)<<8|(b<<3|b>>2)<<16;}
static void put(int x,int y,uint32_t c){if(wantMaps){int a=c>>24;maps.back()[y*480+x]=!blendOn?3:a<=2?1:a>=252&&dstf!=GU_FIX?3:2;}auto&d=fb[y][x];int A=c>>24;++cost.px;++bySprite.px;if(!blendOn){++cost.noblend;d=guarda(c|0xff000000);return;}
 if(!A){++cost.empty;++bySprite.empty;}else if(A==255){++cost.opaque;++bySprite.opaque;}
 int db=dstf==GU_FIX?255:255-A;const bool mul=src==GU_OTHER_COLOR&&dstf==GU_FIX,scr=src==GU_FIX&&dstf==GU_ONE_MINUS_OTHER_COLOR;uint32_t o=0xff000000;for(int k=0;k<24;k+=8){int s=(c>>k)&255,t=(d>>k)&255;int r=mul?(s*2+1)*(t*2+1)>>10:scr?((s*2+1)*511>>10)+((t*2+1)*((255-s)*2+1)>>10):src==GU_FIX&&dstf==GU_SRC_ALPHA?((s*2+1)*511>>10)+((t*2+1)*(A*2+1)>>10):((s*2+1)*(A*2+1)>>10)+((t*2+1)*(db*2+1)>>10);o|=(uint32_t)std::min(r,255)<<k;}d=guarda(o);}
static uint32_t mod(uint32_t a,uint32_t b){if(!tcc)a|=0xff000000;if(b==0xffffffff)return a;uint32_t o=0;for(int k=0;k<32;k+=8)o|=((((a>>k)&255)*(((b>>k)&255)+1))>>8)<<k;return o;}
struct V{float u,v;uint32_t c;float x,y,z;};struct S{uint32_t c;float x,y,z;};
static const bool exacto=getenv("EXACTO");
static float q4(float a){if(exacto)return a;return floorf(a*16+.5f)/16;}
static void quad(const V&a,const V&b,bool t){float x0=q4(a.x),x1=q4(b.x),y0=q4(a.y),y1=q4(b.y);if(x1<=x0||y1<=y0)return;++cost.sprites;
 int X0=std::max(0,(int)ceilf(x0-.5f)),X1=std::min(480,(int)ceilf(x1-.5f)),Y0=std::max(0,(int)ceilf(y0-.5f)),Y1=std::min(272,(int)ceilf(y1-.5f));
 float du=(b.u-a.u)/(x1-x0),dv=(b.v-a.v)/(y1-y0);
 for(int y=Y0;y<Y1;y++)for(int x=X0;x<X1;x++){uint32_t c=b.c;if(t)c=mod(sample(a.u+(x+.5f-x0)*du,a.v+(y+.5f-y0)*dv),b.c);put(x,y,c);}}
static void tri(const V*p,bool t){const double d=((double)p[1].x-p[0].x)*((double)p[2].y-p[0].y)-((double)p[2].x-p[0].x)*((double)p[1].y-p[0].y);if(!d)return;++cost.sprites;
 int X0=std::max(0.f,floorf(std::min({p[0].x,p[1].x,p[2].x}))),X1=std::min(479.f,ceilf(std::max({p[0].x,p[1].x,p[2].x}))),Y0=std::max(0.f,floorf(std::min({p[0].y,p[1].y,p[2].y}))),Y1=std::min(271.f,ceilf(std::max({p[0].y,p[1].y,p[2].y})));
 auto edge=[&](const V&a,const V&b,float x,float y,bool&ok){double e=((double)b.x-a.x)*(y-a.y)-((double)b.y-a.y)*(x-a.x);if(d<0)e=-e;if(e<0)ok=false;if(e==0){float ex=b.x-a.x,ey=b.y-a.y;if(d<0)ex=-ex,ey=-ey;if(!(ey<0||(ey==0&&ex>0)))ok=false;}return e;};
 for(int y=Y0;y<=Y1;y++)for(int x=X0;x<=X1;x++){bool ok=true;double w2=edge(p[0],p[1],x+.5f,y+.5f,ok),w0=edge(p[1],p[2],x+.5f,y+.5f,ok),w1=edge(p[2],p[0],x+.5f,y+.5f,ok);if(!ok)continue;double k=fabs(d);
  uint32_t c=p[2].c;if(p[0].c!=c||p[1].c!=c){c=0;for(int b=0;b<32;b+=8)c|=(uint32_t)std::min(255.,(((p[0].c>>b)&255)*w0+((p[1].c>>b)&255)*w1+((p[2].c>>b)&255)*w2)/k+.5)<<b;}
  if(t)c=mod(sample((p[0].u*w0+p[1].u*w1+p[2].u*w2)/k,(p[0].v*w0+p[1].v*w1+p[2].v*w2)/k),c);put(x,y,c);}}
std::vector<DrawRec> recs;const char* curTex="";bool keep=false;
void sceGuDrawArray(int prim,int flags,int n,const void*,const void*data){
 ++cost.calls;if(!keep)return;bySprite={};bool t=flags&GU_TEXTURE_32BITF;static std::vector<V> v;v.resize(n);if(wantMaps)maps.emplace_back(480*272,0);
 for(int i=0;i<n;i++)if(t)v[i]=((const V*)data)[i];else{auto&s=((const S*)data)[i];v[i]={0,0,s.c,s.x,s.y,s.z};}
 if(!t)texOn=false; unsigned tb=cost.texblocks;
 if(prim==GU_SPRITES)for(int i=0;i+1<n;i+=2)quad(v[i],v[i+1],t);
 else if(prim==GU_TRIANGLES)for(int i=0;i+2<n;i+=3)tri(&v[i],t);
 else if(prim==GU_TRIANGLE_STRIP)for(int i=0;i+2<n;i++)tri(&v[i],t);
 if(keep){DrawRec r;r.c=bySprite;r.c.texblocks=cost.texblocks-tb;r.tex=t?curTex:"(liso)";r.prim=prim;r.x0=r.y0=1e9;r.x1=r.y1=-1e9;for(auto&q:v){r.x0=std::min(r.x0,q.x);r.x1=std::max(r.x1,q.x);r.y0=std::min(r.y0,q.y);r.y1=std::max(r.y1,q.y);}recs.push_back(r);}
}
