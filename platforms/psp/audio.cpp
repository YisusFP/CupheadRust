#include "audio.h"
#include "diagnostic.h"
#include <pspaudio.h>
#include <cstdlib>
#include <cstring>

static uint16_t read_le16(FILE *f) {
    uint8_t b[2] = {};
    if (std::fread(b, 1, 2, f) != 2) return 0;
    return (uint16_t)b[0] | ((uint16_t)b[1] << 8);
}

static uint32_t read_le32(FILE *f) {
    uint8_t b[4] = {};
    if (std::fread(b, 1, 4, f) != 4) return 0;
    return (uint32_t)b[0] | ((uint32_t)b[1] << 8) | ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
}

static uint16_t buf_le16(const uint8_t *p) {
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}

static uint32_t buf_le32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

void audio_lock(AudioEngine *eng) {
    if (eng && eng->sema >= 0) sceKernelWaitSema(eng->sema, 1, nullptr);
}

void audio_unlock(AudioEngine *eng) {
    if (eng && eng->sema >= 0) sceKernelSignalSema(eng->sema, 1);
}

// One PSP engine. Track replacement and the reader always take streamGate
// before audio_lock. The mixer never waits for storage.
static SceUID streamGate=-1, readerWake=-1, readerThread=-1;
static std::atomic<unsigned> backgroundUs{0}, starvedBlocks{0};
struct StreamGuard {
    StreamGuard(){if(streamGate>=0)sceKernelWaitSema(streamGate,1,nullptr);}
    ~StreamGuard(){if(streamGate>=0)sceKernelSignalSema(streamGate,1);}
};
static void refill_blocks(AudioEngine*,bool);
static int reader_main(SceSize,void* argp){
    auto* eng=*static_cast<AudioEngine**>(argp);
    while(eng->running){
        if(sceKernelWaitSema(readerWake,1,nullptr)<0)break;
        if(!eng->running)break;
        StreamGuard guard;
        refill_blocks(eng,true);
    }
    return 0;
}
static void stop_reader(){
    if(readerThread>=0){
        sceKernelSignalSema(readerWake,1);
        sceKernelWaitThreadEnd(readerThread,nullptr);
        sceKernelDeleteThread(readerThread);
    }
    if(readerWake>=0)sceKernelDeleteSema(readerWake);
    if(streamGate>=0)sceKernelDeleteSema(streamGate);
    readerThread=readerWake=streamGate=-1;
}
static void start_reader(AudioEngine* eng){
    streamGate=sceKernelCreateSema("music_file",0,1,1,nullptr);
    readerWake=sceKernelCreateSema("music_empty",0,0,1,nullptr);
    if(streamGate>=0 && readerWake>=0){
        readerThread=sceKernelCreateThread("music_reader",reader_main,0x19,0x6000,0,nullptr);
        if(readerThread>=0){
            if(sceKernelStartThread(readerThread,sizeof(eng),&eng)>=0)return;
            sceKernelDeleteThread(readerThread);
            readerThread=-1;
        }
    }
    stop_reader();
}

static uint32_t fill_music_half(MusicStream &m, int idx, bool background=false) {
    if (!m.fp || m.data_bytes == 0) return 0;
    uint32_t target_bytes = (uint32_t)(BGM_BUF_SAMPLES * sizeof(int16_t));
    uint8_t *dst = (uint8_t *)m.buf[idx];
    uint32_t filled = 0;
    while (filled < target_bytes) {
        uint32_t rem_in_file = m.data_bytes - m.file_pos;
        if (rem_in_file == 0) {
            if (std::fseek(m.fp, (long)m.data_offset, SEEK_SET)) break;
            m.file_pos = 0;
            rem_in_file = m.data_bytes;
        }
        uint32_t to_read = (target_bytes - filled < rem_in_file) ? (target_bytes - filled) : rem_in_file;
        size_t got;
        const unsigned start=perf::now();
        got=std::fread(dst + filled, 1, to_read, m.fp);
        const unsigned elapsed=perf::now()-start;
        if(background)backgroundUs.fetch_add(elapsed,std::memory_order_relaxed);
        else perf::frame.audio_io+=elapsed;
        if (got == 0) break;
        filled += (uint32_t)got;
        m.file_pos += (uint32_t)got;
    }
    return (filled / 4) * 2; // Publish complete stereo frames only.
}

