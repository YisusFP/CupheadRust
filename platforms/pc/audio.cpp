#include "audio.h"
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <thread>

static constexpr uint32_t BGM_BUF_SAMPLES = 32768; // 64 KB por mitad (~0.74 s a 22050 Hz estereo)

struct BgmStreamState
{
    FILE *fp = nullptr;
    uint32_t data_offset = 0;
    uint32_t data_bytes = 0;
    uint32_t file_pos = 0;
    char next_path[256] = {};
    const char *const *rotation = nullptr; // pistas en rueda (music_open_stream_rotation)
    int rotation_count = 0;
    std::atomic<int> rotation_track{0};
    int16_t buf[2][BGM_BUF_SAMPLES];
    uint32_t samples[2] = {0, 0};
    std::atomic<bool> ready[2] = {{false}, {false}};
    std::atomic<uint8_t> cur_buf{0};
    uint32_t cur_pos = 0;
    std::atomic<bool> stop{false};
    std::thread th;
    std::mutex mu;
    std::condition_variable cv;
};

static BgmStreamState s_bgm;

static bool open_wav_pcm22k(const char *path, FILE **out_fp, uint32_t *out_off, uint32_t *out_bytes);

static uint32_t fill_bgm_half(int idx)
{
    if (!s_bgm.fp || s_bgm.data_bytes < 2)
        return 0;
    uint32_t target_bytes = BGM_BUF_SAMPLES * sizeof(int16_t);
    uint8_t *dst = (uint8_t *)s_bgm.buf[idx];
    uint32_t filled = 0;
    while (filled < target_bytes)
    {
        uint32_t rem = s_bgm.data_bytes - s_bgm.file_pos;
        if (rem == 0)
        {
            if (s_bgm.rotation_count > 0)
            {
                const int next = (s_bgm.rotation_track.load() + 1) % s_bgm.rotation_count;
                s_bgm.rotation_track.store(next);
                std::snprintf(s_bgm.next_path, sizeof s_bgm.next_path, "%s", s_bgm.rotation[next]);
            }
            if (s_bgm.next_path[0] != 0)
            {
                FILE *nfp = nullptr;
                uint32_t noff = 0, nbytes = 0;
                if (open_wav_pcm22k(s_bgm.next_path, &nfp, &noff, &nbytes))
                {
                    std::fclose(s_bgm.fp);
                    s_bgm.fp = nfp;
                    s_bgm.data_offset = noff;
                    s_bgm.data_bytes = nbytes;
                    s_bgm.file_pos = 0;
                    s_bgm.next_path[0] = 0;
                    rem = nbytes;
                }
                else
                {
                    s_bgm.next_path[0] = 0;
                }
            }
            if (rem == 0)
            {
                std::fseek(s_bgm.fp, (long)s_bgm.data_offset, SEEK_SET);
                s_bgm.file_pos = 0;
                rem = s_bgm.data_bytes;
            }
        }
        uint32_t to_read = (target_bytes - filled < rem) ? (target_bytes - filled) : rem;
        size_t got = std::fread(dst + filled, 1, to_read, s_bgm.fp);
        if (got == 0)
            break;
        filled += (uint32_t)got;
        s_bgm.file_pos += (uint32_t)got;
    }
    uint32_t n = (filled / 4) * 2; // numero par de muestras (pares L/R)
    s_bgm.samples[idx] = n;
    s_bgm.ready[idx].store(n >= 2, std::memory_order_release);
    return n;
}

static void bgm_reader_loop()
{
    // Opening primes half zero. Always publish in sequence, even after a stall.
    int next = 1;
    while (!s_bgm.stop.load(std::memory_order_acquire))
    {
        if (!s_bgm.ready[next].load(std::memory_order_acquire))
        {
            if (!fill_bgm_half(next)) return; // No busy loop on a truncated file.
            next ^= 1;
            continue;
        }
        std::unique_lock<std::mutex> lk(s_bgm.mu);
        s_bgm.cv.wait_for(lk, std::chrono::milliseconds(16), [next]() {
            return s_bgm.stop.load(std::memory_order_acquire) ||
                   !s_bgm.ready[next].load(std::memory_order_acquire);
        });
    }
}

