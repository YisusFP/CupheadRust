#pragma once
#include <SDL.h>
#include "audio.h"
#include "carrot_atlas.h"
#include "cuphead_atlas.h"
#include "dirt_atlas.h"
#include "explo_atlas.h"
#include "ffi_core.h"
#include "hud_atlas.h"
#include "onion_atlas.h"
#include "potato_atlas.h"
#include "radish_atlas.h"
#include "ui_atlas.h"
#include "end_atlas.h"
#include "death_card_atlas.h"
#include "winscreen_atlas.h"
#include "veggies_bg_atlas.h"
#include "devil_bg_atlas.h"
#include "devil_bg2_atlas.h"
#include "devil_p1_atlas.h"
#include "devil_p3_atlas.h"
#include "slime_atlas.h"
#include "slime_bg_atlas.h"
#include "frogs_atlas.h"
#include "frogs_morph_atlas.h"
#include "frogs_bg_atlas.h"
#include "flower_atlas.h"
#include "blimp_atlas.h"
#include "blimp_extra_atlas.h"
#include "forest_atlas.h"
#include "forest_enemy_atlas.h"
#include "tree_atlas.h"
#include "tree_enemy_atlas.h"
#include "rg_ui_atlas.h"
#include "flower_puff_atlas.h"

struct Sprite
{
    SDL_Texture *tex;
    int w;
    int h;
};

struct Assets
{
    // Banco compartido, solo el nivel activo. En PSP las hojas son de 512x512 y Djimmi lleva 175.
#ifdef __PSP__
    Sprite isle2[184], isle2_bg[64];
#else
    Sprite isle2[64], isle2_bg[64];
#endif
    Sprite isle2_loop; // cuadro actual de un fondo animado en JPEG (platforms/pc/jpeg_loop.h)
    Sprite cuphead[CUPHEAD_ATLAS_PAGES + 1]; // +1: Intro_Scared (player_scared_atlas.h, solo The Devil)
    Sprite hud;
    Sprite veggies_bg; // atlas unico 2048x2048 con las 12 capas de paralaje, 7 nubes y columpio
    Sprite potato[POTATO_ATLAS_PAGES];
    Sprite onion[ONION_ATLAS_PAGES];
    Sprite carrot[CARROT_ATLAS_PAGES];
    Sprite dirt[DIRT_ATLAS_PAGES];
    Sprite explo[EXPLO_ATLAS_PAGES];
    Sprite radish[RADISH_ATLAS_PAGES];
    Sprite ui[UI_ATLAS_PAGES]; // tarjetas READY? / WALLOP! / KNOCKOUT / Iris
    Sprite end_pages[END_ATLAS_PAGES]; // YOU DIED, Death Card, WinScreen, fuentes
    Sprite death_card_extra;
    Sprite winscreen_bg;
    Sprite winscreen_atlas[WINSCREEN_ATLAS_PAGES];
    Sprite defeat_background;
    bool defeat_background_captured;
    Sprite film_grain; // 32 frames 512x256 de cuphead_screen_fx (SDL_BLENDMODE_MOD)
    Sprite devil_bg[DEVIL_BG_ATLAS_PAGES];   // sala del trono (Fase 1 y subida)
    Sprite devil_bg2[DEVIL_BG2_ATLAS_PAGES]; // infierno (Fases 2-4) y cueva de la transicion
    Sprite devil_p1[DEVIL_P1_ATLAS_PAGES];
    Sprite devil_p3[DEVIL_P3_ATLAS_PAGES];
    Sprite slime[SLIME_ATLAS_PAGES];
    Sprite slime_bg[SLIME_BG_ATLAS_PAGES];
    Sprite frogs[FROGS_ATLAS_PAGES];             // Ribby & Croaks: ranas, bolas de fuego, luciernagas
    Sprite frogs_morph[FROGS_MORPH_ATLAS_PAGES]; // maquina tragamonedas (se carga al transformarse)
    Sprite frogs_bg[FROGS_BG_ATLAS_PAGES];       // salon de jazz y publico
    Sprite frogs_slot;                           // tira de simbolos de los rodillos
    Sprite frogs_slot_flash;
    Sprite flower[FLOWER_ATLAS_PAGES];           // Cagney Carnation: jefe, plantas, proyectiles, fondo
    Sprite flower_puff[FLOWER_PUFF_ATLAS_PAGES]; // soplo de la bellota (tools/pack_flower_puff.py)
    Sprite blimp[BLIMP_ATLAS_PAGES];             // Hilda Berg: jefa, constelaciones, luna, avion y fondo
    Sprite blimp_extra[BLIMP_EXTRA_ATLAS_PAGES]; // canonero B y peashot encogido (pack_blimp_extra_atlas.py)
#ifndef __PSP__
    Sprite plane_bomb;                           // mini-bombas, explosion e iman EX para Hilda Berg (pack_plane_bombs.py)
#endif
    Sprite forest[FOREST_ATLAS_PAGES];           // Forest Follies: decorado (tools/pack_forest_atlas.py)
    Sprite forest_en[FOREST_EN_ATLAS_PAGES];     // Forest Follies: enemigos y efectos (tools/pack_forest_enemies.py)
    Sprite tree[TREE_ATLAS_PAGES];               // Treetop Trouble: decorado (tools/pack_tree_atlas.py)
    Sprite tree_en[TREE_EN_ATLAS_PAGES];         // Treetop Trouble: enemigos y efectos (tools/pack_tree_enemies.py)
    Sprite rg_ui[RG_UI_ATLAS_PAGES];             // Run & Gun: banners oficiales RUN 'N GUN! y BRAVO!
};

