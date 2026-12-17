// Bucles de ambiente por nivel (sync_ambient_loops) y sonidos de los enemigos de los run and gun.
#include "audio_internal.h"

void sync_ambient_loops(AudioEngine &audio, const SoundBank &bank, const GameState &state, IntroAudio &st)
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

// Forest Follies: AudioManager.Play/PlayLoop/Stop de los enemigos (bits de ForestEnemyView.sfx + reposo 21-22 +
// moneda 23).
// Cada clave elige una toma al azar con su pitch (AudioSource.m_Pitch); volumen = m_Volume * bus creatures (-3.5 dB).
void play_forest_sfx(AudioEngine &audio, const SoundBank &bank, uint32_t fs)
{
    if (fs == 0)
        return;
    const float BUS = 0.668f;
    if (audio.dev)
        SDL_LockAudioDevice(audio.dev);
    const SoundClip *fly = &bank.sfx_forest[3][0];
    if (fs & FOREST_SFX_ACORN_FLY_STOP)
        audio_stop_clip(&audio, fly);
    if (fs & FOREST_SFX_ACORN_DROP_STOP)
        stop_variant_set(audio, bank.sfx_forest[5], FOREST_SFX[5].count);
    if (fs & FOREST_SFX_BLOB_MELT) // Stop("level_blobrunner")
        stop_variant_set(audio, bank.sfx_forest[FOREST_SFX_IDLE_BLOB], FOREST_SFX[FOREST_SFX_IDLE_BLOB].count);
    if ((fs & FOREST_SFX_ACORN_FLY) && fly->data)
    {
        const bool playing = std::any_of(audio.voices, audio.voices + MAX_SFX_VOICES,
            [fly](const Voice &voice) { return voice.active && voice.loop && voice.clip == fly; });
        if (!playing)
            audio_play_sfx_loop_unlocked(&audio, fly, FOREST_SFX[3].vol * BUS);
    }
    for (int k = 0; k < FOREST_SFX_ROWS; ++k)
    {
        const ForestSfxDef &d = FOREST_SFX[k];
        if (k == 3 || !(fs & (1u << k)) || d.count == 0)
            continue;
        const int i = std::rand() % d.count;
        if (bank.sfx_forest[k][i].data)
            audio_play_sfx_unlocked(&audio, &bank.sfx_forest[k][i], d.vol * BUS, d.pitch[i]);
    }
    if (audio.dev)
        SDL_UnlockAudioDevice(audio.dev);
}

// Treetop Trouble: AudioManager.Play / PlayLoop / Stop (TREE_SFX_* de tree_sfx_table.h, de tree_enemies_tick). Un
// bucle suena mientras su bit siga en `loops` (una toma al azar al empezar); al soltarse se corta. Volumen = m_Volume *
// bus creatures (-3.5 dB), como Forest Follies.
void play_tree_sfx(AudioEngine &audio, const SoundBank &bank, uint32_t ts, uint32_t loops)
{
    const float BUS = 0.668f;
    if (audio.dev)
        SDL_LockAudioDevice(audio.dev);
    static float s_tree_cave_fade = 0.0f;
    for (int k = 0; k < TREE_SFX_ROWS; ++k)
    {
        const ForestSfxDef &d = TREE_SFX[k];
        if (d.count == 0)
            continue;
        const uint32_t bit = 1u << k;
        if (TREE_SFX_LOOP[k])
        {
            if (k == TREE_SFX_AMB_TREECAVE)
            {
                if ((loops & bit) && !(g_tree_loops & bit))
                {
                    s_tree_cave_fade = 1.0f / 60.0f;
                    const SoundClip *c = &bank.sfx_tree[k][0];
                    if (c->data)
                        audio_play_sfx_loop_unlocked(&audio, c, d.vol * BUS * s_tree_cave_fade);
                }
                else if (loops & bit)
                {
                    s_tree_cave_fade = std::min(1.0f, s_tree_cave_fade + (1.0f / 60.0f));
                    audio_set_clip_vol_unlocked(&audio, &bank.sfx_tree[k][0], d.vol * BUS * s_tree_cave_fade);
                }
                else if (g_tree_loops & bit)
                {
                    s_tree_cave_fade = std::max(0.0f, s_tree_cave_fade - (1.0f / 60.0f));
                    if (s_tree_cave_fade <= 0.001f)
                    {
                        stop_variant_set(audio, bank.sfx_tree[k], d.count);
                    }
                    else
                    {
                        audio_set_clip_vol_unlocked(&audio, &bank.sfx_tree[k][0], d.vol * BUS * s_tree_cave_fade);
                        loops |= bit;
                    }
                }
            }
            else if (!(loops & bit) && (g_tree_loops & bit))
                stop_variant_set(audio, bank.sfx_tree[k], d.count);
            else if ((loops & bit) && !(g_tree_loops & bit))
            {
                const SoundClip *c = &bank.sfx_tree[k][std::rand() % d.count];
                if (c->data)
                    audio_play_sfx_loop_unlocked(&audio, c, d.vol * BUS);
            }
            continue;
        }
        if (!(ts & bit))
            continue;
        const int i = std::rand() % d.count;
        if (bank.sfx_tree[k][i].data)
            audio_play_sfx_unlocked(&audio, &bank.sfx_tree[k][i], d.vol * BUS, d.pitch[i]);
    }
    g_tree_loops = loops;
    if (audio.dev)
        SDL_UnlockAudioDevice(audio.dev);
}