static uint16_t read_le16(FILE *f)
{
    uint8_t b[2] = {};
    if (std::fread(b, 1, 2, f) != 2)
        return 0;
    return (uint16_t)b[0] | ((uint16_t)b[1] << 8);
}

static uint32_t read_le32(FILE *f)
{
    uint8_t b[4] = {};
    if (std::fread(b, 1, 4, f) != 4)
        return 0;
    return (uint32_t)b[0] | ((uint32_t)b[1] << 8) | ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
}

static void mix_q8_block(int32_t *accum, const int16_t *src, int count, int32_t vol_q8)
{
    for (int i = 0; i < count; i++)
        accum[i] += ((int32_t)src[i] * vol_q8) >> 8;
}

static int16_t soft_limit_s16(int32_t x)
{
    // Limite transparente debajo del 75% de escala completa; compresion suave arriba
    // (analogo al compresor Master de Unity) para evitar clipping duro al apilar SFX.
    const int32_t KNEE = 24576;
    const int32_t HEAD = 32767 - KNEE;
    int32_t ax = (x < 0) ? -x : x;
    if (ax <= KNEE)
        return (int16_t)x;
    int32_t excess = ax - KNEE;
    int32_t limited = KNEE + (int32_t)(((int64_t)HEAD * excess) / (excess + HEAD));
    if (limited > 32767)
        limited = 32767;
    return (int16_t)((x < 0) ? -limited : limited);
}

