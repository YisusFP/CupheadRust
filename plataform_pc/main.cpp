#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <cstdio>
#include "assets.h"
#include "audio.h"
#include "ffi_core.h"
#include "input.h"
#include "render.h"

// El AudioManager original mapea cada key a varias tomas y elige una al azar
// (Level_Audio.prefab); replicamos esa variacion con un contador determinista.
static uint32_t g_sfx_variant = 0;

static const SoundClip *pick_variant(const SoundClip *set, int count)
{
    for (int i = 0; i < count; i++)
    {
        int idx = (int)((g_sfx_variant + (uint32_t)i) % (uint32_t)count);
        if (set[idx].data)
        {
            g_sfx_variant = (uint32_t)(idx + 1);
            return &set[idx];
        }
    }
    return nullptr;
}

static void play_clip(AudioEngine &audio, const SoundClip &clip, float vol)
{
    audio_play_sfx_unlocked(&audio, &clip, vol);
}

static void play_variant(AudioEngine &audio, const SoundClip *set, int count, float vol)
{
    const SoundClip *clip = pick_variant(set, count);
    if (clip)
        audio_play_sfx_unlocked(&audio, clip, vol);
}

// Level.knockoutSFX_cr: campana + "Knockout!" y 1.4s despues el sting de derrota.
struct KoAudio
{
    bool active;
    float timer;
    bool sting_played;
};

// Level.startBattle_cr: locutor "Ready?" al empezar y "Wallop!" en el evento StartLevel.
struct IntroAudio
{
    bool ready;
    bool begin;
};

