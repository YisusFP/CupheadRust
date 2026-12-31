#pragma once
#include "render_djimmi_masks.h"

// Lo que rodea a Djimmi: columnas, sarcofago, piramides, sombrero y todo lo que lanza, con los sortingOrder de sus
// prefabs. Que va delante de que lo decide render_djimmi.cpp.
namespace genie
{
// Numero fijo entre 0 y 1 a partir de dos enteros, para lo que en Unity sale de Random y no afecta a la pelea.
inline float dice(uint32_t a, uint32_t b)
{
    uint32_t h = a * 374761393u + b * 668265263u + 1274126177u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return float((h ^ (h >> 16)) & 0xFFFF) / 65536.f;
}

struct Props
{
    const Art &a;
    const DjimmiView &v;
    float shade; // 0 a pleno sol, 1 en la sombra del BG_Gradient

    template <class Fn> void each(Fn fn) const
    {
        for (int i = 0; i < v.n_pieces; ++i) fn(v.pieces[i]);
    }

    // Default, 0 a 101: columnas. Lo de arriba se apoya en lo de abajo, y encima de cada pieza va su version a la
    // sombra con la opacidad del sol.
    void columns() const
    {
        for (const DjimmiColumn &c : v.columns)
        {
            if (!c.on) continue;
            const int base = c.look & 0x80 ? BaseB : BaseA;
            shaded(base, base + 1, c.x - 6, -316, 0);
            const float t = (1340 - c.x) / std::max(1.f, v.wall_speed);
            for (int i = 4; i >= 0; --i)
            {
                if (!(c.alive >> i & 1)) continue;
                const int letter = block_letter(c.heads, i);
                const bool back = spins_back(c, i);
                shaded(BlockA + letter * 2, BlockDarkA + letter * 2, c.x, 276.2f - 125.64f * i,
                       back ? std::max(0.f, 32 * FRAME - std::fmod(t, 32 * FRAME) - .001f) : t);
            }
        }
    }

    // Background, 255 y 260: las sierras pasan por detras de las columnas, y SAW_MASK corta su palo donde empieza el
    // muro de ladrillos.
    void saws() const
    {
        for (const DjimmiColumn &c : v.columns)
            if (c.on && c.saw) sawn(Saw, c, 1), sawn(SawDark, c, shade);
    }

    // Default, 0: el sarcofago, con el espacio por el hueco.
    void tomb() const
    {
        const float x = v.tomb_x, y = v.tomb_y, t = v.tomb_t;
        const int f = int(t * 24);
        int hole = 0; // cuadro de `tomb_opening` si ya esta abierto
        static constexpr int LOOP[] = {18, 19, 20, 19};
        switch (v.tomb)
        {
        case DJIMMI_TOMB_FALLING: a.at(TombIn, x, y, 1, 25.5f * FRAME); break;
        case DJIMMI_TOMB_LAND:
            a.at(TombInUnder, x, y, 1, t);
            a.at(TombIn, x, y, 1, t);
            break;
        case DJIMMI_TOMB_OPEN: f < 18 ? a.at(TombOpen, x, y, 1, t) : void(hole = f - 10); break;
        case DJIMMI_TOMB_LOOP: hole = LOOP[f % 4]; break;
        case DJIMMI_TOMB_CLOSE:
            if (f < 4) hole = LOOP[f];
            else if (f < 15) hole = 22 - f;
            else a.at(TombClose, x, y, 1, t);
            break;
        case DJIMMI_TOMB_CRY: a.at(TombCry, x, y, 1, t); break;
        default: return;
        }
        if (!hole) return;
        const int i = std::max(0, std::min(12, hole - 8));
#ifdef __PSP__
        Space(a).fill(TombHoleParts, TombHoleFirst[i], TombHoleFirst[i + 1], false, x, y, 0);
#else
        Space(a).fill(TombHoleSpans, TombHoleFirst[i], TombHoleFirst[i + 1], TombHoleBand, false, x, y, 0);
#endif
        a.at(TombHole, x, y, 1, (i + .5f) * FRAME);
    }

    // Enemies, 100: el goop, dentro del sarcofago.
    void goop(bool lit) const
    {
        if (v.goop == DJIMMI_GOOP_OFF) return;
        static constexpr int CLIPS[] = {GoopIn, GoopIn, Goop, GoopAttack, GoopDeath};
        const int clip = CLIPS[v.goop];
        Lip(v.tomb_x, v.tomb_y).draw(a, clip, v.goop_x, v.goop_y, v.goop_t, 0, 1, lit);
    }

