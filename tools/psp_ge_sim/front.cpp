// Campana real (titulo, libro, casa, mausoleo) sobre host.cpp. Uso en run.sh, con FRENTE=1.
#define main host_main
#define anticipate_card host_ac
#define anticipate_results host_ar
#include "host.cpp"
#undef anticipate_card
#undef anticipate_results
#undef main
#include "island.h"
#include "loading.h"
#include "map_perf.h"
#include "live.h"
bool g_running=true;bool nearest=false;
extern "C"{
void isle_menu(MenuState*a,const MenuInput*b,float d){menu_update(a,b,d);}void isle_house(HouseState*a,const InputState*b,bool c,float d){house_update(a,b,c,d);}void isle_tutorial(TutorialState*a,const InputState*b,bool c,float d){tutorial_update(a,b,c,d);}
void isle_shop_tick(void*,float){}void isle_step(MapState*a,const MapInput*b,float d,uint16_t g){map_update_gated(a,b,d,g);}void isle_place(MapState*a,float x,float y){map_place_player(a,x,y);}}
void campaign_boot(AudioEngine&);int campaign_step(const InputState&,unsigned);
AudioEngine motor;HouseState* casa_estado();
LoadingScreen::LoadingScreen(bool){}LoadingScreen::~LoadingScreen(){}
void audio_preload(char const*const*,int,char const*m,float){printf("adelanta %s\n",m);}void audio_preload_drop(){}void music_refill(AudioEngine*){}
namespace perf{void map_enter(unsigned){}void map_sample(){}void map_wake(bool){}}
int main(int c,char**a){if(chdir(getenv("CARPETA")))return 1;int n=atoi(a[1]),cada=atoi(a[2]);const char*out=a[3];
 if(getenv("LIBRE"))libre=atoi(getenv("LIBRE"));
 gu_init();campaign_boot(motor);cache_expand();{unsigned l=libre;printf("libre %u\n",l);}
 int peor=0;unsigned largo=0;
 // INICIO=casa|casa1..casa4 entra directo a la casa; INICIO=mausoleo juega el mausoleo con un bot que hace parry.
 const char* ini=getenv("INICIO");
 if(getenv("IDIOMA"))island.menu.language=atoi(getenv("IDIOMA"));
 if(ini&&getenv("MUGMAN"))island.menu.slots[island.active].is_mugman=true;
 if(getenv("BANDERAS"))island.slot().npc_flags=atoi(getenv("BANDERAS"));if(getenv("MUERTES"))island.slot().death_count=atoi(getenv("MUERTES"));
 if(ini&&!strncmp(ini,"casa",4)){island.enter(House,ini[4]?2:0);if(ini[4]){house_set_talk(casa_estado(),ini[4]-48);casa_estado()->player.x=400;}}
 if(ini&&!strcmp(ini,"tutorial"))island.enter(Tutorial,0);
 if(ini&&!strcmp(ini,"titulo"))island.enter(Title,1); // Como al salir de una partida.
 if(ini&&!strcmp(ini,"mapa")){if(getenv("SITIO")){float x,y;sscanf(getenv("SITIO"),"%f %f",&x,&y);isle_place(&island.map,x,y);}island.enter(World,0);}
 if(ini&&!strcmp(ini,"mapa2")){
  auto& p=island.slot();island.save().used=true;p.root_pack_cleared=p.slime_cleared=p.frogs_cleared=p.blimp_cleared=p.flower_cleared=true;p.contracts_mask=31;
  if(getenv("PASO")){p.isle2.cleared=atoi(getenv("PASO"));p.isle2.contracts=p.isle2.cleared&31;}
  island.travel(2);
  if(getenv("SITIO")){float x,y;sscanf(getenv("SITIO"),"%f %f",&x,&y);isle_place(&island.map,x,y);}
  island.enter(World,0);}
 if(ini&&!strcmp(ini,"mapa3")){
  auto& p=island.slot();island.save().used=true;p.root_pack_cleared=p.slime_cleared=p.frogs_cleared=p.blimp_cleared=p.flower_cleared=true;p.contracts_mask=31;p.isle2.cleared=p.isle2.contracts=31;
  if(getenv("PASO")){p.isle3.cleared=atoi(getenv("PASO"));p.isle3.contracts=p.isle3.cleared&127;}
  island.travel(3);
  if(getenv("SITIO")){float x,y;sscanf(getenv("SITIO"),"%f %f",&x,&y);isle_place(&island.map,x,y);}
  island.enter(World,0);}
 if(ini&&!strcmp(ini,"mausoleo")){
  static GameState s;game_init_mausoleum(&s,12345);game_set_weapon(&s,1,0);if(getenv("MUGMAN"))gu_character(true);else gu_character(false);
  gu_level(LEVEL_MAUSOLEUM);live_expand_level(LEVEL_MAUSOLEUM);extern int campaign_result(GameState&,unsigned);
  int et=-1,pg=-1;
  for(int f=0;f<n;++f){InputState in{};MausoleumView v;mausoleum_view(&s,&v);unsigned edge=0;
   if(!v.won)for(int k=0;k<v.ghost_count;++k){auto&g=v.ghosts[k];if(hypotf(g.x-2,g.y+22)<230){s.x=g.x;s.y=g.y;s.grounded=false;in.jump_pressed=f%2;in.jump_held=true;break;}}
   if(v.won&&f%60==0){edge=PSP_CTRL_CROSS;in.jump_pressed=v.chalice_state<4;}
   s.hp=3;game_update(&s,&in,1.f/60);if(edge)mausoleum_confirm(&s);mausoleum_view(&s,&v);
   if(v.chalice_state!=et||v.chalice_page!=pg){printf("f%d ola %d estado %d pagina %d\n",f,v.wave,v.chalice_state,v.chalice_page);et=v.chalice_state;pg=v.chalice_page;}
   keep=f%cada==0;cost={};recs.clear();perf::frame={};unsigned t=clk;clk+=3000;gu_begin();gu_draw(s);gu_present(nullptr,nullptr,true);
   if(perf::frame.misses)printf("f%d fallos %u %s\n",f,perf::frame.misses,perf::frame.texture?perf::frame.texture:"");
   if(keep){char p[200];snprintf(p,200,"%s_%05d.ppm",out,f);shot(p);}
   if(s.level_won){printf("fin f%d\n",f);break;}}
  printf("errores %u\n",cache_errors);return 0;}
 if(getenv("NPC")){bool ok=false;for(float x=-60;x<60&&!ok;x+=.25f)for(float y=-40;y<40&&!ok;y+=.25f){isle_place(&island.map,x,y);ok=map_npc_at(&island.map,profile_unlocked_gates(island.slot()))==atoi(getenv("NPC"));}printf("npc %d\n",ok);}
 if(getenv("CONTRATO")){island.pending=atoi(getenv("CONTRATO"));island.enter(World,0);puts("contrato");}
 if(getenv("ENTRADA")){float x,y;if(map_entry_return_pos(atoi(getenv("ENTRADA")),&x,&y)){int e=atoi(getenv("ENTRADA"));bool ok=false;
  for(float d=0;d<3&&!ok;d+=.05f)for(int g=0;g<32&&!ok;++g){float X=x+d*cosf(g*.19635f),Y=y+d*sinf(g*.19635f);isle_place(&island.map,X,Y);ok=worldmap_entry_at(island.map)==e;}
  printf("colocado %d\n",ok);}}
 for(int f=0;f<n;++f){unsigned edge=0;
  bool abajo=false;
  for(int k=4;k<c;++k)if(atoi(a[k])==f)edge=PSP_CTRL_CROSS;
  if(getenv("TRI")&&f==atoi(getenv("TRI")))edge=PSP_CTRL_TRIANGLE;
  if(getenv("CIR")&&f==atoi(getenv("CIR")))edge=PSP_CTRL_CIRCLE;
  if(getenv("ABAJO")&&f==atoi(getenv("ABAJO")))abajo=true;if(getenv("ABAJO2")&&f==atoi(getenv("ABAJO2")))abajo=true;
  if(edge)printf("== f%d boton %x\n",f,edge);
  InputState in{};in.jump_pressed=edge;if(abajo)in.move_y=-1;if(getenv("CAMINA")){in.move_x=(f/200)%2?-1:1;in.jump_held=f%60<20;in.jump_pressed|=f%60==0;in.shoot_held=f%120>60;if(f%90==45)in.dash_pressed=true;}keep=f%cada==0;cost={};recs.clear();perf::frame={};unsigned t=clk;clk+=3000;unsigned er=perf::frame.misses;
  campaign_step(in,edge);unsigned d=clk-t;if(d>18000){++largo;printf("f%d escena %d pantalla %d t%.2f: %u us fallos %u %s\n",f,int(island.scene),island.menu.screen,island.menu.timer,d,perf::frame.misses,perf::frame.texture?perf::frame.texture:"");}
  {static int v=-1;int w=int(island.scene)*100+island.menu.screen;if(w!=v){printf("-- f%d escena %d pantalla %d\n",f,int(island.scene),island.menu.screen);v=w;}}
  if(keep){char p[200];snprintf(p,200,"%s_%05d.ppm",out,f);shot(p);}
 }
 printf("cuadros largos %u, errores %u\n",largo,cache_errors);}