static void audio_callback(void *userdata, Uint8 *stream, int len)
{
    AudioEngine *eng = (AudioEngine *)userdata;
    std::memset(stream, 0, len);
    int16_t *out = (int16_t *)stream;
    int total_out = len / 2;

    const int MIX_CHUNK = 1024;
    int32_t accum[MIX_CHUNK];

    for (int base = 0; base < total_out; base += MIX_CHUNK)
    {
        int block_len = (total_out - base < MIX_CHUNK) ? (total_out - base) : MIX_CHUNK;
        std::memset(accum, 0, sizeof(int32_t) * (size_t)block_len);

        MusicStream &m = eng->music;
        if (m.active)
        {
            const int32_t fade = (m.fade_q8 >= 0) ? m.fade_q8 : 256;
            const int32_t volume = (((m.vol_q8 * eng->music_master_q8) >> 8) * fade) >> 8;
            uint32_t pitch = (m.pitch_q16 > 0) ? m.pitch_q16 : 65536u;
            if (pitch == 65536u)
            {
                int rem = block_len;
                int out_off = 0;
                while (rem > 0)
                {
                    uint8_t cb = s_bgm.cur_buf.load(std::memory_order_acquire);
                    if (!s_bgm.ready[cb].load(std::memory_order_acquire))
                        break;
                    uint32_t avail = (s_bgm.samples[cb] > s_bgm.cur_pos) ? (s_bgm.samples[cb] - s_bgm.cur_pos) : 0;
                    int chunk = (avail < (uint32_t)rem) ? (int)avail : rem;
                    if (chunk > 0)
                    {
                        mix_q8_block(accum + out_off, s_bgm.buf[cb] + s_bgm.cur_pos, chunk, volume);
                        s_bgm.cur_pos += (uint32_t)chunk;
                        out_off += chunk;
                        rem -= chunk;
                    }
                    if (s_bgm.cur_pos >= s_bgm.samples[cb])
                    {
                        s_bgm.ready[cb].store(false, std::memory_order_release);
                        s_bgm.cur_buf.store(cb ^ 1, std::memory_order_release);
                        s_bgm.cur_pos = 0;
                    }
                }
            }
            else
            {
                for (int i = 0; i + 1 < block_len; i += 2)
                {
                    uint8_t cb = s_bgm.cur_buf.load(std::memory_order_acquire);
                    if (!s_bgm.ready[cb].load(std::memory_order_acquire))
                        break;
                    if (s_bgm.cur_pos + 1 < s_bgm.samples[cb])
                    {
                        accum[i] += ((int32_t)s_bgm.buf[cb][s_bgm.cur_pos] * volume) >> 8;
                        accum[i + 1] += ((int32_t)s_bgm.buf[cb][s_bgm.cur_pos + 1] * volume) >> 8;
                    }
                    m.frac_q16 += pitch;
                    uint32_t adv_frames = m.frac_q16 >> 16;
                    m.frac_q16 &= 0xFFFFu;
                    uint32_t adv = adv_frames * 2;
                    while (adv > 0)
                    {
                        uint32_t left = (s_bgm.samples[cb] > s_bgm.cur_pos) ? (s_bgm.samples[cb] - s_bgm.cur_pos) : 0;
                        if (adv < left)
                        {
                            s_bgm.cur_pos += adv;
                            adv = 0;
                        }
                        else
                        {
                            adv -= left;
                            s_bgm.ready[cb].store(false, std::memory_order_release);
                            cb ^= 1;
                            s_bgm.cur_buf.store(cb, std::memory_order_release);
                            s_bgm.cur_pos = 0;
                            if (!s_bgm.ready[cb].load(std::memory_order_acquire))
                                break;
                        }
                    }
                }
            }
        }

        int32_t sfx_master = (eng->sfx_master_q8 >= 0) ? eng->sfx_master_q8 : 256;
        for (int v = 0; v < MAX_SFX_VOICES; v++)
        {
            Voice &voice = eng->voices[v];
            if (!voice.active || !voice.clip || !voice.clip->data)
                continue;
            int32_t eff_vol = (voice.vol_q8 * sfx_master) >> 8;
            const int16_t *src = (const int16_t *)voice.clip->data;
            uint32_t total_samples = voice.clip->len / 2;
            if (total_samples == 0)
            {
                voice.active = false;
                continue;
            }
            uint32_t vpitch = (voice.pitch_q16 > 0) ? voice.pitch_q16 : 65536u;
            if (vpitch == 65536u)
            {
                int rem = block_len;
                int out_off = 0;
                while (rem > 0)
                {
                    if (voice.pos_samples >= total_samples)
                    {
                        if (voice.loop)
                            voice.pos_samples = 0;
                        else
                        {
                            voice.active = false;
                            break;
                        }
                    }
                    int avail = (int)(total_samples - voice.pos_samples);
                    int chunk = (avail < rem) ? avail : rem;
                    if (eff_vol > 0)
                        mix_q8_block(accum + out_off, src + voice.pos_samples, chunk, eff_vol);
                    voice.pos_samples += (uint32_t)chunk;
                    out_off += chunk;
                    rem -= chunk;
                }
            }
            else
            {
                uint32_t total_frames = total_samples / 2;
                uint32_t frame_idx = voice.pos_samples / 2;
                for (int i = 0; i + 1 < block_len; i += 2)
                {
                    if (frame_idx >= total_frames)
                    {
                        if (voice.loop)
                            frame_idx %= total_frames;
                        else
                        {
                            voice.active = false;
                            break;
                        }
                    }
                    if (eff_vol > 0)
                    {
                        uint32_t base_s = frame_idx * 2;
                        accum[i] += ((int32_t)src[base_s] * eff_vol) >> 8;
                        accum[i + 1] += ((int32_t)src[base_s + 1] * eff_vol) >> 8;
                    }
                    voice.frac_q16 += vpitch;
                    frame_idx += voice.frac_q16 >> 16;
                    voice.frac_q16 &= 0xFFFFu;
                }
                voice.pos_samples = frame_idx * 2;
            }
        }

        if (eng->vintage_enabled)
        {
            // Phonograph 1920s EQ (Snapshots.Unpaused_1920s): pasa-altos ~340Hz + pasa-bajos ~2.8kHz + leve crepiteo
            uint32_t rng = eng->vint_rng ? eng->vint_rng : 0x13579BDFu;
            for (int i = 0; i + 1 < block_len; i += 2)
            {
                int32_t xl = accum[i];
                int32_t xr = accum[i + 1];
                int32_t hp_l = ((eng->vint_hp_l + xl - eng->vint_prev_l) * 232) >> 8;
                int32_t hp_r = ((eng->vint_hp_r + xr - eng->vint_prev_r) * 232) >> 8;
                eng->vint_prev_l = xl;
                eng->vint_prev_r = xr;
                eng->vint_hp_l = hp_l;
                eng->vint_hp_r = hp_r;
                eng->vint_lp_l += ((hp_l - eng->vint_lp_l) * 142) >> 8;
                eng->vint_lp_r += ((hp_r - eng->vint_lp_r) * 142) >> 8;
                rng = rng * 1664525u + 1013904223u;
                int32_t crackle = ((rng & 0x3FFu) == 0u) ? (int32_t)((rng >> 22) & 0x3FFu) - 512 : 0;
                int32_t hiss = ((int32_t)((rng >> 26) & 31) - 16) * 2;
                accum[i] = ((eng->vint_lp_l * 290) >> 8) + crackle + hiss;
                accum[i + 1] = ((eng->vint_lp_r * 290) >> 8) + crackle + hiss;
            }
            eng->vint_rng = rng;
        }

        for (int i = 0; i < block_len; i++)
            out[base + i] = soft_limit_s16(accum[i]);
    }
}