static void mix_q8_block_mono_to_stereo(int32_t *accum, const int16_t *src, int stereo_count, int32_t vol_q8) {
    int frames = stereo_count / 2;
    for (int i = 0; i < frames; ++i) {
        int32_t s = ((int32_t)src[i] * vol_q8) >> 8;
        accum[i * 2 + 0] += s;
        accum[i * 2 + 1] += s;
    }
}

static int16_t soft_limit_s16(int32_t x) {
    const int32_t KNEE = 24576;
    const int32_t HEAD = 32767 - KNEE;
    int32_t ax = (x < 0) ? -x : x;
    if (ax <= KNEE) return (int16_t)x;
    int32_t excess = ax - KNEE;
    int32_t limited = KNEE + (int32_t)(((int64_t)HEAD * excess) / (excess + HEAD));
    if (limited > 32767) limited = 32767;
    return (int16_t)((x < 0) ? -limited : limited);
}

// IMA ADPCM, con las tablas de pack_sfx.py: una cuarta parte de memoria por unos pocos ciclos por muestra.
static void ima_decode(Voice &voice, int16_t *out, int count) {
    static const int16_t steps[89] = {
        7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107,
        118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963,
        1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894,
        6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794,
        32767};
    static const int8_t moves[8] = {-1, -1, -1, -1, 2, 4, 6, 8};
    int level = voice.level, index = voice.step;
    for (uint32_t at = voice.pos_samples, end = at + (uint32_t)count; at < end; ++at) {
        const int code = voice.clip->data[at >> 1] >> ((at & 1) * 4);
        const int step = steps[index];
        int move = step >> 3;
        if (code & 4) move += step;
        if (code & 2) move += step >> 1;
        if (code & 1) move += step >> 2;
        level += code & 8 ? -move : move;
        if (level > 32767) level = 32767;
        if (level < -32768) level = -32768;
        index += moves[code & 7];
        if (index < 0) index = 0;
        if (index > 88) index = 88;
        *out++ = (int16_t)level;
    }
    voice.level = (int16_t)level;
    voice.step = (uint8_t)index;
}

