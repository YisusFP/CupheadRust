#pragma once
#include "dice_horse_art.h"
#include "render_isle2.h"
#include "still_grid.h"

// El caballo, sus regalos y herraduras, y los caballitos con sus jinetes.
namespace dice_horse_cast
{
using namespace dice_horse_art;
namespace piece = dice_horse::piece;
constexpr uint8_t BACK = 0x80; // `HorsePiece::lane`: vuelve por el fondo

// Vida del jinete, modulo 32 (`HorsePiece::look`): cambia con cada golpe.
inline int jockey_hp(const HorsePiece &p) { return p.look >> 3; }
inline int jockey_look(const HorsePiece &p) { return p.look & 7; }

// Lo que se recuerda de un cuadro a otro. Solo es dibujo: nada vuelve al juego.
class Memory
{
public:
    // `clock`: el reloj de la simulacion, sin suavizar. Cada pieza se reconoce por el momento en que nacio.
    void update(const HorseView &v, float clock)
    {
        if (clock < time_ || clock > time_ + 1) *this = Memory();
        time_ = clock;
        for (int i = 0; i < v.n_pieces; ++i)
        {
            const HorsePiece &p = v.pieces[i];
            if (p.kind == piece::Shoe && !burst(clock - p.t))
                bursts_[next_burst_++ % 8] = {clock - p.t, random() | 1u << 31};
            if (p.kind == piece::Rider && i + 1 < v.n_pieces && v.pieces[i + 1].kind == piece::Jockey)
                hit(clock - p.t, p.lane & 3, jockey_hp(v.pieces[i + 1]));
        }
    }

    // `Animator.Variant`: cada herradura sortea uno de sus dos dibujos al nacer.
    bool second_look(float born, int look) const
    {
        const uint32_t bits = burst(born);
        return bits >> (look & 7) & 1;
    }

    // `HitFlash.flash_cr`: 0,0416 s con color y 0,0832 sin el, mientras el ultimo golpe no tenga mas de 0,1 s.
    bool lit(float born, uint8_t lane) const
    {
        for (const Seat &s : seats_)
            if (s.used && s.lane == lane && std::abs(s.born - born) < SAME) return s.flash >= 0 && time_ - s.flash < 2.5f / 60;
        return false;
    }

private:
    static constexpr float SAME = .05f; // el K.O. puede correr el reloj un cuadro
    static constexpr float CYCLE = 8 / 60.f - .0005f; // las dos esperas, en cuadros enteros
    struct Burst { float born; uint32_t bits; };
    struct Seat { float born, flash, last; uint8_t lane, hp; bool used; };
    Burst bursts_[8] = {};
    Seat seats_[24] = {};
    int next_burst_ = 0, next_seat_ = 0;
    float time_ = -1;
    uint32_t seed_ = 0x9E3779B9u;

    uint32_t random()
    {
        seed_ ^= seed_ << 13;
        seed_ ^= seed_ >> 17;
        seed_ ^= seed_ << 5;
        return seed_ >> 7;
    }

    uint32_t burst(float born) const
    {
        for (const Burst &b : bursts_)
            if (b.bits && std::abs(b.born - born) < SAME) return b.bits;
        return 0;
    }

    void hit(float born, uint8_t lane, int hp)
    {
        Seat *seat = nullptr;
        for (Seat &s : seats_)
            if (s.used && s.lane == lane && std::abs(s.born - born) < SAME) seat = &s;
        if (!seat)
        {
            seats_[next_seat_++ % 24] = {born, -1, -1, lane, uint8_t(hp), true};
            return;
        }
        if (seat->hp != hp)
        {
            seat->hp = uint8_t(hp);
            seat->last = time_;
            if (seat->flash < 0) seat->flash = time_;
        }
        if (seat->flash >= 0 && time_ - seat->flash >= CYCLE) seat->flash = time_ - seat->last < .1f ? time_ : -1;
    }
};

struct Cast
{
    const isle2::Art &a;
    const HorseView &v;
    const Memory &memory;
    float clock; // el de la simulacion: los relojes de las piezas van con el