void audio_start(AudioEngine *eng)
{
    eng->music_master_q8 = 256;
    eng->music.fade_q8 = 256;
    eng->sfx_master_q8 = 256;
    eng->vintage_enabled = false;
    eng->vint_hp_l = eng->vint_hp_r = 0;
    eng->vint_lp_l = eng->vint_lp_r = 0;
    eng->vint_prev_l = eng->vint_prev_r = 0;
    eng->vint_rng = 0x13579BDFu;
    SDL_AudioSpec want = {};
    want.freq = 22050;
    want.format = AUDIO_S16LSB;
    want.channels = 2;
    want.samples = 1024;
    want.callback = audio_callback;
    want.userdata = eng;
    eng->dev = SDL_OpenAudioDevice(nullptr, 0, &want, nullptr, 0);
    if (eng->dev != 0)
        SDL_PauseAudioDevice(eng->dev, 0);
}

void audio_set_mix(AudioEngine *eng, float music, float sfx)
{
    if (eng->dev)
        SDL_LockAudioDevice(eng->dev);
    eng->music_master_q8 = (int32_t)(music * 256.0f + 0.5f);
    eng->sfx_master_q8 = (int32_t)(sfx * 256.0f + 0.5f);
    if (eng->dev)
        SDL_UnlockAudioDevice(eng->dev);
}

SoundClip load_wav(const char *path)
{
    SDL_AudioSpec spec = {};
    SoundClip c = {nullptr, 0, 256};
    if (!SDL_LoadWAV(path, &spec, &c.data, &c.len))
    {
        std::fprintf(stderr, "No se pudo cargar %s: %s\n", path, SDL_GetError());
        return c;
    }
    if (spec.freq != 22050 || spec.channels != 2 || spec.format != AUDIO_S16LSB)
    {
        std::fprintf(stderr, "Formato WAV incompatible (%s): esperado 22050Hz S16LSB 2ch\n", path);
        SDL_FreeWAV(c.data);
        return {nullptr, 0, 256};
    }
    // Respetar los niveles dinamicos reales de cada clip sin comprimir ni normalizar picos
    c.gain_q8 = 256;
    if (g_load_progress_cb)
        g_load_progress_cb();
    return c;
}

void free_wav(SoundClip *clip)
{
    if (clip && clip->data)
    {
        SDL_FreeWAV(clip->data);
        clip->data = nullptr;
        clip->len = 0;
    }
    if (clip)
        clip->gain_q8 = 256;
}

static char s_music_path[260] = {};

const char *music_current_path()
{
    return s_music_path[0] ? s_music_path : nullptr;
}

