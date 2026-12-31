// Vagon de Cuphead, jefes y proyectiles de Phantom Express: cada uno sale de una pieza de `TrainView`.
#pragma once
#include "render_train_cars.h"

namespace train_draw
{
// `PieceKind` y los estados de cada pieza (core/src/levels/train/view.rs y sus modulos).
enum : uint8_t { SPECTER = 1, EYE, PUMPKIN, BRICK, SKULL, HAND, GHOUL, BOLT, GHOST, GHOST_SKULL, HEART, TAIL, FIRE, BOMB };
enum : uint8_t { HIDDEN, COMING, WAITING, LEAVING, DYING };
enum : uint8_t { G_COMING, G_IDLE, G_STARTING, G_CHARGING, G_RELEASING, G_BEAM, G_ENDING, G_DYING };
enum : uint8_t { DOOR_CLOSED, DOOR_OPENING, DOOR_OPEN, DOOR_CLOSING };

struct Cast
{
    const isle2::Art &art;
    const TrainView &v;
    float offset; // train_x - 455

    static bool lit(const TrainPiece &p) { return p.flags & TRAIN_LIT; }
    static float side(const TrainPiece &p) { return p.flags & TRAIN_MIRROR ? -1.f : 1.f; }

    template <class F> void each(uint8_t kind, F f) const
    {
        for (uint8_t i = 0; i < v.n_pieces && i < TRAIN_MAX_PIECES; ++i)
            if (v.pieces[i].kind == kind) f(v.pieces[i]);
    }

    float length(int clip) const { return art.clips[clip].count / art.clips[clip].fps; }

    void handcar() const
    {
        const float x = v.cart_x, y = v.cart_y;
        art.at(CartShadow, x, y);
        art.at(CartBottom, x, y);
        art.at(CartWheels, x, y);
        art.at(CartTop, x, y);
        for (float vx : {x - 233.f, x + 242.f})
        {
            if (v.valves_on) art.at(ValveLines, vx, y + 74);
            // `animHelper.Speed`: el volante gira a la mitad en la segunda parte del viaje
            const float spin = v.cart_t < .75f ? v.cart_t : .75f + (v.cart_t - .75f) / 2;
            art.at(v.valves_on ? ValveOn : ValveSpin, vx, y + 20, 1, v.valves_on ? -1 : spin);
        }
        if (v.valves_on) spark(x, y);
    }

    // `spark_cr`: una chispa cada segundo, mas o menos, en una de las ocho raices de las valvulas.
    void spark(float x, float y) const
    {
        static constexpr float ROOTS[][2] = {{257, 37}, {268, 42}, {233, 37}, {221, 39},
                                             {-206, 43}, {-221, 37}, {-242, 37}, {-254, 42}};
        const float beat = 1.08f;
        const unsigned n = unsigned(art.clock / beat), pick = (n * 2654435761u) >> 16;
        const int clip = SparkA + int(pick / 8 % 3);
        const float t = art.clock - n * beat;
        if (t < length(clip)) art.at(clip, x + ROOTS[pick % 8][0], y + ROOTS[pick % 8][1], 1, t);
    }

    // --- Fase 1 ---
    void specter() const
    {
        static constexpr int CLIPS[] = {SpecterIntro,  SpecterIdle,      SpecterAttackStart,
                                        SpecterAttack, SpecterAttackEnd, SpecterDeath};
        each(SPECTER, [&](const TrainPiece &p) {
            if (p.t < 0) return;
            art.at(CLIPS[std::min<int>(p.state, 5)], 397 + offset, -36, 1, p.t, lit(p));
        });
    }

    void eyes() const
    {
        each(EYE, [&](const TrainPiece &p) {
            art.at(Eye, p.x, p.y, p.vx, p.t, lit(p), 0, p.vy);
        });
    }

    void pumpkins() const
    {
        each(PUMPKIN, [&](const TrainPiece &p) {
            const float sx = p.vx > 0 ? -1.f : 1.f; // mira hacia la izquierda
            art.at(p.state ? PumpkinDie : Pumpkin, p.x, p.y - 7, sx, p.t, lit(p));
        });
        each(BRICK, [&](const TrainPiece &p) { art.center(p.t > 0 ? Brick : BrickFall, p.x, p.y); });
    }