    void boss(bool lit) const
    {
        using namespace dice_horse::boss;
        const HorsePiece &p = v.pieces[0];
        const StillPoint at = still({p.x, p.y});
        const auto play = [&](int clip) { a.at(clip, at.x, at.y, 1, p.t, lit); };
        switch (p.state)
        {
        case HIDDEN: play(Hidden); break;
        case INTRO: play(IntroBody), play(Intro); break;
        case IDLE: play(Idle); break;
        case ATTACK: play(Attack); break;
        default: play(Death); break;
        }
    }

    void gifts() const
    {
        for (int i = 0; i < v.n_pieces; ++i)
        {
            const HorsePiece &p = v.pieces[i];
            if (p.kind == piece::Gift) a.at(p.state == dice_horse::gift::WRAP ? GiftBurst : Gift, p.x, p.y, 1, p.t);
        }
    }

    void shoes() const
    {
        for (int i = 0; i < v.n_pieces; ++i)
        {
            const HorsePiece &p = v.pieces[i];
            if (p.kind != piece::Shoe) continue;
            const int clip = p.state == dice_horse::shoe::SHOE_PINK ? ShoePinkA : ShoeA;
            a.at(clip + memory.second_look(clock - p.t, p.look), p.x, p.y, 1, p.t, false, -45.f * p.look);
        }
    }

    // `sortingOrder` = 3 por carril, mas 0 el caballito, 1 el resorte y 2 el jinete.
    void riders(bool back) const
    {
        for (uint8_t lane = 0; lane < 3; ++lane)
        {
            const uint8_t wanted = lane | (back ? BACK : 0);
            each(wanted, [&](const HorsePiece &p) { run(p, back); });
            if (!back) each(wanted, [&](const HorsePiece &p) { spring(p); });
            each(wanted, [&](const HorsePiece &p) { jockey(p, back); });
        }
    }

private:
    template <class F> void each(uint8_t lane, F draw) const
    {
        for (int i = 0; i < v.n_pieces; ++i)
            if (v.pieces[i].kind == piece::Rider && v.pieces[i].lane == lane) draw(v.pieces[i]);
    }

    // El jinete de un caballito va justo despues que el.
    const HorsePiece *mounted(const HorsePiece &p) const
    {
        const HorsePiece *next = &p + 1;
        return next < v.pieces + v.n_pieces && next->kind == piece::Jockey ? next : nullptr;
    }

    void run(const HorsePiece &p, bool back) const { put(p.look == 1 ? RunA : RunB, p.x, p.y, back ? -.5f : 1, p.t, back); }

    // Al saltar, el resorte se queda con el caballito lo que dura su clip.
    void spring(const HorsePiece &p) const
    {
        const HorsePiece *j = mounted(p);
        if (j && j->state == dice_horse::jockey::LEAP && j->t < length(Spring)) a.at(Spring, p.x + 21.2f, p.y + 12.2f, 1, j->t);
    }

    void jockey(const HorsePiece &p, bool back) const
    {
        const HorsePiece *j = mounted(p);
        if (!j) return;
        const bool lit = !back && memory.lit(clock - p.t, p.lane & 3);
        if (j->state == dice_horse::jockey::LEAP) // ya no es hijo del caballito: ni se encoge ni se voltea
        {
            const bool first = j->t < length(Leap);
            put(first ? Leap : LeapLoop, j->x, j->y, 1, first ? j->t : j->t - length(Leap), back, lit);
            return;
        }
        static constexpr int RIDING[] = {CaddyA, CaddyA, CaddyB, CaddyC, Cloaked};
        const int clip = j->state == dice_horse::jockey::CROUCH ? Crouch : RIDING[std::min(4, jockey_look(*j))];
        if (back) put(clip, p.x - 5.3f, p.y + 3.05f, -.5f, j->t, true); // (10.6, 6.1) a la escala del caballito
        else put(clip, j->x, j->y, 1, j->t, false, lit);
    }

    float length(int clip) const { return a.clips[clip].count / a.clips[clip].fps; }

    void put(int clip, float x, float y, float scale, float t, bool grey, bool lit = false) const
    {
        if (!grey) return a.at(clip, x, y, scale, t, lit);
        isle2::Art dim = a.washed(isle2::Art::WASH_TINT);
        dim.tint = {0xC5, 0xC5, 0xC5, 255}; // `move_cr`: C5C5C5 al volver
        dim.at(clip, x, y, scale, t, true);
    }
};
}