static bool open_wav_pcm22k(const char *path, FILE **out_fp, uint32_t *out_off, uint32_t *out_bytes)
{
    FILE *f = std::fopen(path, "rb");
    if (!f)
    {
        std::fprintf(stderr, "No se pudo abrir la musica %s\n", path);
        return false;
    }
    char id[4] = {};
    if (std::fread(id, 1, 4, f) != 4 || std::memcmp(id, "RIFF", 4) != 0)
    {
        std::fclose(f);
        return false;
    }
    std::fseek(f, 12, SEEK_SET);
    uint32_t data_bytes = 0;
    bool valid_fmt = false;
    while (std::fread(id, 1, 4, f) == 4)
    {
        uint32_t sz = read_le32(f);
        long next_chunk = std::ftell(f) + (long)(sz + (sz & 1u));
        if (std::memcmp(id, "fmt ", 4) == 0 && sz >= 16)
        {
            uint16_t audio_fmt = read_le16(f);
            uint16_t channels = read_le16(f);
            uint32_t sample_rate = read_le32(f);
            read_le32(f);
            read_le16(f);
            uint16_t bits = read_le16(f);
            valid_fmt = (audio_fmt == 1 && channels == 2 && sample_rate == 22050 && bits == 16);
        }
        else if (std::memcmp(id, "data", 4) == 0)
        {
            data_bytes = sz;
            break;
        }
        std::fseek(f, next_chunk, SEEK_SET);
    }
    if (!valid_fmt || data_bytes < 2 || data_bytes > 128u * 1024u * 1024u)
    {
        if (!valid_fmt)
            std::fprintf(stderr, "Formato BGM incompatible (%s): esperado PCM 22050Hz 16-bit 2ch\n", path);
        std::fclose(f);
        return false;
    }
    *out_fp = f;
    *out_off = (uint32_t)std::ftell(f);
    *out_bytes = (data_bytes / 4) * 4;
    return true;
}

static void music_open_stream_impl(AudioEngine *eng, const char *path, const char *loop_path, float vol,
                                   const char *const *rotation = nullptr, int rotation_count = 0, int rotation_first = 0)
{
    music_close(eng);
    s_bgm.rotation = rotation;
    s_bgm.rotation_count = rotation_count;
    s_bgm.rotation_track.store(rotation_first);
    FILE *f = nullptr;
    uint32_t off = 0, bytes = 0;
    if (!open_wav_pcm22k(path, &f, &off, &bytes))
        return;

    // Streaming en hilo secundario con doble buffer (128 KB RAM) para no cargar 20-27 MB ni bloquear en disco.
    s_bgm.fp = f;
    s_bgm.data_offset = off;
    s_bgm.data_bytes = bytes;
    s_bgm.file_pos = 0;
    if (loop_path && loop_path[0])
        std::snprintf(s_bgm.next_path, sizeof s_bgm.next_path, "%s", loop_path);
    else
        s_bgm.next_path[0] = 0;
    s_bgm.cur_buf.store(0, std::memory_order_release);
    s_bgm.cur_pos = 0;
    s_bgm.ready[0].store(false, std::memory_order_release);
    s_bgm.ready[1].store(false, std::memory_order_release);
    s_bgm.stop.store(false, std::memory_order_release);
    if (fill_bgm_half(0) < 2)
    {
        std::fclose(s_bgm.fp);
        s_bgm.fp = nullptr;
        s_bgm.next_path[0] = 0;
        return;
    }
    std::snprintf(s_music_path, sizeof s_music_path, "%s", path);
    s_bgm.th = std::thread(bgm_reader_loop);

    if (eng->dev)
        SDL_LockAudioDevice(eng->dev);
    MusicStream &m = eng->music;
    m.frac_q16 = 0;
    m.pitch_q16 = 65536u;
    m.pitch_cur = 1.0f;
    m.pitch_target = 1.0f;
    m.pitch_rate = 0.0f;
    m.vol_q8 = (int32_t)(vol * 256.0f);
    m.fade_q8 = 256;
    m.active = true;
    if (eng->dev)
        SDL_UnlockAudioDevice(eng->dev);
}

void music_open_stream(AudioEngine *eng, const char *path, float vol)
{
    music_open_stream_impl(eng, path, nullptr, vol);
}

void music_open_stream_playlist(AudioEngine *eng, const char *first_path, const char *loop_path, float vol)
{
    music_open_stream_impl(eng, first_path, loop_path, vol);
}

void music_open_stream_rotation(AudioEngine *eng, const char *const *paths, int count, int first, float vol)
{
    music_open_stream_impl(eng, paths[first], nullptr, vol, paths, count, first);
}

int music_rotation_track()
{
    return s_bgm.rotation_track.load();
}

