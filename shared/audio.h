#pragma once
#include <SDL.h>
#include <cstdint>

struct SoundClip
{
    Uint8 *data;
    Uint32 len;
    int32_t gain_q8; // ganancia de normalizacion por clip (256 = 1.0x)
};

struct Voice
{
    const SoundClip *clip;
    uint32_t pos_samples;
    uint32_t frac_q16;
    uint32_t pitch_q16;
    int32_t vol_q8;
    bool loop;
    bool active;
};

const int MAX_SFX_VOICES = 12; // voces simultaneas (0 = loop de disparo); varias capas a la vez

struct MusicStream
{
    uint32_t frac_q16;
    uint32_t pitch_q16;
    float pitch_cur;
    float pitch_target;
    float pitch_rate;
    bool active;
    int32_t vol_q8;
    int32_t fade_q8;
};

struct AudioEngine
{
    SDL_AudioDeviceID dev;
    MusicStream music;
    Voice voices[MAX_SFX_VOICES];
    int32_t music_master_q8;
    int32_t sfx_master_q8;
    bool vintage_enabled;
    int32_t vint_hp_l, vint_hp_r;
    int32_t vint_lp_l, vint_lp_r;
    int32_t vint_prev_l, vint_prev_r;
    uint32_t vint_rng;
};

void audio_start(AudioEngine *eng);
void audio_set_mix(AudioEngine *eng, float music, float sfx);
extern void (*g_load_progress_cb)();
SoundClip load_wav(const char *path);
void free_wav(SoundClip *clip);
void music_open_stream(AudioEngine *eng, const char *path, float vol = 0.45f);
void music_open_stream_playlist(AudioEngine *eng, const char *first_path, const char *loop_path, float vol = 0.45f);
// AudioManagerComponent.play_track_cr: `count` pistas en rueda, empezando por `first`. `paths` tiene que seguir vivo.
void music_open_stream_rotation(AudioEngine *eng, const char *const *paths, int count, int first, float vol = 0.45f);
int music_rotation_track(); // la pista de la rueda que suena ahora (0 sin rueda)
void music_set_pitch(AudioEngine *eng, float pitch);
void music_ramp_pitch(AudioEngine *eng, float target_pitch, float duration_sec);
void music_update_ramp(AudioEngine *eng, float dt);
void music_set_active(AudioEngine *eng, bool active);
void music_set_fade(AudioEngine *eng, float scale);
void music_refill(AudioEngine *eng);
void music_close(AudioEngine *eng);
// Ruta del WAV que suena ahora (nullptr si no hay musica abierta).
const char *music_current_path();
void audio_play_sfx(AudioEngine &audio, const SoundClip &clip, float vol);
void audio_play_sfx_unlocked(AudioEngine *eng, const SoundClip *clip, float vol = 0.65f, float pitch = 1.0f);
void audio_play_sfx_loop_unlocked(AudioEngine *eng, const SoundClip *clip, float vol = 0.65f);
void audio_set_shoot_loop_unlocked(AudioEngine *eng, const SoundClip *clip, bool playing, float vol = 0.22f);
void audio_set_clip_vol_unlocked(AudioEngine *eng, const SoundClip *clip, float vol);
void audio_stop_clip(AudioEngine *eng, const SoundClip *clip); // Level's AudioManager.Stop(key)
void audio_stop_sfx(AudioEngine *eng);
void audio_shutdown(AudioEngine *eng);