// Clips que caben de un nivel del palacio del Rey Dado (platforms/pc/palace_sfx.h: el que mas trae son 38).
constexpr int PALACE_CLIPS = 48;

struct SoundBank
{
#ifndef __PSP__
    SoundClip palace[PALACE_CLIPS]; // solo el nivel del palacio en curso (platforms/pc/palace_audio.cpp)
    int palace_level;
#endif
    SoundClip sfx_wally[41];
    SoundClip sfx_djimmi[96];
    SoundClip sfx_grim[85];
    SoundClip sfx_bee[163];
    SoundClip isle3_boss[219];
    int isle3_sound_level;
    SoundClip sfx_baroness[89];
    SoundClip sfx_clown[106];
    SoundClip sfx_jump[3];             // player_jump_01..03
    SoundClip sfx_dash[3];             // player_dash_01..03
    SoundClip sfx_shoot;
    SoundClip sfx_shoot_loop;
    SoundClip sfx_parry[2];            // player_parry_slap_01..02
    SoundClip sfx_hit[5];              // player_hit: el AudioManager original elige al azar
    SoundClip sfx_potato_spit[3];      // Potato_Spit_01/002/003
    SoundClip sfx_carrot_beam[2];      // MindMeld_BeamFire_01/02
    SoundClip sfx_carrot_bomb[4];      // Carrot_Bomb_Explode_01..04 (mini-zanahoria destruida)
    SoundClip sfx_knockout;
    SoundClip sfx_ex_fire[4];          // player_ex_forward_ground_01..04
    SoundClip sfx_ex_hit[3];           // player_weapon_peashoot_ex_impact_01..03
    SoundClip sfx_parry_full;
    SoundClip sfx_land[2];             // player_land_ground_01..02
    SoundClip sfx_parry_power[2];      // player_parry_power_up_hit_01..02
    SoundClip sfx_damage_crack[4];     // player_damage_crack_level1..4 (segun vida restante)
    SoundClip sfx_potato_ground;
    SoundClip sfx_potato_worm[2];      // Potato_Spit_Worm_01/02
    SoundClip sfx_worm_explode[2];     // Potato_Worm_Explode_01/02 (lombriz rosa destruida)
    SoundClip sfx_onion_rise;
    SoundClip sfx_onion_crying;
    SoundClip sfx_onion_teardrop[6];   // Onion_Teardrop_01..06
    SoundClip sfx_onion_die;
    SoundClip sfx_onion_bashful;
    SoundClip sfx_radish_start;
    SoundClip sfx_radish_end;
    SoundClip sfx_radish_voice_death;
    SoundClip sfx_radish_death;
    SoundClip sfx_carrot_rise;
    SoundClip sfx_carrot_mindmeld;
    SoundClip sfx_carrot_die;
    SoundClip sfx_boss_explo;
    SoundClip sfx_ko_voice;            // level_announcer_knockout
    SoundClip sfx_defeat_sting;        // level_boss_defeat_sting (silbato de derrota, 1.4s tras KO)
    SoundClip sfx_announcer_ready[5];  // level_announcer_ready (0001_a..e)
    SoundClip sfx_announcer_begin[5];  // level_announcer_begin (0002_a..e)
    SoundClip sfx_player_death[2];     // player_death_01/02
    SoundClip sfx_vinyl_scratch[2];    // sfx_vinyl_scratch_01/02
    SoundClip sfx_menu_card_up;        // Menu_CardUp
    SoundClip sfx_menu_card_down;      // Menu_CardDown
    SoundClip sfx_menu_move;           // Menu_Move
    SoundClip sfx_menu_select;         // Menu_Category_Select
    SoundClip sfx_win_tick[2];         // win_score_tick_01/02
    SoundClip sfx_win_chalk[2];        // win_chalk_scoreboard_01/02
    SoundClip sfx_win_ping[2];         // win_award_ping_01/02
    SoundClip sfx_win_time_loop;       // win_time_loop
    SoundClip sfx_win_time_end;        // win_time_loop_end
    SoundClip sfx_radish_voice_intro;  // veggies_Raddish_Voice_Intro
    SoundClip sfx_radish_bonk;         // level_veggies_raddish_bonk
    SoundClip sfx_radish_loop;         // level_veggies_raddish_loop
    SoundClip sfx_carrot_mindmeld_loop;// level_veggies_mindmeld_loop
    // The Devil (Phase 1 Normal)
    SoundClip sfx_devil_intro_pupils;
    SoundClip sfx_devil_ram_start;
    SoundClip sfx_devil_ram_clap[2];
    SoundClip sfx_devil_ram_slap;
    SoundClip sfx_devil_ram_end;
    SoundClip sfx_devil_spider_intro;
    SoundClip sfx_devil_spider_fall[2];
    SoundClip sfx_devil_spider_hit[2];
    SoundClip sfx_devil_spider_end;
    SoundClip sfx_devil_dragon_start;
    SoundClip sfx_devil_dragon_end;
    SoundClip sfx_devil_trident_start;
    SoundClip sfx_devil_trident_head;
    SoundClip sfx_devil_trident_atk[2];
    SoundClip sfx_devil_trident_end;
    SoundClip sfx_devil_proj_start;
    SoundClip sfx_devil_proj_stop;
    SoundClip sfx_devil_bounce[2];
    SoundClip sfx_devil_ring[2];
    SoundClip sfx_devil_imp_spawn[2];
    SoundClip sfx_devil_imp_death[2];
    SoundClip sfx_devil_p1_death;
    SoundClip sfx_devil_firewall;
    SoundClip sfx_devil_amb_hell;
    SoundClip sfx_devil_trans_sting;
    SoundClip sfx_player_intro_scared; // player_scared_intro (The Devil)
    SoundClip sfx_devil_imp_step[2];
    // The Devil (Phases 2-4 Underground)
    SoundClip sfx_devil_p3_intro_end;
    SoundClip sfx_devil_p3_bomb_appear;
    SoundClip sfx_devil_p3_bomb_atk;
    SoundClip sfx_devil_p3_bomb_explo[2];
    SoundClip sfx_devil_p3_spiral_atk;
    SoundClip sfx_devil_p3_hurt_trans[2];
    SoundClip sfx_devil_p3_hand_rel;
    SoundClip sfx_devil_p3_fat_spawn[2];
    SoundClip sfx_devil_p3_fat_atk[2];
    SoundClip sfx_devil_p3_fat_die[2];
    SoundClip sfx_devil_p3_swoop_atk[2];
    SoundClip sfx_devil_p3_swoop_die[2];
    SoundClip sfx_devil_p3_swoop_spin;
    SoundClip sfx_devil_p3_swoop_end[2];
    SoundClip sfx_devil_p3_cry[2];
    SoundClip sfx_devil_p3_dead_loop;
    // 'Ruse of an Ooze' (Goopy Le Grande)
    SoundClip sfx_slime_intro;
    SoundClip sfx_slime_tiphat[3];
    SoundClip sfx_slime_small_jump[4];
    SoundClip sfx_slime_small_land[5];
    SoundClip sfx_slime_big_jump[5];
    SoundClip sfx_slime_big_land[6];
    SoundClip sfx_slime_big_punch[4];
    SoundClip sfx_slime_stretch_punch[2];
    SoundClip sfx_slime_blink[3];
    SoundClip sfx_slime_tomb_splat[5];
    SoundClip sfx_slime_tomb_taunt[4];
    SoundClip sfx_slime_transform;
    SoundClip sfx_slime_big_death;
    SoundClip sfx_slime_tomb_drop;
    SoundClip sfx_slime_tomb_slide[5];
    SoundClip sfx_slime_tomb_splat_start;
    // Ribby & Croaks: una fila por clave de AudioManager (frogs_sfx_table.h), hasta 6 tomas
    SoundClip sfx_frogs[23][6];
    SoundClip sfx_frogs_loops[9][6];
    // Cagney Carnation (flower_sfx_table.h)
    SoundClip sfx_flower[25][1];
    SoundClip sfx_flower_loops[2][1];
    // Forest Follies: fila k = bit k de ForestEnemyView.sfx (forest_sfx_table.h; 21-22 reposo, 23 moneda), hasta 8 tomas
    SoundClip sfx_forest[24][8];
    // Treetop Trouble: fila k = TREE_SFX_* de tree_sfx_table.h (tools/pack_tree_audio.py), hasta 8 tomas
    SoundClip sfx_tree[20][8];
    // Funfair Fever: fila k = CIRCUS_SFX_* de circus_sfx_table.h (tools/pack_circus_audio.py), hasta 10 tomas
    SoundClip sfx_circus[31][10];
    // Rugged Ridge: fila k = MOUNTAIN_SFX_* de mountain_sfx_table.h (tools/pack_mountain_audio.py)
    SoundClip sfx_mountain[32][10];
    // Hilda Berg y avion (blimp_sfx_table.h)
    SoundClip sfx_blimp[32][5];
    SoundClip sfx_blimp_plane[6][4]; // BLIMP_PLANE_SFX de blimp_sfx_table.h (super_beam_start trae 4 tomas)
    SoundClip sfx_blimp_player[17][16]; // BLIMP_PLAYER_SFX (BlimpView.psfx); player_shoot_hit_cuphead trae 16 tomas
    SoundClip sfx_slime_tomb_death;
    SoundClip sfx_super_beam_start;
    SoundClip sfx_super_beam_loop;
    SoundClip sfx_super_beam_end;
    SoundClip sfx_super_beam_hit;
    SoundClip sfx_super_invincibility;
    SoundClip sfx_super_ghost;
    SoundClip sfx_super_ghost_voice[4];
    SoundClip sfx_bravo[4];            // sfx_platforming_outro_bravo_a..d
};