    // Enemies: las momias salen por el mismo borde y pierden lo morado en segundo y medio.
    void mummies() const
    {
        each([&](const DjimmiPiece &p) {
            if (p.kind != DJIMMI_MUMMY) return;
            const int clip = Classic + 2 * std::min<int>(p.look, 2);
            const float turn = p.angle * DEG;
            if (!v.tomb) return a.at(clip, p.x, p.y, 1, p.t, p.flash, -turn);
            const Lip lip(v.tomb_x, v.tomb_y);
            lip.draw(a, clip, p.x, p.y, p.t, turn, 1, p.flash);
            lip.draw(a, clip + 1, p.x, p.y, p.t, turn, 1 - p.t / 1.5f);
        });
    }

    // Default, 0 y 24: lo que pasa por detras de los enemigos.
    void low_shots() const
    {
        each([&](const DjimmiPiece &p) {
            const float turn = -p.angle * DEG;
            if (p.kind == DJIMMI_EYE) a.at(p.look ? EyeTop : EyeBottom, p.x, p.y, 1, p.t);
            if (p.kind == DJIMMI_STREAM) stream(p, p.t);
            if (p.kind == DJIMMI_STREAM_TAIL) stream(p, p.t);
            if (p.kind == DJIMMI_TINY_SHOT && !p.pink) a.at(TinyShot, p.x, p.y, 1, p.t, false, turn);
        });
    }

    // Default, 1 a 35: piramides y rayos.
    void pyramids() const
    {
        if (v.orbit_t < 0) return;
        for (const DjimmiPyramid &p : v.pyramids) rays(p);
        for (const DjimmiPyramid &p : v.pyramids)
        {
            float t = p.beam_t;
            int clip = PyramidIdle;
            if (t >= 0)
            {
                const float steps[] = {7 * FRAME, v.beam_warning, 12 * FRAME, .25f + v.beam_time, 10 * FRAME};
                for (clip = PyramidOpen; clip < PyramidEnd && t >= steps[clip - PyramidOpen]; ++clip)
                    t -= steps[clip - PyramidOpen];
            }
            faded(a, clip, p.x, p.y, v.orbit_t / 2.5f, t);
        }
    }

    // Enemies, 130 y 140: lo que todavia esta saliendo del cofre, entre la caja y la tapa.
    void rising() const
    {
        each([&](const DjimmiPiece &p) {
            if (in_chest(p)) sword(p), gem(p), sphinx(p);
        });
    }

    // Projectiles.
    void shots() const
    {
        each([&](const DjimmiPiece &p) {
            if (!in_chest(p)) sword(p), gem(p), sphinx(p);
            const float turn = -p.angle * DEG;
            switch (p.kind)
            {
            case DJIMMI_CAT:
            {
                // el sprite es un hijo girado un cuarto de vuelta
                const float back = -4.47f;
                a.at(p.pink ? CatPink : Cat, p.x + back * std::cos(p.angle), p.y + back * std::sin(p.angle), 1, p.t,
                     false, turn + 90);
                break;
            }
            case DJIMMI_SKULL:
                a.at(p.t < 7 * FRAME ? SkullInFlames : SkullFlames, p.x, p.y, 1, p.t);
                a.at(p.t < 7 * FRAME ? SkullIn : Skull, p.x, p.y, 1, p.t);
                break;
            case DJIMMI_GHOST: a.at(p.pink ? GhostPink : Ghost, p.x, p.y, 1, p.t, false, turn); break;
            case DJIMMI_CHILD: a.at(ChildA + pick(p, 3), p.x, p.y, 1, p.t, false, turn); break;
            case DJIMMI_TINY_SHOT:
                if (p.pink) a.at(TinyShotPink, p.x, p.y, 1, p.t, false, turn);
                break;
            case DJIMMI_RING: stones(p); break;
            }
        });
    }

    void hat() const
    {
        static constexpr int CLIPS[] = {HatIdle, HatIn, HatAttack, HatBoil, HatOut};
        if (v.hat_on) a.at(CLIPS[std::min<int>(v.hat, 4)], v.hat_x, v.hat_y, 1, v.hat_t);
    }

