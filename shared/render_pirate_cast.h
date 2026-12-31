#pragma once
// Captain Brineybeard: que animacion toca cada actor segun lo que dice el nucleo (`PirateView`).
// Posiciones y capas de `scene_level_pirate` y prefabs; tiempos de los controladores y `PirateLevel*.cs`.
#include "pirate_art.h"
#include "render_isle2.h"

namespace pirate_cast
{
// `core/src/levels/pirate`: estados que se dibujan distinto.
enum PirateClip { P_IDLE, P_LAUGH, P_GUN_START, P_GUN, P_SHOOT, P_GUN_END, P_WHISTLE, P_BLINK, P_PATCH, P_BOTH };
enum Boat { B_NONE, B_PAUSE, B_WINCE, B_LAUNCH, B_SPIT, B_POST_SPIT, B_CHARGE, B_BEAM, B_REST };
enum BarrelStage { BAR_MOVE, BAR_FALL, BAR_HOLD, BAR_UP, BAR_SAFE };
enum Shark { SH_NONE, SH_FIN, SH_ATTACK, SH_EXIT };
enum Squid { SQ_NONE, SQ_ENTER, SQ_ATTACK, SQ_EXIT, SQ_DIE };
// `LaunchPirate` (cuadro de `fly_t`) y lo que tardan las piezas del barco en salir de cuadro.
constexpr uint32_t LAUNCH_AT = 8;

inline float secs(float frames) { return frames / 60.f; }

// Azar repetible para lo que solo se ve: el mismo cuadro sale igual en todas las plataformas.
inline uint32_t dice(uint32_t a, uint32_t b)
{
    const uint32_t h = a * 0x9e3779b9u ^ b * 0x85ebca6bu;
    return h ^ h >> 15;
}

// `PirateLevelBoat.IdleManager`: el barco parpadea tras 21 vueltas de 0.25 s la primera vez y de 21 a 61 las demas.
// Devuelve los segundos que lleva parpadeando, o -1.
inline float boat_blink(float clock)
{
    constexpr float LEN = 7.f / 24.f;
    float at = 21 * .25f - .7f; // la escena de Steam arranca 0.7 s antes que nuestras tarjetas: 1er parpadeo en el cuadro 102
    for (uint32_t n = 1; clock >= at; ++n)
    {
        if (clock < at + LEN) return clock - at;
        at += LEN + float(21 + dice(n, 5) % 41) * .25f;
    }
    return -1;
}

struct Cast
{
    isle2::Art art;
    const GameState &s;
    const PirateView &v;
    float clock; // segundos de nivel (sigue tras el K.O.)
    bool lit;    // destello de `HitFlash` en el jefe

    void draw(int clip, float x, float y, float t, bool flash = false, float angle = 0) const
    {
        art.at(clip, x, y, pirate_art::clip_scale[clip], std::max(0.f, t), flash, angle);
    }
    // t < 0 en `Art::at` usa el reloj y repite: para las animaciones en bucle sin origen propio
    void loop(int clip, float x, float y, float angle = 0, float phase = 0) const
    {
        draw(clip, x, y, clock + phase, false, angle);
    }

    // La mandibula y la campanilla destellan en naranja (`HitFlash.damageColor` de `Bottom` y `Ully`) y con otro material.
    void warm(int clip, float x, float y, float t, bool flash) const
    {
        isle2::Art a = art.washed(isle2::Art::WASH_OVERLAY);
        a.tint = {255, 127, 0, 160};
        a.at(clip, x, y, pirate_art::clip_scale[clip], std::max(0.f, t), flash);
    }

    bool raised() const { return v.fly_t >= LAUNCH_AT; }
    float boat_y() const { return raised() ? -69.9f : -139.9f + v.bob; }
    // Mastil, vela y baranda salen volando con el pirata.
    float mast_lift() const { return raised() ? 70.f + v.pirate_lift : v.bob; }