static void mix_audio_samples(AudioEngine *eng, int16_t *out, int total_out) {
    int32_t accum[PSP_AUDIO_FRAMES * 2];
    if (total_out > PSP_AUDIO_FRAMES * 2) total_out = PSP_AUDIO_FRAMES * 2;
    std::memset(accum, 0, sizeof(int32_t) * (size_t)total_out);

    audio_lock(eng);

    MusicStream &m = eng->music;
    if (m.active) {
        int rem = total_out;
        int out_off = 0;
        while (rem > 0) {
            uint8_t cb = m.cur_buf.load(std::memory_order_acquire);
            if (!m.buf_ready[cb].load(std::memory_order_acquire)){
                starvedBlocks.fetch_add(1,std::memory_order_relaxed);
                if(readerWake>=0)sceKernelSignalSema(readerWake,1);
                break;
            }
            int avail = (int)(m.buf_samples[cb] - m.cur_pos);
            int chunk = (avail < rem) ? avail : rem;
            if (avail >= 2 && (eng->pollenSamples || eng->musicRate != eng->ownPitch || eng->musicStep)) {
                // Remuestreo estereo exclusivo de la musica. Nunca leer la otra mitad
                // hasta que el productor publique buf_ready.
                unsigned rate = 65536;
                if (eng->pollenSamples) {
                    const unsigned elapsed = 22050 - eng->pollenSamples--;
                    // warble_pitch_cr: 0.1 por cuadro entre 0.5 y 1.5 y un cuadro de espera en cada punta: 22 cuadros
                    const unsigned phase = (elapsed + 2021) % 8086;
                    const unsigned tri = phase < 4043 ? phase : 8086 - phase;
                    rate = 32768 + (tri * 65536u) / 4043;
                }
                if (eng->musicStep) {
                    eng->musicRate += eng->musicStep;
                    if ((eng->musicStep > 0) == (eng->musicRate >= eng->musicGoal)) {
                        eng->musicRate = eng->musicGoal;
                        eng->musicStep = 0;
                    }
                }
                rate = (rate >> 4) * (unsigned(eng->musicRate) >> 12) >> 8;
                const int16_t *src = m.buf[cb] + m.cur_pos;
                const int gain = (m.vol_q8*eng->music_gain)>>8;
                for(int c=0;c<2;++c){
                    int s=src[c];
                    if(avail>=4) s+=((int(src[c+2])-s)*int(eng->pollenFrac>>8))>>8;
                    accum[out_off+c] += (s*gain)>>8;
                }
                eng->pollenFrac += rate;
                const unsigned advance = eng->pollenFrac >> 16;
                m.cur_pos += (advance*2u > unsigned(avail)) ? unsigned(avail) : advance*2u;
                eng->pollenFrac &= 65535;
                rem-=2;
                out_off+=2;
            } else if (chunk > 0) {
                const int16_t *msrc = m.buf[cb] + m.cur_pos;
                for (int i = 0; i < chunk; ++i) {
                    accum[out_off + i] += ((int32_t)msrc[i] * ((m.vol_q8*eng->music_gain)>>8)) >> 8;
                }
                m.cur_pos += (uint32_t)chunk;
                out_off += chunk;
                rem -= chunk;
            }
            if (m.cur_pos >= m.buf_samples[cb]) {
                m.buf_ready[cb].store(false, std::memory_order_release);
                m.cur_buf.store(cb ^ 1, std::memory_order_release);
                if(readerWake>=0)sceKernelSignalSema(readerWake,1);
                m.cur_pos = 0;
            }
        }
    }

    for (int v = 0; v < MAX_SFX_VOICES; ++v) {
        Voice &voice = eng->voices[v];
        if (!voice.active || !voice.clip || !voice.clip->data) continue;
        const int16_t *src = (const int16_t *)voice.clip->data;
        uint32_t total_frames = voice.clip->samples();
        if (total_frames == 0) {
            voice.active = false;
            continue;
        }
        int rem_frames = total_out / 2;
        int out_off = 0;
        while (rem_frames > 0) {
            if (voice.pos_samples >= total_frames) {
                if (voice.loop) {
                    voice.pos_samples = 0;
                    voice.level = 0;
                    voice.step = 0;
                } else {
                    voice.active = false;
                    break;
                }
            }
            int avail = (int)(total_frames - voice.pos_samples);
            int chunk_frames = (avail < rem_frames) ? avail : rem_frames;
            const int16_t *from = src + voice.pos_samples;
            if (voice.clip->ima) {
                static int16_t plain[PSP_AUDIO_FRAMES]; // Solo el hilo de mezcla.
                if (chunk_frames > PSP_AUDIO_FRAMES) chunk_frames = PSP_AUDIO_FRAMES;
                ima_decode(voice, plain, chunk_frames);
                from = plain;
            }
            mix_q8_block_mono_to_stereo(accum + out_off, from, chunk_frames * 2, (voice.vol_q8*eng->sfx_gain)>>8);
            voice.pos_samples += (uint32_t)chunk_frames;
            out_off += chunk_frames * 2;
            rem_frames -= chunk_frames;
        }
    }

    audio_unlock(eng);

    for (int i = 0; i < total_out; ++i) {
        out[i] = soft_limit_s16(accum[i]);
    }
}

static int16_t __attribute__((aligned(16))) g_psp_mix_buf[2][PSP_AUDIO_FRAMES * 2];

static int psp_audio_thread(SceSize, void *argp) {
    AudioEngine *eng = *(AudioEngine **)argp;
    int buf_idx = 0;
    while (eng->running) {
        mix_audio_samples(eng, g_psp_mix_buf[buf_idx], PSP_AUDIO_FRAMES * 2);
        // A failed output returns immediately. Avoid starving the game thread.
        if (sceAudioSRCOutputBlocking(PSP_AUDIO_VOLUME_MAX, g_psp_mix_buf[buf_idx]) < 0)
            sceKernelDelayThread(PSP_AUDIO_FRAMES * 1000000u / 22050u);
        buf_idx ^= 1;
    }
    return 0;
}

