#pragma once
#include "render_wally_boss.h"

// Todo lo que vuela en el nivel de Wally: pajaritos, huevos, plumas, pildoras, basura y sus efectos.
namespace cuckoo
{
struct Props
{
    const Art &a;
    const WallyView &v;

    // Default: la orbita del hijo pasa por detras de el y del cuco, igual que el humo de las balas del corazon.
    void behind() const
    {
        for (const WallyPiece *p = begin(); p != end(); ++p)
        {
            if (p->kind == WALLY_ORBIT_EGG)
                a.at(OrbitEgg, p->x, p->y, 1, p->t);
            else if (p->kind == WALLY_ORBIT_POP && p->t < 9 * FRAME)
                a.at(OrbitPop, p->x, p->y, 1, p->t, false, p->look * 73.f);
            else if (p->kind == WALLY_HEART_SHOT)
                smoke(*p);
        }
    }

    // Enemies, -100.
    void feathers() const
    {
        for (const WallyPiece *p = begin(); p != end(); ++p)
        {
            if (p->kind == WALLY_SMOKE_BACK) a.at(SmokeBack, p->x, p->y, 1, p->t);
            if (p->kind == WALLY_FEATHER) a.at(Feather, p->x, p->y, 1, p->t, false, tail_first(*p));
        }
    }

    // Enemies, 2 y 6. La basura pasa a Projectiles al segundo de salir (change_layer_cr).
    void enemies() const
    {
        for (const WallyPiece *p = begin(); p != end(); ++p)
        {
            switch (p->kind)
            {
            case WALLY_BIRD: a.at(p->pink ? PinkBird : Bird, p->x, p->y, 1, p->t, p->flash); break;
            case WALLY_BIRD_POP: a.at(BirdPop, p->x, p->y, 1, p->t); break;
            case WALLY_PINK_POP: a.at(PinkPop, p->x, p->y, 1, p->t); break;
            }
        }
    }
    void garbage(bool in_front) const
    {
        for (const WallyPiece *p = begin(); p != end(); ++p)
            if (p->kind >= WALLY_APPLE && p->kind <= WALLY_PINK_BOOT && (p->t >= 1) == in_front) trash(*p);
    }

    // Projectiles
    void shots() const
    {
        for (const WallyPiece *p = begin(); p != end(); ++p)
        {
            const float x = p->x, y = p->y, t = p->t;
            switch (p->kind)
            {
            case WALLY_EGG: a.at(EggA + p->look % 3, x, y, 1, t); break;
            case WALLY_SHELL: a.at(ShellA + p->look % 3, x, y, 1, t, false, nose_first(*p)); break;
            case WALLY_LASER: a.at(Cannon, x, y, 1, t, false, tail_first(*p)); break;
            case WALLY_SON_LASER: a.at(SonLaser, x, y, 1, t, false, tail_first(*p)); break;
            case WALLY_PILL: a.at(Pill, x, y, 1, t); break;
            case WALLY_PINK_PILL: a.at(PinkPill, x, y, 1, t); break;
            case WALLY_HALF_A: a.at(p->pink ? LightHalf : YellowHalf, x, y, 1, t, false, nose_first(*p)); break;
            case WALLY_HALF_B: a.at(p->pink ? DarkHalf : BlueHalf, x, y, 1, t, false, nose_first(*p)); break;
            case WALLY_HEART_SHOT: a.at(HeartShot, x, y, 1, t, false, nose_first(*p)); break;
            }
        }
    }

    // Effects
    void effects() const
    {
        for (const WallyPiece *p = begin(); p != end(); ++p)
        {
            const float x = p->x, y = p->y, t = p->t;
            // randomRotation y randomMirror: cualquier numero fijo sirve, y la altura de cada uno es distinta
            const int dice = int(std::abs(y) * 7);
            const float mirror = dice & 1 ? -1.f : 1.f;
            switch (p->kind)
            {
            case WALLY_EGG_BREAK: a.at(EggBreak, x, y, mirror, t, false, float(dice % 360)); break;
            case WALLY_CANNON: a.at(CannonDust, x, y, mirror, t); break;
            case WALLY_HEART_PUFF: a.at(HeartPuff, x, y, 1, t); break;
            case WALLY_SMOKE_FRONT: a.at(SmokeFront, x, y, 1, t); break;
            }
        }
    }

private:
    const WallyPiece *begin() const { return v.pieces; }
    const WallyPiece *end() const { return v.pieces + std::min<size_t>(v.n_pieces, WALLY_MAX_PIECES); }

    // Grados de SDL. Unos prefabs avanzan hacia transform.right y otros, con velocidad negativa, de espaldas.
    static float nose_first(const WallyPiece &p) { return -std::atan2(p.vy, p.vx) * 57.29578f; }
    static float tail_first(const WallyPiece &p) { return -std::atan2(-p.vy, -p.vx) * 57.29578f; }

    // Las botas giran con su clip, a un lado u otro; el pez y la manzana, 5 o 10 grados por cuadro.
    void trash(const WallyPiece &p) const
    {
        if (p.kind == WALLY_BOOT || p.kind == WALLY_PINK_BOOT)
        {
            const float lap = 16 * FRAME, t = std::fmod(p.t, lap);
            a.at(p.kind == WALLY_BOOT ? Boot : PinkBoot, p.x, p.y, 1, p.look & 1 ? lap - FRAME * .5f - t + 1e-4f : t);
            return;
        }
        const float step = (p.look & 2 ? 10.f : 5.f) * (p.look & 1 ? -1.f : 1.f);
        a.at(p.kind == WALLY_FISH ? Fish : Apple, p.x, p.y, 1, p.t, false, std::floor(p.t * 24) * step);
    }

    // spawn_fx_cr: una nube a los 0.17 s y otra cada 0.2 s, quietas donde nacieron.
    void smoke(const WallyPiece &p) const
    {
        for (float born = std::floor((p.t - .17f) / .2f) * .2f + .17f; born >= .17f; born -= .2f)
        {
            const float age = p.t - born;
            if (age >= 8 * FRAME) break;
            const bool upside_down = int(born * 5) & 1;
            a.at(HeartSmoke, p.x - p.vx * age, p.y - p.vy * age, upside_down ? -1.f : 1.f, age, false,
                 nose_first(p) + (upside_down ? 180.f : 0.f));
        }
    }
};
}
