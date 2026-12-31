#pragma once
// Recorte de lo que no se ve, incluido solo por gu_backend.cpp.
//
// El limite en los niveles con muchas capas es el GE: cada pantalla completa de sprites cuesta ~1.7 ms a
// 95 MHz de bus y el bosque pintaba 7.5 por cuadro, de las que solo se ven 1.3. Una lista de sprites se
// recorre del ultimo al primero con una rejilla de 16x16: se omiten las celdas vacias de cada uno y las
// que tapa por completo otro sprite opaco posterior. Lo que queda se dibuja igual, en el mismo orden.
//
// El GE debe empezar pronto, porque pinta mientras la CPU prepara el resto. Hay dos formas de usarlo:
//  - Capas (bosque y arbol): el decorado es una tabla fija. Se anota entero, se resuelve (~1 ms) y luego
//    cada pieza se dibuja en su turno, entre enemigos y jugador (gu_layers_*).
//  - Grupos (jefes): los sprites grandes seguidos, casi siempre el fondo, esperan juntos. Se mandan al
//    llegar uno pequeno o cuando hay que descomprimir una hoja. Con gu_group_hold / gu_hold_group esperan todos.
//
// cover (cover.bin, pack_cover.py): por cada celda de 8x8 texeles de la hoja, un bit "tiene algo" y otro
// "toda opaca". Sin ese dato la hoja se considera llena y translucida: se dibuja y no tapa a nadie.
namespace occ {
constexpr int cell=16,cols=480/cell,rows=272/cell;
constexpr uint32_t everyCol=(1u<<cols)-1;
constexpr float groupArea=4096.f; // Pixeles de panel desde los que compensa esperar.

struct Page {const void* image; const uint32_t* palette; const Cover* cover; int tw,th; unsigned serial;};
// Un decorado girado siempre tiene el mismo giro y tamano: al cargar se anota que celdas de su caja en
// pantalla tienen algo y cuales tapan. En la partida se resuelve igual que uno recto.
struct Baked {const SDL_Texture* tex; float w,h,su,sv; Cover cover;};
enum Kind:uint8_t {Sprite,Clear,Flat,Rotated,Strips};
struct Item {
    float x0,y0,x1,y1,u0,v0,u1,v1; // Con vertices propios: su caja.
    uint32_t color;
    Page page;                     // image nula: sin textura, o por enlazar (capas).
    SDL_Texture* tex;              // Capas: la hoja se enlaza al dibujar.
    int16_t top,bottom;            // y las filas de texeles que se van a leer.
    int16_t id,extra;              // Capas: pieza del decorado. extra: vertices en points.
    int16_t vis;                   // filas en el deposito, -1: entero, -2: tapado
    uint8_t kind,mode,first,last,count;
    const Baked* baked;            // Capas: decorado girado ya convertido, o nulo.
};
constexpr int maxItems=128,maxExtra=640,maxRows=1024;
struct Point {float x,y,u,v; uint32_t color;};
static Item items[maxItems];
static Point points[maxExtra];
static uint32_t visible[maxRows];
static int itemCount,pointCount,cursor,layerId,smalls;
enum Mode {Off,Record,Group};
static Mode mode=Off;
static bool emitting,full;
static bool held;          // Grupos: los pequenos tambien esperan (gu_group_hold / gu_hold_group).
static bool enabled=true;  // Opciones: comparar con y sin recorte.
static Page current;       // Grupos: ultima hoja que pidio cache_bind.
static unsigned sentSerial;

static uint32_t span(int a,int b){return (everyCol>>(cols-1-b)) & (everyCol<<a);}
// Que celdas de textura pisa cada columna de pantalla, y al reves: de un tramo de celdas seguidas salen de
// una vez las columnas que caen dentro. Una fila tiene pocos tramos y hasta 30 columnas.
struct Columns {
    uint8_t from[66],to[66]; // Orden de textura: primera columna que empieza en k o despues; cuantas acaban en k o antes.
    uint32_t region[2];
    int c0,c1;
    bool flipped;
    __attribute__((optimize("no-tree-loop-distribute-patterns"))) // Tramos de uno o dos bytes: sin memset.
    void build(int a,int b,int at,int step,int lo,int hi,int reach,int last){
        c0=a;c1=b;flipped=step<0;
        if(flipped){at+=step*(b-a+1);step=-step;}
        const auto clamp=[last](int v){return v<0?0:v>last?last:v;};
        const int n=b-a+1;
        int f=0,g=0,first=0;
        for(int j=0;j<n;++j,at+=step){
            const int ta=clamp((std::max(lo,at)-reach)>>19),tb=clamp((std::min(hi,at+step)+reach)>>19);
            if(!j)first=f=g=ta;
            while(f<=ta)from[f++]=uint8_t(j);
            while(g<tb)to[g++]=uint8_t(j);
        }
        const int end=clamp((std::min(hi,at)+reach)>>19);
        while(f<=end+1)from[f++]=uint8_t(n);
        to[end]=uint8_t(n);
        const uint32_t head=0xffffffffu<<(first&31),tail=0xffffffffu>>(31-(end&31));
        region[0]=region[1]=0;
        if((first>>5)==(end>>5))region[first>>5]=head&tail;
        else{region[0]=head;region[1]=tail;}
    }
    // Columnas cuyas celdas estan todas en bits, que solo tiene celdas de region.
    uint32_t inside(uint32_t w0,uint32_t w1)const{
        uint32_t out=0;
        while(w0|w1){
            int a,b;
            if(w0){
                a=__builtin_ctz(w0);
                const uint32_t rest=~(w0>>a);
                b=a+(rest?__builtin_ctz(rest):32);
                if(b>=32){
                    const uint32_t more=~w1;
                    b=32+(more?__builtin_ctz(more):32);
                    w0=0;w1=b<64?w1&(0xffffffffu<<(b-32)):0;
                }else w0&=0xffffffffu<<b;
            }else{
                a=__builtin_ctz(w1);
                const uint32_t rest=~(w1>>a);
                b=a+(rest?__builtin_ctz(rest):32);
                if(b>32)b=32;
                w1=b<32?w1&(0xffffffffu<<b):0;
                a+=32;b+=32;
            }
            const int j=from[a],k=to[b-1]-1;
            if(j<=k)out|=flipped?span(c1-k,c1-j):span(c0+j,c0+k);
        }
        return out;
    }
};

// Giro: coordenadas (s,t) dentro del sprite, 0..1 entre sus bordes, de un punto de la pantalla.
struct Turn {
    float x,y,sx,sy,tx,ty,u,v,du,dv;
    explicit Turn(const Item& it){
        const auto* p=points+it.extra; // bit 0: u, bit 1: v
        const float ax=p[1].x-p[0].x,ay=p[1].y-p[0].y,bx=p[2].x-p[0].x,by=p[2].y-p[0].y;
        // Inversa completa: 480x272 no escala igual en x y en y, y los lados dejan de ser perpendiculares.
        const float det=ax*by-ay*bx,k=fabsf(det)>1e-6f?1.f/det:0.f;
        x=p[0].x;y=p[0].y;sx=by*k;sy=-bx*k;tx=-ay*k;ty=ax*k;
        u=p[0].u;v=p[0].v;du=p[1].u-u;dv=p[2].v-v;
    }
    float s(float px,float py)const{return (px-x)*sx+(py-y)*sy;}
    float t(float px,float py)const{return (px-x)*tx+(py-y)*ty;}
};
static constexpr float turnedArea=2048.f; // Las balas giradas van enteras.

// La CPU es el limite en el bosque: por fila se calcula que columnas toca el sprite y dentro se avanza en
// coma fija 16.16, sin volver a transformar cada celda.
static bool solve_turned(Item& it,uint32_t* covered,int c0,int c1,int r0,int r1,uint32_t* vis){
    const auto& page=it.page;
    const Cover* cover=page.cover;
    const Turn turn(it);
    const bool solid=(points[it.extra].color>>24)>=252 && it.mode<SDL_BLENDMODE_ADD;
    constexpr float half=cell*.5f,one=65536.f;
    const float es=half*(fabsf(turn.sx)+fabsf(turn.sy)),et=half*(fabsf(turn.tx)+fabsf(turn.ty));
    const float ds=turn.sx*cell,dt=turn.tx*cell;
    const bool flatS=fabsf(ds)<1e-5f,flatT=fabsf(dt)<1e-5f;
    const float is=flatS?0.f:1.f/ds,itt=flatT?0.f:1.f/dt;
    // Evitar overflow en trunc.w.s (FPU Exception IUV en MIPS) si un sprite girado queda casi plano.
    if(cover && !(fabsf(turn.du)*es<=256.f && fabsf(turn.dv)*et<=256.f &&
                  fabsf(ds*turn.du)<=512.f && fabsf(dt*turn.dv)<=512.f))
        cover=nullptr;
    const int eu=cover?int((fabsf(turn.du)*es+.6f)*one)+64:0,ev=cover?int((fabsf(turn.dv)*et+.6f)*one)+64:0;
    const int stepU=cover?int(ds*turn.du*one):0,stepV=cover?int(dt*turn.dv*one):0;
    const int lastU=(page.tw-1)>>3,lastV=(page.th-1)>>3;
    const uint32_t reach=span(c0,c1);
    bool any=false;
    for(int r=r0;r<=r1;++r){
        uint32_t show=reach&~covered[r];
        vis[r-r0]=0;
        if(!show)continue;
        // s y t en el centro de la columna 0; a..b: columnas donde la celda toca el sprite; e..f: donde cabe entera.
        const float y=r*cell+half,s=turn.s(half,y),t=turn.t(half,y);
        float a=0,b=cols-1,e=0,f=cols-1;
        const auto limit=[&](float at,float inv,bool flat,float extra){
            if(flat){
                if(at+extra<=0 || at-extra>=1)b=-1;
                if(at-extra<0 || at+extra>1)f=-1;
                return;
            }
            float lo=(-extra-at)*inv,hi=(1.f+extra-at)*inv;
            if(lo>hi)std::swap(lo,hi);
            a=std::max(a,lo-.01f);b=std::min(b,hi+.01f);
            lo=(extra-at)*inv;hi=(1.f-extra-at)*inv;
            if(inv<0)std::swap(lo,hi);
            e=std::max(e,lo+.01f);f=std::min(f,hi-.01f);
        };
        limit(s,is,flatS,es);limit(t,itt,flatT,et);
        if(a>b)continue;
        const int ca=int(a)+(a>float(int(a))),cb=int(b);
        if(ca>cb)continue;
        show&=span(ca,cb);
        if(cover && show){
            const int first=__builtin_ctz(show);
            int u=int((turn.u+s*turn.du)*one)+first*stepU,v=int((turn.v+t*turn.dv)*one)+first*stepV,at=first;
            uint32_t could=0;
            if(solid && e<=f){
                const int ea=int(e)+(e>float(int(e))),eb=int(f);
                if(ea<=eb)could=span(ea,eb);
            }
            for(uint32_t m=show;m;m&=m-1){
                const int c=__builtin_ctz(m);
                for(;at<c;++at){u+=stepU;v+=stepV;}
                int ua=(u-eu)>>19,ub=(u+eu)>>19,va=(v-ev)>>19,vb=(v+ev)>>19;
                if(ua<0)ua=0;
                if(ub<0)ub=0;
                if(va<0)va=0;
                if(vb<0)vb=0;
                if(ua>lastU)ua=lastU;
                if(ub>lastU)ub=lastU;
                if(va>lastV)va=lastV;
                if(vb>lastV)vb=lastV;
                const int w=ua>>5;
                const uint32_t head=0xffffffffu<<(ua&31),tail=0xffffffffu>>(31-(ub&31));
                uint32_t some=0,full=0xffffffffu;
                if((ub>>5)==w){
                    const uint32_t lo=head&tail;
                    for(int k=va;k<=vb;++k){some|=cover->some[k][w];full&=cover->full[k][w];}
                    some&=lo;full|=~lo;
                }else{
                    for(int k=va;k<=vb;++k){
                        some|=(cover->some[k][0]&head)|(cover->some[k][1]&tail);
                        full&=(cover->full[k][0]|~head)&(cover->full[k][1]|~tail);
                    }
                }
                if(!some)show&=~(1u<<c);
                else if((could>>c)&1 && full==0xffffffffu)covered[r]|=1u<<c;
            }
        }
        vis[r-r0]=show;
        any|=show!=0;
    }
    return any;
}

static void solve(){
    uint32_t covered[rows]={};
    int used=0;
    for(int k=itemCount-1;k>=0;--k){
        auto& it=items[k];
        it.vis=-1;
        float x0=it.x0,x1=it.x1,y0=it.y0,y1=it.y1;
        if(x0<0)x0=0;
        if(y0<0)y0=0;
        if(x1>480)x1=480;
        if(y1>272)y1=272;
        if(x1<=x0 || y1<=y0){it.vis=-2;continue;}
        const int c0=int(x0)/cell,r0=int(y0)/cell;
        const int c1=std::min(cols-1,int(x1-.01f)/cell),r1=std::min(rows-1,int(y1-.01f)/cell);
        if(c1<c0 || r1<r0){it.vis=-2;continue;}
        const uint32_t reach=span(c0,c1);
        uint32_t left=0;
        for(int r=r0;r<=r1;++r)left|=reach&~covered[r];
        if(!left){it.vis=-2;continue;}
        const Baked* baked=it.kind==Rotated && (x1-x0)*(y1-y0)>=turnedArea?it.baked:nullptr;
        if(it.kind==Rotated && !baked && (x1-x0)*(y1-y0)>=turnedArea && used+(r1-r0+1)<=maxRows){
            if(solve_turned(it,covered,c0,c1,r0,r1,visible+used)){
                it.vis=int16_t(used);
                it.first=uint8_t(r0);it.last=uint8_t(r1);
                used+=r1-r0+1;
            }else it.vis=-2;
            continue;
        }
        if(it.kind>=Rotated && !baked)continue; // Ni tapan ni se trocean.
        const bool solid=(it.color>>24)>=252 && it.mode<SDL_BLENDMODE_ADD;
        const Cover* cover=baked?&baked->cover:it.page.cover;
        // Celdas que el rectangulo ocupa enteras.
        const int f0=(int(x0)+cell-1+(x0>float(int(x0))))/cell,f1=int(x1)/cell-1;
        const uint32_t inside=f1>=f0?span(f0,f1):0;
        if(it.kind!=Sprite && !baked){
            if(solid || it.mode==SDL_BLENDMODE_NONE)
                for(int r=r0;r<=r1;++r)if(r*cell>=y0 && (r+1)*cell<=y1)covered[r]|=inside;
            continue; // Un color liso no cuesta textura: entero.
        }
        if(it.mode==SDL_BLENDMODE_NONE && !baked){
            for(int r=r0;r<=r1;++r)if(r*cell>=y0 && (r+1)*cell<=y1)covered[r]|=inside;
        }
        // Un sprite pequeno sale mas barato entero.
        const bool tiny=(x1-x0)*(y1-y0)<1024.f;
        if(tiny && !(cover && solid && inside))continue;
        if(used+(r1-r0+1)>maxRows)continue;
        uint32_t* vis=visible+used;
        Columns col;
        // Texeles en coma fija 16.16: cada celda de pantalla avanza lo mismo en la hoja.
        // Si el sprite esta aplastado a una franja sub-pixel (ej. rodillos de Ranas), du/dv puede
        // dispararse y desbordar int32 en trunc.w.s (FPU Exception IUV en PSP): dibujarlo entero.
        constexpr float one=65536.f;
        if(!baked && (it.x1-it.x0<.25f || it.y1-it.y0<.25f))continue;
        const float du=baked?baked->su:(it.u1-it.u0)/(it.x1-it.x0),dv=baked?baked->sv:(it.v1-it.v0)/(it.y1-it.y0);
        if(!(fabsf(du)<=32.f && fabsf(dv)<=32.f))continue;
        const float u0=baked?0.f:it.u0,v0=baked?0.f:it.v0;
        const int reachU=baked?64:39400; // 0,6 texeles: lo que alcanza el filtro bilineal.
        const int lastU=baked?63:(it.page.tw-1)>>3,lastV=baked?63:(it.page.th-1)>>3;
        const int stepU=int(cell*du*one),stepV=int(cell*dv*one);
        int baseV=0,minV=0,maxV=0;
        if(cover){
            int lo=int((u0+(x0-it.x0)*du)*one),hi=int((u0+(x1-it.x0)*du)*one);
            if(lo>hi)std::swap(lo,hi);
            col.build(c0,c1,int((u0+(c0*cell-it.x0)*du)*one),stepU,lo,hi,reachU,lastU);
            baseV=int((v0+(r0*cell-it.y0)*dv)*one);
            minV=int((v0+(y0-it.y0)*dv)*one);maxV=int((v0+(y1-it.y0)*dv)*one);
            if(minV>maxV)std::swap(minV,maxV);
        }
        bool whole=true,any=false;
        for(int r=r0;r<=r1;++r,baseV+=stepV){
            uint32_t open=reach&~covered[r],show=open;
            if(cover && open){
                const int next=baseV+stepV;
                int va=(std::max(minV,std::min(baseV,next))-reachU)>>19,vb=(std::min(maxV,std::max(baseV,next))+reachU)>>19;
                if(va<0)va=0;
                if(vb<0)vb=0;
                if(va>lastV)va=lastV;
                if(vb>lastV)vb=lastV;
                uint32_t some[2]={},full[2]={0xffffffffu,0xffffffffu};
                for(int t=va;t<=vb;++t){
                    some[0]|=cover->some[t][0];some[1]|=cover->some[t][1];
                    full[0]&=cover->full[t][0];full[1]&=cover->full[t][1];
                }
                const bool edge=!(r*cell>=y0 && (r+1)*cell<=y1);
                const uint32_t could=solid && !edge?inside:0;
                const uint32_t blank0=col.region[0]&~some[0],blank1=col.region[1]&~some[1];
                if(blank0|blank1)show&=~col.inside(blank0,blank1);
                if(const uint32_t m=could&show)covered[r]|=m&col.inside(col.region[0]&full[0],col.region[1]&full[1]);
            }
            vis[r-r0]=show;
            whole&=show==reach;
            any|=show!=0;
        }
        if(!any){it.vis=-2;continue;}
        if(whole || tiny)continue;
        it.vis=int16_t(used);
        it.first=uint8_t(r0);it.last=uint8_t(r1);
        used+=r1-r0+1;
    }
}

static void send_page(const Page& p){
    if(sentSerial==p.serial)return;
    sentSerial=p.serial;
    sceGuClutLoad(32,p.palette);
    sceGuTexImage(0,p.tw,p.th,p.tw,p.image);
}
constexpr int texturedFlags=GU_TEXTURE_32BITF|GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D;
constexpr int flatFlags=GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D;

static Vertex batch[128];
static int batched;
static void send_batch(int prim=GU_SPRITES){
    if(!batched)return;
    const int bytes=batched*sizeof(Vertex);
    auto* out=sceGuGetMemory(bytes);
    memcpy(out,batch,bytes);
    ++perf::frame.calls;
    sceGuDrawArray(prim,texturedFlags,batched,nullptr,out);
    batched=0;
}
// Tiras de 64 px: el GE recorre por filas y su cache de textura es de 8 KB.
static void send_rect(const Item& it,float du,float dv,float x,float y,float x2,float y2){
    const float v=it.v0+(y-it.y0)*dv,v2=y2==it.y1?it.v1:it.v0+(y2-it.y0)*dv;
    const float step=y2-y<=float(cell)?256.f:64.f;
    const bool cut=x2-x>2.f*64.f;
    while(x<x2){
        const float right=cut && x2-x>step?x+step:x2;
        if(batched==int(sizeof batch/sizeof *batch))send_batch();
        batch[batched++]={it.u0+(x-it.x0)*du,v,it.color,x,y,0};
        batch[batched++]={right==it.x1?it.u1:it.u0+(right-it.x0)*du,v2,it.color,right,y2,0};
        x=right;
    }
}

// Un rectangulo de celdas de un sprite girado, recortado contra sus cuatro bordes.
static void send_turned(const Turn& turn,uint32_t color,float x,float y,float x2,float y2){
    struct Corner {float x,y,s,t;} a[8],b[8];
    int n=4;
    a[0]={x,y,turn.s(x,y),turn.t(x,y)};a[1]={x2,y,turn.s(x2,y),turn.t(x2,y)};
    a[2]={x2,y2,turn.s(x2,y2),turn.t(x2,y2)};a[3]={x,y2,turn.s(x,y2),turn.t(x,y2)};
    const auto out=[](const Corner& c){return unsigned(c.s<0)|unsigned(c.s>1)<<1|unsigned(c.t<0)<<2|unsigned(c.t>1)<<3;};
    const unsigned k0=out(a[0]),k1=out(a[1]),k2=out(a[2]),k3=out(a[3]);
    if(k0&k1&k2&k3)return;
    const unsigned crossed=k0|k1|k2|k3;
    for(int side=0;side<4;++side)if(crossed>>side&1){
        const auto inside=[side](const Corner& c){return side==0?c.s:side==1?1.f-c.s:side==2?c.t:1.f-c.t;};
        bool cut=false;
        for(int i=0;i<n;++i)cut|=inside(a[i])<0;
        if(!cut)continue;
        int m=0;
        for(int i=0;i<n;++i){
            const auto &p=a[i],&q=a[i+1==n?0:i+1];
            const float d=inside(p),e=inside(q);
            if(d>=0)b[m++]=p;
            if((d>=0)!=(e>=0)){
                const float k=d/(d-e);
                b[m++]={p.x+(q.x-p.x)*k,p.y+(q.y-p.y)*k,p.s+(q.s-p.s)*k,p.t+(q.t-p.t)*k};
            }
        }
        n=m;
        if(n<3)return;
        memcpy(a,b,n*sizeof(Corner));
    }
    if(batched+3*(n-2)>int(sizeof batch/sizeof *batch))send_batch(GU_TRIANGLES);
    const auto put=[&](const Corner& c){
        batch[batched++]={turn.u+c.s*turn.du,turn.v+c.t*turn.dv,color,c.x,c.y,0};
    };
    for(int i=2;i<n;++i){put(a[0]);put(a[i-1]);put(a[i]);}
}

template<class Out> static void each_rect(const Item& it,Out out){
    uint32_t* vis=visible+it.vis;
    const int n=it.last-it.first+1;
    for(int r=0;r<n;++r)while(vis[r]){
        const int a=__builtin_ctz(vis[r]);
        const uint32_t rest=~(vis[r]>>a);
        const int width=rest?__builtin_ctz(rest):32;
        const uint32_t run=span(a,a+width-1);
        int h=0;
        do{vis[r+h]&=~run;++h;}while(r+h<n && (vis[r+h]&run)==run);
        out(float(a*cell),float((it.first+r)*cell),float((a+width)*cell),float((it.first+r+h)*cell));
    }
}

static void emit(const Item& it){
    if(it.kind==Clear){
        sceGuClearColor(it.color);
        sceGuClear(GU_COLOR_BUFFER_BIT);
        return;
    }
    blend(SDL_BlendMode(it.mode));
    if(it.kind==Flat){
        sceGuDisable(GU_TEXTURE_2D);
        auto* v=(Solid*)sceGuGetMemory(2*sizeof(Solid));
        v[0]={it.color,it.x0,it.y0,0};v[1]={it.color,it.x1,it.y1,0};
        ++perf::frame.calls;
        sceGuDrawArray(GU_SPRITES,flatFlags,2,nullptr,v);
        sceGuEnable(GU_TEXTURE_2D);
        return;
    }
    if(it.kind==Rotated && it.vis>=0){
        const Turn turn(it);
        each_rect(it,[&](float x,float y,float x2,float y2){ // Lo ancho, en tiras de 64 px, como send_rect.
            const float step=x2-x>128.f && y2-y>float(cell)?64.f:480.f;
            for(;x<x2;x+=step)send_turned(turn,it.color,x,y,std::min(x2,x+step),y2);
        });
        send_batch(GU_TRIANGLES);
        return;
    }
    if(it.kind>=Rotated){
        const int n=it.count;
        auto* v=(Vertex*)sceGuGetMemory(n*sizeof(Vertex));
        for(int i=0;i<n;++i){const auto& p=points[it.extra+i];v[i]={p.u,p.v,p.color,p.x,p.y,0};}
        ++perf::frame.calls;
        sceGuDrawArray(it.kind==Rotated?GU_TRIANGLE_STRIP:GU_SPRITES,texturedFlags,n,nullptr,v);
        return;
    }
    const float du=(it.u1-it.u0)/(it.x1-it.x0),dv=(it.v1-it.v0)/(it.y1-it.y0);
    if(it.vis<0){
        float x=it.x0,x2=it.x1;
        if(x2-x>128.f){x=std::max(0.f,x);x2=std::min(480.f,x2);}
        send_rect(it,du,dv,x,it.y0,x2,it.y1);
    }else each_rect(it,[&](float x,float y,float x2,float y2){
        send_rect(it,du,dv,std::max(it.x0,x),std::max(it.y0,y),std::min(it.x1,x2),std::min(it.y1,y2));
    });
    send_batch();
}

// ---- Decorado girado
constexpr int maxBaked=512;
static Baked* bakedRows=nullptr;
static int bakedCount=0,bakedRoom=0,bakedBlock=-1;
static int16_t bakedOf[maxBaked]; // Pieza del decorado -> posicion + 1.
static void drop_baked(){
    if(bakedBlock>=0)sceKernelFreePartitionMemory(bakedBlock);
    bakedBlock=-1;bakedRows=nullptr;bakedCount=bakedRoom=0;
    memset(bakedOf,0,sizeof bakedOf);
}
static void bake(const Item& it,const Cover* cover){
    if(bakedCount>=bakedRoom || !cover || unsigned(it.id)>=unsigned(maxBaked))return;
    auto& out=bakedRows[bakedCount];
    out.tex=it.tex;out.w=it.x1-it.x0;out.h=it.y1-it.y0;
    if(out.w*out.h<turnedArea)return;
    // Celdas de 8 pixeles, o mayores si la caja no cabe en 63.
    out.su=out.w<=504.f?1.f:504.f/out.w;out.sv=out.h<=504.f?1.f:504.f/out.h;
    memset(&out.cover,0,sizeof out.cover);
    const Turn turn(it);
    const int lastU=it.page.tw-1,lastV=it.page.th-1;
    const float hx=4.f/out.su,hy=4.f/out.sv;
    const float es=hx*fabsf(turn.sx)+hy*fabsf(turn.sy),et=hx*fabsf(turn.tx)+hy*fabsf(turn.ty);
    const float eu=fabsf(turn.du)*es+.6f,ev=fabsf(turn.dv)*et+.6f;
    const auto at=[](float v,int last){return std::min(last,std::max(0,int(v)))>>3;};
    for(int r=0;r<64;++r)for(int c=0;c<64;++c){
        const float x=it.x0+(2*c+1)*hx,y=it.y0+(2*r+1)*hy,s=turn.s(x,y),t=turn.t(x,y);
        if(s+es<=0 || s-es>=1 || t+et<=0 || t-et>=1)continue;
        const float u=turn.u+s*turn.du,v=turn.v+t*turn.dv;
        const int ua=at(u-eu,lastU),ub=at(u+eu,lastU),va=at(v-ev,lastV),vb=at(v+ev,lastV);
        bool some=false,full=s-es>=0 && s+es<=1 && t-et>=0 && t+et<=1;
        for(int k=va;k<=vb;++k)for(int j=ua;j<=ub;++j){
            some|=cover->some[k][j>>5]>>(j&31)&1;
            full&=cover->full[k][j>>5]>>(j&31)&1;
        }
        if(some)out.cover.some[r][c>>5]|=1u<<(c&31);
        if(some && full)out.cover.full[r][c>>5]|=1u<<(c&31);
    }
    bakedOf[it.id]=int16_t(++bakedCount);
}
static const Baked* baked_for(const Item& it){
    if(unsigned(it.id)>=unsigned(maxBaked) || !bakedOf[it.id])return nullptr;
    const auto& b=bakedRows[bakedOf[it.id]-1];
    // Otra hoja (fondos lejanos) u otro tamano: se calcula como siempre.
    return b.tex==it.tex && fabsf(it.x1-it.x0-b.w)<.25f && fabsf(it.y1-it.y0-b.h)<.25f?&b:nullptr;
}

static bool room_for(int extra){return itemCount<maxItems && pointCount+extra<=maxExtra;}
static Item& add(Kind kind,float x0,float y0,float x1,float y1,uint32_t color,SDL_BlendMode blending,const Page& page){
    auto& it=items[itemCount++];
    it.x0=x0;it.y0=y0;it.x1=x1;it.y1=y1;it.color=color;it.page=page;
    it.kind=kind;it.mode=uint8_t(blending);
    it.vis=-1;
    it.id=int16_t(layerId);
    it.baked=nullptr;
    return it;
}
// Los n vertices ya estan en points, a partir de pointCount.
static Item& add_points(Kind kind,int n,SDL_BlendMode blending,const Page& page){
    const auto* p=points+pointCount;
    float a=p[0].x,b=a,c=p[0].y,d=c;
    for(int i=1;i<n;++i){
        a=std::min(a,p[i].x);b=std::max(b,p[i].x);
        c=std::min(c,p[i].y);d=std::max(d,p[i].y);
    }
    auto& it=add(kind,a,c,b,d,p[0].color,blending,page);
    it.extra=int16_t(pointCount);
    it.count=uint8_t(n);
    pointCount+=n;
    return it;
}

// ---- Grupos
static void flush(){
    if(!itemCount)return;
    emitting=true;
    if(itemCount>1 || items[0].page.cover)solve();
    for(int k=0;k<itemCount;++k){
        const auto& it=items[k];
        if(it.vis==-2)continue;
        // Sin cache_ge_finished: las hojas de lo que falta por mandar siguen en uso.
        if(sceGuCheckList()>int(sizeof(commands))-32768){
            sceGuFinish();
            {perf::Timer wait(perf::frame.gpu);sceGuSync(GU_SYNC_FINISH,GU_SYNC_WHAT_DONE);}
            start_list();
        }
        if(it.page.image)send_page(it.page);
        emit(it);
    }
    itemCount=pointCount=0;
    emitting=false;
}
static bool wide(float x0,float y0,float x1,float y1){
    const float w=std::min(480.f,x1)-std::max(0.f,x0),h=std::min(272.f,y1)-std::max(0.f,y0);
    return w>0 && h>0 && w*h>=groupArea;
}
// Lo que sigue se manda directo: primero lo que esperaba y despues su hoja.
static void direct(bool textured){
    flush();
    if(textured)send_page(current);
}
}