    // --- Fase 2: la cabeza y las manos van detras de los vagones; sus `Top`, delante. ---
    void skeleton(bool top) const
    {
        each(SKULL, [&](const TrainPiece &p) {
            int clip = 0, over = -1;
            float t = p.t;
            switch (p.state)
            {
            case COMING: clip = HeadIntro, over = HeadIntroTop; break;
            case WAITING: clip = HeadIdle, over = HeadIdleTop; break;
            case LEAVING: clip = HeadOut; break;
            case DYING:
                clip = p.t < length(HeadDeath) ? HeadDeath : HeadDeathLoop;
                if (clip == HeadDeathLoop) t = p.t - length(HeadDeath);
                break;
            default: return;
            }
            const int draw = top ? over : clip;
            if (draw >= 0) art.at(draw, p.vx, 156, 1, t, lit(p));
        });
        each(HAND, [&](const TrainPiece &p) {
            // `p.x` es el centro de la palmada, a 25 px de la raiz
            const float sx = side(p), root = p.x - 25 * sx, slap = p.vx;
            int clip = HandIdle, over = -1;
            float t = -1;
            if (p.state == DYING) clip = HandDeath, t = p.t;
            else if (p.state == LEAVING && slap >= 0) clip = HandOut, over = HandOutTop, t = p.t;
            else if (slap >= length(HandSlap)) clip = HandHold, over = HandHoldTop;
            else if (slap >= 0) clip = HandSlap, over = HandSlapTop, t = slap;
            else if (p.state == COMING && p.t < length(HandIntro)) clip = HandIntro, t = p.t;
            const int draw = top ? over : clip;
            if (draw >= 0) art.at(draw, root, -44, sx, t);
        });
    }

    // `PlaySlapFX`: el polvo de la palmada, delante y detras del jugador.
    void slap_dust(int clip) const
    {
        each(HAND, [&](const TrainPiece &p) {
            const float t = p.vx - 13.f / 24;
            if (p.state == DYING || t < 0 || t >= length(clip)) return;
            art.at(clip, p.x - 25 * side(p), -329, side(p), t);
        });
    }

    // --- Fase 3 ---
    void ghouls(bool top) const
    {
        each(GHOUL, [&](const TrainPiece &p) {
            // al soltar el rayo la cabeza se va (`p.vx`) y el cuello se queda en su vagon
            const float y = 149, sx = side(p), root = -365 * sx;
            const auto draw = [&](int body, int over, float t) {
                const int clip = top ? over : body;
                if (clip < 0) return;
                const bool neck = clip == GhoulNeck || clip == GhoulDieNeck;
                art.at(clip, neck ? root : p.vx, y, sx, t, lit(p));
            };
            switch (p.state)
            {
            case G_COMING: draw(GhoulIntro, -1, p.t); break;
            case G_IDLE: draw(GhoulIdle, GhoulIdleTop, p.t); break;
            case G_STARTING: draw(GhoulStart, GhoulStartTop, p.t); break;
            case G_CHARGING: draw(-1, GhoulStartTop, 99), draw(GhoulCharge, -1, -1); break;
            case G_RELEASING: draw(-1, GhoulStartTop, 99), draw(GhoulRelease, -1, p.t); break;
            case G_BEAM: draw(GhoulNeck, -1, -1), draw(-1, GhoulHead, -1), draw(-1, GhoulHeadTop, -1); break;
            case G_ENDING: draw(GhoulEnd, GhoulEndTop, p.t); break;
            case G_DYING: draw(GhoulDieNeck, GhoulDieHead, p.t); break;
            default: break;
            }
        });
    }

    // `Train_Lollipop_Lightning`, colgado a (-42, -100) de la cabeza. `front`: lo que va en la capa Effects.
    void bolts(bool front) const
    {
        each(GHOUL, [&](const TrainPiece &p) {
            // si muere a medio barrido, el rayo se apaga donde estaba (TRAIN_WARNING marca muerte en pleno rayo)
            const bool cut = p.state == G_DYING && ((p.flags & TRAIN_WARNING) || std::abs(std::abs(p.vx) - 365) > 1);
            const bool ending = p.state == G_ENDING || cut;
            const float side = this->side(p), x = p.vx - 42 * side, y = 49;
            const auto part = [&](int start, int loop, int end, float dy) {
                if (ending)
                {
                    if (p.t < length(end)) art.at(end, x, y + dy, side, p.t);
                }
                else if (p.t < length(start)) art.at(start, x, y + dy, side, p.t);
                else art.at(loop, x, y + dy, side, p.t - length(start));
            };
            if (p.state != G_BEAM && !ending) return;
            if (!front)
            {
                part(SineStart, SineLoop, SineEnd, 0);
                part(ZapStart, ZapLoop, ZapEnd, 0);
                return;
            }
            part(BoltDustStart, BoltDustLoop, BoltDustEnd, -315);
            if (ending || p.t < length(SineStart)) return;
            art.at(BoltFlame, x - 24 * side, y - 261, side);
            art.at(BoltSpark, x - 43 * side, y - 274.7f, side);
            art.at(BoltSpark, x - 23 * side, y - 245, -side, std::fmod(art.clock + .3f, length(BoltSpark)));
            // `animator_level_train_lollipop_burst_fx.anim`: ocho estallidos independientes (28 cuadros a 24 fps)
            static constexpr struct { int clip; float x, y, start; } BURSTS[8] = {
                {BurstA, -182, -257, 0.f / 24},  {BurstB, 204, -296, 3.f / 24},  {BurstB, -238, -369, 6.f / 24},
                {BurstA, 199, -356, 9.f / 24},   {BurstB, -173, -404, 13.f / 24}, {BurstA, 143, -265, 16.f / 24},
                {BurstA, -230, -301, 19.f / 24}, {BurstB, 148, -395, 22.f / 24},
            };
            for (const auto &b : BURSTS)
            {
                const float t = p.t - b.start;
                if (t >= 0 && std::fmod(t, 28.f / 24) < 5.f / 24) art.at(b.clip, x + b.x * side, y + b.y, side, t);
            }
        });
    }

