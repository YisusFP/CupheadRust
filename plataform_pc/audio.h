#pragma once
#include <SDL.h>
#include <atomic>
#include <cstdint>
#include <cstdio>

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
    int32_t vol_q8;
    bool loop;
    bool active;
};

const int MAX_SFX_VOICES = 12; // voces simultaneas (0 = loop de disparo); varias capas a la vez
const int BGM_BUF_SAMPLES = 16384; // ~0.37s stereo @ 22050Hz por half-buffer (64 KB total)

struct MusicStream
{
    FILE *fp;
    uint32_t data_offset;
    uint32_t data_bytes;
    uint32_t file_pos;
    int16_t buf[2][BGM_BUF_SAMPLES];
    uint32_t buf_samples[2];
    uint32_t cur_pos;
    std::atomic<uint8_t> cur_buf;
    std::atomic<bool> buf_ready[2];
    bool active;
    int32_t vol_q8;
};

struct AudioEngine
{
    SDL_AudioDeviceID dev;
    MusicStream music;
    Voice voices[MAX_SFX_VOICES];
};

void audio_start(AudioEngine *eng);
SoundClip load_wav(const char *path);
void free_wav(SoundClip *clip);
void music_open_stream(AudioEngine *eng, const char *path, float vol = 0.45f);
void music_refill(AudioEngine *eng);
void music_close(AudioEngine *eng);
void audio_play_sfx_unlocked(AudioEngine *eng, const SoundClip *clip, float vol = 0.65f);
void audio_set_shoot_loop_unlocked(AudioEngine *eng, const SoundClip *clip, bool playing, float vol = 0.22f);
void audio_stop_clip(AudioEngine *eng, const SoundClip *clip); // Level's AudioManager.Stop(key)
void audio_stop_sfx(AudioEngine *eng);
void audio_shutdown(AudioEngine *eng);