void music_set_pitch(AudioEngine *eng, float pitch)
{
    if (!eng)
        return;
    if (pitch < 0.1f)
        pitch = 0.1f;
    if (eng->dev)
        SDL_LockAudioDevice(eng->dev);
    eng->music.pitch_cur = pitch;
    eng->music.pitch_target = pitch;
    eng->music.pitch_rate = 0.0f;
    eng->music.pitch_q16 = (uint32_t)(pitch * 65536.0f);
    if (eng->dev)
        SDL_UnlockAudioDevice(eng->dev);
}

void music_ramp_pitch(AudioEngine *eng, float target_pitch, float duration_sec)
{
    if (!eng)
        return;
    if (target_pitch < 0.1f)
        target_pitch = 0.1f;
    if (duration_sec <= 0.001f)
    {
        music_set_pitch(eng, target_pitch);
        return;
    }
    if (eng->dev)
        SDL_LockAudioDevice(eng->dev);
    eng->music.pitch_target = target_pitch;
    eng->music.pitch_rate = (target_pitch - eng->music.pitch_cur) / duration_sec;
    if (eng->dev)
        SDL_UnlockAudioDevice(eng->dev);
}

void music_update_ramp(AudioEngine *eng, float dt)
{
    if (!eng || eng->music.pitch_rate == 0.0f)
        return;
    float cur = eng->music.pitch_cur + eng->music.pitch_rate * dt;
    bool done = (eng->music.pitch_rate > 0.0f) ? (cur >= eng->music.pitch_target)
                                               : (cur <= eng->music.pitch_target);
    if (done)
    {
        cur = eng->music.pitch_target;
        eng->music.pitch_rate = 0.0f;
    }
    if (cur < 0.1f)
        cur = 0.1f;
    eng->music.pitch_cur = cur;
    if (eng->dev)
        SDL_LockAudioDevice(eng->dev);
    eng->music.pitch_q16 = (uint32_t)(cur * 65536.0f);
    if (eng->dev)
        SDL_UnlockAudioDevice(eng->dev);
}

void music_set_active(AudioEngine *eng, bool active)
{
    if (!eng)
        return;
    if (eng->dev)
        SDL_LockAudioDevice(eng->dev);
    eng->music.active = active;
    if (eng->dev)
        SDL_UnlockAudioDevice(eng->dev);
}

void music_set_fade(AudioEngine *eng, float scale)
{
    if (!eng)
        return;
    if (scale < 0.0f) scale = 0.0f;
    if (scale > 1.0f) scale = 1.0f;
    if (eng->dev)
        SDL_LockAudioDevice(eng->dev);
    eng->music.fade_q8 = (int32_t)(scale * 256.0f + 0.5f);
    if (eng->dev)
        SDL_UnlockAudioDevice(eng->dev);
}

void music_refill(AudioEngine *)
{
    if (!s_bgm.fp)
        return;
    if (!s_bgm.ready[0].load(std::memory_order_acquire) || !s_bgm.ready[1].load(std::memory_order_acquire))
        s_bgm.cv.notify_one();
}

void music_close(AudioEngine *eng)
{
    s_music_path[0] = 0;
    if (eng && eng->dev)
        SDL_LockAudioDevice(eng->dev);
    if (eng)
    {
        eng->music.active = false;
        eng->music.frac_q16 = 0;
        eng->music.pitch_q16 = 65536u;
    }
    if (eng && eng->dev)
        SDL_UnlockAudioDevice(eng->dev);
    s_bgm.stop.store(true, std::memory_order_release);
    s_bgm.cv.notify_all();
    if (s_bgm.th.joinable())
        s_bgm.th.join();
    if (s_bgm.fp)
    {
        std::fclose(s_bgm.fp);
        s_bgm.fp = nullptr;
    }
    s_bgm.ready[0].store(false, std::memory_order_release);
    s_bgm.ready[1].store(false, std::memory_order_release);
    s_bgm.samples[0] = 0;
    s_bgm.samples[1] = 0;
    s_bgm.cur_pos = 0;
    s_bgm.data_bytes = 0;
    s_bgm.file_pos = 0;
    s_bgm.next_path[0] = 0;
    s_bgm.rotation_count = 0;
}