    void pirate() const
    {
        using namespace pirate_art;
        if (!v.pirate_present) return;
        const float x = 603.9f, y = -44.1f + v.bob + v.pirate_lift;
        if (v.ko)
        {
            draw(Knockout, 506.9f, 167.9f + v.bob, s.win_timer);
            return;
        }
        const float t = secs(float(v.pirate_clip_t));
        switch (v.pirate_clip)
        {
        case P_IDLE: draw(Idle, x, y, t, lit); break;
        case P_BLINK: draw(IdleB, x, y, t, lit); break;
        case P_PATCH: draw(IdleP, x, y, t, lit); break;
        case P_BOTH: draw(IdleBP, x, y, t, lit); break;
        case P_LAUGH: draw(Laugh, x, y, t, lit); break;
        case P_GUN_START: draw(GunStart, x, y, t, lit); break;
        case P_GUN: draw(Gun, x, y, t, lit); break;
        case P_SHOOT: draw(Shoot, x, y, t, lit); break;
        case P_GUN_END: draw(GunEnd, x, y, t, lit); break;
        default: {
            const float start = 27.f / 24.f, loops = 15.f / 24.f;
            if (t < start) draw(WhistleStart, x, y, t, lit);
            else if (t < start + loops) draw(WhistleLoop, x, y, t - start, lit);
            else draw(WhistleEnd, x, y, t - start - loops, lit);
        }
        }
    }

    // `Gun_Top`: el canon de la pistola va en una capa por delante del jugador.
    void gun_top() const
    {
        using namespace pirate_art;
        if (!v.pirate_present || v.ko || v.pirate_clip < P_GUN_START || v.pirate_clip > P_GUN_END) return;
        const int tops[] = {GunStartTop, GunTop, ShootTop, GunEndTop};
        draw(tops[v.pirate_clip - P_GUN_START], 603.9f, -44.1f + v.bob + v.pirate_lift,
             secs(float(v.pirate_clip_t)), lit);
    }

    // El cuerpo del barco: parado, canoneando, transformandose o convertido en boca.
    void boat() const
    {
        using namespace pirate_art;
        const float x = 330.f, y = boat_y(), t = secs(float(v.boat_t));
        const bool hurt = lit && raised();
        // La campanilla no se oculta nunca desde que aparece, 1 s despues de `OnTransformContinue`: lo que `beam_start` y
        // `beam_start_shoot` apagan es su `BoxCollider2D`. Va detras del barco (orden 90) y asoma por la boca.
        const bool tongue = v.fly_t >= 60;
        if (v.ko)
        {
            if (tongue) uvula(hurt);
            draw(v.fly_t ? WhaleDeath : EasyDeath, x, y, s.win_timer, hurt);
            return;
        }
        if (v.boat_stage == B_WINCE)
        {
            if (t < 1.f / 24.f) draw(WinceStart, x, y, 0);
            else draw(Wince, x, y, t - 1.f / 24.f);
            return;
        }
        if (v.fly_t == 0)
        {
            const float blink = boat_blink(clock);
            if (v.cannon_t) draw(Cannon, x, y, secs(float(v.cannon_t)));
            else if (blink >= 0) draw(BoatBlink, x, y, blink);
            else loop(BoatIdle, x, y);
            return;
        }
        if (secs(float(v.fly_t)) < 64.f / 24.f)
        {
            if (tongue) uvula(hurt);
            draw(Transform, x, y, secs(float(v.fly_t - 1)), hurt);
            return;
        }
        const bool idle = v.boat_stage == B_SPIT || v.boat_stage == B_POST_SPIT ||
                          (v.boat_stage == B_REST && v.boat_t >= 3);
        if (idle)
        {
            warm(Jaw, x, y, clock, hurt);
            uvula(hurt);
            draw(Whale, x, y, clock, hurt);
            return;
        }
        if (v.boat_stage != B_CHARGE || v.boat_t < 5) uvula(hurt); // con la boca cerrada no se ve
        if (v.boat_stage == B_CHARGE)
            draw(t < .25f ? BeamCharge : BeamDelay, x, y, t < .25f ? t : t - .25f, hurt);
        else if (v.boat_stage == B_BEAM)
            draw(t < .25f ? BeamOpen : BeamHold, x, y, t < .25f ? t : t - .25f, hurt);
        else
            draw(BeamClose, x, y, 0, hurt);
    }

    void uvula(bool hurt) const
    {
        using namespace pirate_art;
        if (v.uvula_t) warm(UvulaShoot, 330.f, boat_y(), secs(float(v.uvula_t - 1)), hurt);
        else warm(Uvula, 330.f, boat_y(), clock, hurt);
    }

    // Salpicadura de la transformacion (hija del barco, girada 32.6 grados).
    void transform_splash() const
    {
        using namespace pirate_art;
        const float t = secs(float(v.fly_t));
        if (v.fly_t && t < 24.f / 24.f) draw(TransformSplash, 330.f, boat_y(), t, false, -32.6f);
    }

