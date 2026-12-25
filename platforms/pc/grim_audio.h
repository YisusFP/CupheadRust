#pragma once
#include "audio_internal.h"
#include "grim_lightning.h"
#include "grim_sfx_table.h"

namespace grim_audio
{
static_assert(SoundCount <= 32, "Grim cue mask overflow");
constexpr unsigned bit(Sound id) { return 1u << id; }

struct Sounds
{
    unsigned play = 0, loops = 0, stop = 0;
    void cue(Sound id, bool on) { if (on) play |= bit(id); }
    bool changed() const { return play || loops || stop; }
};

struct Heard
{
    int clip = -1, breath = 0, tongue = 0, shot = 0, torch = 0;
    float clipTime = -1, lastTime = -1, tailY = 0;
    bool tail = false, dashed = false, dead = false;
    unsigned loops = 0, lightning = matchstick::lightning_serial();

    Sounds tick(const GrimView *v, bool reset, float now)
    {
        Sounds out;
        if (reset || !v)
        {
            out.stop = loops;
            if (clip == GRIM_METEOR_LOOP) out.stop |= bit(Anticipation);
            *this = {};
            if (!v) return out;
        }
        if (v->dead)
        {
            out.cue(Death, !dead);
            dead = true;
            out.stop |= loops;
            if (clip == GRIM_METEOR_LOOP) out.stop |= bit(Anticipation);
            loops = 0;
            clip = -1;
            return out;
        }
        if (now == lastTime)
        {
            out.loops = loops;
            return out;
        }
        const auto enters = [&](int c) { return v->clip == c && clip != c; };
        const auto frame = [&](int c, int n)
        {
            return v->clip == c && v->clip_t >= n / 24.f && (clip != c || clipTime < n / 24.f);
        };

        // DragonLevelDragon: los eventos de alas pertenecen a Intro y Meteor_Attack_End.
        out.cue(Intro, frame(GRIM_INTRO, 0) || enters(GRIM_SIDE_FLY));
        out.cue(EyeIn, frame(GRIM_PEASHOT_IN, 10));
        out.cue(EyeOut, enters(GRIM_PEASHOT_OUT));
        out.cue(MeteorStart, enters(GRIM_METEOR_START));
        out.cue(Anticipation, enters(GRIM_METEOR_LOOP));
        if (clip == GRIM_METEOR_LOOP && clip != v->clip) out.stop |= bit(Anticipation);
        out.cue(Meteor, enters(GRIM_METEOR_ATTACK));
        out.cue(Dash, !dashed && v->dash_t >= 0);
        dashed |= v->dash_t >= 0;
        if (!dashed && v->stage == 0 && v->clip != GRIM_METEOR_START &&
            ((loops & bit(Wings)) || frame(GRIM_INTRO, 49) || frame(GRIM_METEOR_OUT, 7)))
            out.loops |= bit(Wings);

        bool hasTail = false;
        for (int i = 0; i < v->n_pieces && i < int(GRIM_MAX_PIECES); ++i)
        {
            const GrimPiece &p = v->pieces[i];
            switch (p.kind)
            {
            case GRIM_RING: out.cue(Ring, p.t <= 1.f / 60 + .0001f); break;
            case GRIM_METEOR: out.loops |= bit(MeteorFlight); break;
            case GRIM_TAIL:
                hasTail = true;
                out.cue(Tail, !tail);
                // Tras el aviso se queda en -1045 hasta iniciar el golpe.
                out.cue(TailAttack, tail && tailY <= -1045 && p.y > -1045);
                tailY = p.y;
                break;
            case GRIM_MARCHER:
                // Crouch_Start y Jump_Start reinician el reloj del clip.
                out.cue(Crouch, p.state == 4 && p.t < 1.f / 60);
                out.cue(Jump, p.state == 7 && p.t < 1.f / 60);
                break;
            }
        }
        tail = hasTail;
        out.cue(Tongue, v->tongue == GRIM_TONGUE_OUT && tongue != v->tongue);
        // Fire_Loop y Smoke_Loop usan Play, no PlayLoop, en DragonLevelLeftSideDragon.
        if (breath != v->breath)
        {
            out.cue(FireStart, v->breath == GRIM_BREATH_START);
            out.cue(FireLoop, v->breath == GRIM_BREATH_FIRE);
            out.cue(FireEnd, v->breath == GRIM_BREATH_FADE);
            out.cue(SmokeStart, v->breath == GRIM_SMOKE_START);
            out.cue(SmokeLoop, v->breath == GRIM_SMOKE_LOOP);
            out.cue(SmokeEnd, v->breath == GRIM_SMOKE_FADE);
        }

        out.cue(Grow, enters(GRIM_GROW));
        out.cue(Head, v->shot != GRIM_NO_SHOT && shot != v->shot);
        if (torch != v->torch)
        {
            out.cue(WarningOne, v->torch == 1);
            out.cue(ContinueTorch, v->torch == 3 || v->torch == 7);
            out.cue(WarningTwo, v->torch == 5);
            out.cue(TorchEnd, v->torch == 9);
        }
        if (v->flame == GRIM_FLAME_ON)
        {
            out.cue(Burst, !(loops & bit(Torch)));
            out.loops |= bit(Torch);
        }
        out.cue(Thunder, v->storm >= 0 && lightning != matchstick::lightning_serial());
        lightning = matchstick::lightning_serial();
        out.stop |= loops & ~out.loops;
        loops = out.loops;
        clip = v->clip; clipTime = v->clip_t;
        breath = v->breath; tongue = v->tongue;
        shot = v->shot; torch = v->torch;
        lastTime = now;
        return out;
    }
};

// Bajo el bloqueo de SDL. Tras una pausa se recupera la misma toma del bucle.
inline void dispatch(AudioEngine &audio, const SoundBank &bank, const Sounds &s)
{
    static_assert(sizeof(bank.sfx_grim) / sizeof(SoundClip) == ClipCount, "Grim bank mismatch");
    static int cursor[SoundCount] = {};
    const auto *fx = bank.sfx_grim;
    for (int i = 0; i < SoundCount; ++i)
    {
        const unsigned mask = 1u << i;
        if (!((s.play | s.loops | s.stop) & mask)) continue;
        const Group &g = groups[i];
        if (s.stop & mask)
        {
            for (int j = 0; j < g.count; ++j) audio_stop_clip(&audio, fx + g.takes[j].clip);
            cursor[i] = (cursor[i] + 1) % g.count;
        }
        const Take &take = g.takes[cursor[i]];
        if (take.volume <= 0) continue; // meteor_a_loop esta silenciado en la escena
        if (s.play & mask)
        {
            play_clip(audio, fx[take.clip], .65f * take.volume);
            cursor[i] = (cursor[i] + 1) % g.count;
        }
        if (s.loops & mask)
        {
            bool playing = false;
            for (const auto &voice : audio.voices)
                playing |= voice.active && voice.loop && voice.clip == fx + take.clip;
            if (!playing) audio_play_sfx_loop_unlocked(&audio, fx + take.clip, .65f * take.volume);
        }
    }
}
}