    void cannons() const
    {
        // las posiciones son las de la escena dentro de `Train`
        static constexpr struct { int idle, shoot; float x, y; } CANNON[] = {
            {CannonL, CannonLShoot, 2701, 43}, {CannonM, CannonMShoot, 2844, 65}, {CannonR, CannonRShoot, 2982, 43}};
        if (v.stage == 0 || (v.stage == 1 && !v.between)) return;
        for (int i = 0; i < 3; ++i)
        {
            const float x = CANNON[i].x + offset;
            const bool firing = i == v.cannon && v.cannon_t >= 0 && v.cannon_t < length(CANNON[i].shoot);
            art.at(firing ? CANNON[i].shoot : CANNON[i].idle, x, CANNON[i].y, 1, firing ? v.cannon_t : -1);
        }
    }

    void cannon_smoke() const
    {
        static constexpr float ROOTS[][2] = {{2701, 85}, {2844, 91}, {2982, 85}};
        const float t = v.cannon_t - .45f;
        if (v.cannon_t < 0 || t < 0 || t >= length(CannonSmoke)) return;
        art.at(CannonSmoke, ROOTS[v.cannon % 3][0] + offset, ROOTS[v.cannon % 3][1], 1, t);
    }

    void ghosts() const
    {
        each(GHOST, [&](const TrainPiece &p) {
            // `spriteRotation` = -90: caza de cabeza. `p.x`, `p.y` son el centro del collider, a 5 px del pivote.
            const bool hunting = p.state >= 2;
            const float tilt = (p.vx + 90) * 3.14159265f / 180;
            const float x = p.x + 5 * std::sin(tilt), y = p.y - 5 * std::cos(tilt);
            art.at(p.state == 3 ? GhostDie : hunting ? Ghost : GhostIntro, x, y, 1, p.t, lit(p), hunting ? 90 - p.vx : 0);
        });
        each(GHOST_SKULL, [&](const TrainPiece &p) { art.center(Skull, p.x, p.y); });
    }

    // --- Fase 4 ---
    const TrainPiece *first(uint8_t kind) const
    {
        for (uint8_t i = 0; i < v.n_pieces && i < TRAIN_MAX_PIECES; ++i)
            if (v.pieces[i].kind == kind) return &v.pieces[i];
        return nullptr;
    }

    // Cola y fondo, detras de las vias de atras.
    void engine_back() const
    {
        const TrainPiece *tail = first(TAIL);
        if (!tail) return;
        const float x = v.engine_x, y = 50;
        if (v.dead) return art.at(DieBack, x, y);
        const bool attack = v.attack_t >= 0;
        const float t = attack ? v.attack_t : tail->t;
        const TrainPiece *heart = first(HEART);
        const bool on = heart && lit(*heart);
        art.at(tail->flags & TRAIN_PINK ? (attack ? TailOnAttack : TailOn) : (attack ? TailOffAttack : TailOff), x, y, 1, t, on);
        art.at(attack ? RunBackAttack : RunBack, x, y, 1, t, on);
    }

    void engine() const
    {
        const TrainPiece *heart = first(HEART);
        if (!heart) return;
        const bool attack = v.attack_t >= 0;
        if (v.dead) art.at(Die, v.engine_x, 50);
        else art.at(attack ? RunAttack : Run, v.engine_x, 50, 1, attack ? v.attack_t : heart->t, lit(*heart));
    }

