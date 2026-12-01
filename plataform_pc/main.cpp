#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <vector>
#ifdef _WIN32
#include <direct.h>
#else
#include <unistd.h>
#endif
#include "assets.h"
#include "audio.h"
#include "debug_draw.h"
#include "ffi_core.h"
#include "greybox.h"
#include "input.h"
#include "render.h"
#include "render_end.h"
#include "overworld.h"
#include "worldmap.h"
#include "menu_profile.h"
#include "house_tutorial.h"
#include "title_menu.h"
#include "film_grain.h"
#include "frogs_sfx_table.h"
#include "flower_sfx_table.h"
#include "blimp_sfx_table.h"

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

// AudioManager.Stop(key): corta todas las tomas de una key (p. ej. slime_tombstone_slide).
static void stop_variant_set(AudioEngine &audio, const SoundClip *set, int count)
{
    for (int i = 0; i < count; ++i)
        audio_stop_clip(&audio, &set[i]);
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

static void play_variant_pitched(AudioEngine &audio, const SoundClip *set, const float *pitches, int count, float vol)
{
    for (int i = 0; i < count; i++)
    {
        int idx = (int)((g_sfx_variant + (uint32_t)i) % (uint32_t)count);
        if (set[idx].data)
        {
            g_sfx_variant = (uint32_t)(idx + 1);
            audio_play_sfx_unlocked(&audio, &set[idx], vol, pitches ? pitches[idx] : 1.0f);
            return;
        }
    }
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
    bool radish_active;
    bool radish_bonk;
    bool radish_loop;
    bool carrot_loop;
    bool devil_firewall_loop;
    bool devil_amb_loop;
    bool devil_p3_bgm;
    bool devil_swoop_spin_loop;
    bool devil_dead_loop;
};

static void sync_ambient_loops(AudioEngine &audio, const SoundBank &bank, const GameState &state, IntroAudio &st)
{
    const Radish &rad = state.veggies.radish;
    bool rad_on = rad.active;
    // anim_level_veggies_radish_intro.anim: RaddishVoiceIntroSFX @ 0.0833s, RaddishBonkSFX @ 0.375s
    if (!st.radish_active && rad_on && !rad.dead && rad.anim_id == 0 && rad.anim_time >= 0.0833333f)
    {
        st.radish_active = true;
        if (audio.dev) SDL_LockAudioDevice(audio.dev);
        play_clip(audio, bank.sfx_radish_voice_intro, 0.70f);
        if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
    }
    if (rad_on && !rad.dead && rad.anim_id == 0 && !st.radish_bonk && rad.anim_time >= 0.375f)
    {
        st.radish_bonk = true;
        if (audio.dev) SDL_LockAudioDevice(audio.dev);
        play_clip(audio, bank.sfx_radish_bonk, 0.70f);
        if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
    }
    // VeggiesLevelOnionHomingHeart.start_cr(): PlayLoop("level_veggies_raddish_loop") 1s tras Radish_Intro (timer <= 0)
    bool rad_rolling = rad_on && !rad.dead && rad.anim_id == 1 && rad.timer <= 0.0f && !state.level_won;
    if (rad_rolling && !st.radish_loop)
    {
        if (audio.dev) SDL_LockAudioDevice(audio.dev);
        audio_play_sfx_loop_unlocked(&audio, &bank.sfx_radish_loop, 0.50f);
        if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
    }
    else if (!rad_rolling && st.radish_loop)
    {
        if (audio.dev) SDL_LockAudioDevice(audio.dev);
        audio_stop_clip(&audio, &bank.sfx_radish_loop);
        if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
    }
    if (!rad_on)
    {
        st.radish_active = false;
        st.radish_bonk = false;
    }
    st.radish_loop = rad_rolling;

    // VeggiesLevelCarrot.carrot_cr(): mindLoop empieza en OnInAnimComplete (0.9583s)
    bool carrot_ready = (state.enemy.anim_id != 4) || (state.enemy.anim_time >= 0.9583333f);
    bool carrot_on = state.enemy.alive && state.enemy.phase == 2 && carrot_ready
                  && state.enemy.anim_id != 5 && !state.level_won;
    if (carrot_on && !st.carrot_loop)
    {
        if (audio.dev) SDL_LockAudioDevice(audio.dev);
        audio_play_sfx_loop_unlocked(&audio, &bank.sfx_carrot_mindmeld_loop, 0.30f);
        if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
    }
    else if (!carrot_on && st.carrot_loop)
    {
        if (audio.dev) SDL_LockAudioDevice(audio.dev);
        audio_stop_clip(&audio, &bank.sfx_carrot_mindmeld_loop);
        if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
    }
    st.carrot_loop = carrot_on;

    bool fw_on = (state.level_id == LEVEL_DEVIL) && state.devil.hole_open && !state.level_won && state.hp > 0;
    if (fw_on && !st.devil_firewall_loop)
    {
        if (audio.dev) SDL_LockAudioDevice(audio.dev);
        audio_play_sfx_loop_unlocked(&audio, &bank.sfx_devil_firewall, 0.45f);
        if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
    }
    else if (!fw_on && st.devil_firewall_loop)
    {
        if (audio.dev) SDL_LockAudioDevice(audio.dev);
        audio_stop_clip(&audio, &bank.sfx_devil_firewall);
        if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
    }
    st.devil_firewall_loop = fw_on;

    bool amb_on = (state.level_id == LEVEL_DEVIL) && !state.level_won && state.hp > 0;
    if (amb_on && !st.devil_amb_loop)
    {
        if (audio.dev) SDL_LockAudioDevice(audio.dev);
        audio_play_sfx_loop_unlocked(&audio, &bank.sfx_devil_amb_hell, 0.26f);
        if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
    }
    else if (!amb_on && st.devil_amb_loop)
    {
        if (audio.dev) SDL_LockAudioDevice(audio.dev);
        audio_stop_clip(&audio, &bank.sfx_devil_amb_hell);
        if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
    }
    st.devil_amb_loop = amb_on;

    if (state.level_id == LEVEL_DEVIL && state.devil.bgm_p3_started && !st.devil_p3_bgm)
    {
        st.devil_p3_bgm = true;
        music_open_stream(&audio, "assets/audio/bgm_devil_p3.wav", 0.22f);
    }
    // Autocorreccion: si suena la pista de otro nivel (o la del titulo/mapa) dentro del Devil, se restaura la
    // que toca (MUS_DevilPhase1_2 hasta la transicion, MUS_DevilPhase3 despues).
    if (state.level_id == LEVEL_DEVIL && !state.level_won)
    {
        const bool p3 = state.devil.bgm_p3_started;
        const char *want = p3 ? "assets/audio/bgm_devil_p3.wav" : "assets/audio/bgm_devil_p1.wav";
        const char *cur = music_current_path();
        if (cur && std::strcmp(cur, want) != 0)
        {
            st.devil_p3_bgm = p3;
            music_open_stream(&audio, want, p3 ? 0.22f : 0.20f);
        }
    }

    bool spin_on = false;
    if (state.level_id == LEVEL_DEVIL && state.devil.underground && !state.level_won && state.hp > 0)
    {
        for (int i = 0; i < MAX_DEVIL_SWOOPERS; i++)
        {
            if (state.devil.swoopers[i].active && state.devil.swoopers[i].state_id == 5)
            {
                spin_on = true;
                break;
            }
        }
    }
    if (spin_on && !st.devil_swoop_spin_loop)
    {
        if (audio.dev) SDL_LockAudioDevice(audio.dev);
        audio_play_sfx_loop_unlocked(&audio, &bank.sfx_devil_p3_swoop_spin, 0.55f);
        if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
    }
    else if (!spin_on && st.devil_swoop_spin_loop)
    {
        if (audio.dev) SDL_LockAudioDevice(audio.dev);
        audio_stop_clip(&audio, &bank.sfx_devil_p3_swoop_spin);
        if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
    }
    st.devil_swoop_spin_loop = spin_on;

    bool dead_on = (state.level_id == LEVEL_DEVIL) && state.level_won && state.win_timer < 5.5f;
    if (dead_on && !st.devil_dead_loop)
    {
        if (audio.dev) SDL_LockAudioDevice(audio.dev);
        audio_play_sfx_loop_unlocked(&audio, &bank.sfx_devil_p3_dead_loop, 0.72f);
        if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
    }
    else if (!dead_on && st.devil_dead_loop)
    {
        if (audio.dev) SDL_LockAudioDevice(audio.dev);
        audio_stop_clip(&audio, &bank.sfx_devil_p3_dead_loop);
        if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
    }
    st.devil_dead_loop = dead_on;
}

// audio_stop_sfx (pausa, retry, cambio de modo) corta tambien los bucles de Hilda Berg (pedaleo, rueda de
// Geminis, motor, disparo, tic-tac del super): al volver hay que reiniciarlos aunque el estado no cambie.
static bool g_blimp_audio_resync = false;

static void stop_all_sfx(AudioEngine *audio)
{
    audio_stop_sfx(audio);
    g_blimp_audio_resync = true;
}

static void dispatch_tick_audio(AudioEngine &audio, const SoundBank &bank, const GameState &state,
                                bool &prev_shoot, bool &prev_cry, KoAudio &ko, IntroAudio &intro,
                                float dt)
{
    uint32_t flags = state.sfx_flags;
    uint32_t dflags = state.devil.sfx_flags;
    uint32_t p3flags = state.devil.sfx_p3_flags;
    uint32_t sflags = state.slime.sfx_flags;
    uint32_t fflags = 0;
    uint32_t floops = 0;
    uint32_t wflags = 0;
    uint32_t bflags = 0;
    uint32_t bloops = 0;
    uint32_t bpsfx = 0;
    uint32_t bploops = 0;
    bool blimp_shrunk = false;
    bool blimp_engine = false;
    uint8_t blimp_super = 0;
    if (state.level_id == LEVEL_FLOWER)
    {
        FlowerView wv;
        if (flower_view(&state, &wv))
            wflags = wv.sfx;
    }
    if (state.level_id == LEVEL_FROGS)
    {
        FrogsView fv;
        if (frogs_view(&state, &fv))
        {
            fflags = fv.sfx;
            floops = fv.loops;
        }
    }
    if (state.level_id == LEVEL_BLIMP)
    {
        BlimpView bv;
        if (blimp_view(&state, &bv))
        {
            bflags = bv.sfx;
            bloops = bv.loops;
            blimp_shrunk = (bv.plane_flags & 1) != 0;
            // PlanePlayerAudioController: PlayLoop en Start y ningun Stop (sigue con el K.O. y al morir).
            blimp_engine = true;
            blimp_super = bv.super_phase;
            bpsfx = bv.psfx;
            bploops = bv.ploops;
        }
    }
    static uint32_t s_blimp_loops = 0;
    static const SoundClip *s_blimp_loop_clip[32] = {};
    static bool s_blimp_shrunk = false;
    static bool s_blimp_engine = false;
    static uint8_t s_blimp_super = 0;
    static bool s_blimp_tick = false;
    if (g_blimp_audio_resync)
    {
        // Los clips ya no suenan: se olvida lo que estaba activo para que todo bucle vigente vuelva a empezar.
        g_blimp_audio_resync = false;
        s_blimp_loops = 0;
        for (const SoundClip *&c : s_blimp_loop_clip)
            c = nullptr;
        s_blimp_engine = false;
        s_blimp_tick = false;
        if (state.level_id == LEVEL_BLIMP)
            prev_shoot = false; // el bucle de disparo tambien se corto
    }
    const bool blimp_tick = (blimp_super == 2); // PlaneSuperBomb: PlayLoop en EndIntroAnimation, Stop en Fire
    // Hilda Berg: el bucle de disparo lo lleva el core (PlayLoop en fireBasic, Stop en EndBasic, tambien con el EX).
    bool is_shooting = (state.level_id == LEVEL_BLIMP) ? (bploops & 1) != 0 : state.is_shooting;
    bool shoot_changed = (is_shooting != prev_shoot);

    // VeggiesLevelOnion.StopCrying(): el llanto se corta al entrar en Sad_Cry_Break
    // (evento StopCrying en t=0), al morir y al pasar a la zanahoria. El clip dura 10s,
    // asi que hay que silenciarlo explicitamente o sigue sonando en la fase 2.
    bool crying = (state.level_id == LEVEL_VEGGIES && state.enemy.alive && state.enemy.phase == 1 && state.enemy.anim_id == 1);
    if (prev_cry && !crying)
    {
        if (audio.dev)
            SDL_LockAudioDevice(audio.dev);
        audio_stop_clip(&audio, &bank.sfx_onion_crying);
        if (audio.dev)
            SDL_UnlockAudioDevice(audio.dev);
    }
    prev_cry = crying;

    bool blimp_changed = (bflags != 0) || (bpsfx != 0) || (bloops != s_blimp_loops) || (blimp_shrunk != s_blimp_shrunk) ||
                         (blimp_engine != s_blimp_engine) || (blimp_super != s_blimp_super) || (blimp_tick != s_blimp_tick);

    bool lock = (flags != 0) || (dflags != 0) || (p3flags != 0) || (sflags != 0) || (wflags != 0) || (fflags != 0) || blimp_changed || shoot_changed;
    if (lock && audio.dev)
        SDL_LockAudioDevice(audio.dev);

    // Volumenes exactos: AudioSource.m_Volume * bus del AudioMixer (Announcer=-7dB, creatures=-3.5dB)
    if (flags & SFX_JUMP)
        play_variant(audio, bank.sfx_jump, 3, 0.50f);
    if (flags & SFX_DASH)
        play_variant(audio, bank.sfx_dash, 3, 0.80f);
    if (flags & SFX_PARRY)
        play_variant(audio, bank.sfx_parry, 2, 1.00f);
    if (flags & SFX_HIT)
        play_variant(audio, bank.sfx_hit, 5, 0.60f);
    if (flags & SFX_POTATO_SPIT)
        play_variant(audio, bank.sfx_potato_spit, 3, 0.50f);   // 0.75 * creatures(-3.5dB)
    if (flags & SFX_CARROT_BEAM)
        play_variant(audio, bank.sfx_carrot_beam, 2, 0.22f);   // 0.30 * creatures
    if (flags & SFX_KNOCKOUT)
        play_clip(audio, bank.sfx_knockout, 0.90f);            // sfx_level_announcer_knockout_bell
    if (flags & SFX_EX_FIRE)
        play_variant(audio, bank.sfx_ex_fire, 4, 1.00f);       // sfx_player_ex_forward_ground
    if (flags & SFX_EX_HIT)
        play_variant(audio, bank.sfx_ex_hit, 3, 0.60f);        // sfx_player_ex_impact
    if (flags & SFX_PARRY_FULL)
        play_clip(audio, bank.sfx_parry_full, 1.00f);
    if (flags & SFX_LAND)
        play_variant(audio, bank.sfx_land, 2, 0.25f);          // sfx_player_land_ground
    if (flags & SFX_PARRY_POWER)
        play_variant(audio, bank.sfx_parry_power, 2, 0.90f);
    if (flags & SFX_DAMAGE_CRACK)
    {
        static const float CRACK_VOL[4] = {0.70f, 0.75f, 0.80f, 0.82f};
        int health_before = state.hp + 1;
        int level = (health_before >= 4) ? 1 : (health_before == 3) ? 2 : (health_before == 2) ? 3 : 4;
        play_clip(audio, bank.sfx_damage_crack[level - 1], CRACK_VOL[level - 1]);
    }
    if (flags & SFX_POTATO_GROUND)
        play_clip(audio, bank.sfx_potato_ground, 0.50f);       // 0.70 * creatures
    if (flags & SFX_POTATO_WORM)
        play_variant(audio, bank.sfx_potato_worm, 2, 0.55f);   // 0.80 * creatures
    if (flags & SFX_ONION_RISE)
        play_clip(audio, bank.sfx_onion_rise, 0.55f);          // 0.80 * creatures
    if (flags & SFX_ONION_CRY)
        play_clip(audio, bank.sfx_onion_crying, 0.45f);        // 0.65 * creatures
    if (flags & SFX_ONION_DROP)
    {
        // scene_level_veggies.unity: cada gota tiene pitch propio (001..006) y suena por cada impacto
        static const float DROP_PITCH[6] = {1.03f, 1.00f, 0.96f, 1.02f, 0.98f, 1.00f};
        int drops = (state.veggies.onion_drops > 0) ? (int)state.veggies.onion_drops : 1;
        for (int d = 0; d < drops; d++)
            play_variant_pitched(audio, bank.sfx_onion_teardrop, DROP_PITCH, 6, 0.32f);
    }
    if (flags & SFX_ONION_DIE)
        play_clip(audio, bank.sfx_onion_die, 0.50f);           // 0.70 * creatures
    if (flags & SFX_ONION_BASHFUL)
        play_clip(audio, bank.sfx_onion_bashful, 0.50f);
    if (flags & SFX_RADISH_START)
        play_clip(audio, bank.sfx_radish_start, 0.58f);
    if (flags & SFX_RADISH_DIE)
        play_clip(audio, bank.sfx_radish_death, 0.70f);
    if (flags & SFX_CARROT_RISE)
        play_clip(audio, bank.sfx_carrot_rise, 0.52f);
    if (flags & SFX_CARROT_MIND)
        play_clip(audio, bank.sfx_carrot_mindmeld, 0.42f);
    if (flags & SFX_CARROT_DIE)
        play_clip(audio, bank.sfx_carrot_die, 0.70f);
    if (flags & SFX_BOSS_EXPLO)
        play_clip(audio, bank.sfx_boss_explo, 0.80f);
    if (flags & SFX_WORM_EXPLODE)
        play_variant(audio, bank.sfx_worm_explode, 2, 0.68f);
    if (flags & SFX_CARROT_BOMB)
        play_variant(audio, bank.sfx_carrot_bomb, 4, 0.68f);
    if (flags & SFX_RADISH_END)
        play_clip(audio, bank.sfx_radish_end, 0.60f);
    if (flags & SFX_RADISH_VOICE_DIE)
        play_clip(audio, bank.sfx_radish_voice_death, 0.60f);
    if (flags & SFX_PLAYER_DEATH)
        play_variant(audio, bank.sfx_player_death, 2, 1.00f);
    if (dflags & DEVIL_SFX_INTRO_PUPILS)
        play_clip(audio, bank.sfx_devil_intro_pupils, 0.65f);
    if (dflags & DEVIL_SFX_RAM_START)
        play_clip(audio, bank.sfx_devil_ram_start, 0.70f);
    if (dflags & DEVIL_SFX_RAM_CLAP)
    {
        play_variant(audio, bank.sfx_devil_ram_clap, 2, 0.85f);
        play_clip(audio, bank.sfx_devil_ram_slap, 0.75f);
    }
    if (dflags & DEVIL_SFX_RAM_END)
        play_clip(audio, bank.sfx_devil_ram_end, 0.65f);
    if (dflags & DEVIL_SFX_SPIDER_INTRO)
        play_clip(audio, bank.sfx_devil_spider_intro, 0.72f);
    if (dflags & DEVIL_SFX_SPIDER_FALL)
        play_variant(audio, bank.sfx_devil_spider_fall, 2, 0.65f);
    if (dflags & DEVIL_SFX_SPIDER_HIT)
        play_variant(audio, bank.sfx_devil_spider_hit, 2, 0.80f);
    if (dflags & DEVIL_SFX_SPIDER_END)
        play_clip(audio, bank.sfx_devil_spider_end, 0.68f);
    if (dflags & DEVIL_SFX_DRAGON_START)
        play_clip(audio, bank.sfx_devil_dragon_start, 0.78f);
    if (dflags & DEVIL_SFX_DRAGON_END)
        play_clip(audio, bank.sfx_devil_dragon_end, 0.68f);
    if (dflags & DEVIL_SFX_TRIDENT_START)
        play_clip(audio, bank.sfx_devil_trident_start, 0.72f);
    if (dflags & DEVIL_SFX_TRIDENT_HEAD)
        play_clip(audio, bank.sfx_devil_trident_head, 0.65f);
    if (dflags & DEVIL_SFX_TRIDENT_ATK)
        play_variant(audio, bank.sfx_devil_trident_atk, 2, 0.75f);
    if (dflags & DEVIL_SFX_TRIDENT_END)
        play_clip(audio, bank.sfx_devil_trident_end, 0.68f);
    if (dflags & DEVIL_SFX_PROJ_START)
        play_clip(audio, bank.sfx_devil_proj_start, 0.65f);
    if (dflags & DEVIL_SFX_PROJ_STOP)
        play_clip(audio, bank.sfx_devil_proj_stop, 0.58f);
    if (dflags & DEVIL_SFX_BOUNCE)
        play_variant(audio, bank.sfx_devil_bounce, 2, 0.55f);
    if (dflags & DEVIL_SFX_RING)
        play_variant(audio, bank.sfx_devil_ring, 2, 0.62f);
    if (dflags & DEVIL_SFX_IMP_SPAWN)
        play_variant(audio, bank.sfx_devil_imp_spawn, 2, 0.62f);
    if (dflags & DEVIL_SFX_IMP_DEATH)
        play_variant(audio, bank.sfx_devil_imp_death, 2, 0.72f);
    if (dflags & DEVIL_SFX_P1_DEATH)
        play_clip(audio, bank.sfx_devil_p1_death, 0.85f);
    if (dflags & DEVIL_SFX_IMP_STEP)
        play_variant(audio, bank.sfx_devil_imp_step, 2, 0.34f);
    if (dflags & DEVIL_SFX_TRANS_STING)
        play_clip(audio, bank.sfx_devil_trans_sting, 0.72f);
    if (dflags & DEVIL_SFX_PLAYER_SCARED)
        play_clip(audio, bank.sfx_player_intro_scared, 0.8f);
    if (p3flags & DEVIL_P3_SFX_INTRO_END)
        play_clip(audio, bank.sfx_devil_p3_intro_end, 0.78f);
    if (p3flags & DEVIL_P3_SFX_BOMB_APPEAR)
        play_clip(audio, bank.sfx_devil_p3_bomb_appear, 0.68f);
    if (p3flags & DEVIL_P3_SFX_BOMB_ATK)
        play_clip(audio, bank.sfx_devil_p3_bomb_atk, 0.75f);
    if (p3flags & DEVIL_P3_SFX_BOMB_EXPLO)
        play_variant(audio, bank.sfx_devil_p3_bomb_explo, 2, 0.85f);
    if (p3flags & DEVIL_P3_SFX_SPIRAL_ATK)
        play_clip(audio, bank.sfx_devil_p3_spiral_atk, 0.75f);
    if (p3flags & DEVIL_P3_SFX_HURT_TRANS)
        play_variant(audio, bank.sfx_devil_p3_hurt_trans, 2, 0.82f);
    if (p3flags & DEVIL_P3_SFX_HAND_REL)
        play_clip(audio, bank.sfx_devil_p3_hand_rel, 0.72f);
    if (p3flags & DEVIL_P3_SFX_FAT_SPAWN)
        play_variant(audio, bank.sfx_devil_p3_fat_spawn, 2, 0.65f);
    if (p3flags & DEVIL_P3_SFX_FAT_ATK)
        play_variant(audio, bank.sfx_devil_p3_fat_atk, 2, 0.70f);
    if (p3flags & DEVIL_P3_SFX_FAT_DIE)
        play_variant(audio, bank.sfx_devil_p3_fat_die, 2, 0.76f);
    if (p3flags & DEVIL_P3_SFX_SWOOP_ATK)
        play_variant(audio, bank.sfx_devil_p3_swoop_atk, 2, 0.65f);
    if (p3flags & DEVIL_P3_SFX_SWOOP_DIE)
        play_variant(audio, bank.sfx_devil_p3_swoop_die, 2, 0.68f);
    if (p3flags & DEVIL_P3_SFX_SWOOP_END)
        play_variant(audio, bank.sfx_devil_p3_swoop_end, 2, 0.58f);
    if (p3flags & DEVIL_P3_SFX_CRY)
        play_variant(audio, bank.sfx_devil_p3_cry, 2, 0.75f);
    // Ribby & Croaks: AudioManager.Play (one-shot) y PlayLoop/Stop (bucles) con el volumen de cada AudioSource
    for (int k = 0; k < 23; ++k)
        if (fflags & (1u << k))
            play_variant(audio, bank.sfx_frogs[k], FROGS_ONESHOTS[k].count, FROGS_ONESHOTS[k].vol * 0.62f);
    static uint32_t s_frogs_loops = 0;
    static const SoundClip *s_frogs_loop_clip[9] = {};
    for (int k = 0; k < 9; ++k)
    {
        const uint32_t bit = 1u << k;
        if ((floops & bit) && !(s_frogs_loops & bit))
        {
            s_frogs_loop_clip[k] = pick_variant(bank.sfx_frogs_loops[k], FROGS_LOOPS[k].count);
            if (s_frogs_loop_clip[k])
                audio_play_sfx_loop_unlocked(&audio, s_frogs_loop_clip[k], FROGS_LOOPS[k].vol * 0.62f);
        }
        else if (!(floops & bit) && (s_frogs_loops & bit) && s_frogs_loop_clip[k])
        {
            audio_stop_clip(&audio, s_frogs_loop_clip[k]);
            s_frogs_loop_clip[k] = nullptr;
        }
    }
    s_frogs_loops = floops;
    // Cagney Carnation: los bucles del láser y la ametralladora siguen sus eventos de animación.
    if (wflags != 0)
    {
        const uint32_t on[2] = {1u << 4, 1u << 14}, off[2] = {1u << 5, 1u << 15};
        for (int k = 0; k < 2; ++k)
        {
            const SoundClip *clip = &bank.sfx_flower_loops[k][0];
            if (wflags & off[k])
            {
                audio_stop_clip(&audio, clip);
            }
            else if (wflags & on[k])
            {
                const bool playing = std::any_of(audio.voices, audio.voices + MAX_SFX_VOICES,
                    [clip](const Voice &voice) { return voice.active && voice.loop && voice.clip == clip; });
                if (!playing)
                    audio_play_sfx_loop_unlocked(&audio, clip, FLOWER_LOOPS[k].vol * 0.62f);
            }
        }
        for (int k = 0; k < 25; ++k)
            if ((wflags & (1u << k)) && FLOWER_ONESHOTS[k].count)
                play_variant(audio, bank.sfx_flower[k], FLOWER_ONESHOTS[k].count, FLOWER_ONESHOTS[k].vol * 0.62f);
    }
    // 'Ruse of an Ooze': AudioManager.Play por key en SlimeLevelSlime/SlimeLevelTombstone
    if (sflags != 0)
    {
        bool big = (state.slime.mode == SLIME_MODE_BIG);
        if (sflags & SLIME_SFX_INTRO)
        {
            // IntroAudio(): slime_small_intro_anim + slime_tiphat
            play_clip(audio, bank.sfx_slime_intro, 0.70f);
            play_variant(audio, bank.sfx_slime_tiphat, 3, 0.62f);
        }
        if (sflags & SLIME_SFX_JUMP)
        {
            if (big)
                play_variant(audio, bank.sfx_slime_big_jump, 5, 0.62f);
            else
                play_variant(audio, bank.sfx_slime_small_jump, 4, 0.55f);
        }
        if (sflags & SLIME_SFX_LAND)
        {
            if (big)
                play_variant(audio, bank.sfx_slime_big_land, 6, 0.62f);
            else
                play_variant(audio, bank.sfx_slime_small_land, 5, 0.52f);
        }
        if (sflags & SLIME_SFX_PUNCH)
        {
            if (big)
                play_variant(audio, bank.sfx_slime_big_punch, 4, 0.70f);
            else
                play_variant(audio, bank.sfx_slime_stretch_punch, 2, 0.60f);
        }
        if (sflags & SLIME_SFX_BLINK)
            play_variant(audio, bank.sfx_slime_blink, 3, 0.55f);
        if (sflags & SLIME_SFX_TRANSFORM)
            play_clip(audio, bank.sfx_slime_transform, 0.66f);
        if (sflags & SLIME_SFX_BIG_DEATH)
            play_clip(audio, bank.sfx_slime_big_death, 0.76f);
        if (sflags & SLIME_SFX_TOMB_DROP)
            play_clip(audio, bank.sfx_slime_tomb_drop, 0.80f);
        if (sflags & SLIME_SFX_TOMB_SLIDE)
            play_variant(audio, bank.sfx_slime_tomb_slide, 5, 0.55f);
        if (sflags & SLIME_SFX_TOMB_SPLAT)
        {
            // Smash_Pre_Hold: AudioManager.Stop("slime_tombstone_slide") + splat + splat_start
            stop_variant_set(audio, bank.sfx_slime_tomb_slide, 5);
            play_clip(audio, bank.sfx_slime_tomb_splat_start, 0.80f);
            play_variant(audio, bank.sfx_slime_tomb_splat, 5, 0.75f);
        }
        if (sflags & SLIME_SFX_EXPLODE)
            play_clip(audio, bank.sfx_boss_explo, 0.85f); // bigSlime.Explode() bajo la lapida
        if (sflags & SLIME_SFX_TOMB_TAUNT)
            play_variant(audio, bank.sfx_slime_tomb_taunt, 4, 0.55f);
        if (sflags & SLIME_SFX_TOMB_DEATH)
            play_clip(audio, bank.sfx_slime_tomb_death, 0.82f);
    }
    if (state.level_id == LEVEL_BLIMP || s_blimp_loops != 0 || s_blimp_engine || s_blimp_tick)
    {
        // Hilda Berg: bits 0..26 corresponden a BLIMP_SFX[0..26]; los loops activos van en bloops.
        for (int k = 0; k < 27; ++k)
        {
            const uint32_t bit = 1u << k;
            if ((bflags & bit) && !(bloops & bit) && BLIMP_SFX[k].count > 0)
                play_variant(audio, bank.sfx_blimp[k], BLIMP_SFX[k].count, BLIMP_SFX[k].vol * 0.62f);
            if ((bloops & bit) && !(s_blimp_loops & bit) && BLIMP_SFX[k].count > 0)
            {
                s_blimp_loop_clip[k] = pick_variant(bank.sfx_blimp[k], BLIMP_SFX[k].count);
                if (s_blimp_loop_clip[k])
                    audio_play_sfx_loop_unlocked(&audio, s_blimp_loop_clip[k], BLIMP_SFX[k].vol * 0.62f);
            }
            else if (!(bloops & bit) && (s_blimp_loops & bit))
            {
                if (s_blimp_loop_clip[k])
                    audio_stop_clip(&audio, s_blimp_loop_clip[k]);
                s_blimp_loop_clip[k] = nullptr;
            }
        }
        s_blimp_loops = bloops;
        if (state.level_id == LEVEL_BLIMP && blimp_shrunk != s_blimp_shrunk)
        {
            const int idx = blimp_shrunk ? 28 : 30; // plane_shrink / plane_expand
            play_variant(audio, bank.sfx_blimp[idx], BLIMP_SFX[idx].count, BLIMP_SFX[idx].vol * 0.62f);
        }
        s_blimp_shrunk = blimp_shrunk;
        if (blimp_engine && !s_blimp_engine)
            audio_play_sfx_loop_unlocked(&audio, &bank.sfx_blimp_plane[BLIMP_PLANE_ENGINE][0],
                                         BLIMP_PLANE_SFX[BLIMP_PLANE_ENGINE].vol * 0.85f);
        else if (!blimp_engine && s_blimp_engine)
            audio_stop_clip(&audio, &bank.sfx_blimp_plane[BLIMP_PLANE_ENGINE][0]);
        s_blimp_engine = blimp_engine;
        // PlaneSuperBomb / AbstractPlaneSuper (130144_av: +player_super_beam_start, +L:ticktock, -ticktock y
        // +player_plane_bomb_explosion en el mismo cuadro del golpe que adelanta la explosion).
        if (blimp_super == 1 && s_blimp_super == 0)
            play_variant(audio, bank.sfx_blimp_plane[BLIMP_PLANE_SUPER_START],
                         BLIMP_PLANE_SFX[BLIMP_PLANE_SUPER_START].count, BLIMP_PLANE_SFX[BLIMP_PLANE_SUPER_START].vol);
        if (blimp_tick && !s_blimp_tick)
            audio_play_sfx_loop_unlocked(&audio, &bank.sfx_blimp_plane[BLIMP_PLANE_TICKTOCK][0],
                                         BLIMP_PLANE_SFX[BLIMP_PLANE_TICKTOCK].vol);
        else if (!blimp_tick && s_blimp_tick)
            audio_stop_clip(&audio, &bank.sfx_blimp_plane[BLIMP_PLANE_TICKTOCK][0]);
        if (blimp_super == 3 && s_blimp_super == 2)
            play_clip(audio, bank.sfx_blimp_plane[BLIMP_PLANE_BOMB_EXPLOSION][0],
                      BLIMP_PLANE_SFX[BLIMP_PLANE_BOMB_EXPLOSION].vol);
        s_blimp_tick = blimp_tick;
        s_blimp_super = blimp_super;
        // Sonidos del jugador (bits de BlimpView.psfx = filas de BLIMP_PLAYER_SFX, core/src/plane/sfx.rs).
        for (int k = 0; k < BLIMP_PLAYER_COUNT; ++k)
            if ((bpsfx & (1u << k)) && BLIMP_PLAYER_SFX[k].count > 0)
                play_variant(audio, bank.sfx_blimp_player[k], BLIMP_PLAYER_SFX[k].count < 16 ? BLIMP_PLAYER_SFX[k].count : 16,
                             BLIMP_PLAYER_SFX[k].vol);
    }
    if (shoot_changed)
    {
        if (state.level_id == LEVEL_BLIMP)
        {
            audio_set_shoot_loop_unlocked(&audio, &bank.sfx_blimp_plane[BLIMP_PLANE_FIRE_LOOP][0], is_shooting,
                                          BLIMP_PLANE_SFX[BLIMP_PLANE_FIRE_LOOP].vol);
            if (!is_shooting)
                play_variant(audio, bank.sfx_blimp_plane[BLIMP_PLANE_FIRE_END],
                             BLIMP_PLANE_SFX[BLIMP_PLANE_FIRE_END].count,
                             BLIMP_PLANE_SFX[BLIMP_PLANE_FIRE_END].vol);
        }
        else
        {
            if (is_shooting)
                play_clip(audio, bank.sfx_shoot, 0.18f);
            audio_set_shoot_loop_unlocked(&audio, &bank.sfx_shoot_loop, is_shooting, 0.20f);
        }
        prev_shoot = is_shooting;
    }
    if (lock && audio.dev)
        SDL_UnlockAudioDevice(audio.dev);

    // Level.startBattle_cr: "Ready?" en 0.4s y "Wallop!" justo al pasar a INTRO_STATE_SPAWN.
    if (!intro.ready && (state.intro_state != INTRO_STATE_BATTLE || state.intro_timer >= INTRO_ANNOUNCE_READY))
    {
        intro.ready = true;
        g_sfx_variant = (uint32_t)(state.rng ^ (uint32_t)SDL_GetPerformanceCounter());
        if (audio.dev)
            SDL_LockAudioDevice(audio.dev);
        play_variant(audio, bank.sfx_announcer_ready, 5, 0.36f); // 0.75 * Announcer(-7dB)
        if (audio.dev)
            SDL_UnlockAudioDevice(audio.dev);
    }
    if (!intro.begin && state.intro_state != INTRO_STATE_BATTLE)
    {
        intro.begin = true;
        g_sfx_variant = (uint32_t)((state.rng >> 3) ^ (uint32_t)SDL_GetPerformanceCounter());
        if (audio.dev)
            SDL_LockAudioDevice(audio.dev);
        play_variant(audio, bank.sfx_announcer_begin, 5, 0.36f); // 0.75 * Announcer(-7dB)
        if (audio.dev)
            SDL_UnlockAudioDevice(audio.dev);
    }

    sync_ambient_loops(audio, bank, state, intro);

    // Level.knockoutSFX_cr: campana + voz. La campana llega como SFX_KNOCKOUT; la voz
    // se dispara con ese flag o al marcarse level_won (lo que ocurra primero).
    if (!ko.active && (state.level_won || (flags & SFX_KNOCKOUT)))
    {
        ko.active = true;
        ko.timer = 0.0f;
        ko.sting_played = false;
        if (audio.dev)
            SDL_LockAudioDevice(audio.dev);
        play_clip(audio, bank.sfx_ko_voice, 0.45f); // 1.00 * Announcer(-7dB)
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
            play_clip(audio, bank.sfx_defeat_sting, 0.39f); // 0.75 * Music_Sting(-5.7dB)
            if (audio.dev)
                SDL_UnlockAudioDevice(audio.dev);
        }
    }
}