    void beam() const
    {
        using namespace pirate_art;
        if (!v.beam_t) return;
        const float x = 490.f, y = -64.86f, t = secs(float(v.beam_t - 1));
        if (v.beam_end_t) draw(BeamFade, x, y, secs(float(v.beam_end_t - 1)));
        else if (t < 3.f / 24.f) draw(BeamGrow, x, y, t);
        else draw(Beam, x, y, t - 3.f / 24.f);
    }

    void barrel() const
    {
        using namespace pirate_art;
        const float x = v.barrel_x, y = v.barrel_y, t = secs(float(v.barrel_t));
        const float turn = 3.f / 24.f;
        switch (v.barrel_stage)
        {
        case BAR_FALL: draw(BarrelFall, x, y, t); break;
        case BAR_HOLD: draw(t < turn ? BarrelSmash : BarrelDown, x, y, t < turn ? t : t - turn); break;
        case BAR_UP:
            // `Smash_Reverse` (el mismo golpe al reves), `Up` y `Up_Loop`
            if (t < turn) draw(BarrelSmash, x, y, turn - t - 1.f / 60.f);
            else if (t < 2 * turn) draw(BarrelUp, x, y, t - turn);
            else draw(BarrelRise, x, y, t - 2 * turn);
            break;
        case BAR_SAFE:
            // `Safe_Trans` avisa que ya no va a caer; al volver a estar listo cambia de golpe
            if (t < 5.f / 24.f) draw(BarrelReady, x, y, t);
            else draw(BarrelSafe, x, y, t - 5.f / 24.f);
            break;
        default: draw(Barrel, x, y, t);
        }
    }

    void fin() const
    {
        if (v.shark_stage == SH_FIN) draw(pirate_art::Fin, v.shark_fin_x, -143.f, clock, v.shark_lit);
    }

    void shark() const
    {
        using namespace pirate_art;
        const float t = secs(float(v.shark_t));
        if (v.shark_stage == SH_ATTACK)
        {
            // curva de `shark_attack`: de -951 a -420 en 0.625 s
            const float x = v.shark_root - 951.f + 531.f * std::min(1.f, t / .625f);
            if (t < 16.f / 24.f) draw(Bite, x, -60.f, t, v.shark_lit);
            else draw(BiteEnd, x, -60.f, t - 16.f / 24.f, v.shark_lit);
        }
        else if (v.shark_stage == SH_EXIT)
            draw(v.shark_hurry ? LeaveHurt : Leave, v.shark_root - 420.f, -60.f, t, v.shark_lit);
    }

    void shark_splash() const
    {
        const float t = secs(float(v.shark_t)) - .125f;
        if (v.shark_stage >= SH_ATTACK && t >= 0 && t < 22.f / 24.f)
            draw(pirate_art::SharkSplash, v.shark_root - 645.f, -232.f, t);
    }

    void squid() const
    {
        using namespace pirate_art;
        if (v.squid_stage == SQ_NONE) return;
        const float x = v.squid_x, y = v.squid_y, t = secs(float(v.squid_t));
        const bool flash = v.squid_lit;
        const isle2::Art b = art.washed(.4f); // `mat_boss_screen_40`
        const auto body = [&](int clip, float at) { b.at(clip, x, y, clip_scale[clip], std::max(0.f, at), flash); };
        switch (v.squid_stage)
        {
        case SQ_ENTER: body(SquidEnter, t); break;
        case SQ_ATTACK:
            // `OnEnterAnimationComplete` salta 5 cuadros antes de que acabe `squid_enter`
            if (t < 5.f / 60.f) body(SquidEnter, 40.f / 60.f + t);
            else if (t < 12.5f / 60.f) body(SquidStart, t - 5.f / 60.f);
            else body(SquidAttack, t - 12.5f / 60.f);
            break;
        case SQ_EXIT: body(SquidExit, t); break;
        default: body(SquidDie, t);
        }
        if (v.squid_stage == SQ_ENTER && t < 13.f / 24.f)
            draw(int(v.squid_x) & 1 ? SquidSplashA : SquidSplashB, x, -260.f, t);
    }