    // Delante de las vias: polvo de las pisadas, puerta, corazon con su fuego y la tapa.
    void engine_front() const
    {
        const TrainPiece *heart = first(HEART);
        if (!heart || v.dead) return;
        const float x = v.engine_x, y = 50, door_t = heart->vx;
        const bool attack = v.attack_t >= 0, on = lit(*heart);
        if (!attack) footsteps(x, y, heart->t);

        switch (heart->state)
        {
        case DOOR_OPENING: art.at(DoorOpening, x, y, 1, door_t, on); break;
        case DOOR_OPEN: art.at(DoorOpen, x, y, 1, heart->t, on); break;
        case DOOR_CLOSING: art.at(DoorClosing, x, y, 1, door_t, on); break;
        default: art.at(DoorClosed, x, y, 1, heart->t, on); break;
        }
        if (heart->state != DOOR_CLOSED)
        {
            const auto fire = [&](int opening, int idle, int closing) {
                const float fx = heart->x - 93, fy = heart->y + 46;
                if (heart->state == DOOR_OPEN) art.at(idle, fx, fy, 1, -1, on);
                else art.at(heart->state == DOOR_OPENING ? opening : closing, fx, fy, 1, door_t, on);
            };
            fire(FireLargeOpen, FireLarge, FireLargeClose);
            art.at(v.since_hit < .25f ? HeartHit : HeartIdle, heart->x, heart->y, 1, -1, on); // `StopHitAnim`
            fire(FireSmallOpen, FireSmall, FireSmallClose);
        }
        art.at(attack ? RunCoverAttack : RunCover, x, y, 1, attack ? v.attack_t : heart->t, on);
    }

    // `SpawnDustOnFeet`: cuatro pisadas por vuelta de `run`, cada una en su sitio de `RunDustRoot`.
    void footsteps(float x, float y, float t) const
    {
        static constexpr float STEPS[][3] = {{2, 200, -357}, {5, 283, -276}, {8, -149, -359}, {12, -64, -273}};
        constexpr float LAP = 16.f / 24;
        for (int i = 0; i < 4; ++i)
        {
            const float start = STEPS[i][0] / 24;
            if (t < start) continue;
            const float age = std::fmod(t - start, LAP);
            const int lap = int((t - start) / LAP), clip = RunDustA + (lap + i) % 3;
            if (age < length(clip)) art.at(clip, x + STEPS[i][1], y + STEPS[i][2], 1, age);
        }
    }

    void engine_smoke() const
    {
        const float t = v.attack_t - 3.f / 24;
        if (v.dead || v.attack_t < 0 || t < 0) return;
        art.at(NoseSmoke, v.engine_x + 375, 230, int(art.clock) % 2 ? 1.f : -1.f, t);
    }

    void shots() const
    {
        each(FIRE, [&](const TrainPiece &p) {
            // el rastro: una bocanada cada 0.1 s donde estuvo el fuego (su caida es una parabola)
            constexpr float GAP = .1f, GRAVITY = 800;
            for (float back = std::fmod(p.t, GAP); back < .55f && back <= p.t - GAP + 1e-3f; back += GAP)
            {
                const int puff = int((p.t - back) / GAP + .5f), clip = (puff * 7 + int(p.vx)) % 3 ? FireTrailA : FireTrailB;
                art.at(clip, p.x - p.vx * back, p.y - (p.vy + GRAVITY * back / 2) * back + 10, 1, back);
            }
        });
        // cada fuego sale girado al azar; la velocidad horizontal no cambia y hace de semilla
        each(FIRE, [&](const TrainPiece &p) { art.at(Fire, p.x, p.y, 1, p.t, false, std::fmod(p.vx * 7, 360.f)); });
        each(BOMB, [&](const TrainPiece &p) {
            if (p.state) return art.at(BombRoll, p.x, p.y, p.vx > 0 ? -1.f : 1.f);
            art.at(Bomb, p.x, p.y, .5f + .5f * std::min(1.f, p.t / .4f), p.t);
        });
    }

    // `projectiles`: `BombDust` va en la capa Projectiles en Steam; el resto en Effects.
    void effects(bool projectiles) const
    {
        for (const TrainFx &f : v.fx)
        {
            if ((f.kind == 7) != projectiles) continue;
            int clip;
            switch (f.kind)
            {
            case 1: clip = EyeDie; break;
            case 2: clip = BrickDie; break;
            case 3: clip = SkullDie; break;
            case 4: clip = int(std::abs(f.x)) % 2 ? FireDieA : FireDieB; break;
            case 5: clip = FireSpawn; break;
            case 6: clip = EyeBounce; break;
            case 7: clip = int(std::abs(f.x)) % 2 ? BombDustA : BombDustB; break;
            default: continue;
            }
            const float sx = f.flags & TRAIN_FX_FLIP_X ? -1.f : 1.f;
            if (f.t < length(clip)) art.at(clip, f.x, f.y, sx, f.t);
        }
    }
};
}
