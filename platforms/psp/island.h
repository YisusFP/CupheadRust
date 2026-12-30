#pragma once
#include "campaign.h"
#include "isle_audio.h"
#include ".isle/house_tutorial.h"
#include ".isle/intro_cutscene.h"
#include ".isle/shop_scene.h"
#include ".isle/render_end.h"
#include ".isle/challenge_mode.h"
#include <pspctrl.h>

extern "C" {
void isle_menu(MenuState*,const MenuInput*,float);
void isle_step(MapState*,const MapInput*,float,uint16_t);
void isle_place(MapState*,float,float);
void isle_house(HouseState*,const InputState*,bool,float);
void isle_tutorial(TutorialState*,const InputState*,bool,float);
}
constexpr float step=1.f/60.f;
// Island::pending: 1 + jefe del contrato (0 a 16), o esto + la isla del mausoleo que se acaba de ganar.
constexpr uint8_t MAUSOLEUM_NOTE=20;
enum Scene { Title, Book, House, Tutorial, World, Shop, Playing, Voyage }; // Voyage: la primera llegada a las islas 2 y 3
struct Island {
    Scene scene;
    AudioEngine* audio;
    SDL_Renderer r;
    MenuState menu;
    ProfileProgress progress;
    MapState map;
    MapObstacleAnimState obs;
    SoundBank clips;
    uint8_t active,difficulty,entry,pending;
    bool save_error,quick;
    uint8_t bound_for; // isla a la que se viaja al acabar Voyage; 0: ninguna
    uint8_t new_mode;  // ChallengeMode elegido para la partida que se esta creando
    SlotProgress& slot(){return progress.slots[active];}
    SaveSlot& save(){return menu.slots[active];}
    ChallengeSlot& challenge(){return progress.challenge[active];}
    ChallengeDeath fall(uint8_t level); // modo 1 HP: aplica lo que cuesta morir; despues hay que guardar
    bool store();
    void remember();
    bool travel(uint8_t world, bool keep_pos = false); // cambia de isla; despues hay que entrar a World
    void place(); // MapData.playerOnePosition de la isla actual
    void enter(Scene next,int spawn=0);
};
extern Island island;
void map_load();
void map_free();
int map_step(const MenuInput&,const InputState&,unsigned);
void map_draw();
bool map_can_pause();
void iris_close();
bool kettle_intro_done(const SlotProgress&);
void campaign_draw_scene();
void apply_menu_volume();
void port_title_begin(TitleMenuAssets&,bool initial);
bool port_card_active();
bool port_notice_step(const MenuInput&);
void port_title_input(const MenuInput&,unsigned edge);
void port_title_draw(TitleMenuAssets&);
bool film_splash(SDL_Renderer*,const MenuState&,TitleMenuAssets&);
void menu_step_psp(MenuState&,const MenuInput&,unsigned edge);
void init_result(GameState&);
Assets& gu_art();
bool psp_overwrite_file(const char* temp, const char* path);