    void dogs() const
    {
        using namespace pirate_art;
        const isle2::Art dog = art.washed(.7f); // `mat_boss_screen_70`
        for (const PirateDog &d : v.dogs)
        {
            const float t = secs(float(d.t));
            const bool flash = d.lit != 0;
            if (d.stage == 1) dog.at(DogJump, d.x, d.y, clip_scale[DogJump], std::max(0.f, t), flash);
            else if (d.stage == 2) dog.at(DogSlide, d.x, d.y, clip_scale[DogSlide], std::max(0.f, t), flash);
            else if (d.stage == 3) dog.at(DogDead, d.x, d.y, clip_scale[DogDead], std::max(0.f, t), flash);
        }
    }

    // Balas de la pistola, del canon, gotas de tinta y burbujas del barco.
    void shots() const
    {
        using namespace pirate_art;
        for (size_t i = 0; i < PIRATE_N_BULLETS; ++i)
        {
            const PirateShot &b = v.bullets[i];
            if (!b.kind) continue;
            // el sprite mira a la izquierda (escala -1, -1 sobre el angulo de disparo fijo)
            const int pea[] = {PeaA, PeaB, PeaC}, pink[] = {PinkA, PinkB, PinkC};
            draw((b.kind == 2 ? pink : pea)[b.skin % 3], b.x, b.y, clock, false, -(b.angle + 180.f));
        }
        for (const PirateShot &b : v.balls)
            if (b.kind) loop(Cannonball, b.x, b.y - 2.f);
        for (size_t i = 0; i < PIRATE_N_BLOBS; ++i)
            if (v.blobs[i].kind) loop(Blob, v.blobs[i].x, v.blobs[i].y, 0, i * .13f);
        for (const PirateShot &b : v.shots)
        {
            if (!b.kind) continue; // aqui `kind` son los cuadros que lleva volando
            const float t = secs(float(b.kind - 1));
            if (t < 3.f / 24.f) draw(BubbleGrow, b.x, b.y, t);
            else draw(Bubble, b.x, b.y, t - 3.f / 24.f);
        }
    }

    // Proyectiles que se deshacen: el mismo objeto, asi que siguen en la capa Projectiles.
    static bool bursting(uint32_t kind)
    {
        return kind == PIRATE_FX_BULLET_DIE || kind == PIRATE_FX_PINK_DIE || kind == PIRATE_FX_BUBBLE_DIE ||
               kind == PIRATE_FX_INK_DIE;
    }

    // Efectos sueltos del nucleo: `bursts` dibuja solo los proyectiles que mueren y, si no, lo de la capa Effects.
    // `dust`: el polvo y las astillas del barril (orden 5 y 10) van por delante del resto.
    void effects(bool bursts, bool dust = false) const
    {
        using namespace pirate_art;
        for (const PirateFxView &f : v.fx)
        {
            if (!f.kind || f.t < 0 || bursting(f.kind) != bursts || (f.kind == PIRATE_FX_BARREL_DUST) != dust) continue;
            const float t = secs(float(f.t));
            const uint32_t n = f.variant;
            const auto one = [&](int clip) { draw(clip, f.x, f.y, t); };
            const int whistle[] = {WhistleA, WhistleB, WhistleC};
            const int pea[] = {PeaADie, PeaBDie, PeaCDie}, pink[] = {PinkADie, PinkBDie, PinkCDie};
            const int large[] = {SplatLargeA, SplatLargeB, SplatLargeC};
            switch (f.kind)
            {
            case PIRATE_FX_MUZZLE: one(n & 1 ? MuzzleA : MuzzleB); break;
            case PIRATE_FX_WHISTLE: one(whistle[n % 3]); break;
            case PIRATE_FX_CANNON_SMOKE: one(n & 1 ? SmokeA : SmokeB); break;
            case PIRATE_FX_BULLET_DIE: one(pea[n % 3]); break;
            case PIRATE_FX_PINK_DIE: one(pink[n % 3]); break;
            case PIRATE_FX_BUBBLE_DIE: one(BubbleDie); break;
            case PIRATE_FX_INK_DIE: one(BlobDie); break;
            case PIRATE_FX_DOG_SPLASH: one(n & 1 ? DogSplashA : DogSplashB); break;
            case PIRATE_FX_DOG_BOOM: one(DogBoom); break;
            case PIRATE_FX_BARREL_DUST:
                one(n & 1 ? ChipsA : ChipsB);
                one(n & 2 ? DustA : DustB);
                break;
            case PIRATE_FX_SPLAT_SMALL: one(n & 1 ? SplatSmallA : SplatSmallB); break;
            case PIRATE_FX_SPLAT_LARGE: one(large[n % 3]); break;
            default: break;
            }
        }
    }
};
}