void audio_start(AudioEngine *eng) {
    eng->sema = sceKernelCreateSema("audio_lock", 0, 1, 1, nullptr);
    eng->thread = -1;
    eng->running = false;
    eng->src_reserved = false;
    if (eng->sema < 0) return;
    eng->src_reserved = sceAudioSRCChReserve(PSP_AUDIO_FRAMES, 22050, 2) >= 0;
    if (eng->src_reserved) {
        eng->thread = sceKernelCreateThread("cuphead_audio", psp_audio_thread, 0x14, 0x8000, 0, nullptr);
        if (eng->thread >= 0) {
            eng->running = true;
            if (sceKernelStartThread(eng->thread, sizeof(eng), &eng) >= 0) {
                start_reader(eng);
                return;
            }
            eng->running = false;
            sceKernelDeleteThread(eng->thread);
            eng->thread = -1;
        }
        sceAudioSRCChRelease();
        eng->src_reserved = false;
    }
    sceKernelDeleteSema(eng->sema);
    eng->sema = -1;
}

static int32_t compute_gain_q8(const uint8_t *data, uint32_t len) {
    const int16_t *samples = (const int16_t *)data;
    uint32_t count = len / 2;
    int32_t peak = 0;
    for (uint32_t i = 0; i < count; ++i) {
        int32_t a = (samples[i] < 0) ? -samples[i] : samples[i];
        if (a > peak) peak = a;
    }
    if (peak <= 0) return 256;
    float gain = (0.62f * 32767.0f) / (float)peak;
    if (gain > 3.5f) gain = 3.5f;
    if (gain < 0.5f) gain = 0.5f;
    return (int32_t)(gain * 256.0f);
}

#include "live.h"
static SoundClip read_wav(const char *path) {
    SoundClip c = {nullptr, 0, 256};
    FILE *f = std::fopen(path, "rb");
    if (!f) return c;

    uint8_t hdr[12];
    if (std::fread(hdr, 1, 12, f) != 12 ||
        std::memcmp(hdr, "RIFF", 4) != 0 || std::memcmp(hdr + 8, "WAVE", 4) != 0) {
        std::fclose(f);
        return c;
    }

    bool valid_fmt = false;
    uint32_t data_off = 0, data_bytes = 0;
    uint8_t chdr[8];
    while (std::fread(chdr, 1, 8, f) == 8) {
        uint32_t sz = buf_le32(chdr + 4);
        long pos = std::ftell(f);
        if (std::memcmp(chdr, "fmt ", 4) == 0 && sz >= 16) {
            uint8_t fmt[16];
            if (std::fread(fmt, 1, 16, f) == 16) {
                uint16_t af = buf_le16(fmt + 0);
                uint16_t ch = buf_le16(fmt + 2);
                uint32_t sr = buf_le32(fmt + 4);
                uint16_t bp = buf_le16(fmt + 14);
                valid_fmt = (af == 1 && ch == 2 && sr == 22050 && bp == 16);
            }
        } else if (std::memcmp(chdr, "data", 4) == 0) {
            data_off = (uint32_t)pos;
            data_bytes = sz;
            break;
        }
        std::fseek(f, pos + (long)(sz + (sz & 1u)), SEEK_SET);
    }

    if (!valid_fmt || data_bytes == 0) {
        std::fclose(f);
        return c;
    }

    // Only the game thread decodes clips. Keep one small block on its stack.
    if(data_bytes%4 || data_bytes>16*1024*1024 || std::fseek(f,(long)data_off,SEEK_SET)){
        std::fclose(f);
        return c;
    }
    uint32_t frames=data_bytes/4;
    int16_t* mono=(int16_t*)std::malloc(frames*sizeof(int16_t));
    if(!mono){std::fclose(f);return c;}
    alignas(64) int16_t stereo[8192];
    for(uint32_t off=0;off<frames;){
        uint32_t n=frames-off;
        if(n>4096)n=4096;
        if(std::fread(stereo,4,n,f)!=n){
            std::free(mono);std::fclose(f);return c;
        }
        for(uint32_t j=0;j<n;++j)
            mono[off+j]=(int16_t)(((int32_t)stereo[2*j]+stereo[2*j+1])>>1);
        off+=n;
    }
    std::fclose(f);

    c.data = (uint8_t *)mono;
    c.len = frames * (uint32_t)sizeof(int16_t);
#ifdef CUPHEAD_LIVE
    live::wavBytes+=c.len;
    ++live::wavCount;
#endif
    c.gain_q8 = compute_gain_q8(c.data, c.len);
    return c;
}

