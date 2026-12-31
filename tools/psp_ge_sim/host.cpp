// Corre el juego real (nucleo, dibujantes, cache y occlusion.h) en un PC con un GE por software.
// Mide pixeles por cuadro y comprueba que el recorte no cambie la imagen. Uso en run.sh.
#include "native.h"
#include "diagnostic.h"
#include "ffi_psp.h"
#include <map>
#include <set>
#include <string>
#include <vector>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <cstring>
#include <cmath>
#include "ge.h"
using namespace std;
extern "C"{void psp_core_init(GameState*s,uint32_t k){game_init(s,k);}void psp_core_update(GameState*s,const InputState*i,float d){game_update(s,i,d);}}
static unsigned clk=1;unsigned sceKernelGetSystemTimeLow(){return clk+=3;}
alignas(64) static unsigned char vram[2<<20];void* sceGeEdramGetAddr(){return vram;}
void sceKernelDcacheWritebackRange(const void*,unsigned){}void sceKernelDcacheWritebackInvalidateRange(const void*,unsigned){}
// LENTA=2: tarjeta al doble de lenta, como a 99 MHz.
unsigned lenta(unsigned us){static const unsigned k=getenv("LENTA")?atoi(getenv("LENTA")):1;return us*k;}
int sceIoOpen(const char*p,int,int){if(!strncmp(p,"host0:",6))return -1;clk+=lenta(110000);return open(p,O_RDONLY);}
int sceIoClose(int f){return close(f);}int sceIoRead(int f,void*d,unsigned n){clk+=lenta(1000+n/10);return read(f,d,n);}
int sceIoLseek32(int f,int o,int w){return lseek(f,o,w);}
int sceIoGetstat(const char*p,SceIoStat*s){struct stat t;if(stat(p,&t))return -1;s->st_size=t.st_size;return 0;}
// Tarjeta asincrona con los tiempos medidos en la PSP-1000: abrir en assets ~110 ms, leer ~10 MB/s mas ~30 ms de espera.
// La tarjeta atiende una operacion a la vez: varias lecturas pendientes hacen cola.
struct As{void*d;unsigned n;bool rd;unsigned listo;};static std::map<int,As> as;static unsigned tarjeta_libre;
static unsigned cola(unsigned us){if(int(tarjeta_libre-clk)<0)tarjeta_libre=clk;return tarjeta_libre+=lenta(us);}
int sceIoOpenAsync(const char*p,int,int){int f=open(p,O_RDONLY);as[f]={nullptr,0,false,cola(110000)};return f;}
int sceIoReadAsync(int f,void*d,unsigned n){if(as.count(f)){puts("dos lecturas en un archivo");abort();}as[f]={d,n,true,cola(3000+n/10)};return 0;}
int sceIoWaitAsync(int f,SceInt64*b){auto it=as.find(f);if(it==as.end()){*b=-1;return -1;}As q=it->second;as.erase(it);if(int(q.listo-clk)>0)clk=q.listo;*b=q.rd?read(f,q.d,q.n):f;return 0;}
int sceIoPollAsync(int f,SceInt64*b){auto it=as.find(f);if(it!=as.end()&&int(it->second.listo-clk)>0)return 1;return sceIoWaitAsync(f,b);}
alignas(64) static unsigned char vol[4<<20];static bool lockd;
int sceKernelVolatileMemTryLock(int,void**p,int*n){if(lockd)return -1;lockd=true;*p=vol;*n=sizeof vol;return 0;}int sceKernelVolatileMemUnlock(int){lockd=false;return 0;}
int sceKernelCreateCallback(const char*,int(*)(int,int,void*),void*){return 1;}int sceKernelDeleteCallback(int){return 0;}int scePowerRegisterCallback(int,int){return 0;}
// Mayor hueco libre real en PSP-1000 Casual tras Oleada 1+2: ~(2481 - 528) * 1024 = 1,999,872 B (sobreescribible con LIBRE=).
static unsigned libre=1999872,tam[9999];static void*blk[9999];static int nb=1,nivelg;
unsigned sceKernelMaxFreeMemSize(){return libre;}
int sceKernelAllocPartitionMemory(int,const char*n,int,unsigned b,void*){b=(b+255)&~255u;if(b>libre)return -1;libre-=b;tam[nb]=b;blk[nb]=memalign(64,b);if(getenv("MEMO"))printf("mem %s %u libre %u\n",n,b,libre);return nb++;}
void*sceKernelGetBlockHeadAddr(int i){return blk[i];}int sceKernelFreePartitionMemory(int i){libre+=tam[i];free(blk[i]);return 0;}
// Uso de monton (armas + fightN.bin) actualizado tras pasar fight6/7/12/13/16 a IMA ADPCM.
// MONTON=bytes lo cambia: el Diablo ya no gasta 6,6 MB (fight1.bin es IMA). A eso se suma lo que reserve gu_assets.
static std::map<void*,unsigned> reservado;
void*monton(size_t a,size_t n){void*p=memalign(a,n);reservado[p]=n;return p;}void suelta(void*p){if(reservado.erase(p)||p)free(p);}
unsigned usado_heap(){unsigned v[]={5110712,6608888,5110712,5110712,5110712,6608888,1580016,2205576,3918000,5355268,4602244},n=getenv("MONTON")?atoi(getenv("MONTON")):v[nivelg==14?9:nivelg==15?10:nivelg>=12?8:nivelg];for(auto&r:reservado)n+=r.second+16;return n;}
void sceKernelDelayThread(int n){clk+=n;}
static unsigned fstart_,cuadro_;unsigned gu_ticks_total(){return cuadro_;}
// Pantalla simulada: comprueba que nunca se dibuje en el bufer visible ni en el que espera su refresco.
static uintptr_t target=0,visible=557056/2,waiting=~0ul;static unsigned waitAt=0,flips=0,queued=0;
unsigned sceDisplayGetVcount(){return clk/16683;}
static void settle(){if(waiting!=~0ul&&sceDisplayGetVcount()>=waitAt){visible=waiting;waiting=~0ul;}}
int sceDisplayWaitVblankStart(){clk=(clk/16683+1)*16683+1;settle();return 0;}
int sceDisplaySetFrameBuf(void*p,int,int,int when){settle();uintptr_t o=(unsigned char*)p-vram;++flips;if(when){if(waiting!=~0ul){puts("dos cuadros en cola");abort();}waiting=o;waitAt=sceDisplayGetVcount()+1;++queued;}else{visible=o;waiting=~0ul;}return 0;}
void sceGuDrawBufferList(int,void*p,int){settle();target=(uintptr_t)p;if(target==visible||target==waiting){printf("dibuja en un bufer ocupado %lu\n",target);abort();}if(target!=0&&target!=278528&&target!=1605632){puts("bufer desconocido");abort();}}
namespace perf{Times frame;unsigned hud_frame_us(){return clk-fstart_;}}
void reloj(unsigned n){clk+=n;}
bool psp_sync=true,psp_full_fonts=true;void anticipate_card(){}void anticipate_results(const GameState&){}
bool lab_vfpu=false;int lab_margin=0;unsigned lab_tail=0;
void gu_begin();void gu_draw(const GameState&,bool=false);void gu_level(uint8_t);void gu_present(const char*,const char*,bool);void gu_character(bool);void gu_init();void cache_expand();void warm_tree_weapons();bool live_expand_level(unsigned);void gu_count_tick(unsigned);
static void bajar(GameState&,int);extern "C" void clown_debug_hurt(GameState*,float);extern "C" void baroness_debug_hurt(GameState*,float);extern "C" void grim_debug_hurt(GameState*,float);extern "C" void bee_debug_hurt(GameState*,float);extern "C" void pirate_debug_hurt(GameState*,float);extern "C" void mouse_debug_hurt(GameState*,float);extern "C" void mermaid_debug_hurt(GameState*,float);extern "C" void djimmi_debug_step(GameState*,float);extern "C" void wally_debug_step(GameState*,float);extern "C" void robot_debug_step(GameState*,int,float);extern "C" void sally_debug_step(GameState*,float,int);extern "C" void train_debug_step(GameState*,float,int);extern "C" void court_debug_step(GameState*,float,int);extern "C" void booze_debug_step(GameState*,float);extern "C" void chips_debug_step(GameState*,float);extern "C" void cigar_debug_step(GameState*,float);extern "C" void domino_debug_step(GameState*,float);extern "C" void rabbit_debug_step(GameState*,float);extern "C" void horse_debug_step(GameState*,float);extern "C" void roulette_debug_step(GameState*,float);extern "C" void memory_debug_step(GameState*,float);extern "C" void eightball_debug_step(GameState*,float);void gu_upcoming(const GameState*);
static void drive(GameState&s,InputState&i,int f,unsigned m){
 if(m==1&&s.intro_state==INTRO_STATE_FIGHT&&s.level_id==1){if(s.enemy.hp>40)s.enemy.hp-=.35f;else if(f%4==0&&s.enemy.hp>1)s.enemy.hp-=.05f; if(s.devil.boss_state>=6&&!s.devil.underground){i.move_x=s.x>0?-1:1;if(fabsf(s.x)<30)i.move_x=0;i.jump_pressed=false;}}
 if(m==1&&s.level_id==5&&f>400){bajar(s,f);}
 if(s.level_id==LEVEL_SHMUP_TUTORIAL&&f>130){ // Tutorial de avion: vuela, dispara, da un EX, se encoge, parrea las dos esferas y se para en EXIT sin salir. BOMBAS=1.
  static ShmupTutView v;if(!shmup_tutorial_view(&s,&v))return;if(f==131&&getenv("BOMBAS")){game_set_plane_bomb(&s,1);game_switch_weapon(&s);s.super_meter=50;}
  const bool sale=f>780;const float x=f<400?-300:sale?v.exit_x:v.target_x[v.pink],y=f<400?(f/70%2?100:-100):sale?v.exit_y:v.target_y[v.pink];
  i={};i.move_x=s.x<x-8?1:s.x>x+8?-1:0;i.move_y=s.y<y-8?1:s.y>y+8?-1:0;i.shoot_held=f<330;i.dash_held=f>330&&f<400;i.dash_pressed=f==331;i.ex_pressed=f==220;i.jump_pressed=f>=400&&!sale&&!i.move_x&&!i.move_y&&f%30==0;}
 if(m==1&&s.level_id==LEVEL_CLOWN){ // Beppi: unos segundos por fase, para ver todos sus ataques.
  static const float estancia[]={14,14,16,30};ClownView v;if(clown_view(&s,&v)&&!v.dead&&v.transition<=0&&v.phase_t>estancia[v.stage])clown_debug_hurt(&s,50);}
 if(m==1&&s.level_id==LEVEL_BARONESS){ // Baronesa: 12 s por minijefe y 25 de persecucion.
  static float vivo=0;static BaronessView v;if(baroness_view(&s,&v)&&!v.dead){if(v.boss_id||v.stage==1||v.stage==3)vivo+=1/60.f;else vivo=0;if(vivo>(v.stage==3?25:12))baroness_debug_hurt(&s,v.stage==3?2:50);}}
 if(s.level_id==LEVEL_DJIMMI){ // Djimmi: lo mismo. SALTO=1 busca la ruta del titere pequeno (encogido al salir del cofre).
  DjimmiView v;if(!djimmi_view(&s,&v))return;static const float estancia[]={99,26,99,16,24,99,99,99,26,99,99,30,99};static bool salto=getenv("SALTO");
  i.dash_held=salto&&v.stage<=DJIMMI_MORPH;i.move_x=(f/110)%2?1:-1;i.move_y=(f/70)%2?1:-1;i.jump_pressed=f%50==0;if(s.x>0)i.move_x=-1;
  const float meta=v.stage<DJIMMI_PILLARS?v.thresholds[0]:v.stage<DJIMMI_MORPH?v.thresholds[1]:v.stage<DJIMMI_GIANT?v.thresholds[2]:-1;
  djimmi_debug_step(&s,m==1&&v.stage_t>estancia[v.stage]&&v.hp>v.max_hp*meta?v.stage==DJIMMI_PILLARS?.001f:8.f:0.f);}
 if(s.level_id==LEVEL_WALLY){ // Wally: 25 s de casa por estado, 20 de hijo y 45 de camilla. BOMBAS=1 cambia de arma; ENCOGE=1 se encoge a ratos.
  static float vivo=0;static int fase=-1;static WallyView v;if(!wally_view(&s,&v))return;static bool bombas=getenv("BOMBAS"),encoge=getenv("ENCOGE");
  if(f==300&&bombas){game_set_plane_bomb(&s,1);game_switch_weapon(&s);}
  i.move_x=(f/110)%2?1:-1;i.move_y=v.form==WALLY_HOUSE?(v.plane.y<v.y?1:-1):(f/70)%2?1:-1;i.jump_pressed=f%50==0;i.dash_held=encoge&&f%600>450;if(s.x>0)i.move_x=-1;i.ex_pressed=f%400==0;
  const int etapa=v.form*10+v.stage;if(etapa!=fase){fase=etapa;vivo=0;}vivo+=1/60.f;
  static const float estancia[]={25,99,20,99,45};wally_debug_step(&s,m==1&&!v.dead&&vivo>estancia[v.form]&&f%6==0?14.f:0.f);}
 if(s.level_id==LEVEL_BEE){ // Abeja: va de un lado a otro, salta de panal en panal y la pelea entera dura unos 100 s.
  static float total=0;const float x=(f/400)%2?300.f:-300.f;i.move_x=s.x<x-20?1:s.x>x+20?-1:0;i.move_y=1;i.jump_held=s.y<0;i.jump_pressed=f%24==0&&s.y<-60;
  if(s.intro_state==INTRO_STATE_FIGHT){if(!total)total=s.enemy.hp;if(m==1&&!s.level_won)bee_debug_hurt(&s,total/100/60);}}
 if(s.level_id==LEVEL_ROBOT){ // Dr. Kahl: pecho a los 14 s, escotilla a los 22, antena a los 31, corazon hasta los 47; 25 s de cabeza y 50 de doctor. BOMBAS=1.
  static RobotView v;if(!robot_view(&s,&v))return;static bool bombas=getenv("BOMBAS");int t=-1;float d=0;
  i.move_x=(f/110)%2?1:-1;i.move_y=(f/70)%2?1:-1;i.jump_pressed=f%50==0;if(s.x>0)i.move_x=-1;i.ex_pressed=f%400==0;if(f==300&&bombas){game_set_plane_bomb(&s,1);game_switch_weapon(&s);}
  if(m==1&&!v.dead_t&&v.frame>60){d=9999;
   if(v.stage==ROBOT_GIANT){if(v.chest_alive&&v.frame>840)t=1;else if(v.hatch_alive&&v.frame>1320)t=3;else if(v.head_alive==1&&v.frame>1860)t=0;else if(v.heart_t!=~0u&&v.heart_t>400&&f%6==0)t=2,d=v.heart_t>900?9999.f:4.f;}
   else if(v.stage==ROBOT_HELI&&v.t>1500&&v.heli_on&&f%6==0)t=4,d=30;else if(v.stage==ROBOT_INVENTOR&&v.t>3000&&f%6==0)t=5,d=30;}
  robot_debug_step(&s,t,d);}
 if(s.level_id==LEVEL_PIRATE){ // Brineybeard: va y viene sin matar a las criaturas; unos 130 s de pelea, 45 de ellos con el barco.
  static float total=0;i.shoot_held=(f/600)%2;if(s.intro_state==INTRO_STATE_FIGHT){if(!total)total=s.enemy.hp;if(m==1&&!s.level_won)pirate_debug_hurt(&s,total/(s.enemy.hp<total*.22f?200:110)/60);}}
 if(s.level_id==LEVEL_MOUSE){ // Werner: de lado a lado, saltando; la pelea entera dura unos 120 s (DURA=segundos).
  static float total=0;static float dura=getenv("DURA")?atof(getenv("DURA")):120;const float x=(f/300)%2?420.f:-420.f;i.move_x=s.x<x-20?1:s.x>x+20?-1:0;i.jump_pressed=f%70==0;i.jump_held=f%70<18;i.move_y=(f/200)%3==0?1:0;
  if(s.intro_state==INTRO_STATE_FIGHT){if(!total)total=s.enemy.hp;if(m==1&&!s.level_won)mouse_debug_hurt(&s,total/dura/60);}}
 if(s.level_id==LEVEL_SALLY){ // Sally: de lado a lado, saltando; unos 120 s (DURA=segundos). CANDELABRO=1 baja los querubines a los 8 y 14 s: ruta del convento.
  static float total=0,vivo=0;static SallyView v;if(!sally_view(&s,&v))return;static float dura=getenv("DURA")?atof(getenv("DURA")):120;static bool cae=getenv("CANDELABRO");
  const float x=(f/300)%2?420.f:-420.f;i.move_x=s.x<x-20?1:s.x>x+20?-1:0;i.jump_pressed=f%70==0;i.jump_held=f%70<18;i.move_y=(f/200)%3==0?1:0;
  if(s.intro_state==INTRO_STATE_FIGHT){if(!total)total=v.max_hp;vivo+=1/60.f;const bool iglesia=cae&&s.difficulty&&v.stage==0;if(iglesia&&vivo>12)i.shoot_held=false;
   sally_debug_step(&s,m==1&&!s.level_won&&!iglesia?total/dura/60:0,iglesia?vivo>14?2:vivo>8?1:0:0);}}
 if(s.level_id==LEVEL_MERMAID){ // Cala Maria: unos 60 s de sirena, 35 de Medusacabeza y 30 de cabeza. BOMBAS=1 y ENCOGE=1, como con Wally.
  static MermaidView v;if(!mermaid_view(&s,&v))return;static bool bombas=getenv("BOMBAS"),encoge=getenv("ENCOGE");static float total=0;
  if(f==300&&bombas){game_set_plane_bomb(&s,1);game_switch_weapon(&s);}
  i.move_x=v.plane.x>-250?-1:(f/110)%2?1:-1;i.move_y=v.stone>0?(f/8)%2:(f/70)%2?1:-1;i.jump_pressed=f%50==0;i.dash_held=encoge&&f%600>450;i.ex_pressed=f%400==0;i.shoot_held=(f/300)%3!=0;
  if(!total)total=v.max_hp;const int form=v.head_act?2:v.merdusa_act?1:0;static const float dura[3][3]={{75,35,99},{60,35,30},{60,35,30}};
  static const float parte[3][3]={{.65f,.35f,1},{.45f,.25f,.3f},{.4f,.3f,.3f}};const int d=s.difficulty<2?s.difficulty:2;
  if(m==1&&!v.dead&&s.intro_state==INTRO_STATE_FIGHT&&v.queen_act!=5)mermaid_debug_hurt(&s,total*parte[d][form]/dura[d][form]/60);}
 if(s.level_id==LEVEL_TRAIN){ // Phantom Express: 30 s por jefe (DURA=segundos) y 45 de locomotora, con la cola parreada cada 5 s.
  static TrainView v;if(!train_view(&s,&v))return;static float vivo=0;static int fase=-1;static float dura=getenv("DURA")?atof(getenv("DURA")):30;
  if(v.stage!=fase){fase=v.stage;vivo=0;}if(!v.between&&s.intro_state==INTRO_STATE_FIGHT)vivo+=1/60.f;i.ex_pressed=f%400==0;
  const float meta=v.stage==3?1.5f*dura:v.stage==2?dura/2:dura;train_debug_step(&s,m==1&&!v.dead&&!v.between&&vivo>meta&&f%4==0?8.f:0.f,v.stage==3&&f%300==0);}
 if(level_is_mausoleum(s.level_id)){ // Mausoleos: para al fantasma mas cercano a la urna y oye al caliz entero. PIERDE=1 los deja pasar.
  static MausoleumView v;if(!mausoleum_view(&s,&v))return;i={};if(!f)mausoleum_set_talk(&s,s.level_id==LEVEL_MAUSOLEUM_3?2:s.level_id==LEVEL_MAUSOLEUM_2?1:0);
  if(v.won){if(v.talking&&f%90==0)mausoleum_confirm(&s);return;}if(getenv("PIERDE"))return;int n=-1;float cerca=1e9f;
  for(int k=0;k<v.ghost_count;++k){const float d=hypotf(v.ghosts[k].x-v.urn_x,v.ghosts[k].y-v.urn_y);if(d<cerca)cerca=d,n=k;}
  if(n>=0&&f%3==0){const auto&g=v.ghosts[n];if(cerca<(g.kind==MAUS_GHOST_CIRCLE?230:g.kind==MAUS_GHOST_BIG?300:330)){s.x=g.x+25;s.y=max(-200.f,g.y-20);s.grounded=false;s.parry_ready=true;i.jump_pressed=true;}}}
 if(s.level_id==LEVEL_KING_DICE){ // Rey Dado: parrea el dado a los 2 s de verlo girar, cruza la mesa y pelea 60 s (DURA). TIRO=1..3 fija el numero.
  static CourtView v;if(!king_dice_view(&s,&v))return;static float gira=0;static const int tiro=getenv("TIRO")?atoi(getenv("TIRO")):0;
  gira=v.die==1?gira+1/60.f:0;if(gira>2&&f%3==0&&(!tiro||v.die_face==tiro||gira>12)){s.x=v.die_x;s.y=v.die_y-20;s.grounded=false;s.parry_ready=true;i.jump_pressed=true;}
  static const float dura=getenv("DURA")?atof(getenv("DURA")):60;court_debug_step(&s,m==1&&v.battle&&!v.dead?v.max_hp/dura/60:0,0);}
 if(s.level_id==LEVEL_DICE_BOOZE){ // Tipsy Troop: de lado a lado, saltando; una bebida cada 20 s (DURA=segundos).
  static const float dura=getenv("DURA")?atof(getenv("DURA")):60;booze_debug_step(&s,m==1&&!s.level_won&&s.intro_state==INTRO_STATE_FIGHT?s.enemy.max_hp/dura/60:0);}
 if(s.level_id==LEVEL_DICE_CHIPS){ // Chips Bettigan: cae a los 60 s (DURA=segundos).
  static const float dura=getenv("DURA")?atof(getenv("DURA")):60;chips_debug_step(&s,m==1&&!s.level_won&&s.intro_state==INTRO_STATE_FIGHT?s.enemy.max_hp/dura/60:0);}
 if(s.level_id==LEVEL_DICE_CIGAR){ // Mr. Wheezy: cae a los 60 s (DURA=segundos). Va y viene sin caer al foso; cada 15 s salta al otro cenicero.
  static const float dura=getenv("DURA")?atof(getenv("DURA")):60;const float lado=(f/900)%2?410.f:-430.f;
  if(fabsf(s.x-lado)>260){s.x=lado;s.y=-60;s.grounded=false;}if(s.x>lado+120)i.move_x=-1;else if(s.x<lado-120)i.move_x=1;
  cigar_debug_step(&s,m==1&&!s.level_won&&s.intro_state==INTRO_STATE_FIGHT?s.enemy.max_hp/dura/60:0);}
 if(s.level_id==LEVEL_DICE_DOMINO){ // Pip and Dot: caen a los 60 s (DURA=segundos).
  static const float dura=getenv("DURA")?atof(getenv("DURA")):60;domino_debug_step(&s,m==1&&!s.level_won&&s.intro_state==INTRO_STATE_FIGHT?s.enemy.max_hp/dura/60:0);}
 if(s.level_id==LEVEL_DICE_RABBIT){ // Hopus Pocus: cae a los 60 s (DURA=segundos). Cada 10 s sube a la plataforma y se queda 4.
  static const float dura=getenv("DURA")?atof(getenv("DURA")):60;if(f%600==0){s.x=-200;s.y=60;s.grounded=false;}
  if(f%600<240){i.move_x=0;i.jump_pressed=f%600==160;}else if(s.x>300)i.move_x=-1;
  rabbit_debug_step(&s,m==1&&!s.level_won&&s.intro_state==INTRO_STATE_FIGHT?s.enemy.max_hp/dura/60:0);}
 if(s.level_id==LEVEL_DICE_ROULETTE){ // Pirouletta: cae a los 60 s (DURA=segundos). Cada 9 s parrea la ficha que le toca y se queda encima 2.
  static const float dura=getenv("DURA")?atof(getenv("DURA")):60,sitio[]={-392,-143,107,384};const int k=f%540,n=f/540%4;
  if(s.intro_state==INTRO_STATE_FIGHT&&!s.level_won){if(k==60){s.x=sitio[n];s.y=-30;s.grounded=false;s.parry_ready=true;i.jump_pressed=true;}if(k>=60&&k<200){i.move_x=0;if(k>60)i.jump_pressed=false;i.dash_pressed=false;}}
  roulette_debug_step(&s,m==1&&!s.level_won&&s.intro_state==INTRO_STATE_FIGHT?s.enemy.max_hp/dura/60:0);}
 if(s.level_id==LEVEL_DICE_EIGHT_BALL){ // Mangosteen: cae a los 60 s (DURA=segundos). GOLPES=0 no lo hace destellar en cada cuadro.
  static const float dura=getenv("DURA")?atof(getenv("DURA")):60;static const bool sigue=!getenv("GOLPES")||atoi(getenv("GOLPES"));
  if(sigue||f%60==0)eightball_debug_step(&s,m==1&&!s.level_won&&s.intro_state==INTRO_STATE_FIGHT?s.enemy.max_hp/dura/(sigue?60:1):0);}
 if(s.level_id==LEVEL_DICE_HORSE){ // Phear Lap: cae a los 60 s (DURA=segundos). Vuela de lado a lado, sin morir. BOMBAS=1 cambia de arma; ENCOGE=1 se encoge a ratos.
  static const float dura=getenv("DURA")?atof(getenv("DURA")):60;static const bool bombas=getenv("BOMBAS"),encoge=getenv("ENCOGE");
  if(s.intro_state==INTRO_STATE_FIGHT){i.move_x=(f/110)%2?1:-1;i.move_y=(f/70)%2?1:-1;if(s.x>100)i.move_x=-1;i.jump_pressed=f%50==0;i.dash_held=encoge&&f%600>400;i.dash_pressed=encoge&&f%600==401;i.ex_pressed=f%240==0;
   static bool cambio=false;if(bombas&&!cambio){game_set_plane_bomb(&s,1);game_switch_weapon(&s);cambio=true;}}
  horse_debug_step(&s,m==1&&!s.level_won&&s.intro_state==INTRO_STATE_FIGHT?s.enemy.max_hp/dura/60:0);}
 if(s.level_id==LEVEL_DICE_MEMORY){ // Mr. Chimes: vuela a parrear las cartas, sin morir: dos parejas buenas y un fallo, por turnos (FALLA=1, siempre mal). DURA=segundos con el mono abierto. BOMBAS=1 y ENCOGE=1, como en Phear Lap.
  static const float dura=getenv("DURA")?atof(getenv("DURA")):60;static const bool bombas=getenv("BOMBAS"),encoge=getenv("ENCOGE"),falla=getenv("FALLA");
  static MemoryView v;static int carta=-1,turno=0;if(!dice_memory_view(&s,&v))return;
  if(s.intro_state==INTRO_STATE_FIGHT&&!s.level_won){i.move_x=(f/110)%2?1:-1;i.move_y=(f/70)%2?1:-1;if(s.x>100)i.move_x=-1;i.jump_pressed=false;i.ex_pressed=f%240==0;
   if(carta>=0&&!v.cards[carta].pink)carta=-1;
   if(carta<0&&f%60==0){int libres[12],n=0,arriba=-1;for(int k=0;k<12;++k){if(v.cards[k].pink)libres[n++]=k;if(v.cards[k].up&&!v.cards[k].kept)arriba=k;}
    if(n){const bool mal=falla||turno%3==1;carta=libres[(f/60*7)%n];if(arriba>=0){for(int k=0;k<n;++k)if((v.cards[libres[k]].face==v.cards[arriba].face)!=mal)carta=libres[k];++turno;}}}
   const float dx=carta>=0?v.cards[carta].x-v.plane.x:0,dy=carta>=0?v.cards[carta].y-v.plane.y:0;
   if(carta>=0){i.move_x=dx>12?1:dx<-12?-1:0;i.move_y=dy>12?1:dy<-12?-1:0;i.jump_pressed=fabsf(dx)<30&&fabsf(dy)<30&&f%4==0;}
   else i.dash_held=encoge&&f%600>400,i.dash_pressed=encoge&&f%600==401;
   static bool cambio=false;if(bombas&&!cambio){game_set_plane_bomb(&s,1);game_switch_weapon(&s);cambio=true;}}
  memory_debug_step(&s,m==1&&!s.level_won&&s.intro_state==INTRO_STATE_FIGHT?s.enemy.max_hp/dura/60:0);}
 if(m==1&&s.level_id==LEVEL_GRIM){ // Grim: 20 s en cada una de sus tres fases. Se mantiene sobre las nubes.
  static float vivo=0;static int fase=0;static GrimView v;if(grim_view(&s,&v)&&!v.dead){if(v.stage!=fase){fase=v.stage;vivo=0;}if((vivo+=1/60.f)>20&&f%6==0&&v.clip!=GRIM_SIDE_BURN&&v.clip!=GRIM_GROW&&v.dash_t<0)grim_debug_hurt(&s,12);}
  if(s.y<-200||s.x<-560||s.x>200){const GrimPiece*n=nullptr;for(int k=0;k<v.n_pieces;++k){auto&p=v.pieces[k];if(p.kind==GRIM_CLOUD&&p.x>-450&&p.x<100&&p.y<150&&(!n||p.x>n->x))n=&p;}if(n){s.x=n->x;s.y=n->y+90;}}
  i.move_x=0;i.dash_pressed=false;}
}
// El palacio, como platforms/psp/palace.h: de un minijefe se vuelve al tablero con esa casilla ganada. CASILLA=n empieza en la n.
static Hub palacio;
static void tablero(GameState*s,uint32_t k){dice_hub_reset(&palacio,k);if(getenv("CASILLA")){palacio.moved=atoi(getenv("CASILLA"));palacio.hp=3;palacio.safe=(1<<palacio.moved)-1;palacio.entered=true;}game_init_dice(s,LEVEL_KING_DICE,k);}
static void bebidas(GameState*s,uint32_t k){dice_hub_reset(&palacio,k);game_init_dice(s,LEVEL_DICE_BOOZE,k);}
static void fichas(GameState*s,uint32_t k){dice_hub_reset(&palacio,k);game_init_dice(s,LEVEL_DICE_CHIPS,k);}
static void puro(GameState*s,uint32_t k){dice_hub_reset(&palacio,k);game_init_dice(s,LEVEL_DICE_CIGAR,k);}
static void parejita(GameState*s,uint32_t k){dice_hub_reset(&palacio,k);game_init_dice(s,LEVEL_DICE_DOMINO,k);}
static void conejo(GameState*s,uint32_t k){dice_hub_reset(&palacio,k);game_init_dice(s,LEVEL_DICE_RABBIT,k);}
static void caballo(GameState*s,uint32_t k){dice_hub_reset(&palacio,k);game_init_dice(s,LEVEL_DICE_HORSE,k);}
static void mono(GameState*s,uint32_t k){dice_hub_reset(&palacio,k);game_init_dice(s,LEVEL_DICE_MEMORY,k);}
static void ruleta(GameState*s,uint32_t k){dice_hub_reset(&palacio,k);game_init_dice(s,LEVEL_DICE_ROULETTE,k);}
static void bola8(GameState*s,uint32_t k){dice_hub_reset(&palacio,k);game_init_dice(s,LEVEL_DICE_EIGHT_BALL,k);}
static void siguiente(GameState&s,int f){const bool mesa=s.level_id==LEVEL_KING_DICE;const int n=mesa?dice_hub_next(&s):0;if(mesa?!n:!s.level_won||s.win_timer<6.425f)return;
 dice_hub_leave(&s,&palacio);const int va=mesa&&(n==LEVEL_DICE_BOOZE||n==LEVEL_DICE_CHIPS||n==LEVEL_DICE_CIGAR||n==LEVEL_DICE_DOMINO||n==LEVEL_DICE_RABBIT||n==LEVEL_DICE_HORSE||n==LEVEL_DICE_MEMORY||n==LEVEL_DICE_ROULETTE||n==LEVEL_DICE_EIGHT_BALL)?n:LEVEL_KING_DICE;printf("f%d %s: vida %d, casilla %d -> nivel %d\n",f,mesa?"tablero":"minijefe",palacio.hp,palacio.moved,va);
 const bool otro=va!=s.level_id;const int d=s.difficulty,sup=getenv("SUPER")?atoi(getenv("SUPER")):0;game_init_dice(&s,va,f+77);game_set_difficulty(&s,d);if(!plane_boss(va))game_set_weapon(&s,1,0);if(sup)game_set_super(&s,sup);dice_hub_enter(&s,&palacio);
 extern void gu_boss_retry(unsigned);extern void gu_level_super(const GameState&);gu_upcoming(&s);if(otro){gu_level(va);gu_level_super(s);live_expand_level(va);}else gu_boss_retry(va);}