    void effects() const
    {
        if (v.goop == DJIMMI_GOOP_ATTACK) a.at(GoopStars, v.goop_x, v.goop_y, 1, v.goop_t);
        if (v.hat_on && v.hat == DJIMMI_HAT_ATTACK) a.at(HatFx, v.hat_x, v.hat_y, 1, v.hat_t);
        each([&](const DjimmiPiece &p) {
            // de donde salio, para lo que se queda en la boca del arma
            const float x0 = p.x - p.vx * p.t, y0 = p.y - p.vy * p.t;
            switch (p.kind)
            {
            case DJIMMI_SWORD:
                if (p.look == 4 && p.t < .25f + 9 * FRAME)
                    a.at(p.pink ? SwordFxPink : SwordFx, p.x, p.y, 1, p.t - .25f, false, 180 - p.angle * DEG);
                break;
            case DJIMMI_SPHINX:
                if (splitting(p)) a.at(SphinxFx, p.x, p.y, 1, SPLIT_AT - p.angle);
                break;
            case DJIMMI_HALF:
                if (p.look && p.t + SPLIT_AT < 15 * FRAME) a.at(SphinxFx, x0, p.y, 1, p.t + SPLIT_AT);
                break;
            case DJIMMI_CHILD:
                if (p.t < 13 * FRAME) a.at(ChildFx, x0, y0, 1, p.t);
                break;
            case DJIMMI_TINY_SHOT:
                if (p.t < secs(TinyShotFx)) a.at(TinyShotFx, x0, y0, 1, p.t, false, 90 - p.angle * DEG);
                sparks(p);
                break;
            case DJIMMI_HEAD_POP: a.at(HeadPop, p.x - 75, p.y, 2, p.t); break;
            case DJIMMI_MUMMY_POP: confetti(p); break;
            }
        });
    }

private:
    static constexpr float SPLIT_AT = 14.f / 60; // cuando `sphinx_split` suelta las mitades

    float secs(int clip) const { return a.clips[clip].count / a.clips[clip].fps; }

    void shaded(int clip, int dark, float x, float y, float t) const
    {
#ifdef __PSP__
        (void)dark; // alli la copia en sombra es la misma con luces en los vertices
        lamp_sprite(a, clip, lamps[lamp_of(clip)], shade, x, y, t);
#else
        a.at(clip, x, y, 1, t);
        faded(a, dark, x, y, shade, t);
#endif
    }

    void sawn(int clip, const DjimmiColumn &c, float alpha) const
    {
        constexpr float MASK = -279;
        SpriteFrame f = a.frame(clip, a.clock, true);
        SDL_Texture *tex = a.pages[f.page].tex;
        const float top = c.saw_y - f.oy;
        f.h = int16_t(std::min(float(f.h), top - MASK));
        if (!tex || f.h <= 0 || alpha <= 0) return;
        blend(a, clip, alpha);
        a.draw(f, c.saw_x + f.ox, top, f.w, f.h, false, 0, false, 0, 0);
        blend(a, clip, 1);
    }

    // ActivateObelisk: que dibujo (PickBlock 1..5, y el 2 es la cabeza) toca a cada altura.
    static int block_letter(uint8_t heads, int i)
    {
        static constexpr int8_t TWO[][6] = {{0x12, 0, 1, 4, 0, 1}, {0x09, 1, 4, 0, 1, 4}, {0x11, 1, 3, 4, 0, 1}};
        for (const auto &row : TWO)
            if (row[0] == heads) return row[1 + i];
        int head = 0;
        while (head < 5 && !(heads >> head & 1)) ++head;
        return head < 5 ? (i - head + 6) % 5 : i;
    }

    // Vecinos en sentidos contrarios, salvo con la cabeza sola en el segundo lugar.
    static bool spins_back(const DjimmiColumn &c, int i) { return c.heads != 0x02 && ((i + c.look) & 1); }

    static bool in_chest(const DjimmiPiece &p)
    {
        return (p.kind == DJIMMI_SWORD || p.kind == DJIMMI_SPHINX) ? p.look == 0
               : (p.kind == DJIMMI_GEM || p.kind == DJIMMI_GEM_BIG) && p.t < .25f;
    }

    // El mismo proyectil elige siempre lo mismo: sale de donde nacio.
    static uint32_t seed(const DjimmiPiece &p)
    {
        return uint32_t(int(std::floor(p.vx * 3 + p.vy * 7 + 5e4f)));
    }
    static int pick(const DjimmiPiece &p, int n) { return int(dice(seed(p), 1) * n); }

    void sword(const DjimmiPiece &p) const
    {
        if (p.kind != DJIMMI_SWORD) return;
        static constexpr int CLIPS[] = {SwordBoil, SwordBoil, SwordBoil, SwordSpin, SwordAttack};
        a.at(CLIPS[std::min<int>(p.look, 4)] + (p.pink ? 1 : 0), p.x, p.y, 1, p.t, false, 180 - p.angle * DEG);
    }

    void gem(const DjimmiPiece &p) const
    {
        if (p.kind == DJIMMI_GEM || p.kind == DJIMMI_GEM_BIG)
            a.at(Gems + std::min<int>(p.look, 9), p.x, p.y, 1, p.t, false, -p.angle * DEG);
    }

    // `angle` trae lo que falta para partirse.
    static bool splitting(const DjimmiPiece &p) { return p.look == 2 && p.angle < SPLIT_AT; }

