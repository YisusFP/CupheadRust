#pragma once
#include <pspkernel.h>
#include <atomic>
#include <cstdio>
#include <cstdint>

const int MAX_SFX_VOICES = 12;
const int BGM_BUF_SAMPLES = 16384; // 32 KB per half-buffer (stereo int16)
const int PSP_AUDIO_FRAMES = 512;  // 512 stereo frames (~23.2ms @ 22050Hz)

struct SoundClip {
    uint8_t *data;
    uint32_t len;
    int32_t gain_q8;
    bool ima=false; // 4 bits por muestra (pack_sfx.py), se descomprime al mezclar.
    uint32_t samples()const{return ima?len*2:len/2;}
};

struct Voice {
    const SoundClip *clip;
    uint32_t pos_samples;
    int32_t vol_q8;
    bool loop;
    bool active;
    int16_t level=0; // Estado del descompresor. Una voz siempre avanza seguido.
    uint8_t step=0;
};

struct MusicStream {
    FILE *fp;
    uint32_t data_offset;
    uint32_t data_bytes;
    uint32_t file_pos;
    int32_t vol_q8;
    bool active;
    int16_t buf[2][BGM_BUF_SAMPLES];
    uint32_t buf_samples[2];
    std::atomic<bool> buf_ready[2];
    std::atomic<uint8_t> cur_buf;
    uint32_t cur_pos;
};

struct AudioEngine {
    int32_t music_gain=256,sfx_gain=256;
    unsigned pollenSamples=0, pollenFrac=0;
    static constexpr int ownPitch=1<<24;
    int musicRate=ownPitch, musicGoal=ownPitch, musicStep=0; // Tono de la musica (Super Arts II y III).
    SceUID sema;
    SceUID thread;
    std::atomic<bool> running{false};
    bool src_reserved;
    Voice voices[MAX_SFX_VOICES];
    MusicStream music;
};

void audio_start(AudioEngine *eng);
void audio_lock(AudioEngine *eng);
void audio_unlock(AudioEngine *eng);
SoundClip load_wav(const char *path);
void free_wav(SoundClip *clip);
// Lee clips y una pista en un hilo de fondo. load_wav y music_open_stream los recogen por su ruta.
void audio_preload(const char* const* paths,int count,const char* music,float volume);
void audio_preload_drop();
void music_open_stream(AudioEngine *eng, const char *path, float vol);
void music_prepare_devil(AudioEngine *eng);
bool music_start_devil(AudioEngine *eng);
void music_release_devil();
void music_refill(AudioEngine *eng);
void music_reopen_after_sleep(AudioEngine *eng);
void music_close(AudioEngine *eng);
void music_ramp_pitch(AudioEngine *eng, float pitch, float seconds); // Con audio_lock puesto.
void audio_play_sfx_unlocked(AudioEngine *eng, const SoundClip *clip, float vol, bool loop=false);
void audio_set_shoot_loop_unlocked(AudioEngine *eng, const SoundClip *clip, bool playing, float vol);
void audio_stop_clip(AudioEngine *eng, const SoundClip *clip);
void audio_stop_sfx(AudioEngine *eng);
void audio_shutdown(AudioEngine *eng);
