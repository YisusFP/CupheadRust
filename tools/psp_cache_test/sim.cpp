// Runs the real gu_assets.cpp on a PC against a fake console: VRAM, volatile
// memory, asynchronous reads and sleep. Every row that the GE would sample is
// compared with the original page when it is drawn and when the list ends.
#include "gu_assets.cpp"
#include <map>
#include <vector>
#include <string>
#include <random>
#include <algorithm>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
using namespace std;
// ---- fake console
static unsigned clk=1;unsigned sceKernelGetSystemTimeLow(){return clk+=3;}
alignas(64) static unsigned char vram[2<<20];void* sceGeEdramGetAddr(){return vram;}
static unsigned long wbytes;void sceKernelDcacheWritebackRange(const void*,unsigned n){wbytes+=n;}
static unsigned long ioReads,ioBytes;
int sceIoOpen(const char*p,int,int){if(!strncmp(p,"host0:",6))return -1;return open(p,O_RDONLY);}
int sceIoClose(int f){return close(f);}
int sceIoRead(int f,void*d,unsigned n){ioReads++;ioBytes+=n;clk+=1000+n/10;return read(f,d,n);}
int sceIoLseek32(int f,int o,int w){return lseek(f,o,w);}
int sceIoGetstat(const char*p,SceIoStat*s){struct stat t;if(stat(p,&t))return -1;s->st_size=t.st_size;return 0;}
struct As{int f;void*d;unsigned n;int wait;bool rd;};static map<int,As> lecturas;static mt19937 R(1);
int sceIoOpenAsync(const char*p,int,int){int f=open(p,O_RDONLY);lecturas[f]={f,nullptr,0,(int)(R()%2),false};return f;}
int sceIoReadAsync(int f,void*d,unsigned n){if(lecturas.count(f)&&lecturas[f].rd){puts("dos lecturas en un archivo");abort();}lecturas[f]={f,d,n,(int)(R()%4),true};memset(d,0xEE,n);return 0;}
int sceIoPollAsync(int f,SceInt64*b){auto&as=lecturas[f];if(as.wait-->0)return 1;const As q=as;lecturas.erase(f);*b=q.rd?read(f,q.d,q.n):f;return 0;}
int sceIoWaitAsync(int f,SceInt64*b){lecturas[f].wait=0;return sceIoPollAsync(f,b);}
alignas(64) static unsigned char vol[4<<20];static bool lockd;
int sceKernelVolatileMemTryLock(int,void**p,int*n){if(lockd)return -1;lockd=true;*p=vol;*n=sizeof vol;return 0;}
int sceKernelVolatileMemUnlock(int){lockd=false;memset(vol,0xDD,sizeof vol);return 0;}
int sceKernelCreateCallback(const char*,int(*)(int,int,void*),void*){return 1;}int sceKernelDeleteCallback(int){return 0;}int scePowerRegisterCallback(int,int){return 0;}
static unsigned freeMem=2708*1024,blkSize[9999];static void* blk[9999];static int nb=1;
unsigned sceKernelMaxFreeMemSize(){return freeMem;}
int sceKernelAllocPartitionMemory(int,const char*,int,unsigned n,void*){if(n>freeMem)return -1;freeMem-=n;int i=nb++%9998+1;blkSize[i]=n;blk[i]=memalign(64,n);return i;}
void* sceKernelGetBlockHeadAddr(int i){return blk[i];}int sceKernelFreePartitionMemory(int i){freeMem+=blkSize[i];free(blk[i]);return 0;}
void sceKernelDelayThread(int){}
static const void* lastTex;static const void* lastClut;
void sceGuClutLoad(int,const void*p){lastClut=p;}void sceGuTexImage(int,int,int,int,const void*p){lastTex=p;}
void close_loop_film(){}void gu_kick(){}void gu_bind(const SDL_Texture*,const void*image,const uint32_t*palette){sceGuClutLoad(32,palette);sceGuTexImage(0,0,0,0,image);}
namespace perf{Times frame;static unsigned fstart;unsigned hud_frame_us(){return sceKernelGetSystemTimeLow()-fstart;}}
int platforming_intro_frame(const GameState*){return -1;}
// ---- reference
struct RefPage{vector<unsigned char> d;};static map<string,RefPage> refs;
static const unsigned char* refPage(const char*p){string k=p;auto&r=refs[k];if(r.d.empty()){string f=k[0]=='#'?"ref/"+k.substr(1)+".gu":k;FILE*h=fopen(f.c_str(),"rb");if(!h){printf("no ref %s\n",p);abort();}r.d.resize(263184);r.d.resize(fread(r.d.data(),1,263184,h));fclose(h);}return r.d.data();}
struct Draw{SDL_Texture*t;const unsigned char*px;const uint32_t*pal;int y0,y1;};static vector<Draw> list;
static unsigned long verified,halfway,hojasHD;
static void check(const Draw&d,const char*when){auto*r=refPage(d.t->path);int a=max(0,d.y0-1)/8*8,b=min(d.t->th,(d.y1+1+7)/8*8);
 if(memcmp(d.px+a*d.t->tw,r+1040+a*d.t->tw,(b-a)*d.t->tw)){printf("PIXELES DISTINTOS %s filas %d-%d %s\n",d.t->path,d.y0,d.y1,when);abort();}
 if(!d.t->mugman && memcmp(d.pal,r+16,1024)){printf("PALETA DISTINTA %s %s\n",d.t->path,when);abort();}
 verified+=b-a;}