static void start_sfx_voice(AudioEngine *eng, const SoundClip *clip, float vol, bool loop, float pitch)
{
    if (!clip || !clip->data)
        return;
    int32_t vol_q8 = (int32_t)(vol * 256.0f);
    vol_q8 = (vol_q8 * clip->gain_q8) >> 8;
    if (vol_q8 > 1024)
        vol_q8 = 1024;
    uint32_t pitch_q16 = (pitch <= 0.1f) ? 6554u : (uint32_t)(pitch * 65536.0f + 0.5f);
    int slot = -1;
    int steal_slot = 1;
    uint32_t best_pos = 0;
    uint32_t best_total = 1;
    for (int i = 1; i < MAX_SFX_VOICES; i++)
    {
        if (!eng->voices[i].active)
        {
            slot = i;
            break;
        }
        uint32_t tot = (eng->voices[i].clip && eng->voices[i].clip->len >= 2) ? (eng->voices[i].clip->len / 2) : 1;
        if ((uint64_t)eng->voices[i].pos_samples * best_total >= (uint64_t)best_pos * tot)
        {
            best_pos = eng->voices[i].pos_samples;
            best_total = tot;
            steal_slot = i;
        }
    }
    if (slot < 0)
        slot = steal_slot;
    eng->voices[slot] = {clip, 0, 0, pitch_q16, vol_q8, loop, true};
}

void audio_play_sfx(AudioEngine &audio, const SoundClip &clip, float vol)
{
    if (audio.dev)
        SDL_LockAudioDevice(audio.dev);
    audio_play_sfx_unlocked(&audio, &clip, vol);
    if (audio.dev)
        SDL_UnlockAudioDevice(audio.dev);
}

void audio_play_sfx_unlocked(AudioEngine *eng, const SoundClip *clip, float vol, float pitch)
{
    start_sfx_voice(eng, clip, vol, false, pitch);
}

void audio_play_sfx_loop_unlocked(AudioEngine *eng, const SoundClip *clip, float vol)
{
    start_sfx_voice(eng, clip, vol, true, 1.0f);
}

void audio_set_shoot_loop_unlocked(AudioEngine *eng, const SoundClip *clip, bool playing, float vol)
{
    if (!clip || !clip->data)
        return;
    if (playing)
    {
        if (!eng->voices[0].active)
        {
            int32_t vol_q8 = (int32_t)(vol * 256.0f);
            vol_q8 = (vol_q8 * clip->gain_q8) >> 8;
            if (vol_q8 > 1024)
                vol_q8 = 1024;
            eng->voices[0] = {clip, 0, 0, 65536u, vol_q8, true, true};
        }
    }
    else
    {
        eng->voices[0].active = false;
    }
}

void audio_set_clip_vol_unlocked(AudioEngine *eng, const SoundClip *clip, float vol)
{
    if (!clip || !clip->data)
        return;
    int32_t vol_q8 = (int32_t)(vol * 256.0f);
    vol_q8 = (vol_q8 * clip->gain_q8) >> 8;
    if (vol_q8 < 0) vol_q8 = 0;
    if (vol_q8 > 1024) vol_q8 = 1024;
    for (int i = 0; i < MAX_SFX_VOICES; i++)
    {
        if (eng->voices[i].active && eng->voices[i].clip == clip)
            eng->voices[i].vol_q8 = vol_q8;
    }
}

void audio_stop_clip(AudioEngine *eng, const SoundClip *clip)
{
    for (int i = 0; i < MAX_SFX_VOICES; i++)
    {
        if (eng->voices[i].active && eng->voices[i].clip == clip)
            eng->voices[i].active = false;
    }
}

void audio_stop_sfx(AudioEngine *eng)
{
    if (!eng->dev)
        return;
    SDL_LockAudioDevice(eng->dev);
    for (int i = 0; i < MAX_SFX_VOICES; i++)
        eng->voices[i].active = false;
    SDL_UnlockAudioDevice(eng->dev);
}

void audio_shutdown(AudioEngine *eng)
{
    music_close(eng);
    if (!eng->dev)
        return;
    SDL_LockAudioDevice(eng->dev);
    for (int i = 0; i < MAX_SFX_VOICES; i++)
        eng->voices[i] = {};
    SDL_UnlockAudioDevice(eng->dev);
    SDL_CloseAudioDevice(eng->dev);
    eng->dev = 0;
}
