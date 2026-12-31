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
void isle_shop_tick(void*a,float d){shop_tick(static_cast<ShopState*>(a),d);}void isle_step(MapState*a,const MapInput*b,float d,uint16_t g){map_update_gated(a,b,d,g);}void isle_place(MapState*a,float x,float y){map_place_player(a,x,y);}}
void campaign_boot(AudioEngine&);int campaign_step(const InputState&,unsigned);
AudioEngine motor;HouseState* casa_estado();
LoadingScreen::LoadingScreen(bool){}LoadingScreen::~LoadingScreen(){}
void audio_preload(char const*const*,int,char const*m,float){printf("adelanta %s\n",m);}void audio_preload_drop(){}void music_refill(AudioEngine*){}
namespace perf{void map_enter(unsigned){}void map_sample(){}void map_wake(bool){}}
int main(int c,char**a){if(chdir(getenv("CARPETA")))return 1;int n=atoi(a[1]),cada=atoi(a[2]);const char*out=a[3];
 if(getenv("LIBRE"))libre=atoi(getenv("LIBRE"));
 if(getenv("SINGRANO"))gu_toggle_film_grain();gu_init();campaign_boot(motor);cache_expand();{unsigned l=libre;printf("libre %u\n",l);}
 int peor=0;unsigned largo=0;double suma=0,maximo=0;unsigned medidos=0; // MIDE=1: pantallas pintadas en cada cuadro guardado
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
 // INICIO=mapa4: Inkwell Hell con todo lo anterior ganado. PASO=1 con el Rey Dado vencido, 3 tambien el Diablo. PORTON=1: acaba de vencerlo.
 if(ini&&!strcmp(ini,"mapa4")){
  auto& p=island.slot();island.save().used=true;p.root_pack_cleared=p.slime_cleared=p.frogs_cleared=p.blimp_cleared=p.flower_cleared=true;p.contracts_mask=31;p.isle2.cleared=p.isle2.contracts=31;p.isle3.cleared=p.isle3.contracts=127;
  if(getenv("PASO")){p.isle4.cleared=p.isle4.contracts=atoi(getenv("PASO"));p.isle4.grade[0]=p.isle4.grade[1]=getenv("NOTA")?atoi(getenv("NOTA")):8;}
  island.travel(3);island.travel(4);if(getenv("PORTON"))island.obs.seen_gates=0;
  if(getenv("SITIO")){float x,y;sscanf(getenv("SITIO"),"%f %f",&x,&y);isle_place(&island.map,x,y);}
  island.enter(World,0);}
 // INICIO=tienda: la de Porkrind, con MONEDAS y con ARMAS y AMULETOS (mascaras) ya comprados. PULSA="cuadro:boton ..." con D, I, X y O.
 if(ini&&!strcmp(ini,"tienda")){
  auto& p=island.slot();island.save().used=true;p.map_flags=MAP_FLAG_KETTLE_INTRO|MAP_FLAG_TUT_DONE;p.coins=getenv("MONEDAS")?atoi(getenv("MONEDAS")):40;
  if(getenv("ARMAS"))p.owned_weapons|=atoi(getenv("ARMAS"));if(getenv("AMULETOS"))p.owned_charms=atoi(getenv("AMULETOS"));island.enter(Shop,0);}
 // INICIO=viaje2 o viaje3: la primera llegada a esa isla, desde la casa del dado.
 if(ini&&!strncmp(ini,"viaje",5)){
  auto& p=island.slot();island.save().used=true;p.root_pack_cleared=p.slime_cleared=p.frogs_cleared=p.blimp_cleared=p.flower_cleared=true;p.contracts_mask=31;
  if(ini[5]=='3'){p.isle2.cleared=p.isle2.contracts=31;island.travel(2);}
  island.scene=Playing;island.bound_for=ini[5]-48;island.enter(Voyage,0);}
 // INICIO=mausoleo, mausoleo2 o mausoleo3: la visita entera desde el mapa de su isla. El bot para a los fantasmas (con PIERDE=1 no, y sale la
 // tarjeta de derrota) y al acabar se vuelve al mapa, con el aviso del Super. HECHOS=mascara de Super Arts que ya se tienen.
 if(ini&&!strncmp(ini,"mausoleo",8)){
  extern int campaign_result(GameState&,unsigned);extern void campaign_overlay(const GameState&);
  const int isla=ini[8]?ini[8]-48:1;auto& p=island.slot();island.save().used=true;p.map_flags=MAP_FLAG_KETTLE_INTRO|MAP_FLAG_TUT_DONE;
  if(isla>1){p.root_pack_cleared=p.slime_cleared=p.frogs_cleared=p.blimp_cleared=p.flower_cleared=true;p.contracts_mask=31;}if(isla>2)p.isle2.cleared=p.isle2.contracts=31;
  if(getenv("HECHOS")){p.unlocked_supers=atoi(getenv("HECHOS"));p.mausoleum1_cleared=p.unlocked_supers&1;}
  if(isla>1)island.travel(isla);{float x,y;if(map_entry_return_pos(isla==3?MAP_ENTRY_MAUSOLEUM_3:isla==2?MAP_ENTRY_MAUSOLEUM_2:MAP_ENTRY_MAUSOLEUM,&x,&y))isle_place(&island.map,x,y);}island.enter(Playing);
  static GameState s;(isla==3?game_init_mausoleum_3:isla==2?game_init_mausoleum_2:game_init_mausoleum)(&s,12345);gu_character(getenv("MUGMAN")!=nullptr);campaign_level(s);
  gu_level(s.level_id);live_expand_level(s.level_id);
  int et=-1,pg=-1,res=PLAY_ON,fin=0,muere=0;
  for(int f=0;f<n&&res==PLAY_ON;++f){InputState in{};MausoleumView v;mausoleum_view(&s,&v);unsigned edge=0;
   if(!v.won&&f%3==0&&!getenv("PIERDE"))for(int k=0;k<v.ghost_count;++k){auto&g=v.ghosts[k];if(hypotf(g.x-v.urn_x,g.y-v.urn_y)<(g.kind==MAUS_GHOST_CIRCLE?230:320)){s.x=g.x+25;s.y=max(-200.f,g.y-20);s.grounded=false;s.parry_ready=true;in.jump_pressed=true;break;}}
   if(v.won&&v.talking&&f%90==0)edge=PSP_CTRL_CROSS;if(s.hp<=0&&++muere==400)edge=PSP_CTRL_DOWN;if(muere==440)edge=PSP_CTRL_CROSS; // la segunda opcion: al mapa
   if(s.hp>0)game_update(&s,&in,1.f/60);res=campaign_result(s,edge);mausoleum_view(&s,&v);
   if(v.chalice_state!=et||v.chalice_page!=pg){printf("f%d ola %d estado %d pagina %d\n",f,v.wave,v.chalice_state,v.chalice_page);et=v.chalice_state;pg=v.chalice_page;}
   keep=f%cada==0;cost={};recs.clear();perf::frame={};clk+=3000;gu_begin();gu_draw(s);campaign_overlay(s);gu_present(nullptr,nullptr,true);
   if(perf::frame.misses)printf("f%d fallos %u %s\n",f,perf::frame.misses,perf::frame.texture?perf::frame.texture:"");
   if(keep){char q[200];snprintf(q,200,"%s_%05d.ppm",out,f);shot(q);}fin=f;}
  printf("f%d %s\n",fin,res==RETRY?"reintentar":res==EXIT_MAP?"al mapa":res==PLAY_ON?"sigue":"titulo");
  if(res==EXIT_MAP){campaign_return(false);for(int f=0;f<420;++f){keep=f%60==59;cost={};recs.clear();perf::frame={};clk+=3000;campaign_step({},0);if(perf::frame.misses)printf("mapa f%d falta %s\n",f,perf::frame.texture?perf::frame.texture:"");
   if(keep){char q[200];snprintf(q,200,"%s_mapa%03d.ppm",out,f);shot(q);}}}
  MenuState m2{};static ProfileProgress leido;const bool ok=read_profile_file(m2,leido,"isla1.dat")==ProfileRead::Complete;
  printf("archivo %s: supers %d, muertes %u, %u%%\n",ok?"bien":"MAL",leido.slots[0].unlocked_supers,leido.slots[0].death_count,m2.slots[0].percent);
  printf("errores %u\n",cache_errors);return 0;}
 // INICIO=unhp: Goopy con el modo 1 HP numero MODO (1 a 3) desde la isla ISLA (1 o 2). Muere, sale la tarjeta, se pulsa X y dice que quedo.
 if(ini&&!strcmp(ini,"unhp")){
  extern int campaign_result(GameState&,unsigned);extern void campaign_overlay(const GameState&);
  const int isla=getenv("ISLA")?atoi(getenv("ISLA")):1;auto& sl=island.save();auto& p=island.slot();
  sl.used=true;challenge_begin(island.challenge(),getenv("MODO")?atoi(getenv("MODO")):1);
  p.map_flags=MAP_FLAG_KETTLE_INTRO|MAP_FLAG_TUT_DONE;p.coins=5;p.equipped_charm=CHARM_HEALTH_UP_2;
  record_root_pack_win(sl,p,9,100);record_slime_win(sl,p,9,100);
  if(isla==2){island.travel(2);record_isle2_win(sl,p,ISLE2_CLOWN,9,100,false,true);p.coins=1;}
  auto di=[&](const char* que){printf("%s: isla %d, isla1 %d%d, isla2 %x, monedas %u, intentos %u, muertes %u, %u%%, error %d\n",que,int(profile_map_world(p)),p.root_pack_cleared,p.slime_cleared,p.isle2.cleared,p.coins,island.challenge().attempts,p.death_count,sl.percent,island.save_error);};
  di("antes");island.enter(Playing);
  static GameState s;game_init_slime(&s,12345);island.entry=2;island.difficulty=1;gu_character(false);campaign_level(s);printf("vida al entrar %d\n",int(s.hp));
  gu_level(LEVEL_SLIME);live_expand_level(LEVEL_SLIME);
  int res=PLAY_ON;
  for(int f=0;f<n&&res==PLAY_ON;++f){InputState in{};if(f==60)s.hp=0;game_update(&s,&in,1.f/60);
   res=campaign_result(s,f==n-70?PSP_CTRL_CROSS:0);if(f==60)di("al morir");
   keep=f%cada==0;cost={};recs.clear();perf::frame={};clk+=3000;gu_begin();gu_draw(s);campaign_overlay(s);gu_present(nullptr,nullptr,true);
   if(keep){char q[200];snprintf(q,200,"%s_%05d.ppm",out,f);shot(q);}}
  printf("X da %s\n",res==RETRY?"reintentar":res==EXIT_MAP?"mapa":"otra cosa");
  if(res==EXIT_MAP){campaign_return(false);for(int f=0;f<90;++f){keep=f==89;cost={};recs.clear();clk+=3000;campaign_step({},0);if(keep){char q[200];snprintf(q,200,"%s_mapa.ppm",out);shot(q);}}}
  MenuState m2{};static ProfileProgress leido;const bool ok=read_profile_file(m2,leido,"isla1.dat")==ProfileRead::Complete;
  printf("archivo %s: modo %d, punto de control %d, intentos %u\n",ok?"bien":"MAL",leido.challenge[0].mode,leido.challenge[0].checkpoint_world,leido.challenge[0].attempts);
  printf("errores %u\n",cache_errors);return 0;}
 // TODO=1: partida con todo comprado y las listas de jefes llenas, para mirar el menu de equipo.
 if(getenv("TODO")){auto& p=island.slot();p.owned_weapons=63;p.owned_charms=63;p.unlocked_supers=7;slot_set_shots(p,1,4);p.equipped_super=2;p.equipped_charm=5;
  p.played_mask=127;p.contracts_mask=31;p.expert_mask=5;p.root_pack_cleared=p.slime_cleared=p.blimp_cleared=p.flower_cleared=p.frogs_cleared=p.forest_cleared=p.tree_cleared=true;
  p.best_root_pack_grade=13;p.best_slime_grade=12;p.best_blimp_grade=11;p.best_flower_grade=10;p.best_frogs_grade=9;p.best_forest_grade=14;p.best_tree_grade=8;
  for(int k=0;k<7;++k)p.best_time_s[k]=83+k*17;
  auto llena=[](auto& q,int n){for(int k=0;k<n;++k){q.played|=1<<k;q.cleared|=1<<k;q.contracts|=1<<k;q.grade[k]=5+k;q.best_time_s[k]=95+k*21;}q.expert=5;};llena(p.isle2,7);llena(p.isle3,9);}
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
  int rumbo_x=0,rumbo_y=0; // RUMBO="cuadro:x,y ...": desde ese cuadro camina hacia ahi
  if(const char*q=getenv("RUMBO"))for(;q&&*q;q=strchr(q,' ')){while(*q==' ')++q;int g,x,y;if(sscanf(q,"%d:%d,%d",&g,&x,&y)==3&&g<=f){rumbo_x=x;rumbo_y=y;}}
  bool lado=false; // DER="f f f": cuadros en los que se pulsa a la derecha.
  if(const char* q=getenv("DER"))for(char* e;*q;q=e){if(strtol(q,&e,10)==f&&e!=q)lado=true;if(e==q)break;}
  int mueve=lado;if(const char*q=getenv("PULSA"))for(;q&&*q;q=strchr(q,' ')){while(*q==' ')++q;int g=-1;char b=0;if(sscanf(q,"%d:%c",&g,&b)==2&&g==f){
   if(b=='X')edge=PSP_CTRL_CROSS;if(b=='O')edge=PSP_CTRL_CIRCLE;if(b=='D')mueve=1;if(b=='I')mueve=-1;}}
  if(edge)printf("== f%d boton %x\n",f,edge);
  InputState in{};in.jump_pressed=edge;if(abajo)in.move_y=-1;if(mueve)in.move_x=mueve;if(rumbo_x||rumbo_y){in.move_x=rumbo_x;in.move_y=rumbo_y;}if(getenv("CAMINA")){in.move_x=(f/200)%2?-1:1;in.jump_held=f%60<20;in.jump_pressed|=f%60==0;in.shoot_held=f%120>60;if(f%90==45)in.dash_pressed=true;}keep=f%cada==0;cost={};recs.clear();perf::frame={};unsigned t=clk;clk+=3000;unsigned er=perf::frame.misses;
  campaign_step(in,edge);unsigned d=clk-t;
  if(getenv("MIDE")&&f>2&&keep){const double p=cost.px/130560.;suma+=p;++medidos;if(p>maximo)maximo=p;}
  if(d>18000){++largo;printf("f%d escena %d pantalla %d t%.2f: %u us fallos %u %s\n",f,int(island.scene),island.menu.screen,island.menu.timer,d,perf::frame.misses,perf::frame.texture?perf::frame.texture:"");}
  {static int v=-1;int w=int(island.scene)*100+island.menu.screen;if(w!=v){printf("-- f%d escena %d pantalla %d\n",f,int(island.scene),island.menu.screen);v=w;}}
  if(keep){char p[200];snprintf(p,200,"%s_%05d.ppm",out,f);shot(p);}
 }
 if(getenv("MIDE"))printf("pantallas %.2f de media, %.2f de maximo\n",medidos?suma/medidos:0,maximo);
 printf("cuadros largos %u, errores %u\n",largo,cache_errors);}