static void dispatch_tick_audio(AudioEngine &audio, const SoundBank &bank, const GameState &state,
                                bool &prev_shoot, bool &prev_cry, KoAudio &ko, IntroAudio &intro,
                                float dt)
{
    uint32_t flags = state.sfx_flags;
    bool is_shooting = state.is_shooting;
    bool shoot_changed = (is_shooting != prev_shoot);

    // VeggiesLevelOnion.StopCrying(): el llanto se corta al entrar en Sad_Cry_Break
    // (evento StopCrying en t=0), al morir y al pasar a la zanahoria. El clip dura 10s,
    // asi que hay que silenciarlo explicitamente o sigue sonando en la fase 2.
    bool crying = (state.enemy.alive && state.enemy.phase == 1 && state.enemy.anim_id == 1);
    if (prev_cry && !crying)
    {
        if (audio.dev)
            SDL_LockAudioDevice(audio.dev);
        audio_stop_clip(&audio, &bank.sfx_onion_crying);
        if (audio.dev)
            SDL_UnlockAudioDevice(audio.dev);
    }
    prev_cry = crying;

    bool lock = (flags != 0) || shoot_changed;
    if (lock && audio.dev)
        SDL_LockAudioDevice(audio.dev);

    if (flags & SFX_JUMP)
        play_clip(audio, bank.sfx_jump, 0.6f);
    if (flags & SFX_DASH)
        play_clip(audio, bank.sfx_dash, 0.6f);
    if (flags & SFX_PARRY)
        play_clip(audio, bank.sfx_parry, 0.75f);
    if (flags & SFX_HIT)
        play_variant(audio, bank.sfx_hit, 5, 0.75f);
    // Volumenes exactos por key (AudioSource.m_Volume del banco de scene_level_veggies.unity)
    if (flags & SFX_POTATO_SPIT)
        play_variant(audio, bank.sfx_potato_spit, 3, 0.75f);   // levels_veggies_potato_spit
    if (flags & SFX_CARROT_BEAM)
        play_variant(audio, bank.sfx_carrot_beam, 2, 0.30f);   // level_veggies_carrot_beam
    if (flags & SFX_KNOCKOUT)
        play_clip(audio, bank.sfx_knockout, 0.55f); // Announcer (-7 dB)
    if (flags & SFX_EX_FIRE)
        play_clip(audio, bank.sfx_ex_fire, 0.70f);
    if (flags & SFX_EX_HIT)
        play_clip(audio, bank.sfx_ex_hit, 0.75f);
    if (flags & SFX_PARRY_FULL)
        play_clip(audio, bank.sfx_parry_full, 0.75f);
    if (flags & SFX_LAND)
        play_clip(audio, bank.sfx_land, 0.55f);
    if (flags & SFX_PARRY_POWER)
        play_clip(audio, bank.sfx_parry_power, 0.70f);
    if (flags & SFX_DAMAGE_CRACK)
    {
        // LevelPlayerAnimationController.OnDamageTaken: player_damage_crack_levelN segun la
        // vida ANTES del golpe (4->level1, 3->level2, 2->level3, 1->level4).
        int health_before = state.hp + 1;
        int level = (health_before >= 4) ? 1 : (health_before == 3) ? 2 : (health_before == 2) ? 3 : 4;
        play_clip(audio, bank.sfx_damage_crack[level - 1], 0.70f);
    }
    if (flags & SFX_POTATO_GROUND)
        play_clip(audio, bank.sfx_potato_ground, 0.70f);       // level_veggies_potato_ground
    if (flags & SFX_POTATO_WORM)
        play_variant(audio, bank.sfx_potato_worm, 2, 0.80f);   // level_veggies_potato_spit_worm
    if (flags & SFX_ONION_RISE)
        play_clip(audio, bank.sfx_onion_rise, 0.80f);          // level_veggies_onion_rise
    if (flags & SFX_ONION_CRY)
        play_clip(audio, bank.sfx_onion_crying, 0.65f);        // level_veggies_onion_crying
    if (flags & SFX_ONION_DROP)
        play_variant(audio, bank.sfx_onion_teardrop, 6, 0.45f); // level_veggies_onion_teardrop
    if (flags & SFX_ONION_DIE)
        play_clip(audio, bank.sfx_onion_die, 0.70f);           // level_veggies_onion_die
    if (flags & SFX_ONION_BASHFUL)
        play_clip(audio, bank.sfx_onion_bashful, 0.70f);       // level_veggies_onion_exit_bashful
    if (flags & SFX_RADISH_START)
        play_clip(audio, bank.sfx_radish_start, 0.82f);        // level_veggies_raddish_start
    if (flags & SFX_RADISH_DIE)
        play_clip(audio, bank.sfx_radish_death, 1.00f);        // level_veggies_raddish_death
    if (flags & SFX_CARROT_RISE)
        play_clip(audio, bank.sfx_carrot_rise, 0.75f);         // level_veggies_carrot_rise
    if (flags & SFX_CARROT_MIND)
        play_clip(audio, bank.sfx_carrot_mindmeld, 0.60f);     // level_veggies_mindmeld_start
    if (flags & SFX_CARROT_DIE)
        play_clip(audio, bank.sfx_carrot_die, 1.00f);          // level_veggies_carrot_die
    if (flags & SFX_BOSS_EXPLO)
        play_clip(audio, bank.sfx_boss_explo, 0.80f);          // level_explosion_boss_death (m_Volume=0.8)
    if (flags & SFX_WORM_EXPLODE)
        play_variant(audio, bank.sfx_worm_explode, 2, 1.00f);  // level_veggies_potato_worm_explode
    if (flags & SFX_CARROT_BOMB)
        play_variant(audio, bank.sfx_carrot_bomb, 4, 1.00f);   // level_veggies_carrot_projectile_death
    if (flags & SFX_RADISH_END)
        play_clip(audio, bank.sfx_radish_end, 0.85f);          // level_veggies_raddish_end
    if (flags & SFX_RADISH_VOICE_DIE)
        play_clip(audio, bank.sfx_radish_voice_death, 0.85f);  // veggies_raddish_voice_death
    if (shoot_changed)
    {
        if (is_shooting)
            play_clip(audio, bank.sfx_shoot, 0.22f);
        audio_set_shoot_loop_unlocked(&audio, &bank.sfx_shoot_loop, is_shooting, 0.20f);
        prev_shoot = is_shooting;
    }
    if (lock && audio.dev)
        SDL_UnlockAudioDevice(audio.dev);

    // Level.startBattle_cr: aviso de inicio de pelea (no gasta bits de SFX)
    if (state.intro_state == 0)
    {
        if (!intro.ready && state.intro_timer >= 0.4f)
        {
            intro.ready = true;
            if (audio.dev)
                SDL_LockAudioDevice(audio.dev);
            play_clip(audio, bank.sfx_announcer_ready, 0.90f);
            if (audio.dev)
                SDL_UnlockAudioDevice(audio.dev);
        }
        if (!intro.begin && state.intro_timer >= INTRO_CARD_START + INTRO_READY_LEN)
        {
            intro.begin = true;
            if (audio.dev)
                SDL_LockAudioDevice(audio.dev);
            play_clip(audio, bank.sfx_announcer_begin, 0.90f);
            if (audio.dev)
                SDL_UnlockAudioDevice(audio.dev);
        }
    }

    // Level.knockoutSFX_cr: campana + voz. La campana llega como SFX_KNOCKOUT; la voz
    // se dispara con ese flag o al marcarse level_won (lo que ocurra primero).
    if (!ko.active && (state.level_won || (flags & SFX_KNOCKOUT)))
    {
        ko.active = true;
        ko.timer = 0.0f;
        ko.sting_played = false;
        if (audio.dev)
            SDL_LockAudioDevice(audio.dev);
        play_clip(audio, bank.sfx_ko_voice, 0.55f); // Announcer (-7 dB)
        if (audio.dev)
            SDL_UnlockAudioDevice(audio.dev);
    }
    if (ko.active && !ko.sting_played)
    {
        ko.timer += dt;
        if (ko.timer >= 1.4f)
        {
            ko.sting_played = true;
            if (audio.dev)
                SDL_LockAudioDevice(audio.dev);
            play_clip(audio, bank.sfx_defeat_sting, 0.48f); // Music_Sting (-5.7 dB) * 0.75
            if (audio.dev)
                SDL_UnlockAudioDevice(audio.dev);
        }
    }
}