    void sphinx(const DjimmiPiece &p) const
    {
        if (p.kind == DJIMMI_SPHINX)
            splitting(p) ? a.at(SphinxSplit, p.x, p.y, 1, SPLIT_AT - p.angle) : a.at(Sphinx, p.x, p.y, 1, p.t);
        if (p.kind != DJIMMI_HALF) return;
        const float t = p.t + SPLIT_AT;
        const int right = p.look ? 1 : 0;
        if (t < 15 * FRAME) a.at(SplitLeft + right, p.x, p.y, 1, t);
        else a.at(HalfLeft + right, p.x, p.y, 1, t - 15 * FRAME);
    }

    void stream(const DjimmiPiece &p, float t) const
    {
        for (int clip : {Stream, StreamTail}) a.at(clip, p.x, p.y, .45f, t, false, -p.angle * DEG);
    }

    // El ojo avanza sin verse y deja una piedra cada 13.8 cuadros, que se borra en 20 pasos.
    void stones(const DjimmiPiece &p) const
    {
        constexpr float DROP = 13.8f / 60, LIFE = 20 * FRAME;
        for (int k = std::max(1, int((p.t - LIFE) / DROP)); k * DROP <= p.t; ++k)
        {
            const float age = p.t - k * DROP, alpha = 1 - std::floor(age * 24) * .05f;
            const float x = p.x - p.vx * age, y = p.y - p.vy * age;
            faded(a, age < 7 * FRAME ? StoneIn : Stone, x, y, alpha, age < 7 * FRAME ? age : age - 7 * FRAME, 1,
                  -p.angle * DEG);
        }
    }

    // Beams: el hueco se llena de espacio y encima va el contorno. Arranca en 6 cuadros, se repite y acaba en 4.
    void rays(const DjimmiPyramid &p) const
    {
        static constexpr struct { float x, y, angle; } ARMS[] = {{9, 543, 90}, {-1, -581, -90}, {564, -28, 0}, {-568, -22, 180}};
        const float t = p.beam_t - 19 * FRAME - v.beam_warning, on = .25f + v.beam_time;
        if (p.beam_t < 0 || t < 0 || t >= on + 4 * FRAME) return;
        const int f = int(t * 24);
        const int i = t >= on ? 11 + std::min(3, int((t - on) * 24)) : f < 6 ? f : 6 + (f - 6) % 5;
        Space space(a);
        for (const auto &arm : ARMS)
        {
#ifdef __PSP__
            space.fill(LaserParts, LaserFirst[i], LaserFirst[i + 1], true, p.x + arm.x, p.y + arm.y, arm.angle);
#else
            space.fill(LaserSpans, LaserFirst[i], LaserFirst[i + 1], LaserBand, true, p.x + arm.x, p.y + arm.y, arm.angle);
#endif
            a.at(Laser, p.x + arm.x, p.y + arm.y, 1, (i + .5f) * FRAME, false, -arm.angle);
        }
    }

    // PuppetProjectile.spawn_sparks: chispas a 100-200 px cada 0.08-0.2 s.
    void sparks(const DjimmiPiece &p) const
    {
        const uint32_t id = seed(p);
        float at = 0;
        for (uint32_t k = 0; k < 200; ++k)
        {
            at += .08f + .12f * dice(id, k * 4);
            if (at > p.t) return;
            const int clip = (p.pink ? SparkRedA : SparkBlueA) + int(dice(id, k * 4 + 1) * 2);
            const float age = p.t - at;
            if (age >= secs(clip)) continue;
            const float turn = dice(id, k * 4 + 2) * 6.2831853f, reach = 100 + 100 * dice(id, k * 4 + 3);
            a.at(clip, p.x - p.vx * age + std::cos(turn) * reach, p.y - p.vy * age + std::sin(turn) * reach, 1, age);
        }
    }

    // MummyDeathEffect: un fogonazo y seis trozos que caen; se llevan el morado que le quedaba (`angle` = lo que vivio).
    void confetti(const DjimmiPiece &p) const
    {
        if (p.t < 6 * FRAME) a.at(MummyPop, p.x, p.y, 1, p.t);
        for (int i = 0; i < 6; ++i)
        {
            const float vx = -500 + 1000 * dice(p.look, i * 2), vy = 500 + 500 * dice(p.look, i * 2 + 1);
            const float x = p.x + vx * p.t, y = p.y + vy * p.t - 3000 * p.t * p.t;
            a.at(ConfettiA1 + i * 2, x, y, 1, p.t);
            faded(a, ConfettiA1Purple + i * 2, x, y, 1 - p.angle / 1.5f, p.t);
        }
    }
};
}
