#include "palace_audio.h"
#include "audio_internal.h"
#include "dice_booze_audio.h"
#include "dice_chips_audio.h"
#include "dice_cigar_audio.h"
#include "dice_domino_audio.h"
#include "dice_eightball_audio.h"
#include "dice_horse_audio.h"
#include "dice_memory_audio.h"
#include "dice_rabbit_audio.h"
#include "dice_rey_audio.h"
#include "dice_roulette_audio.h"
#include <cstdio>

namespace palace_audio
{
namespace
{
constexpr int LEVELS = LEVEL_DICE_ROULETTE - LEVEL_KING_DICE + 1;
constexpr int KEYS = 32;
static_assert(sizeof(palace_sfx::BANKS) / sizeof(*palace_sfx::BANKS) == LEVELS, "un banco por nivel");

struct Heard
{
    int level = 0;
    float time = -1;
    uint32_t held = 0;  // tomas en bucle que empezo un Play y nada ha cortado
    uint32_t loops = 0; // PlayLoop del cuadro anterior
    uint8_t cursor[LEVELS][KEYS] = {};
} g_heard;

template <class View>
Sounds compare(const GameState &state, int32_t (*read)(const GameState *, View *), Sounds (*listen)(const View &, const View &, bool),
               bool first)
{
    static View was;
    View now;
    if (!read(&state, &now)) return {};
    if (first) was = {};
    if (first && state.world_time > .1f) was = now; // al retroceder en modo foto no se repite lo que ya sono
    const Sounds out = listen(was, now, first);
    was = now;
    return out;
}

Sounds listen(const GameState &s, bool first)
{
    switch (s.level_id)
    {
    case LEVEL_KING_DICE: return compare<CourtView>(s, king_dice_view, dice_rey_audio::listen, first);
    case LEVEL_DICE_BOOZE: return compare<BoozeView>(s, dice_booze_view, dice_booze_audio::listen, first);
    case LEVEL_DICE_CHIPS: return compare<ChipsView>(s, dice_chips_view, dice_chips_audio::listen, first);
    case LEVEL_DICE_CIGAR: return compare<CigarView>(s, dice_cigar_view, dice_cigar_audio::listen, first);
    case LEVEL_DICE_DOMINO: return compare<DominoView>(s, dice_domino_view, dice_domino_audio::listen, first);
    case LEVEL_DICE_EIGHT_BALL: return compare<EightBallView>(s, dice_eightball_view, dice_eightball_audio::listen, first);
    case LEVEL_DICE_HORSE: return compare<HorseView>(s, dice_horse_view, dice_horse_audio::listen, first);
    case LEVEL_DICE_MEMORY: return compare<MemoryView>(s, dice_memory_view, dice_memory_audio::listen, first);
    case LEVEL_DICE_RABBIT: return compare<RabbitView>(s, dice_rabbit_view, dice_rabbit_audio::listen, first);
    case LEVEL_DICE_ROULETTE: return compare<RouletteView>(s, dice_roulette_view, dice_roulette_audio::listen, first);
    default: return {};
    }
}

bool looping(const AudioEngine &audio, const SoundClip *clip)
{
    for (const Voice &v : audio.voices)
        if (v.active && v.loop && v.clip == clip) return true;
    return false;
}

void start_loop(AudioEngine &audio, const SoundClip *clip, float volume, float pitch)
{
    audio_play_sfx_loop_unlocked(&audio, clip, volume);
    for (Voice &v : audio.voices)
        if (v.active && v.loop && v.clip == clip) v.pitch_q16 = uint32_t(pitch * 65536);
}
}

void unload(SoundBank &bank)
{
    for (SoundClip &clip : bank.palace) free_wav(&clip);
    bank.palace_level = 0;
}

void load(SoundBank &bank, int level)
{
    g_heard.level = 0;
    if (level == bank.palace_level || !level_is_palace(uint8_t(level))) return;
    unload(bank);
    const palace_sfx::Bank &sounds = palace_sfx::BANKS[level - LEVEL_KING_DICE];
    for (int i = 0; i < sounds.clips && i < PALACE_CLIPS; ++i)
    {
        char path[64];
        std::snprintf(path, sizeof path, "assets/audio/sfx_dice_%s_%d.wav", sounds.name, i);
        bank.palace[i] = load_wav(path);
    }
    bank.palace_level = level;
}

void tick(AudioEngine &audio, const SoundBank &bank, const GameState &state)
{
    if (!level_is_palace(state.level_id) || bank.palace_level != state.level_id) return;
    const bool first = g_heard.level != state.level_id || state.world_time < g_heard.time;
    if (first) g_heard.held = g_heard.loops = 0;
    g_heard.level = state.level_id;
    g_heard.time = state.world_time;

    const palace_sfx::Bank &sounds = palace_sfx::BANKS[state.level_id - LEVEL_KING_DICE];
    const Sounds now = listen(state, first);
    const uint32_t ended = g_heard.loops & ~now.loops, started = now.loops & ~g_heard.loops;
    g_heard.loops = now.loops;
    if (!(now.play | now.loops | now.stop | ended | g_heard.held)) return;
    if (audio.dev) SDL_LockAudioDevice(audio.dev);
    for (int key = 0; key < sounds.keys; ++key)
    {
        const uint32_t bit = 1u << key;
        const palace_sfx::Group &group = sounds.groups[key];
        const palace_sfx::Take *takes = sounds.takes + group.first;
        uint8_t &turn = g_heard.cursor[state.level_id - LEVEL_KING_DICE][key];
        if ((now.stop | ended) & bit)
        {
            for (int i = 0; i < group.count; ++i) audio_stop_clip(&audio, &bank.palace[takes[i].clip]);
            g_heard.held &= ~bit;
        }
        if ((now.play | started) & bit) turn = uint8_t((turn + 1) % group.count); // `PlayLoop` tambien sortea la toma
        const palace_sfx::Take &take = takes[turn];
        const SoundClip *clip = &bank.palace[take.clip];
        const float volume = .65f * take.volume;
        if (now.play & bit)
        {
            if (take.loop) g_heard.held |= bit;
            else audio_play_sfx_unlocked(&audio, clip, volume, take.pitch);
        }
        if ((g_heard.held | now.loops) & bit && !looping(audio, clip)) // tambien despues de la pausa, que vacia las voces
            start_loop(audio, clip, volume, take.pitch);
    }
    if (audio.dev) SDL_UnlockAudioDevice(audio.dev);
}
}