extern void (*g_load_progress_cb)();
Sprite load_sprite(SDL_Renderer *r, const char *path, SDL_BlendMode blend = SDL_BLENDMODE_BLEND, bool mugman_palette = false);
void free_sprite(Sprite &s);
Assets load_level_assets(SDL_Renderer *r, bool mugman_palette = false);
Assets load_devil_assets(SDL_Renderer *r, bool mugman_palette = false);
Assets load_slime_assets(SDL_Renderer *r, bool mugman_palette = false);
Assets load_frogs_assets(SDL_Renderer *r, bool mugman_palette = false);
Assets load_flower_assets(SDL_Renderer *r, bool mugman_palette = false);
Assets load_isle2_assets(SDL_Renderer *r, uint8_t level, bool mugman);
Assets load_blimp_assets(SDL_Renderer *r, bool mugman_palette = false);
Assets load_forest_assets(SDL_Renderer *r, bool mugman_palette = false);
Assets load_tree_assets(SDL_Renderer *r, bool mugman_palette = false);
// Carga la maquina al empezar la transformacion y libera las ranas cuando ya no se ven.
void step_frogs_assets(SDL_Renderer *r, Assets &assets, const GameState &state);
void ensure_end_assets(SDL_Renderer *r, Assets &assets);
void step_level_phase_assets(SDL_Renderer *r, Assets &assets, const GameState &state);
void reload_retry_assets(SDL_Renderer *r, Assets &assets);
void free_level_assets(Assets &assets);
// Sube pixeles RGBA ya decodificados (los libera) como textura con mezcla alfa.
Sprite sprite_from_rgba(SDL_Renderer *r, unsigned char *pixels, int w, int h);
// The Devil fases 2-4: carga y libera los grupos de devil_p3_atlas segun la fase (devil_assets.cpp).
void devil_assets_step(SDL_Renderer *r, Assets &assets, const GameState &state);
void devil_assets_reset(Assets &assets);
// Carga lo que se ve al empezar el nivel (grupo comun, intro y retratos).
void devil_assets_initial(SDL_Renderer *r, Assets &assets);
// Hilda Berg y Cagney Carnation: carga y descarga por fase en QOI (phase_assets.cpp).
void blimp_assets_initial(SDL_Renderer *r, Assets &assets);
void blimp_assets_plane(SDL_Renderer *r, Assets &assets); // solo el avion y sus balas, sin la jefa
void blimp_assets_step(SDL_Renderer *r, Assets &assets, const GameState &state);
void shmup_tutorial_paper_step(SDL_Renderer *r, Assets &assets, const GameState &state);
void blimp_assets_reset(Assets &assets);
void flower_assets_initial(SDL_Renderer *r, Assets &assets);
void flower_assets_step(SDL_Renderer *r, Assets &assets, const GameState &state);
void flower_assets_reset(Assets &assets);
// Djimmi: lo mismo, mas su desierto animado (jpeg_loop.cpp).
void djimmi_assets_initial(SDL_Renderer *r, Assets &assets);
void djimmi_assets_step(SDL_Renderer *r, Assets &assets, const GameState &state);
void djimmi_assets_reset(Assets &assets);
// Rumor Honeybottoms: el fondo entero al empezar y los personajes por fase.
void bee_assets_initial(SDL_Renderer *r, Assets &assets);
void bee_assets_step(SDL_Renderer *r, Assets &assets, const GameState &state);
void bee_assets_reset(Assets &assets);
void sally_assets_initial(SDL_Renderer *r, Assets &assets);
void sally_assets_step(SDL_Renderer *r, Assets &assets, const GameState &state);
void sally_assets_reset(Assets &assets);
void pirate_assets_initial(SDL_Renderer *r, Assets &assets);
void pirate_assets_step(SDL_Renderer *r, Assets &assets, const GameState &state);
void pirate_assets_reset(Assets &assets);
void mouse_assets_initial(SDL_Renderer *r, Assets &assets);
void mouse_assets_step(SDL_Renderer *r, Assets &assets, const GameState &state);
void mouse_assets_reset(Assets &assets);
// Cala Maria: igual, con el mar entero al empezar y la cueva al final.
void mermaid_assets_initial(SDL_Renderer *r, Assets &assets);
void mermaid_assets_step(SDL_Renderer *r, Assets &assets, const GameState &state);
void mermaid_assets_reset(Assets &assets);
// Dr. Kahl's Robot: fondo entero y los personajes por fase.
void robot_assets_initial(SDL_Renderer *r, Assets &assets);
void robot_assets_step(SDL_Renderer *r, Assets &assets, const GameState &state);
void robot_assets_reset(Assets &assets);
void train_assets_initial(SDL_Renderer *r, Assets &assets);
void train_assets_step(SDL_Renderer *r, Assets &assets, const GameState &state);
void train_assets_reset(Assets &assets);
// Funfair Fever: por tramos del nivel, segun la camara.
void circus_assets_initial(SDL_Renderer *r, Assets &assets);
void circus_assets_step(SDL_Renderer *r, Assets &assets, const GameState &state);
void circus_assets_reset(Assets &assets);
void mountain_assets_initial(SDL_Renderer *r, Assets &assets);
void mountain_assets_step(SDL_Renderer *r, Assets &assets, const GameState &state);
void mountain_assets_reset(Assets &assets);
// Funhouse Frazzle: los dos atlas (personajes y decorado) por tramos de camara.
void funhouse_assets_initial(SDL_Renderer *r, Assets &assets);
void funhouse_assets_step(SDL_Renderer *r, Assets &assets, const GameState &state);
void funhouse_assets_reset(Assets &assets);
void harbour_assets_initial(SDL_Renderer *r, Assets &assets);
void harbour_assets_step(SDL_Renderer *r, Assets &assets, const GameState &state);
void harbour_assets_reset(Assets &assets);
// Los tres mausoleos: la pelea y la isla al entrar, y la escena del caliz durante la ultima ola. `step` lo llama el dibujo, y da
// las hojas: sin `initial` antes (Android) las carga en el primer cuadro.
void mausoleum_assets_initial(SDL_Renderer *r, uint8_t isle);
const Sprite *mausoleum_assets_step(SDL_Renderer *r, const MausoleumView &view);
void mausoleum_assets_reset();
// El palacio del Rey Dado cambia de nivel sin soltar las hojas comunes (palace_assets.cpp); dos son de avion.
void palace_assets_free(Assets &assets);
void plane_sheets_load(SDL_Renderer *r, Assets &assets);
void plane_sheets_free(Assets &assets);

SoundBank load_sound_bank();
void load_isle3_boss_audio(SoundBank &bank, int level);
void free_sound_bank(SoundBank &bank);