void gu_flush(){for(auto&d:list)check(d,"al vaciar la lista");list.clear();cache_ge_finished();}
static void drew(SDL_Texture*t,int y0,int y1){Draw d{t,(const unsigned char*)lastTex,(const uint32_t*)lastClut,y0,y1};
 if(d.px!=pixels(t->slot)||(void*)d.pal!=slots[t->slot].palette){printf("textura enlazada equivocada %s\n",t->path);abort();}
 check(d,"al dibujar");list.push_back(d);}
static void frame(){gu_flush();list.clear();perf::frame={};perf::fstart=clk;cache_frame();}
int main(int argc,char**argv){
setvbuf(stdout,0,_IONBF,0);
 if(argc<3){puts("simrun semillas cuadros");return 1;}
 int seeds=atoi(argv[1]),frames=atoi(argv[2]);
 struct L{const char*bank;int id,det;};
 L lv[]={{"assets/veggies.lz4",LEVEL_VEGGIES,0},{"assets/slime.lz4",LEVEL_SLIME,2},{"assets/frogs.lz4",LEVEL_FROGS,3},{"assets/flower.lz4",LEVEL_FLOWER,4},{"assets/blimp.lz4",LEVEL_BLIMP,5},{"assets/devil.lz4",LEVEL_DEVIL,-1},{"assets/baroness.lz4",LEVEL_BARONESS,-1},{"assets/grim.lz4",LEVEL_GRIM,-1},{"assets/bee.lz4",LEVEL_BEE,-1},{"assets/pirate.lz4",LEVEL_PIRATE,-1},{"assets/mouse.lz4",LEVEL_MOUSE,-1},{"assets/wally.lz4",LEVEL_WALLY,-1},{"assets/robot.lz4",LEVEL_ROBOT,-1},{"assets/sally.lz4",LEVEL_SALLY,-1},{"assets/mermaid.lz4",LEVEL_MERMAID,-1},{"assets/train.lz4",LEVEL_TRAIN,-1},{"assets/forest.lz4",LEVEL_FOREST,-1},{"assets/tree.lz4",LEVEL_TREE,-1},{"assets/clown.lz4",LEVEL_CLOWN,0}};
 register_cache_power_callback();cache_expand();
 const char* groups[]={"potato","onion","carrot","slime","frogs","frogs_morph","blimp","flower","blimp_extra","forest","tree"};
 for(int seed=1;seed<=seeds;++seed)for(auto&l:lv){
  if(access(l.bank,R_OK))continue; // se puede probar con una carpeta que solo traiga algunos niveles
  R.seed(seed*977+l.id);cache_reset();static unsigned taken=0;freeMem+=taken;taken=0;const bool mug=R()&1;list.clear();cache_ge_finished();
  gu_release();cache_expand();if(seed%3==0){taken=freeMem>1400*1024?freeMem-1400*1024:0;freeMem-=taken;} // consola con poca memoria libre
  open_fast_pages(mug,l.id==LEVEL_BLIMP,true);open_stage_bank(l.bank);
  vector<Sprite> sp;for(unsigned i=0;i<devil_bank.count;++i){char p[64];snprintf(p,64,"%s",devil_bank.entries[i].path);auto s=load_sprite(nullptr,p);if(!s.tex)abort();sp.push_back(s);
    int g=-1,pg=0;for(int k=0;k<11;++k){char pre[64];snprintf(pre,64,"assets/%s_atlas_",groups[k]);if(!strncmp(p,pre,strlen(pre))){tag_isle_sprite(s.tex,groups[k],atoi(p+strlen(pre)));}}}
  static SDL_Texture mt[20];vector<SDL_Texture*> mugs;if(mug)for(int i=(l.id==LEVEL_BLIMP?14:3);i<(l.id==LEVEL_BLIMP?20:14);++i){auto&t=mt[i];t={};snprintf(t.path,64,"assets/mug/v7a31bd70_%d.gu",i);t.w=t.h=t.tw=t.th=512;t.slot=-1;t.u_scale=t.v_scale=1;mugs.push_back(&t);}
  // Hojas HD del Diablo: sueltas o en devil_hd.bnd (hd_bank.h). Solo se dibujan si ya llegaron.
  static SDL_Texture ht[64];vector<Sprite> hd;if(l.id==LEVEL_DEVIL)for(int i=0;i<64;++i){auto&t=ht[i];t={};snprintf(t.path,64,"assets/%s_%d.gu",i<40?"head_v2":"atk_v1",i<40?i:i-40);if(access(t.path,R_OK))continue;t.w=t.h=t.tw=t.th=512;t.slot=-1;t.u_scale=t.v_scale=1;Sprite s{};s.tex=&t;hd.push_back(s);}
  for(int i=0;i<4&&!hd.empty();++i)warm_page(hd[R()%hd.size()]);
  // La Baronesa: hojas que entran y salen de la RAM. Cada tanto cambia de idea sobre cuales quiere.
  auto pedir=[&]{vector<SDL_Texture*> q;for(auto&s:sp)if(R()%2)q.push_back(s.tex);shuffle(q.begin(),q.end(),R);gu_want_sheets(q.data(),min<int>(q.size(),R()%90),R()%4==0);};
  if(devil_bank.sheets()){pedir();gu_fetch_sheets(true);}
  for(int i=0;i<12;++i)warm_page(sp[R()%sp.size()]);
  for(auto&s:sp)if(s.tex->slot>=0 && !fill_complete(s.tex->slot)){puts("carga incompleta");abort();}
  live_expand_level(l.id);
  printf("%-20s semilla %d franjas=%d hd=%d(formato %d) huecos extra=%d packed=%d mug=%d\n",l.bank,seed,devil_bank.banded(),isleDetail.size,(int)isleDetail.format,liveCount,packedSlots,(int)playerBank.banded());
  unsigned base=R();bool dead=false;unsigned long sumNeed=0,miss=0;
  for(int f=0;f<frames && !dead;++f){
   frame();cache_lazy(true);
   if(devil_bank.sheets()){if(R()%25==0)pedir();gu_fetch_sheets(R()%200==0);}
   if(poll_page()&&!hd.empty()&&R()%2)queue_page(hd[(base+R()%6)%hd.size()],true);
   else if(poll_page()){int q=R()%4;while(q--)if(queue_page(sp[(base+R()%14)%sp.size()],true))break;}
   if(f%60==0)base=R();
   int n=6+R()%12;
   for(int k=0;k<n;++k){
    int kind=R()%8;
    if(kind<4&&!hd.empty()){auto*t=hd[(base+R()%6)%hd.size()].tex;if(t->slot>=0){int a=R()%500,b=min(512,a+10+(int)(R()%250));if(!cache_bind(t,a,b)){puts("hoja HD fallo");abort();}drew(t,a,b);++hojasHD;}continue;}
    if(kind==0&&!mugs.empty()){auto*t=mugs[R()%mugs.size()];int a=R()%500,b=min(512,a+10+(int)(R()%200));if(cache_bind(t,a,b))drew(t,a,b);else{puts("mug fallo");abort();}continue;}
    if(kind<4&&isleDetail.size){const auto&q=isleDetail.tiles[(base+R()%25)%isleDetail.size];SDL_Rect r={q.key[1],q.key[2],q.key[3],q.key[4]};int g=q.key[0]>>8,pg=q.key[0]&255;char p[64];snprintf(p,64,"assets/%s_atlas_%d.gu",groups[g-1],pg);auto s=load_sprite(nullptr,p);
      if(kind==1){SpriteFrame fr{};fr.page=0;fr.x=r.x;fr.y=r.y;fr.w=r.w;fr.h=r.h;Sprite one[1]={s};forecast_pose(one,fr,1+R()%3);continue;}
      auto*t=bind_isle_sprite(s.tex,r);if(!t){if(!isleDetail.sheets[q.page].data)continue;puts("hd fallo");abort();}drew(t,r.y,r.y+r.h);continue;}
    auto*t=sp[(base+R()%14)%sp.size()].tex;int a=R()%t->th,b=min(t->th,a+1+(int)(R()%(t->th/2)));unsigned c0=perf::frame.misses;
    if(!cache_bind(t,a,b)){printf("fallo %s\n",t->path);abort();}drew(t,a,b);miss+=perf::frame.misses-c0;
    // La misma hoja con la paleta repintada (palette_tone.h): sus indices no cambian y al soltarla vuelve la suya.
    if(R()%6==0){
     static const PaletteTone tones[3]={{{{.4f,.2f,.2f,-70},{.2f,.4f,.2f,-70},{.2f,.2f,.4f,-70}}},{{{.7f,0,0,40},{0,.7f,0,40},{0,0,.8f,60}}},{{{1,0,0,0},{0,1,0,0},{0,0,1,0}}}};
     const PaletteTone* tone=tones+R()%3;const float level=(R()%33)/32.f;
     gu_repaint(t,tone,level);
     if(!cache_bind(t,a,b)){puts("repintada fallo");abort();}
     auto*own=slots[t->slot].palette;auto*got=(const uint32_t*)lastClut;
     for(int i=0;i<256;++i){if((own[i]^got[i])>>24){puts("alfa repintado");abort();}
      for(int c=0;c<3;++c){float v=0;for(int k2=0;k2<3;++k2)v+=tone->m[c][k2]*(own[i]>>(8*k2)&255);v+=tone->m[c][3];v=v*level+(own[i]>>(8*c)&255)*(1-level);v=v<0?0:v>255?255:v;
       if(fabsf(v-float(got[i]>>(8*c)&255))>1.01f){printf("color repintado %f %u\n",v,got[i]>>(8*c)&255);abort();}}}
     gu_repaint(t,nullptr,0);
     if(!cache_bind(t,a,b))abort();
     drew(t,a,b);
    }
   }
   if(R()%3==0)spend_prediction();if(R()%3==0)live_warm_cached(sp[(base+R()%20)%sp.size()]);if(R()%20==0)live_touch(sp[R()%sp.size()]);
   clk+=R()%9000;cache_idle(R()%4!=0);
   if(R()%50==0){auto*t=sp[(base+R()%14)%sp.size()].tex;if(t->slot>=0){int u=R()%t->tw,v=R()%t->th;bool o=cache_opaque(t,u,v);auto*r=refPage(t->path);int of=(v/8)*t->tw*8+(u/16)*128+(v%8)*16+u%16;if(!t->mugman&&o!=(r[16+4*r[1040+of]+3]>=100)){puts("mascara");abort();}}}
   if(f==frames*3/4&&R()%2){ // sleep mid-fight: volatile memory is lost
     cache_power_event(0,PSP_POWER_CB_SUSPENDING,nullptr);memset(vol,0xAB,sizeof vol);
     for(int k=0;k<20;++k){auto*t=sp[R()%sp.size()].tex;int a=R()%t->th,b=min(t->th,a+40);if(cache_bind(t,a,b))drew(t,a,b);}
     cache_power_event(0,PSP_POWER_CB_RESUMING|PSP_POWER_CB_RESUME_COMPLETE,nullptr);frame();
     volatile bool run=true;wait_for_resume(run);
     for(int i=0;i<slotCount;++i)if(slots[i].owner){if(!fill_complete(i)){auto*t=slots[i].owner;if(cache_bind(t,0,t->th))drew(t,0,t->th);++halfway;continue;}Draw d{slots[i].owner,pixels(i),slots[i].palette,0,slots[i].owner->th};check(d,"tras suspender");}
     dead=true;cache_errors=0;}
  }
  frame();
  // everything still resident must match completely once finished
  if(!dead)for(int i=0;i<slotCount;++i)if(slots[i].owner){if(!finish_page(i)){puts("no termina");abort();}Draw d{slots[i].owner,pixels(i),slots[i].palette,0,slots[i].owner->th};check(d,"al terminar");}
  printf("   necesarias=%u ociosas=%u carga=%u tarjeta=%u errores=%u\n",bandsNeeded,bandsIdle,bandsLoad,cardBands,cache_errors);
  if(cache_errors)abort();
 }
 cache_reset();if(openFills){puts("contador");abort();}printf("OK filas verificadas %lu, a medias al suspender %lu, dibujos con hojas HD sueltas %lu\n",verified,halfway,hojasHD);
}