void free_wav(SoundClip *clip) {
    if (clip && clip->data) {
#ifdef CUPHEAD_LIVE
        live::wavBytes-=clip->len;
        --live::wavCount;
#endif
        std::free(clip->data);
        clip->data = nullptr;
        clip->len = 0;
    }
    if (clip) clip->gain_q8 = 256;
}

static bool prime_music(MusicStream &m, const char *path, float vol, bool background=false, uint32_t start_pos=0) {
    FILE *f = std::fopen(path, "rb");
    if (!f) return false;

    char id[4] = {};
    if (std::fread(id, 1, 4, f) != 4 || std::memcmp(id, "RIFF", 4) != 0) {
        std::fclose(f);
        return false;
    }
    if (std::fseek(f, 8, SEEK_SET) || std::fread(id, 1, 4, f) != 4 ||
        std::memcmp(id, "WAVE", 4) != 0) {
        std::fclose(f);
        return false;
    }
    uint32_t data_off = 0, data_bytes = 0;
    bool valid_fmt = false;
    while (std::fread(id, 1, 4, f) == 4) {
        uint32_t sz = read_le32(f);
        long next_chunk = std::ftell(f) + (long)(sz + (sz & 1u));
        if (std::memcmp(id, "fmt ", 4) == 0 && sz >= 16) {
            uint16_t audio_fmt = read_le16(f);
            uint16_t channels = read_le16(f);
            uint32_t sample_rate = read_le32(f);
            read_le32(f);
            read_le16(f);
            uint16_t bits = read_le16(f);
            valid_fmt = (audio_fmt == 1 && channels == 2 && sample_rate == 22050 && bits == 16);
        } else if (std::memcmp(id, "data", 4) == 0) {
            data_off = (uint32_t)std::ftell(f);
            data_bytes = sz;
            break;
        }
        std::fseek(f, next_chunk, SEEK_SET);
    }

    if (!valid_fmt || data_bytes == 0 || data_bytes % 4) {
        std::fclose(f);
        return false;
    }

    start_pos &= ~3u;
    if (start_pos >= data_bytes) start_pos = 0;
    if (start_pos && std::fseek(f, (long)(data_off + start_pos), SEEK_SET)) start_pos = 0;

    m.fp = f;
    m.data_offset = data_off;
    m.data_bytes = data_bytes;
    m.file_pos = start_pos;
    m.cur_pos = 0;
    m.cur_buf.store(0, std::memory_order_relaxed);
    m.vol_q8 = (int32_t)(vol * 256.0f);
    m.buf_samples[0] = fill_music_half(m, 0, background);
    m.buf_ready[0].store(m.buf_samples[0] > 0, std::memory_order_relaxed);
    m.buf_samples[1] = fill_music_half(m, 1, background);
    m.buf_ready[1].store(m.buf_samples[1] > 0, std::memory_order_relaxed);
    if (m.buf_samples[0]) return true;
    std::fclose(f);
    m.fp = nullptr;
    return false;
}

// Only the game thread owns the standby stream. Never open or close a
// Memory Stick file while switching tracks on the descent.
static MusicStream standby{};
static FILE *retired = nullptr;
void music_release_devil() {
    audio_preload_drop(); // Tambien usa standby.
    if (standby.fp) std::fclose(standby.fp);
    if (retired) std::fclose(retired);
    standby.fp = retired = nullptr;
}
void music_prepare_devil(AudioEngine *eng) {
    if (!eng->running || standby.fp) return;
    music_release_devil();
    prime_music(standby, "assets/audio/bgm_devil_p3.wav", .34f);
}
static bool adopt_standby(AudioEngine *eng) {
    if (!eng->running || !standby.fp) return false;
    StreamGuard guard;
    if (retired) { std::fclose(retired); retired = nullptr; }
    MusicStream &m = eng->music;
    audio_lock(eng);
    if (m.fp) retired = m.fp;
    m.fp = standby.fp;
    standby.fp = nullptr;
    m.data_offset = standby.data_offset;
    m.data_bytes = standby.data_bytes;
    m.file_pos = standby.file_pos;
    m.vol_q8 = standby.vol_q8;
    m.cur_pos = 0;
    m.cur_buf.store(0, std::memory_order_relaxed);
    std::memcpy(m.buf, standby.buf, sizeof(m.buf));
    for (int i=0; i<2; ++i) {
        m.buf_samples[i] = standby.buf_samples[i];
        m.buf_ready[i].store(m.buf_samples[i]!=0, std::memory_order_relaxed);
    }
    m.active = true;
    audio_unlock(eng);
    return true;
}
bool music_start_devil(AudioEngine *eng) { return adopt_standby(eng); }

