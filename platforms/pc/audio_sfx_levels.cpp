// Sonido de Ribby & Croaks, Cagney Carnation, Goopy Le Grande y los Super Arts.
#include "audio_internal.h"
#include "super_arts_cues.h"

// Ribby & Croaks.
void play_frogs_sfx(AudioEngine &audio, const SoundBank &bank, uint32_t fflags, uint32_t floops)
{
    // Ribby & Croaks: AudioManager.Play (one-shot) y PlayLoop/Stop (bucles) con el volumen de cada AudioSource
    for (int k = 0; k < 23; ++k)
        if (fflags & (1u << k))
            play_variant(audio, bank.sfx_frogs[k], FROGS_ONESHOTS[k].count, FROGS_ONESHOTS[k].vol * 0.62f);
    static uint32_t s_frogs_loops = 0;
    static const SoundClip *s_frogs_loop_clip[9] = {};
    if (g_frogs_audio_resync)
    {
        g_frogs_audio_resync = false; // audio_stop_sfx ya corto los clips: se olvidan
        s_frogs_loops = 0;
        for (const SoundClip *&c : s_frogs_loop_clip)
            c = nullptr;
    }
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
}

// Cagney Carnation.
void play_flower_sfx(AudioEngine &audio, const SoundBank &bank, const GameState &state, uint32_t wflags)
{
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
}

// 'Ruse of an Ooze'.
void play_slime_sfx(AudioEngine &audio, const SoundBank &bank, const GameState &state, uint32_t sflags)
{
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
}

// Super Art I (Energy Beam): start, loop, end.
void play_super_beam_sfx(AudioEngine &audio, const SoundBank &bank, const GameState &state, float dt)
{
    // Super Art I (Energy Beam): start, loop, end
    {
        static uint8_t s_prev_sb_state = 0;
        static float s_sb_hit_cd = 0.0f;
        if (state.world_time < 0.08f)
        {
            s_prev_sb_state = 0;
            s_sb_hit_cd = 0.0f;
        }
        if (s_sb_hit_cd > 0.0f)
            s_sb_hit_cd = std::max(0.0f, s_sb_hit_cd - dt);
        SuperBeamView sb;
        const uint8_t cur_sb = game_super_beam_view(&state, &sb) ? sb.state : 0;
        if (cur_sb != s_prev_sb_state)
        {
            if (cur_sb == 1)
                audio_play_sfx_unlocked(&audio, &bank.sfx_super_beam_start, 0.72f);
            else if (cur_sb == 2)
                audio_play_sfx_loop_unlocked(&audio, &bank.sfx_super_beam_loop, 0.58f);
            else if (cur_sb == 3 && s_prev_sb_state == 2)
            {
                if (audio.dev) SDL_LockAudioDevice(audio.dev);
                audio_stop_clip(&audio, &bank.sfx_super_beam_loop);
                if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
                audio_play_sfx_unlocked(&audio, &bank.sfx_super_beam_end, 0.72f);
            }
            if (cur_sb == 0 && s_prev_sb_state == 2)
            {
                if (audio.dev) SDL_LockAudioDevice(audio.dev);
                audio_stop_clip(&audio, &bank.sfx_super_beam_loop);
                if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
            }
            s_prev_sb_state = cur_sb;
        }
        if (cur_sb == 2 && state.enemy.hit_flash > 0.11f && s_sb_hit_cd <= 0.0f && bank.sfx_super_beam_hit.data)
        {
            if (audio.dev) SDL_LockAudioDevice(audio.dev);
            audio_play_sfx_unlocked(&audio, &bank.sfx_super_beam_hit, 0.65f);
            if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
            s_sb_hit_cd = 0.06f;
        }
    }

}

// Super Arts II (invencible) y III (fantasma), con el tono de la musica.
void play_super_arts_sfx(AudioEngine &audio, const SoundBank &bank, const GameState &state)
{
    static SuperArtsCues cues;
    if (state.world_time < 0.08f)
        cues = SuperArtsCues();
    const int now = cues.step(state);
    if (cues.seconds > 0.0f)
        music_ramp_pitch(&audio, cues.pitch, cues.seconds);
    if (!now)
        return;
    if (audio.dev)
        SDL_LockAudioDevice(audio.dev);
    if (now & SUPER_CUE_CUP)
        play_clip(audio, bank.sfx_super_invincibility, 0.72f);
    if (now & SUPER_CUE_GHOST)
        play_clip(audio, bank.sfx_super_ghost, 0.58f);
    if (now & SUPER_CUE_RELEASE)
    {
        play_variant(audio, bank.sfx_super_ghost_voice, 4, 0.58f);
        play_clip(audio, bank.sfx_super_beam_hit, 0.72f); // player_super_beam: el mismo clip
    }
    if (audio.dev)
        SDL_UnlockAudioDevice(audio.dev);
}
