#pragma once
// Verificador A/V de Hilda Berg (tools/avcheck): reproduce `<traza>.csv` con el nucleo Rust real
// (`--features avcheck`), dibuja cada cuadro con render_blimp*.cpp contra un SDL falso (sdl_shim.cpp) y
// compara hitboxes, sprites y sonido contra `<traza>_av.jsonl` (tools/GoldenMasterMod/AvCapture.cs).
#include <cstdint>
#include <cstdio>
#include <map>
#include <string>
#include <vector>

struct GameState;

extern "C"
{
    struct AvReplay;
    AvReplay *av_replay_open(const char *csv_path, const char *av_jsonl);
    int32_t av_replay_steer_log(const AvReplay *r, uint32_t i, char *buf, uint32_t cap);
    int32_t av_replay_step(AvReplay *r);
    const GameState *av_replay_state(const AvReplay *r);
    void av_replay_sfx(const AvReplay *r, uint32_t *state_flags, uint32_t *blimp_flags);
    uint32_t av_replay_psfx(const AvReplay *r);
    uint32_t av_replay_updates(const AvReplay *r);
    uint32_t av_replay_sim_errors(const AvReplay *r, char *buf, uint32_t cap);
    void av_replay_close(AvReplay *r);
    uint32_t av_blimp_shapes_tagged(const GameState *state, float (*out)[6], uint8_t *tags, uint32_t cap);
}

// Objeto de un snapshot (igual para Steam y para el port). `b` = centro y semiejes en mundo, como
// SpriteRenderer.bounds / Collider2D.bounds de Unity.
struct AvObj
{
    std::string key;    // objeto de Unity ("BlimpLady", "FlyingBlimp_EnemyA(Clone)", ...)
    std::string sprite; // nombre del Sprite (solo `sp`)
    float cx = 0, cy = 0, hx = 0, hy = 0;
    float angle = 0; // grados (solo port)
    float lw = 0, lh = 0; // semiejes locales antes de girar (solo colliders del port)
    char shape = 0;  // 'B' / 'C' (solo `bx`)
};

struct AvFrame
{
    int f = 0;
    bool snap = false; // trae `sp` / `bx`
    std::vector<AvObj> sp, bx;
    std::vector<std::string> sfx; // "+nombre", "+L:nombre", "-nombre"
};

using AvTrace = std::map<int, AvFrame>; // por numero de cuadro

// av_steam.cpp
bool av_load_steam(const std::string &path, AvTrace &out);

// av_port.cpp: captura del render real (sdl_shim.cpp) y de las formas de colision del cuadro.
void av_port_init();
void av_port_snapshot(const GameState &state, AvFrame &out);
// Dibujo capturado por el SDL falso: atlas 0 = blimp, 1 = blimp_extra; `bg` = fondo/primer plano.
struct AvDraw
{
    int atlas, page, sx, sy, sw, sh;
    float dx, dy, dw, dh, px, py; // destino y pivote (pantalla)
    double angle;
    bool has_pivot, flip_h, flip_v, bg;
};
void av_shim_begin();
const std::vector<AvDraw> &av_shim_draws();
void av_shim_set_bg(bool bg);
struct SDL_Texture *av_shim_texture(int atlas, int page);

// av_audio.cpp: los mismos sonidos que dispatch_tick_audio (main.cpp) con nombres de Steam.
struct AvAudio
{
    uint32_t loops = 0;
    bool started = false; // el motor ya sonaba antes de la traza (PlanePlayerAudioController.Start)
    bool shrunk = false, engine = false, tick = false, shooting = false, ko = false;
    uint8_t super_phase = 0;
    float ko_timer = 0;
    bool sting = false;
};
void av_audio_step(AvAudio &a, const GameState &state, uint32_t state_flags, uint32_t blimp_flags,
                   uint32_t player_flags, float dt, std::vector<std::string> &out);

// av_compare.cpp
struct AvReport;
using AvNotes = std::vector<std::pair<int, std::string>>;
AvReport *av_compare(const AvTrace &steam, const AvTrace &port, const AvNotes &sim, const AvNotes &steer);
int av_print_report(const AvReport *rep, const std::string &title, FILE *out);
void av_free_report(AvReport *rep);