#include "audio_preload.h"
SoundClip load_wav(const char *path) {
    SoundClip ready;
    return preload_take(path,ready) ? ready : read_wav(path);
}

static char g_music_path[96]{};
static float g_music_vol = 0.f;

void music_open_stream(AudioEngine *eng, const char *path, float vol) {
    music_close(eng);
    if (path) {
        std::snprintf(g_music_path, sizeof(g_music_path), "%s", path);
        g_music_vol = vol;
    }
    if (preload_take_music(path) && adopt_standby(eng)) return;
    StreamGuard guard;
    if (retired) { std::fclose(retired); retired = nullptr; }
    MusicStream &m = eng->music;
    if (!eng->running || !prime_music(m,path,vol)) return;
    audio_lock(eng);
    m.active = true;
    audio_unlock(eng);
}

// Tras suspension en menus/mapa el FILE* de la pista queda invalido: se reabre en la misma posicion.
void music_reopen_after_sleep(AudioEngine *eng) {
    audio_preload_drop();
    char path[sizeof(g_music_path)];
    float vol = g_music_vol;
    std::memcpy(path, g_music_path, sizeof(path));
    if (!eng->running || !path[0]) return;
    StreamGuard guard;
    if (retired) { std::fclose(retired); retired = nullptr; }
    MusicStream &m = eng->music;
    audio_lock(eng);
    const bool was_active = m.active;
    const int cb = m.cur_buf.load(std::memory_order_relaxed);
    uint32_t unread_samples = 0;
    if (m.buf_ready[cb].load(std::memory_order_relaxed) && m.buf_samples[cb] > m.cur_pos)
        unread_samples += m.buf_samples[cb] - m.cur_pos;
    if (m.buf_ready[cb ^ 1].load(std::memory_order_relaxed))
        unread_samples += m.buf_samples[cb ^ 1];
    const uint32_t unread_bytes = unread_samples * sizeof(int16_t);
    const uint32_t saved_pos = m.data_bytes ? ((m.file_pos + m.data_bytes - (unread_bytes % m.data_bytes)) % m.data_bytes) : 0;
    m.active = false;
    m.buf_ready[0].store(false, std::memory_order_relaxed);
    m.buf_ready[1].store(false, std::memory_order_relaxed);
    FILE *old_fp = m.fp;
    m.fp = nullptr;
    audio_unlock(eng);
    if (old_fp) std::fclose(old_fp);
    if (!was_active) return;
    if (!prime_music(m, path, vol, false, saved_pos)) return;
    audio_lock(eng);
    m.active = true;
    audio_unlock(eng);
}

static void refill_blocks(AudioEngine *eng,bool background) {
    auto& m=eng->music;
    if(!m.active || !m.fp)return;
    for(int k=0;k<2;++k){
        // Snapshot both halves under the mixer lock. A late refill must not
        // publish the next samples into the wrong half after an underrun.
        audio_lock(eng);
        int idx=m.cur_buf.load(std::memory_order_relaxed);
        if(m.buf_ready[idx].load(std::memory_order_relaxed))idx^=1;
        bool full=m.buf_ready[idx].load(std::memory_order_relaxed);
        audio_unlock(eng);
        if(full)return;
        uint32_t samples=fill_music_half(m,idx,background);
        if(!samples)return;
        audio_lock(eng);
        m.buf_samples[idx]=samples;
        if(m.cur_buf.load(std::memory_order_relaxed)==idx)m.cur_pos=0;
        m.buf_ready[idx].store(true,std::memory_order_release);
        audio_unlock(eng);
    }
}

void music_refill(AudioEngine *eng) {
    perf::frame.bg_read_us+=backgroundUs.exchange(0,std::memory_order_relaxed);
    perf::frame.underruns+=starvedBlocks.exchange(0,std::memory_order_relaxed);
    if(readerThread<0)refill_blocks(eng,false);
}