int main()
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        std::fprintf(stderr, "SDL_Init fallo: %s\n", SDL_GetError());
        return 1;
    }
    // Sin audio el juego sigue funcionando (audio.dev queda en 0 y todo se omite)
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0)
        std::fprintf(stderr, "Audio no disponible: %s\n", SDL_GetError());
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    SDL_Window *window = SDL_CreateWindow("cuphead", SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED, 1280, 720,
                                          SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!window)
    {
        std::fprintf(stderr, "SDL_CreateWindow fallo: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_Renderer *renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer)
    {
        std::fprintf(stderr, "Render acelerado no disponible (%s); usando software\n", SDL_GetError());
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    }
    if (!renderer)
    {
        std::fprintf(stderr, "SDL_CreateRenderer fallo: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    SDL_RenderSetLogicalSize(renderer, 1280, 720);

    Assets assets = load_level_assets(renderer);

    AudioEngine audio = {};
    audio_start(&audio);
    SoundBank bank = load_sound_bank();
    music_open_stream(&audio, "assets/audio/bgm_veggies.wav", 0.34f); // BGM (-3.5 dB) + BGM_Level (-6 dB)

    GameState state = {};
    uint32_t seed = (SDL_GetTicks() ^ (uint32_t)SDL_GetPerformanceCounter()) | 1u;
    game_init(&state, seed);

    bool running = true;
    bool show_debug = false;
    bool prev_shoot = false;
    bool prev_cry = false;
    bool first_frame = true;
    KoAudio ko = {};
    IntroAudio intro = {};
    InputTracker tracker = {};
    SDL_Event event;

    Uint64 prev_ticks = SDL_GetPerformanceCounter();
    double freq = (double)SDL_GetPerformanceFrequency();
    double accumulator = 0.0;
    const double FIXED_DT = 1.0 / 60.0;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = false;
        }

        const Uint8 *keys = SDL_GetKeyboardState(nullptr);
        FrameInput frame = poll_frame_input(tracker, keys);
        bool did_step = false;

        if (frame.retry_pressed)
        {
            audio_stop_sfx(&audio);
            reload_retry_assets(renderer, assets);
            uint32_t retry_seed = (SDL_GetTicks() ^ (uint32_t)SDL_GetPerformanceCounter()) | 1u;
            game_init(&state, retry_seed);
            accumulator = 0.0;
            prev_shoot = false;
            prev_cry = false;
            ko = {};
            intro = {};
            tracker.pending_jump = false;
            tracker.pending_dash = false;
            tracker.pending_ex = false;
            did_step = true;
        }

        if (frame.debug_toggled)
        {
            show_debug = !show_debug;
            did_step = true;
        }

        Uint64 now_ticks = SDL_GetPerformanceCounter();
        double frame_time = (double)(now_ticks - prev_ticks) / freq;
        prev_ticks = now_ticks;
        if (frame_time > 0.1)
            frame_time = 0.1;
        accumulator += frame_time;

        InputState step_input = frame.game;
        while (accumulator >= FIXED_DT)
        {
            step_input.jump_pressed = tracker.pending_jump;
            step_input.dash_pressed = tracker.pending_dash;
            step_input.ex_pressed = tracker.pending_ex;
            tracker.pending_jump = false;
            tracker.pending_dash = false;
            tracker.pending_ex = false;

            game_update(&state, &step_input, (float)FIXED_DT);
            accumulator -= FIXED_DT;
            did_step = true;
            dispatch_tick_audio(audio, bank, state, prev_shoot, prev_cry, ko, intro, (float)FIXED_DT);
        }

        music_refill(&audio);
        step_level_phase_assets(renderer, assets, state);
        if (did_step || first_frame)
        {
            render_game(renderer, state, assets, show_debug);
            first_frame = false;
        }
        else
        {
            // Sin paso ni dibujo no hay vsync que frene el bucle: cede la CPU hasta el
            // siguiente paso de simulacion (antes giraba al 100% en monitores > 60 Hz).
            SDL_Delay(1);
        }
    }

    audio_shutdown(&audio);
    free_sound_bank(bank);
    free_level_assets(assets);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