// Las rutas de assets y de la partida guardada son relativas al directorio de trabajo.
// Si se lanza el .exe desde otra carpeta, nos movemos a la carpeta del ejecutable.
static void ensure_executable_working_dir()
{
    std::FILE *probe = std::fopen("assets/hud_atlas.png", "rb");
    if (probe)
    {
        std::fclose(probe);
        return;
    }
    char *base = SDL_GetBasePath();
    if (!base)
        return;
    std::printf("Assets no encontrados en el directorio actual; usando %s\n", base);
#ifdef _WIN32
    _chdir(base);
#else
    chdir(base);
#endif
    SDL_free(base);
}

enum AppMode
{
    MODE_TITLE,
    MODE_HOUSE,
    MODE_TUTORIAL,
    MODE_WORLDMAP,
    MODE_SANDBOX_MAP,
    MODE_LEVEL,
    MODE_DEVIL,
    MODE_SLIME,
    MODE_FROGS,
    MODE_FLOWER,
    MODE_BLIMP
};

int main(int argc, char **argv)
{
    const bool devil_greybox = argc > 1 && std::strcmp(argv[1], "--devil-greybox") == 0;
    const bool greybox = devil_greybox;
    const bool sandbox_map = argc > 1 && std::strcmp(argv[1], "--sandbox-map") == 0;
    AppMode initial_mode = sandbox_map ? MODE_SANDBOX_MAP : MODE_TITLE;
    float blimp_debug_hp = 0.0f;
    if (argc > 1)
    {
        if (std::strcmp(argv[1], "--level") == 0)
            initial_mode = MODE_LEVEL;
        else if (std::strcmp(argv[1], "--devil") == 0)
            initial_mode = MODE_DEVIL;
        else if (std::strcmp(argv[1], "--slime") == 0)
            initial_mode = MODE_SLIME;
        else if (std::strcmp(argv[1], "--frogs") == 0)
            initial_mode = MODE_FROGS;
        else if (std::strcmp(argv[1], "--flower") == 0)
            initial_mode = MODE_FLOWER;
        else if (std::strcmp(argv[1], "--blimp") == 0)
            initial_mode = MODE_BLIMP;
        else if (std::strcmp(argv[1], "--blimp-taurus") == 0)
        {
            initial_mode = MODE_BLIMP;
            blimp_debug_hp = 0.90f;
        }
        else if (std::strcmp(argv[1], "--blimp-moon") == 0)
        {
            initial_mode = MODE_BLIMP;
            blimp_debug_hp = 0.30f;
        }
        else if (std::strcmp(argv[1], "--map") == 0 || std::strcmp(argv[1], "--worldmap") == 0)
            initial_mode = MODE_WORLDMAP;
        else if (std::strcmp(argv[1], "--tutorial") == 0)
            initial_mode = MODE_TUTORIAL;
        else if (std::strcmp(argv[1], "--house") == 0)
            initial_mode = MODE_HOUSE;
    }
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0)
    {
        std::fprintf(stderr, "SDL_Init fallo: %s\n", SDL_GetError());
        return 1;
    }
    SDL_GameControllerEventState(SDL_ENABLE);
    ensure_executable_working_dir();
    // Sin audio el juego sigue funcionando (audio.dev queda en 0 y todo se omite)
    if (!greybox && SDL_InitSubSystem(SDL_INIT_AUDIO) != 0)
        std::fprintf(stderr, "Audio no disponible: %s\n", SDL_GetError());
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    SDL_Window *window = SDL_CreateWindow(sandbox_map ? "Observatorio costero" : "cuphead", SDL_WINDOWPOS_CENTERED,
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
    if (greybox)
    {
        const int result = run_devil_greybox(window, renderer);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return result;
    }

    AudioEngine audio = {};
    audio_start(&audio);

    TitleMenuAssets menu_assets = {};
    MenuState menu_state = {};
    ProfileProgress profile_progress = {};
    menu_init(&menu_state, false);
    title_menu_load_profile(menu_state, profile_progress);
    int active_save = -1;
    const SlotProgress no_progress = {};
    auto current_progress = [&]() -> const SlotProgress & {
        return active_save >= 0 && active_save < 3 ? profile_progress.slots[active_save] : no_progress;
    };
    bool retry_progress_save = false;
    Uint32 next_progress_retry = 0;
    auto save_profile = [&]() {
        if (!title_menu_save_profile(menu_state, profile_progress))
            return false;
        retry_progress_save = false;
        return true;
    };
    auto autosave_progress = [&]() {
        if (!save_profile())
        {
            retry_progress_save = true;
            next_progress_retry = SDL_GetTicks() + 1000;
        }
    };
    uint8_t applied_resolution = 0;
    bool applied_vsync = true;

    Sprite shared_grain = {};
    HouseAssets house_assets = {};
    TutorialAssets tutorial_assets = {};
    WorldMapAssets map_assets = {};
    Assets assets = {};
    bool level_assets_loaded = false;
    uint8_t loaded_level_kind = 0; // 1 = Veggies, 2 = Devil
    bool house_is_mugman = false;
    bool tut_is_mugman = false;
    bool level_is_mugman = false;
    bool level_from_map = false;
    bool map_card = false;          // tarjeta de dificultad abierta (MapDifficultySelectStartUI)
    uint8_t map_card_entry = 0;
    uint8_t map_card_diff = 1;      // 0 Simple, 1 Regular
    uint8_t level_difficulty = 1;   // dificultad del combate en curso (Level.Mode); Regular fuera del mapa
    float map_card_t = 0.0f;
    bool win_progress_saved = false;
    SoundBank bank = {};
    bool bank_loaded = false;

    struct SceneTrans
    {
        enum Phase { NONE, OUT_FADE, IN_FADE, IN_IRIS } phase;
        AppMode next_mode;
        uint8_t next_spawn;
        uint8_t in_kind; // 1 = IN_FADE, 2 = IN_IRIS
        float t;
        float dur;
    } trans = {};

    uint32_t seed = (SDL_GetTicks() ^ (uint32_t)SDL_GetPerformanceCounter()) | 1u;
    HouseState house_state = {};
    house_init(&house_state, seed, 0);
    TutorialState tutorial_state = {};
    tutorial_init(&tutorial_state, seed);
    MapState map_state = {};
    map_init(&map_state, seed);
    OverworldState sandbox_state = {};
    if (sandbox_map)
        overworld_init(&sandbox_state);
    AppMode return_map = MODE_WORLDMAP;

    GameState state = {};
    game_init(&state, seed);

    bool running = true;
    bool paused = false;
    bool photo_paused = false;
    double frozen_render_time = 0.0;
    bool show_debug = false;
    bool prev_shoot = false;
    bool prev_cry = false;
    bool first_frame = true;
    KoAudio ko = {};
    IntroAudio intro = {};
    EndScreenState end = {};
    end_screen_reset(end);
    struct PhotoSnap
    {
        GameState state;
        KoAudio ko;
        IntroAudio intro;
        EndScreenState end;
        bool prev_shoot;
        bool prev_cry;
        float displayed_super_meter;
        double render_time;
    };
    std::vector<PhotoSnap> photo_hist(360); // ~6 s a 60 Hz para retroceder cuadro a cuadro
    size_t photo_head = 0;
    size_t photo_len = 0;
    InputTracker tracker = {};
    SDL_Event event;

    AppMode mode = initial_mode;
    const Uint64 render_start_ticks = SDL_GetPerformanceCounter();
    Uint64 prev_ticks = render_start_ticks;
    float displayed_super_meter = state.super_meter;
    double freq = (double)SDL_GetPerformanceFrequency();
    double accumulator = 0.0;
    const double FIXED_DT = 1.0 / 60.0;

    auto ensure_bank = [&]() {
        if (!bank_loaded)
        {
            bank = load_sound_bank();
            bank_loaded = true;
        }
    };

    auto free_inactive_assets = [&](AppMode keep) {
        if (keep != MODE_TITLE)
            title_menu_free_assets(menu_assets);
        if (keep != MODE_HOUSE)
            house_free_assets(house_assets);
        if (keep != MODE_TUTORIAL)
            tutorial_free_assets(tutorial_assets);
        if (keep != MODE_WORLDMAP)
            worldmap_free_assets(map_assets);
        bool keep_level = (keep == MODE_LEVEL || keep == MODE_DEVIL || keep == MODE_SLIME || keep == MODE_FROGS || keep == MODE_FLOWER || keep == MODE_BLIMP);
        uint8_t want_kind = (keep == MODE_DEVIL) ? 2 : (keep == MODE_SLIME) ? 3 : (keep == MODE_FROGS) ? 4 : (keep == MODE_FLOWER) ? 5 : (keep == MODE_BLIMP) ? 6 : (keep == MODE_LEVEL) ? 1 : 0;
        if (level_assets_loaded && (!keep_level || loaded_level_kind != want_kind))
        {
            free_level_assets(assets);
            level_assets_loaded = false;
            loaded_level_kind = 0;
        }
    };

    auto music_scale = [&]() {
        return menu_slider_gain(menu_state.master_vol) * menu_slider_gain(menu_state.music_vol);
    };
    auto sfx_scale = [&]() {
        return menu_slider_gain(menu_state.master_vol) * menu_slider_gain(menu_state.sfx_vol);
    };

    auto apply_menu_options = [&]() {
        const bool fullscreen = (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) != 0;
        if (fullscreen != menu_state.fullscreen &&
            SDL_SetWindowFullscreen(window, menu_state.fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0) != 0)
        {
            std::fprintf(stderr, "Pantalla completa: %s\n", SDL_GetError());
            menu_state.fullscreen = fullscreen;
        }
        if (!menu_state.fullscreen && applied_resolution != menu_state.resolution)
        {
            static const int RES_W[3] = {1280, 1600, 1920};
            static const int RES_H[3] = {720, 900, 1080};
            uint8_t ridx = (menu_state.resolution < 3) ? menu_state.resolution : 0;
            SDL_SetWindowSize(window, RES_W[ridx], RES_H[ridx]);
            SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
            applied_resolution = ridx;
        }
        if (applied_vsync != menu_state.vsync)
        {
            SDL_RenderSetVSync(renderer, menu_state.vsync ? 1 : 0);
            applied_vsync = menu_state.vsync;
        }
        audio_set_mix(&audio, music_scale(), sfx_scale());
        if (audio.dev)
            SDL_LockAudioDevice(audio.dev);
        audio.vintage_enabled = menu_state.vintage_mode;
        if (audio.dev)
            SDL_UnlockAudioDevice(audio.dev);
    };

    auto enter_mode = [&](AppMode next, uint8_t house_spawn_mode = 0) {
        mode = next;
        if (mode != MODE_LEVEL && mode != MODE_DEVIL && mode != MODE_SLIME && mode != MODE_FROGS && mode != MODE_FLOWER && mode != MODE_BLIMP)
        {
            level_from_map = false;
            level_difficulty = 1;
            return_map = MODE_WORLDMAP;
        }
        if (sandbox_map && mode != MODE_SANDBOX_MAP)
            SDL_SetWindowTitle(window, return_map == MODE_SANDBOX_MAP ? "Nivel 1" : "cuphead");
        paused = false;
        photo_paused = false;
        photo_head = 0;
        photo_len = 0;
        win_progress_saved = false;
        stop_all_sfx(&audio);
        music_set_pitch(&audio, 1.0f);
        accumulator = 0.0;
        first_frame = true;
        prev_shoot = false;
        prev_cry = false;
        tracker.pending_jump = false;
        tracker.pending_dash = false;
        tracker.pending_ex = false;
        tracker.pending_confirm = false;
        tracker.menu = {};
        free_inactive_assets(mode);
        if (mode == MODE_LEVEL || mode == MODE_DEVIL || mode == MODE_SLIME || mode == MODE_FROGS || mode == MODE_FLOWER || mode == MODE_BLIMP || mode == MODE_SANDBOX_MAP)
            free_sprite(shared_grain);
        else if (!shared_grain.tex)
            shared_grain = load_sprite(renderer, "assets/film_grain_atlas.png", SDL_BLENDMODE_MOD);

        const bool is_mugman = (active_save >= 0 && active_save < 3) ? menu_state.slots[active_save].is_mugman : false;
        uint32_t s_seed = (SDL_GetTicks() ^ (uint32_t)SDL_GetPerformanceCounter()) | 1u;
        if (mode == MODE_TITLE)
        {
            active_save = -1;
            music_close(&audio);
            title_menu_load_base(renderer, menu_assets);
            bool skip_splash = (house_spawn_mode != 0);
            uint8_t saved_master = menu_state.master_vol;
            uint8_t saved_mvol = menu_state.music_vol;
            uint8_t saved_svol = menu_state.sfx_vol;
            bool saved_vint = menu_state.vintage_mode;
            uint8_t saved_res = menu_state.resolution;
            bool saved_fs = menu_state.fullscreen;
            bool saved_vsync = menu_state.vsync;
            uint8_t saved_os = menu_state.overscan;
            uint8_t saved_br = menu_state.brightness;
            uint8_t saved_cb = menu_state.color_bleed;
            uint8_t saved_flt = menu_state.filter;
            uint8_t saved_lang = menu_state.language;
            SaveSlot saved_slots[3] = {menu_state.slots[0], menu_state.slots[1], menu_state.slots[2]};
            menu_init(&menu_state, skip_splash);
            menu_state.master_vol = saved_master;
            menu_state.music_vol = saved_mvol;
            menu_state.sfx_vol = saved_svol;
            menu_state.vintage_mode = saved_vint;
            menu_state.resolution = saved_res;
            menu_state.fullscreen = saved_fs;
            menu_state.vsync = saved_vsync;
            menu_state.overscan = saved_os;
            menu_state.brightness = saved_br;
            menu_state.color_bleed = saved_cb;
            menu_state.filter = saved_flt;
            menu_state.language = saved_lang;
            for (int i = 0; i < 3; i++)
                menu_state.slots[i] = saved_slots[i];
            if (skip_splash)
                title_menu_dispatch_audio(audio, menu_assets, menu_state, 1.0f);
        }
        else if (mode == MODE_HOUSE)
        {
            ensure_bank();
            if (house_assets.loaded && house_is_mugman != is_mugman)
                house_free_assets(house_assets);
            house_load_assets(renderer, house_assets, is_mugman);
            house_is_mugman = is_mugman;
            house_init(&house_state, s_seed, house_spawn_mode);
            music_open_stream(&audio, "assets/audio/bgm_house.wav", 0.20f);
        }
        else if (mode == MODE_TUTORIAL)
        {
            ensure_bank();
            if (tutorial_assets.loaded && tut_is_mugman != is_mugman)
                tutorial_free_assets(tutorial_assets);
            tutorial_load_assets(renderer, tutorial_assets, is_mugman);
            tut_is_mugman = is_mugman;
            tutorial_init(&tutorial_state, s_seed);
            music_open_stream(&audio, "assets/audio/bgm_tutorial.wav", 0.20f);
        }
        else if (mode == MODE_WORLDMAP)
        {
            worldmap_load_assets(renderer, map_assets, is_mugman);
            music_open_stream(&audio, "assets/audio/bgm_world1.wav", 0.18f);
        }
        else if (mode == MODE_SANDBOX_MAP)
        {
            music_close(&audio);
            SDL_SetWindowTitle(window, "Observatorio costero | Centro: Z o Enter para entrar");
        }
        else
        {
            ensure_bank();
            uint8_t want_kind = (mode == MODE_DEVIL) ? 2 : (mode == MODE_SLIME) ? 3 : (mode == MODE_FROGS) ? 4 : (mode == MODE_FLOWER) ? 5 : (mode == MODE_BLIMP) ? 6 : 1;
            if (level_assets_loaded && (level_is_mugman != is_mugman || loaded_level_kind != want_kind))
            {
                free_level_assets(assets);
                level_assets_loaded = false;
                loaded_level_kind = 0;
            }
            if (!level_assets_loaded)
            {
                assets = (mode == MODE_DEVIL)
                    ? load_devil_assets(renderer, is_mugman)
                    : (mode == MODE_SLIME) ? load_slime_assets(renderer, is_mugman)
                    : (mode == MODE_FROGS) ? load_frogs_assets(renderer, is_mugman)
                    : (mode == MODE_FLOWER) ? load_flower_assets(renderer, is_mugman)
                    : (mode == MODE_BLIMP) ? load_blimp_assets(renderer, is_mugman)
                                           : load_level_assets(renderer, is_mugman);
                level_assets_loaded = true;
                loaded_level_kind = want_kind;
                level_is_mugman = is_mugman;
            }
            end_screen_reset(end);
            end.return_to_map = level_from_map;
            if (mode == MODE_DEVIL)
                game_init_devil(&state, s_seed);
            else if (mode == MODE_SLIME)
                game_init_slime(&state, s_seed);
            else if (mode == MODE_FROGS)
                game_init_frogs(&state, s_seed);
            else if (mode == MODE_FLOWER)
                game_init_flower(&state, s_seed);
            else if (mode == MODE_BLIMP)
                game_init_blimp(&state, s_seed);
            else
                game_init(&state, s_seed);
            game_set_difficulty(&state, level_difficulty);
            if (mode == MODE_BLIMP && blimp_debug_hp > 0.0f)
                blimp_debug_set_hp(&state, 2600.0f * blimp_debug_hp);
            displayed_super_meter = state.super_meter;
            ko = {};
            intro = {};
            music_open_stream(&audio,
                (mode == MODE_DEVIL) ? "assets/audio/bgm_devil_p1.wav"
                : (mode == MODE_SLIME) ? "assets/audio/bgm_slime.wav"
                : (mode == MODE_FROGS) ? "assets/audio/bgm_frogs.wav"
                : (mode == MODE_FLOWER) ? "assets/audio/bgm_flower.wav"
                : (mode == MODE_BLIMP) ? "assets/audio/bgm_flying_blimp.wav"
                                       : "assets/audio/bgm_veggies.wav",
                0.20f);
        }
    };

    auto start_transition = [&](AppMode next_m, uint8_t spawn_m, float out_dur, uint8_t in_kind) {
        trans.phase = SceneTrans::OUT_FADE;
        trans.next_mode = next_m;
        trans.next_spawn = spawn_m;
        trans.in_kind = in_kind;
        trans.t = 0.0f;
        trans.dur = out_dur;
        paused = false;
        menu_state.in_pause = false;
    };

    // Map.CreatePlayers: el jugador aparece en MapData.playerOnePosition (guardada al activar un nivel).
    auto restore_map_position = [&]() {
        if (active_save < 0 || active_save >= 3)
            return;
        const SlotProgress &p = profile_progress.slots[active_save];
        if (p.map_valid)
            map_place_player(&map_state, (float)p.map_x_cm / 100.0f, (float)p.map_y_cm / 100.0f);
        else if (p.root_pack_cleared)
            map_spawn_at_root_pack(&map_state); // partidas viejas sin posicion guardada
    };

    auto enter_worldmap = [&]() {
        map_card = false;
        if ((mode == MODE_LEVEL || mode == MODE_SLIME || mode == MODE_FROGS) && level_from_map)
            restore_map_position();
        if (active_save >= 0 && active_save < 3)
        {
            bool changed = false;
            if (menu_state.slots[active_save].world == 0)
            {
                menu_state.slots[active_save].world = 1;
                changed = true;
            }
            if (menu_state.slots[active_save].percent < 5)
            {
                menu_state.slots[active_save].percent = 5;
                changed = true;
            }
            if (changed)
                autosave_progress();
        }
        enter_mode(MODE_WORLDMAP);
        trans.phase = SceneTrans::IN_IRIS;
        trans.t = 0.0f;
        trans.dur = 0.6666667f;
    };

    auto present_with_fx = [&](auto &&draw_bg_fn, auto &&draw_ui_fn) {
        const bool in_menu = (mode == MODE_TITLE || paused);
        const bool tone_needed = (menu_state.filter != 0) || (menu_state.brightness != 5) || (menu_state.overscan != 0);
        const bool game_bleed = !in_menu && (menu_state.color_bleed != 5);

        if (in_menu && menu_state.color_bleed > 0)
        {
            // Igual que el original: fondo + letras + grano pasan juntos por la aberracion cromatica (RenderCamera.prefab)
            if (title_menu_begin_postfx(renderer, menu_state, menu_assets, true))
            {
                draw_bg_fn();
                draw_ui_fn();
                if (menu_state.screen != MENU_SCREEN_SPLASH)
                    title_menu_draw_grain(renderer, shared_grain.tex, menu_state.world_time);
                title_menu_end_postfx(renderer, menu_state, menu_assets, true, true, tone_needed, 1.0f);
            }
            else
            {
                draw_bg_fn();
                draw_ui_fn();
                if (menu_state.screen != MENU_SCREEN_SPLASH)
                    title_menu_draw_grain(renderer, shared_grain.tex, menu_state.world_time);
            }
        }
        else if (tone_needed || game_bleed)
        {
            const bool fx = title_menu_begin_postfx(renderer, menu_state, menu_assets, in_menu);
            draw_bg_fn();
            draw_ui_fn();
            if (in_menu && menu_state.screen != MENU_SCREEN_SPLASH)
                title_menu_draw_grain(renderer, shared_grain.tex, menu_state.world_time);
            if (fx)
                title_menu_end_postfx(renderer, menu_state, menu_assets, in_menu, game_bleed, tone_needed);
        }
        else
        {
            draw_bg_fn();
            draw_ui_fn();
            if (in_menu && menu_state.screen != MENU_SCREEN_SPLASH)
                title_menu_draw_grain(renderer, shared_grain.tex, menu_state.world_time);
        }

        if (!(mode == MODE_TITLE && menu_state.screen == MENU_SCREEN_SPLASH))
            film_grain_draw(renderer);

        const float proj_t = in_menu
            ? menu_state.world_time
            : (float)((double)(SDL_GetPerformanceCounter() - render_start_ticks) / freq);
        title_menu_draw_projector(renderer, menu_assets, proj_t, in_menu);
        if (trans.phase == SceneTrans::OUT_FADE || trans.phase == SceneTrans::IN_FADE)
        {
            float u = (trans.dur > 0.0f) ? (trans.t / trans.dur) : 1.0f;
            if (u > 1.0f) u = 1.0f;
            float a = (trans.phase == SceneTrans::OUT_FADE) ? u : (1.0f - u);
            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, (Uint8)(a * 255.0f));
            SDL_Rect scr = {0, 0, 1280, 720};
            SDL_RenderFillRect(renderer, &scr);
        }
        else if (trans.phase == SceneTrans::IN_IRIS)
        {
            float u = (trans.dur > 0.0f) ? (trans.t / trans.dur) : 1.0f;
            title_menu_draw_iris(renderer, menu_assets, u, true);
        }
        SDL_RenderPresent(renderer);
    };

    apply_menu_options();
    enter_mode(mode, 0);
    open_first_gamepad(tracker);

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = false;
            else if (event.type == SDL_KEYDOWN)
                queue_game_button_press(tracker, event.key);
            else if (event.type == SDL_RENDER_TARGETS_RESET && level_assets_loaded)
                assets.defeat_background_captured = false;
            else
                handle_gamepad_event(tracker, event);
        }

        if (!running)
            break;
        if (retry_progress_save && SDL_TICKS_PASSED(SDL_GetTicks(), next_progress_retry))
            autosave_progress();

        const Uint8 *keys = SDL_GetKeyboardState(nullptr);
        FrameInput frame = poll_frame_input(tracker, keys);
        const bool pause_now = tracker.pause_pressed;
        tracker.pause_pressed = false;
        bool did_step = false;

        if (mode != MODE_SANDBOX_MAP && return_map != MODE_SANDBOX_MAP && frame.devil_toggled && trans.phase == SceneTrans::NONE && mode != MODE_DEVIL)
        {
            level_from_map = (mode == MODE_WORLDMAP);
            level_difficulty = 1;
            start_transition(MODE_DEVIL, 0, 0.35f, 2);
            prev_ticks = SDL_GetPerformanceCounter();
            continue;
        }

        if (mode != MODE_SANDBOX_MAP && return_map != MODE_SANDBOX_MAP && frame.map_toggled && active_save < 0 && trans.phase == SceneTrans::NONE)
        {
            AppMode next = (mode == MODE_TITLE) ? MODE_HOUSE
                         : (mode == MODE_HOUSE) ? MODE_TUTORIAL
                         : (mode == MODE_TUTORIAL) ? MODE_WORLDMAP
                         : (mode == MODE_WORLDMAP) ? MODE_LEVEL
                         : (mode == MODE_LEVEL) ? MODE_DEVIL
                         : (mode == MODE_DEVIL) ? MODE_SLIME
                         : MODE_TITLE;
            enter_mode(next, next == MODE_TITLE ? 1 : 2);
            prev_ticks = SDL_GetPerformanceCounter();
            continue;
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

        if (!paused && mode != MODE_TITLE && trans.phase == SceneTrans::NONE && frame.photo_pause_toggled)
        {
            photo_paused = !photo_paused;
            if (photo_paused)
            {
                stop_all_sfx(&audio);
                frozen_render_time = (double)(now_ticks - render_start_ticks) / freq;
            }
            accumulator = 0.0;
            did_step = true;
        }

        const bool photo_step = photo_paused && frame.frame_step_pressed;
        if (photo_paused)
        {
            accumulator = photo_step ? FIXED_DT : 0.0;
            if (photo_step)
                frozen_render_time += FIXED_DT;
        }
        else
        {
            accumulator += frame_time;
        }

        if (trans.phase != SceneTrans::NONE)
        {
            trans.t += (float)frame_time;
            first_frame = true;
            if (trans.t >= trans.dur)
            {
                if (trans.phase == SceneTrans::OUT_FADE)
                {
                    if (trans.next_mode == MODE_WORLDMAP)
                        enter_worldmap();
                    else
                    {
                        enter_mode(trans.next_mode, trans.next_spawn);
                        if (trans.in_kind == 1)
                        {
                            trans.phase = SceneTrans::IN_FADE;
                            trans.t = 0.0f;
                            trans.dur = 0.40f;
                        }
                        else if (trans.in_kind == 2)
                        {
                            trans.phase = SceneTrans::IN_IRIS;
                            trans.t = 0.0f;
                            trans.dur = 0.6666667f;
                        }
                        else
                        {
                            trans.phase = SceneTrans::NONE;
                        }
                    }
                    prev_ticks = SDL_GetPerformanceCounter();
                    accumulator = 0.0;
                    continue;
                }
                else
                {
                    trans.phase = SceneTrans::NONE;
                }
            }
        }

        if (mode == MODE_SANDBOX_MAP)
        {
            if (tracker.menu.back)
                break;

            const bool can_interact = trans.phase == SceneTrans::NONE;
            while (accumulator >= FIXED_DT)
            {
                const bool confirm = tracker.menu.confirm;
                tracker.menu = {};
                overworld_step(&sandbox_state, can_interact ? frame.map_move_x : 0,
                               can_interact ? -frame.map_move_y : 0, (float)FIXED_DT);
                accumulator -= FIXED_DT;
                did_step = true;
                if (can_interact && confirm && overworld_at_level_entry(&sandbox_state))
                {
                    level_from_map = true;
                    return_map = MODE_SANDBOX_MAP;
                    start_transition(MODE_LEVEL, 0, 0.35f, 1);
                    break;
                }
            }
            if (did_step || first_frame)
            {
                present_with_fx([&]() { draw_overworld(renderer, sandbox_state); }, []() {});
                first_frame = false;
            }
            else
                SDL_Delay(1);
            continue;
        }

        bool just_paused = false;
        bool in_boss_level = (mode == MODE_LEVEL || mode == MODE_DEVIL || mode == MODE_SLIME || mode == MODE_FROGS || mode == MODE_FLOWER || mode == MODE_BLIMP);
        if (!paused && trans.phase == SceneTrans::NONE && mode != MODE_TITLE && pause_now && !map_card && !(in_boss_level && end.mode != END_NONE))
        {
            paused = true;
            just_paused = true;
            tracker.pause_pressed = false;
            tracker.menu = {};
            stop_all_sfx(&audio);
            title_menu_load_base(renderer, menu_assets);
            bool has_retry = (mode == MODE_TUTORIAL || in_boss_level);
            bool has_map = (mode == MODE_HOUSE || mode == MODE_TUTORIAL || in_boss_level);
            menu_open_pause(&menu_state, has_retry, has_map);
            title_menu_dispatch_audio(audio, menu_assets, menu_state, 1.0f);
            accumulator = 0.0;
            did_step = true;
        }

        if (paused)
        {
            tracker.pending_jump = false;
            tracker.pending_dash = false;
            tracker.pending_ex = false;
            tracker.pending_confirm = false;
            while (accumulator >= FIXED_DT || just_paused)
            {
                just_paused = false;
                const MenuInput cur = tracker.menu;
                tracker.menu = {};
                menu_update(&menu_state, &cur, (float)FIXED_DT);
                title_menu_dispatch_audio(audio, menu_assets, menu_state, 1.0f);
                if (accumulator >= FIXED_DT)
                    accumulator -= FIXED_DT;
                did_step = true;
                if (menu_state.action == MENU_ACT_APPLY_OPTIONS)
                {
                    apply_menu_options();
                    save_profile();
                }
                else if (menu_state.action == MENU_ACT_PAUSE_RESUME)
                {
                    paused = false;
                    menu_state.in_pause = false;
                    first_frame = true;
                    accumulator = 0.0;
                    prev_ticks = SDL_GetPerformanceCounter();
                    break;
                }
                else if (menu_state.action == MENU_ACT_PAUSE_RETRY)
                {
                    paused = false;
                    menu_state.in_pause = false;
                    enter_mode(mode, 0);
                    prev_ticks = SDL_GetPerformanceCounter();
                    break;
                }
                else if (menu_state.action == MENU_ACT_PAUSE_EXIT_MAP)
                {
                    start_transition(return_map, 0, 0.35f, return_map == MODE_SANDBOX_MAP ? 1 : 2);
                    break;
                }
                else if (menu_state.action == MENU_ACT_PAUSE_EXIT_TITLE)
                {
                    start_transition(MODE_TITLE, 1, 0.35f, 1);
                    break;
                }
                else if (menu_state.action == MENU_ACT_QUIT)
                {
                    running = false;
                    break;
                }
            }
            if (!running)
                continue;
            if (!paused && trans.phase != SceneTrans::OUT_FADE)
                continue;
            music_refill(&audio);
            if (did_step || first_frame || trans.phase != SceneTrans::NONE)
            {
                present_with_fx([&]() {
                    if (mode == MODE_HOUSE)
                        house_render(renderer, house_state, house_assets, shared_grain.tex, show_debug, false);
                    else if (mode == MODE_TUTORIAL)
                        tutorial_render(renderer, tutorial_state, tutorial_assets, shared_grain.tex, show_debug, false);
                    else if (mode == MODE_WORLDMAP)
                        worldmap_render(renderer, map_state, map_assets, shared_grain.tex, show_debug, false,
                                        current_progress().root_pack_cleared);
                    else
                    {
                        const double rt = (double)(now_ticks - render_start_ticks) / freq;
                        render_game(renderer, state, assets, &end, show_debug, rt, displayed_super_meter, false);
                    }
                    if (paused)
                        title_menu_render_overlay(renderer, menu_state, menu_assets, true);
                }, [&]() {
                    if (paused)
                        title_menu_render_overlay_labels(renderer, menu_state, menu_assets);
                });
                first_frame = false;
            }
            else
            {
                SDL_Delay(1);
            }
            continue;
        }

        if (mode == MODE_TITLE)
        {
            while (accumulator >= FIXED_DT)
            {
                const MenuInput cur = (trans.phase == SceneTrans::OUT_FADE) ? MenuInput{} : tracker.menu;
                tracker.menu = {};
                const uint8_t slot_index = menu_state.slot_cursor;
                const SaveSlot old_slot = menu_state.slots[slot_index];
                menu_update(&menu_state, &cur, (float)FIXED_DT);
                title_menu_dispatch_audio(audio, menu_assets, menu_state, 1.0f);
                accumulator -= FIXED_DT;
                did_step = true;
                if (menu_state.action == MENU_ACT_APPLY_OPTIONS)
                {
                    apply_menu_options();
                    save_profile();
                }
                else if (menu_state.action == MENU_ACT_SAVE_SLOTS)
                {
                    const SlotProgress old_progress = profile_progress.slots[slot_index];
                    profile_progress.slots[slot_index] = {};
                    if (!save_profile())
                    {
                        menu_state.slots[slot_index] = old_slot;
                        profile_progress.slots[slot_index] = old_progress;
                    }
                }
                else if (menu_state.action == MENU_ACT_START_NEW_GAME || menu_state.action == MENU_ACT_CONTINUE_GAME)
                {
                    if (!save_profile())
                    {
                        menu_state.slots[slot_index] = old_slot;
                        menu_state.pselect_phase = PSEL_ACTIVE;
                        menu_state.pselect_timer = 0.0f;
                        continue;
                    }
                    active_save = menu_state.active_slot;
                    const SaveSlot &slot = menu_state.slots[active_save];
                    map_init(&map_state, seed);
                    restore_map_position();
                    if (menu_state.action == MENU_ACT_START_NEW_GAME || slot.world == 0)
                        start_transition(MODE_HOUSE, 0, 0.40f, 1);
                    else
                        start_transition(MODE_WORLDMAP, 0, 0.40f, 2);
                    break;
                }
                else if (menu_state.action == MENU_ACT_QUIT)
                {
                    running = false;
                    break;
                }
            }
            if (!running || mode != MODE_TITLE)
                continue;
            music_refill(&audio);
            if (did_step || first_frame || trans.phase != SceneTrans::NONE)
            {
                present_with_fx([&]() {
                    title_menu_render_bg(renderer, menu_state, menu_assets, shared_grain.tex);
                }, [&]() {
                    title_menu_render_labels(renderer, menu_state, menu_assets);
                });
                first_frame = false;
            }
            else
            {
                SDL_Delay(1);
            }
            continue;
        }
        if (mode != MODE_WORLDMAP)
            tracker.menu = {};

        if (mode == MODE_HOUSE)
        {
            InputState step_in = frame.game;
            while (accumulator >= FIXED_DT)
            {
                step_in.jump_pressed = tracker.pending_jump;
                step_in.dash_pressed = tracker.pending_dash;
                step_in.ex_pressed = tracker.pending_ex;
                tracker.pending_jump = false;
                tracker.pending_dash = false;
                tracker.pending_ex = false;
                house_update(&house_state, &step_in, tracker.pending_confirm, (float)FIXED_DT);
                tracker.pending_confirm = false;
                house_dispatch_audio(audio, bank, house_assets, house_state, prev_shoot);
                accumulator -= FIXED_DT;
                did_step = true;
                if (house_state.action == HOUSE_ACT_ENTER_TUTORIAL)
                {
                    enter_mode(MODE_TUTORIAL);
                    prev_ticks = SDL_GetPerformanceCounter();
                    break;
                }
                if (house_state.action == HOUSE_ACT_EXIT_WORLDMAP)
                {
                    enter_worldmap();
                    prev_ticks = SDL_GetPerformanceCounter();
                    break;
                }
            }
            if (mode != MODE_HOUSE)
                continue;
            music_refill(&audio);
            if (did_step || first_frame || trans.phase != SceneTrans::NONE)
            {
                present_with_fx([&]() {
                    house_render(renderer, house_state, house_assets, shared_grain.tex, show_debug, false);
                }, []() {});
                first_frame = false;
            }
            else
            {
                SDL_Delay(1);
            }
            continue;
        }

        if (mode == MODE_TUTORIAL)
        {
            InputState step_in = frame.game;
            while (accumulator >= FIXED_DT)
            {
                step_in.jump_pressed = tracker.pending_jump;
                step_in.dash_pressed = tracker.pending_dash;
                step_in.ex_pressed = tracker.pending_ex;
                tracker.pending_jump = false;
                tracker.pending_dash = false;
                tracker.pending_ex = false;
                tutorial_update(&tutorial_state, &step_in, tracker.pending_confirm, (float)FIXED_DT);
                tracker.pending_confirm = false;
                tutorial_dispatch_audio(audio, bank, tutorial_assets, tutorial_state, prev_shoot);
                accumulator -= FIXED_DT;
                did_step = true;
                if (tutorial_state.action == TUT_ACT_EXIT_HOUSE)
                {
                    if (active_save >= 0 && active_save < 3 && menu_state.slots[active_save].percent < 5)
                    {
                        menu_state.slots[active_save].percent = 5;
                        autosave_progress();
                    }
                    enter_mode(MODE_HOUSE, 1);
                    prev_ticks = SDL_GetPerformanceCounter();
                    break;
                }
            }
            if (mode != MODE_TUTORIAL)
                continue;
            music_refill(&audio);
            if (did_step || first_frame || trans.phase != SceneTrans::NONE)
            {
                present_with_fx([&]() {
                    tutorial_render(renderer, tutorial_state, tutorial_assets, shared_grain.tex, show_debug, false);
                }, []() {});
                first_frame = false;
            }
            else
            {
                SDL_Delay(1);
            }
            continue;
        }

        if (mode == MODE_WORLDMAP)
        {
            const bool can_move = trans.phase == SceneTrans::NONE;
            const MapInput minp = can_move ? MapInput{frame.map_move_x, frame.map_move_y} : MapInput{};
            while (accumulator >= FIXED_DT)
            {
                const bool confirm = tracker.menu.confirm;
                const MenuInput mi = tracker.menu;
                tracker.menu = {};
                tracker.pending_confirm = false;
                tracker.pending_jump = false;
                tracker.pending_dash = false;
                tracker.pending_ex = false;
                const MapInput no_move = {};
                map_update(&map_state, map_card ? &no_move : &minp, (float)FIXED_DT);
                worldmap_play_step_sfx(audio, map_assets, map_state);
                accumulator -= FIXED_DT;
                did_step = true;
                const uint8_t entry_here = (can_move && !map_card && confirm) ? map_entry_at(&map_state) : 0;
                uint8_t entry = 0;
                if (entry_here != 0)
                {
                    map_card = true;
                    map_card_entry = entry_here;
                    map_card_diff = 1;
                    map_card_t = 0.0f;
                    play_clip(audio, map_assets.sfx_card_confirm, 0.85f * sfx_scale());
                }
                else if (map_card && can_move)
                {
                    map_card_t += (float)FIXED_DT;
                    if (mi.back)
                    {
                        map_card = false;
                        play_clip(audio, map_assets.sfx_card_back, 0.85f * sfx_scale());
                    }
                    else if (mi.left && map_card_diff > 0)
                    {
                        map_card_diff--;
                        play_clip(audio, map_assets.sfx_card_move, 0.85f * sfx_scale());
                    }
                    else if (mi.right && map_card_diff < 1)
                    {
                        map_card_diff++;
                        play_clip(audio, map_assets.sfx_card_move, 0.85f * sfx_scale());
                    }
                    else if (confirm && map_card_t > 0.25f)
                    {
                        entry = map_card_entry;
                        level_difficulty = map_card_diff;
                        map_card = false;
                        play_clip(audio, map_assets.sfx_card_confirm, 0.85f * sfx_scale());
                    }
                }
                if (entry != 0)
                {
                    // MapLevelLoader.Activate: guarda la posicion de regreso (loader + returnPositions)
                    float rx = 0.0f, ry = 0.0f;
                    if (active_save >= 0 && active_save < 3 && map_entry_return_pos(entry, &rx, &ry))
                    {
                        SlotProgress &p = profile_progress.slots[active_save];
                        p.map_valid = true;
                        p.map_x_cm = (int16_t)std::lround(rx * 100.0f);
                        p.map_y_cm = (int16_t)std::lround(ry * 100.0f);
                        autosave_progress();
                    }
                    level_from_map = true;
                    start_transition(entry == MAP_ENTRY_SLIME ? MODE_SLIME : entry == MAP_ENTRY_FROGS ? MODE_FROGS : MODE_LEVEL, 0, 0.35f, 2);
                    break;
                }
            }
            music_refill(&audio);
            if (did_step || first_frame || trans.phase != SceneTrans::NONE)
            {
                const SlotProgress &progress = current_progress();
                present_with_fx([&]() {
                    worldmap_render(renderer, map_state, map_assets, shared_grain.tex, show_debug, false,
                                    progress.root_pack_cleared);
                }, [&]() {
                    if (map_card)
                        worldmap_draw_difficulty_card(renderer, map_assets, map_card_entry, map_card_diff, false, map_card_t);
                    else if (trans.phase != SceneTrans::OUT_FADE)
                        worldmap_draw_entry_prompt(renderer, map_state, map_assets);
                });
                first_frame = false;
            }
            else
            {
                SDL_Delay(1);
            }
            continue;
        }

        if (frame.retry_pressed || end.want_retry)
        {
            photo_paused = false;
            photo_head = 0;
            photo_len = 0;
            stop_all_sfx(&audio);
            if (end.win_bgm_started || intro.devil_p3_bgm)
                music_open_stream(&audio,
                    (mode == MODE_DEVIL) ? "assets/audio/bgm_devil_p1.wav"
                    : (mode == MODE_SLIME) ? "assets/audio/bgm_slime.wav"
                    : (mode == MODE_FROGS) ? "assets/audio/bgm_frogs.wav"
                    : (mode == MODE_FLOWER) ? "assets/audio/bgm_flower.wav"
                    : (mode == MODE_BLIMP) ? "assets/audio/bgm_flying_blimp.wav"
                                           : "assets/audio/bgm_veggies.wav",
                    0.20f);
            else
                music_set_pitch(&audio, 1.0f);
            end_screen_reset(end);
            end.return_to_map = level_from_map;
            win_progress_saved = false;
            reload_retry_assets(renderer, assets);
            uint32_t retry_seed = (SDL_GetTicks() ^ (uint32_t)SDL_GetPerformanceCounter()) | 1u;
            if (mode == MODE_DEVIL)
                game_init_devil(&state, retry_seed);
            else if (mode == MODE_SLIME)
                game_init_slime(&state, retry_seed);
            else if (mode == MODE_FROGS)
                game_init_frogs(&state, retry_seed);
            else if (mode == MODE_FLOWER)
                game_init_flower(&state, retry_seed);
            else if (mode == MODE_BLIMP)
                game_init_blimp(&state, retry_seed);
            else
                game_init(&state, retry_seed);
            game_set_difficulty(&state, level_difficulty);
            if (mode == MODE_BLIMP && blimp_debug_hp > 0.0f)
                blimp_debug_set_hp(&state, 2600.0f * blimp_debug_hp);
            displayed_super_meter = state.super_meter;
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

        InputState step_input = frame.game;
        bool sim_active = (end.mode == END_NONE || end.mode == END_YOUDIED);
        if (photo_paused && frame.frame_back_pressed && photo_len > 0)
        {
            photo_head = (photo_head + photo_hist.size() - 1) % photo_hist.size();
            --photo_len;
            const PhotoSnap &snap = photo_hist[photo_head];
            state = snap.state;
            ko = snap.ko;
            intro = snap.intro;
            end = snap.end;
            prev_shoot = snap.prev_shoot;
            prev_cry = snap.prev_cry;
            displayed_super_meter = snap.displayed_super_meter;
            frozen_render_time = snap.render_time;
            did_step = true;
        }
        while (accumulator >= FIXED_DT)
        {
            if (sim_active)
            {
                const double snap_rt = photo_paused ? (frozen_render_time - FIXED_DT)
                                                    : (double)(now_ticks - render_start_ticks) / freq;
                photo_hist[photo_head] = {state, ko, intro, end, prev_shoot, prev_cry, displayed_super_meter, snap_rt};
                photo_head = (photo_head + 1) % photo_hist.size();
                if (photo_len < photo_hist.size())
                    ++photo_len;
                step_input.jump_pressed = tracker.pending_jump;
                step_input.dash_pressed = tracker.pending_dash;
                step_input.ex_pressed = tracker.pending_ex;
                tracker.pending_jump = false;
                tracker.pending_dash = false;
                tracker.pending_ex = false;
                game_update(&state, &step_input, (float)FIXED_DT);
                dispatch_tick_audio(audio, bank, state, prev_shoot, prev_cry, ko, intro, (float)FIXED_DT);
            }
            accumulator -= FIXED_DT;
            did_step = true;
        }

        // Smooth the HUD without changing the meter used by combat.
        const double active_dt = photo_paused ? (photo_step ? FIXED_DT : 0.0) : frame_time;
        constexpr float METER_UNITS_PER_SECOND = 90.0f;
        const float meter_step = METER_UNITS_PER_SECOND * (float)active_dt;
        displayed_super_meter = std::min(displayed_super_meter + meter_step,
            std::max(displayed_super_meter - meter_step, state.super_meter));

        if (!photo_paused || photo_step)
            end_screen_update(end, renderer, assets, audio, bank, state, frame, (float)active_dt);
        if (end.result_ready && !win_progress_saved)
        {
            win_progress_saved = true;
            if ((mode == MODE_LEVEL || mode == MODE_SLIME || mode == MODE_FROGS) && level_from_map && active_save >= 0 && active_save < 3)
            {
                const uint8_t grade = static_cast<uint8_t>(end.target_grade + 1);
                const bool changed = (mode == MODE_FROGS)
                    ? record_frogs_win(menu_state.slots[active_save])
                    : (mode == MODE_SLIME)
                    ? record_slime_win(menu_state.slots[active_save], profile_progress.slots[active_save], grade)
                    : record_root_pack_win(menu_state.slots[active_save], profile_progress.slots[active_save], grade);
                if (changed)
                    autosave_progress();
            }
        }
        if (end.want_quit)
        {
            if (level_from_map)
            {
                if (return_map == MODE_SANDBOX_MAP)
                {
                    enter_mode(return_map);
                    trans.phase = SceneTrans::IN_FADE;
                    trans.t = 0.0f;
                    trans.dur = 0.40f;
                }
                else
                    enter_worldmap();
                prev_ticks = SDL_GetPerformanceCounter();
                continue;
            }
            running = false;
        }

        music_update_ramp(&audio, (float)frame_time);
        music_refill(&audio);
        if (sim_active)
            step_level_phase_assets(renderer, assets, state);
        if (sim_active && mode == MODE_FROGS)
            step_frogs_assets(renderer, assets, state);
        if (did_step || first_frame || (!photo_paused && (end.mode != END_NONE || end.closing || trans.phase != SceneTrans::NONE)))
        {
            const double render_time = photo_paused ? frozen_render_time
                                                    : (double)(now_ticks - render_start_ticks) / freq;
            present_with_fx([&]() {
                render_game(renderer, state, assets, &end, show_debug, render_time, displayed_super_meter, false);
            }, []() {});
            first_frame = false;
        }
        else
        {
            SDL_Delay(1);
        }
    }

    if (retry_progress_save)
        save_profile();
    audio_shutdown(&audio);
    title_menu_free_assets(menu_assets);
    house_free_assets(house_assets);
    tutorial_free_assets(tutorial_assets);
    worldmap_free_assets(map_assets);
    free_sprite(shared_grain);
    film_grain_free();
    if (bank_loaded)
        free_sound_bank(bank);
    if (level_assets_loaded)
        free_level_assets(assets);
    close_gamepad(tracker);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