void music_close(AudioEngine *eng) {
    StreamGuard guard;
    audio_lock(eng);
    eng->music.active = false;
    eng->pollenSamples=eng->pollenFrac=0;
    eng->musicRate=eng->musicGoal=eng->ownPitch;
    eng->musicStep=0;
    eng->music.buf_ready[0].store(false, std::memory_order_relaxed);
    eng->music.buf_ready[1].store(false, std::memory_order_relaxed);
    FILE *fp = eng->music.fp;
    eng->music.fp = nullptr;
    audio_unlock(eng);
    if (fp) std::fclose(fp);
    g_music_path[0] = 0;
}

void music_ramp_pitch(AudioEngine *eng, float pitch, float seconds) {
    eng->musicGoal=int(pitch*eng->ownPitch);
    const int samples=int(seconds*22050);
    eng->musicStep=samples>0?(eng->musicGoal-eng->musicRate)/samples:0;
    if(!eng->musicStep)eng->musicRate=eng->musicGoal;
}

void audio_play_sfx_unlocked(AudioEngine *eng, const SoundClip *clip, float vol, bool loop) {
    if (!clip || !clip->data) return;
    int32_t vol_q8 = (int32_t)(vol * 256.0f);
    vol_q8 = (vol_q8 * clip->gain_q8) >> 8;
    if (vol_q8 > 1024) vol_q8 = 1024;
    int slot = -1;
    int steal_slot = -1;
    uint32_t best_pos = 0;
    uint32_t best_total = 1;
    for (int i = 1; i < MAX_SFX_VOICES; ++i) {
        if (!eng->voices[i].active) {
            slot = i;
            break;
        }
        if (eng->voices[i].loop) continue;
        uint32_t tot = (eng->voices[i].clip && eng->voices[i].clip->samples()) ? eng->voices[i].clip->samples() : 1;
        if ((uint64_t)eng->voices[i].pos_samples * best_total >= (uint64_t)best_pos * tot) {
            best_pos = eng->voices[i].pos_samples;
            best_total = tot;
            steal_slot = i;
        }
    }
    if (slot < 0) {
        if (steal_slot >= 0) slot = steal_slot;
        else if (loop) slot = 1;
        else return;
    }
    eng->voices[slot] = {clip, 0, vol_q8, loop, true};
}

void audio_set_shoot_loop_unlocked(AudioEngine *eng, const SoundClip *clip, bool playing, float vol) {
    if (!clip || !clip->data) return;
    if (playing) {
        if (!eng->voices[0].active) {
            int32_t vol_q8 = (int32_t)(vol * 256.0f);
            vol_q8 = (vol_q8 * clip->gain_q8) >> 8;
            if (vol_q8 > 1024) vol_q8 = 1024;
            eng->voices[0] = {clip, 0, vol_q8, true, true};
        }
    } else {
        eng->voices[0].active = false;
    }
}

void audio_stop_clip(AudioEngine *eng, const SoundClip *clip) {
    for (int i = 0; i < MAX_SFX_VOICES; ++i) {
        if (eng->voices[i].active && eng->voices[i].clip == clip) eng->voices[i].active = false;
    }
}

void audio_stop_sfx(AudioEngine *eng) {
    audio_lock(eng);
    for (int i = 0; i < MAX_SFX_VOICES; ++i) eng->voices[i].active = false;
    audio_unlock(eng);
}

void audio_shutdown(AudioEngine *eng) {
    music_release_devil();
    eng->running = false;
    if (eng->thread >= 0) {
        sceKernelWaitThreadEnd(eng->thread, nullptr);
        sceKernelDeleteThread(eng->thread);
        eng->thread = -1;
    }
    stop_reader();
    music_close(eng);
    if (eng->src_reserved) {
        // The last submitted buffer may still be playing after the mixer exits.
        sceKernelDelayThread(2*PSP_AUDIO_FRAMES*1000000u/22050u+2000u);
        sceAudioSRCChRelease();
        eng->src_reserved = false;
    }
    audio_lock(eng);
    for (int i = 0; i < MAX_SFX_VOICES; ++i) eng->voices[i] = {};
    audio_unlock(eng);
    if (eng->sema >= 0) {
        sceKernelDeleteSema(eng->sema);
        eng->sema = -1;
    }
}