void harbour_fx_reset();void harbour_fx_tick(const GameState&); // shared/harbour_fx.cpp
extern "C" void blimp_debug_set_hp(GameState*,float);
static void bajar(GameState&s,int f){static float hp=-1;if(hp<0)hp=s.enemy.hp;if(f%30==0&&hp>5){hp=min(hp,s.enemy.hp)-8;blimp_debug_set_hp(&s,hp);}}
extern std::vector<std::vector<unsigned char>> maps;extern bool wantMaps;
static void shot(const char*n){FILE*f=fopen(n,"wb");fprintf(f,"P6 480 272 255\n");for(int y=0;y<272;y++)for(int x=0;x<480;x++)fwrite(&fb[y][x],1,3,f);fclose(f);}
int main(int c,char**a){
 if(c<5){puts("sim nivel cuadros cada salida [modo] [fotos]   (ver run.sh)");return 1;}if(chdir(getenv("CARPETA")?getenv("CARPETA"):"/home/claude/gsim/run"))return 1;
 int level=atoi(a[1]),frames=atoi(a[2]),every=atoi(a[3]);const char*out=a[4];nivelg=level;unsigned mode=c>5?atoi(a[5]):0;
 void(*init[])(GameState*,uint32_t)={psp_core_init,game_init_devil,game_init_slime,game_init_frogs,game_init_flower,game_init_blimp,game_init_forest,game_init_tree,0,game_init_shmup_tutorial,0,0,game_init_clown,game_init_baroness,game_init_djimmi,game_init_wally,game_init_grim,game_init_bee,game_init_pirate,game_init_mouse,game_init_robot,game_init_sally,game_init_mermaid,game_init_train,game_init_circus,game_init_funhouse,game_init_mountain,game_init_harbour,tablero,bebidas,fichas,puro,parejita,bola8,caballo,mono,conejo,ruleta};
 if(getenv("LIBRE"))libre=atoi(getenv("LIBRE"));
 const auto inicia=level==LEVEL_MAUSOLEUM?game_init_mausoleum:level==LEVEL_MAUSOLEUM_2?game_init_mausoleum_2:level==LEVEL_MAUSOLEUM_3?game_init_mausoleum_3:init[level];
 static GameState s;inicia(&s,getenv("SEMILLA")?atoi(getenv("SEMILLA")):12345);if(s.level_id!=level){printf("nivel %d\n",s.level_id);return 1;}
 if(getenv("DIFICULTAD"))game_set_difficulty(&s,atoi(getenv("DIFICULTAD")));
 if(level!=5&&level!=9&&!plane_boss(level))game_set_weapon(&s,1,0);static const int super=getenv("SUPER")?atoi(getenv("SUPER")):0;if(super)game_set_super(&s,super);if(level_is_palace(level))dice_hub_enter(&s,&palacio);gu_upcoming(&s);
 extern void gu_toggle_far();if(getenv("COMPLETOS"))gu_toggle_far();
 extern void gu_toggle_culling();if(getenv("SINRECORTE")&&atoi(getenv("SINRECORTE")))gu_toggle_culling();if(getenv("SINGRANO")||getenv("COMPARA")){extern void gu_toggle_film_grain();gu_toggle_film_grain();}{extern void register_cache_power_callback();register_cache_power_callback();}gu_init();cache_expand();gu_character(getenv("MUGMAN")!=nullptr);if(level==24){extern void circus_fx_reset();circus_fx_reset();}if(level==26){extern void mountain_fx_reset();mountain_fx_reset();}if(level==27)harbour_fx_reset();gu_level(level);{extern void gu_level_super(const GameState&);gu_level_super(s);}live_expand_level(level);if(level==6||level==7)warm_tree_weapons();
 char p[200];snprintf(p,200,"%s.csv",out);FILE*csv=fopen(p,"w");fprintf(csv,"f,x,phase,sub,px,empty,opaque,noblend,texblocks,sprites,calls,hojas\n");
 snprintf(p,200,"%s.raw",out);FILE*raw=fopen(p,"wb");float lastx=0;int stuck=0;
 for(int f=0;f<frames;f++){
  InputState i{};bool fight=s.intro_state==INTRO_STATE_FIGHT;
  if(fight){i.shoot_held=true;if((level>=6&&level<13&&level!=LEVEL_MAUSOLEUM)||level==25){i.move_x=1;if(fabsf(s.x-lastx)<1.f)stuck++;else stuck=0;lastx=s.x;if(stuck>5||f%70<2){i.jump_pressed=f%35==0;i.jump_held=true;}if(f%45==0)i.dash_pressed=true;}
   else if(plane_boss(level)){}else if(level==5){i.move_x=0;i.move_y=(f/60)%2?1:-1;if(f<900)i.move_y=0;}else{i.move_x=(f/90)%2?1:-1;if(f%80==0)i.jump_pressed=true;i.jump_held=f%80<20;}}
  if(((level>=6&&level<13)||level==25)&&stuck>90){s.x+=120;s.y+=420;s.grounded=false;stuck=0;}
  drive(s,i,f,mode);
  // POSES=1: dash en suelo y aire, agacharse, girar agachado, apuntar a las ocho direcciones y parry, uno tras otro.
  static const bool poses=getenv("POSES");
  if(poses&&fight&&!plane_boss(level)&&level!=5&&level!=9){
   const int k=f%600,lado=(f/600)%2?1:-1;i={};
   if(k<360){static const int mx[]={0,1,1,1,0,1,1,1},my[]={1,1,0,-1,-1,0,1,0};const int n=k/45;i.lock_held=true;i.shoot_held=k%45>25;i.move_x=mx[n]*lado;i.move_y=my[n];}
   else if(k<420){i.move_y=-1;i.shoot_held=k<390;i.move_x=k>400?-lado:0;}
   else if(k<480){i.shoot_held=true;i.move_x=lado;i.dash_pressed=k==425;i.jump_pressed=k==455;i.jump_held=k<470;if(k==465)i.dash_pressed=true;}
   else{i.shoot_held=true;i.move_x=-lado;i.jump_pressed=k==485||k==497||k==540||k==552;i.jump_held=true;i.dash_pressed=k==575;}
  }
  // TRAZA: una fila por cuadro de pelea. Tras el tick, el jugador queda donde lo grabo Steam.
  static FILE*traza=getenv("TRAZA")?fopen(getenv("TRAZA"),"r"):nullptr;static char fila[1024];float tx=0,ty=0;bool conTraza=false;
  if(traza&&fight){int n,mx,my,jp,jh,dp,dh,lh,sh,ex,parry=0,pausa=0;float dt;
   while(fgets(fila,sizeof fila,traza)&&(fila[0]=='#'||fila[0]=='f')){}
   if(sscanf(fila,"%d,%f,%d,%d,%d,%d,%d,%d,%d,%d,%d,%f,%f,%*[^,],%*[^,],%*[^,],%*[^,],%d,%d",&n,&dt,&mx,&my,&jp,&jh,&dp,&dh,&lh,&sh,&ex,&tx,&ty,&parry,&pausa)==15){
    conTraza=true;i={};i.move_x=mx;i.move_y=my;i.jump_pressed=jp;i.jump_held=jh;i.dash_pressed=dp;i.dash_held=dh;i.lock_held=lh;i.shoot_held=sh;i.ex_pressed=ex;
    s.hitstop_timer=pausa?1/60.f:0;s.invuln_timer=1;}
   fila[0]=0;}
  if(getenv("ALTERNA")&&f%atoi(getenv("ALTERNA"))==0)gu_toggle_far();
  if(super&&fight){s.super_meter=50;i.ex_pressed=f%(super==1?200:600)==(super==1?0:super==2?120:60);if(super==3&&f%600>220)i.move_x=(f/40)%2?1:-1;}
  if(level==LEVEL_KING_DICE)siguiente(s,f); // con el 29, la pelea suelta
  s.hp=3;game_update(&s,&i,1.f/60);if(conTraza){s.x=tx;s.y=ty;}if(level==24){extern uint32_t circus_fx_tick(const GameState&,uint32_t&);uint32_t l;circus_fx_tick(s,l);}if(level==26){extern uint32_t mountain_fx_tick(const GameState&,uint32_t&);uint32_t l;mountain_fx_tick(s,l);}if(level==27)harbour_fx_tick(s);if(getenv("CARGA"))clk+=rand()%atoi(getenv("CARGA"));gu_count_tick(level);
  if(level<6||true){cost={};keep=(f%every==0);recs.clear();maps.clear();wantMaps=keep&&getenv("MAPAS");perf::frame={};cuadro_=f;fstart_=clk;clk+=(level>=6?3000:900)+2500;gu_begin();gu_draw(s,true);wantMaps=false;if(!maps.empty()){static FILE*mf=fopen((string(out)+".maps").c_str(),"wb");int nn[2]={(int)maps.size(),(int)s.x};fwrite(nn,4,2,mf);for(auto&m:maps)fwrite(m.data(),1,m.size(),mf);fflush(mf);}gu_present(nullptr,nullptr,true);Cost k=cost;
   if(keep&&getenv("COMPARA")){for(int z=0;z<3;z++){cost={};recs.clear();gu_begin();gu_draw(s);gu_present(nullptr,nullptr,true);}static uint32_t A[272][512];memcpy(A,fb,sizeof fb);Cost c1=cost;extern bool gu_culling();extern void gu_toggle_culling();cost={};recs.clear();gu_toggle_culling();gu_begin();gu_draw(s);gu_present(nullptr,nullptr,true);gu_toggle_culling();
     int dif=0,mx=0,big=0;for(int y=0;y<272;y++)for(int x=0;x<480;x++){int m=0;for(int b=0;b<24;b+=8)m=max(m,abs(int(A[y][x]>>b&255)-int(fb[y][x]>>b&255)));dif+=m>0;big+=m>3;mx=max(mx,m);}
     static double SA,SB,SQ,SR,SC;static int N,BG,MX;SA+=c1.px;SB+=cost.px;SQ+=c1.sprites;SR+=cost.sprites;SC+=c1.texblocks;N++;BG+=big;MX=max(MX,mx);
     if(big>0){printf("f%d x%.0f dif>3: %d max %d\n",f,s.x,big,mx);char q[200];snprintf(q,200,"%s_MAL%05d_b.ppm",out,f);shot(q);memcpy(fb,A,sizeof fb);snprintf(q,200,"%s_MAL%05d_a.ppm",out,f);shot(q);}
     if(f+every>=frames||s.x>24500)printf("RESUMEN n%d cuadros %d: pantallas %.2f -> %.2f  quads %.0f -> %.0f  peor dif %d, px>3: %d\n",level,N,SB/N/130560,SA/N/130560,SR/N,SQ/N,MX,BG);k=c1;}
   if(getenv("HILDA")&&level==5){BlimpView v;blimp_view(&s,&v);static int la=-1,ma=-1,l1=-1;int m=v.moon_started?v.moon_anim:-1;if(v.lady_anim!=la||m!=ma||v.l1!=l1){printf("%d jefa %d luna %d nube %d hp %.0f miss %u copia\n",f,v.lady_anim,m,v.l1,v.hp,perf::frame.misses);la=v.lady_anim;ma=m;l1=v.l1;}}
   {extern unsigned hud_fallos();static FILE*mf=getenv("FALLOS")?fopen(getenv("FALLOS"),"w"):nullptr;if(mf){BlimpView v;blimp_view(&s,&v);fprintf(mf,"%d,%u,%u,%d,%d,%d\n",f,perf::frame.misses,hud_fallos(),v.lady_anim,v.moon_started?v.moon_anim:-1,v.l1);}}
   ClownView cv={};if(level==12)clown_view(&s,&cv);static BaronessView bv;if(level==13)baroness_view(&s,&bv);static GrimView gv;if(level==16)grim_view(&s,&gv);DjimmiView dv={};if(level==14)djimmi_view(&s,&dv);static WallyView wv;if(level==15)wally_view(&s,&wv);static BeeView ev;if(level==17)bee_view(&s,&ev);static PirateView iv;if(level==18)pirate_view(&s,&iv);static MouseView mv;if(level==19)mouse_view(&s,&mv);static RobotView kv;if(level==20)robot_view(&s,&kv);static MermaidView mmv;if(level==22)mermaid_view(&s,&mmv);static SallyView sv;if(level==21)sally_view(&s,&sv);static TrainView tv;if(level==23)train_view(&s,&tv);static CourtView qv={};if(level==LEVEL_KING_DICE)king_dice_view(&s,&qv);static BoozeView zv;const bool copas=dice_booze_view(&s,&zv);MausoleumView um={};if(level_is_mausoleum(level))mausoleum_view(&s,&um);int ph=copas?2000+zv.pieces[0].state*100+zv.pieces[1].state*10+zv.pieces[2].state+(zv.dead?1000:0):level==LEVEL_KING_DICE?qv.battle*100+qv.king+(qv.dead?1000:0):level_is_mausoleum(level)?um.won*100+um.chalice_state*10+(um.power_t>=0):level==23?tv.stage*100+tv.between*10+(tv.dead?1000:0)+(tv.n_pieces?tv.pieces[0].state:0):level==21?sv.stage*1000+sv.secret*100+(sv.stage>1?(sv.angel_attack?10:0)+sv.sign%8:sv.clip)+(sv.dead?10000:0):level==22?mmv.head_act*10000+mmv.merdusa_act*1000+mmv.queen_act*100+mmv.queen_phase:level==20?kv.stage*1000+kv.arms*100+(kv.chest_alive?0:1)+(kv.hatch_alive?0:2)+(kv.head_alive?0:4)+(kv.stage==ROBOT_INVENTOR?kv.inventor_step*10:0)+(kv.dead_t?10000:0):level==19?mv.stage*100+(mv.stage<2?mv.can_clip*10+(mv.top_clip>2)+(mv.top_clip>6):mv.stage<4?mv.rat_clip:mv.cat_t<300?90:mv.head_clip)+(mv.dead?1000:0):level==18?iv.boat_stage*1000+(iv.squid_stage?100:iv.shark_stage?200:iv.dogs[0].stage?300:0)+iv.pirate_clip+(iv.ko?10000:0):level==17?ev.phase*100+ev.queen_act+ev.plane_flight*1000:level==1?s.devil.boss_state:level==12?cv.stage:level==13?bv.stage*10+bv.boss_id+(bv.dead?100:0):level==14?dv.stage:level==15?wv.form*100+wv.clip+(wv.dead?1000:0):level==16?gv.stage*100+gv.clip+(gv.dead?1000:0):s.enemy.phase,sb=level==1?s.devil.sub_phase:0;
   if(keep){std::set<std::string> hojas;for(auto&q:recs)if(q.tex)hojas.insert(q.tex);fprintf(csv,"%d,%.0f,%d,%d,%u,%u,%u,%u,%u,%u,%u,%u\n",f,s.x,ph,sb,k.px,k.empty,k.opaque,k.noblend,k.texblocks,k.sprites,k.calls,unsigned(hojas.size()));}
   if(f%every==0){for(int y=0;y<272;y++)fwrite(fb[y],4,480,raw);}
   if(getenv("ESTADOS")&&keep){snprintf(p,200,"%s_%05d.bin",out,f);FILE*t=fopen(p,"wb");fwrite(&s,1,sizeof s,t);fclose(t);}
   if(c>6&&f%every==0){snprintf(p,200,"%s_%05d.ppm",out,f);shot(p);snprintf(p,200,"%s_%05d.txt",out,f);FILE*t=fopen(p,"w");for(auto&r:recs)fprintf(t,"%7u vac%3u%% op%3u%% tb%5u spr%3u prim%d  %5.0f,%5.0f %5.0f,%5.0f %s\n",r.c.px,r.c.px?r.c.empty*100/r.c.px:0,r.c.px?r.c.opaque*100/r.c.px:0,r.c.texblocks,r.c.sprites,r.prim,r.x0,r.y0,r.x1,r.y1,r.tex);fclose(t);}
  }
  if(s.level_won&&s.win_timer>6&&!(level==LEVEL_KING_DICE&&s.level_id!=level))break;
  if(level_is_mausoleum(level)&&s.level_won){MausoleumView v;if(mausoleum_view(&s,&v)&&(v.chalice_state==CHALICE_STATE_DONE||v.chalice_state==CHALICE_STATE_NO_CHALICE)&&v.chalice_t>.5f){printf("gana f%d\n",f);break;}}
 }
 if(getenv("DETALLE")){extern void save_devil_detail();save_devil_detail();}
 extern unsigned hud_tarjeta();extern int hud_huecos();printf("tarjeta %u, volteos %u, en cola %u, huecos LIVE %d\n",hud_tarjeta(),flips,queued,hud_huecos());extern unsigned cache_errors;printf("errores %u  x=%.0f\n",cache_errors,s.x);
}
int __attribute__((weak)) psp_action_button(int a){return a%4;} // controls.cpp solo va en la campana
int __attribute__((weak)) campaign_map_world(){return 1;}
