// El castillo y la Baronesa: `animator_level_baroness_castle` y las tres posiciones de la jerarquia.
//
// Cada parte (`MAIN`, `WALL`, `TOP`...) es un SpriteRenderer; `castle_part[clip][parte]` dice que sprite le pone
// el clip en curso. Con `Write Defaults`, lo que un clip no anima vuelve al sprite de la escena.
#pragma once
#include "baroness_art.h"
#include "baroness_ids.h"
#include "render_baroness_scene.h"

namespace bonbon
{
struct Castle
{
    const Art &b;
    const BaronessView &v;
    float chase_t; // reloj de la persecucion (para los brazos)
    bool flash;    // destello del golpe sobre la Baronesa: abajo, al perseguir
    bool head;     // y asomada en la torre (`mat_boss_screen_30`)

    int row() const { return std::min<int>(v.castle.clip, 15); }
    float t() const { return v.castle.t; }
    bool chasing() const { return v.stage == 3; }
    // Tr10 pasa el castillo a la capa `Default` a los 4 cuadros: la Baronesa queda detras de la pared.
    bool switched() const
    {
        return (row() == C_TR10 && t() >= 4.f / 24) || row() == C_TR11 || row() == C_CHASE || row() == C_TOSS ||
               row() == C_DEATH;
    }
    // Las torres abiertas (`CastleEyes`): desde que el clip de apertura las deja ver.
    bool eyes() const { return row() == C_OPEN_LOOP || (row() == C_OPEN && t() >= 9.f / 24); }

    bool part(int column, float x, float y, bool hit = false) const
    {
        const int id = baroness_bg::castle_part[row()][column];
        if (id < 0) return false;
        b.at(id, x, y, 1, t(), hit);
        return true;
    }
    void wall() const
    {
        const float y = row() == C_DEATH ? -28.f : 1.f;
        if (!part(bg::WALL, 188, y)) b.at(bg::WallStill, 188, y, 1, 0);
    }
    void black() const
    {
        if (part(bg::BLACK, 187, 9) || row() == C_TR10 || row() == C_TR11 || row() == C_DEATH) return;
        b.at(bg::BlackStill, 187, 9, 1, 0);
    }
    void body() const
    {
        part(bg::LADY, 186, 11, flash);
        if (eyes()) b.at(bg::Eyes, 186, 11, 1, row() == C_OPEN ? 0 : t());
        black();
    }
    void lady() const
    {
        const int clip = std::min<int>(v.lady.clip, L_DEAD);
        const int id = baroness_bg::lady_clip[clip];
        if (id >= 0) b.washed(.3f).at(id, lady_x(clip), lady_y(clip), 1, v.lady.t, head);
    }
    static float lady_x(int clip)
    {
        if (clip >= L_MAD_START && clip <= L_MAD_END) return 403;
        return (clip >= L_POP_UP && clip <= L_LEAVE) || clip == L_DEAD ? 474 : 186;
    }
    static float lady_y(int clip)
    {
        if (clip >= L_MAD_START && clip <= L_MAD_END) return -117;
        return lady_x(clip) == 474 ? 197 : 20;
    }
    // `BaronessShootPoint` esta en el orden de `CastleBlack`; el resto va delante de la plataforma.
    bool in_window() const { return lady_x(v.lady.clip) == 474; }

    // Detras del suelo y de la plataforma.
    void back() const
    {
        if (row() == C_DEATH) extra_wall();
        wall();
        part(bg::BOTTOM, 186, 11);
        if (switched()) return;
        body();
        if (v.stage == 2) lady();
        if (in_window()) lady();
        part(bg::MAIN, 186, 11);
    }
    void right_arm() const { arm(bg::ARM_R, bg::ArmChaseR, bg::ArmDeathR); }
    void left_arm() const { arm(bg::ARM_L, bg::ArmChaseL, bg::ArmDeathL); }
    void arm(int column, int chase, int death) const
    {
        if (row() == C_CHASE || row() == C_TOSS)
            b.at(chase, 186, 11, 1, chase_t);
        else if (row() == C_DEATH)
            b.at(death, 186, 11, 1, v.ko_t);
        else
            part(column, 186, 11);
    }
    // Delante de la plataforma (capas 150 a 250 de `Background`).
    void front() const
    {
        if (v.stage != 2 && !in_window()) lady();
        if (row() == C_DEATH) return;
        part(bg::TOP, 186, 11);
        if (!switched()) part(bg::BLINK, 186, 11);
    }
    // `castleWallFix`: persiguiendo esta en `Default` 2, con el castillo; al caer baja y vuelve a `Background` 15.
    void wall_fix(bool fallen) const
    {
        if (chasing() && v.dead == uint8_t(fallen)) b.at(bg::WallFix, 186, fallen ? -45.f : -19.f, 1, 0);
    }
    // Capa `Default`, de abajo arriba: con la persecucion el cuerpo del castillo pasa aqui. Entre `shell` y `trim` van
    // las bolas del racimo, los trozos del waffle y la menta, que asi sale por detras de los dientes.
    void inside() const
    {
        // `BaronessPhase2Dead` es `Default` 0 y el castillo `Default` 2: cae dentro, con la pared por delante.
        if (row() == C_DEATH)
            b.at(bg::Defeat, 426, 99, 1, v.ko_t);
        else if (switched())
            body();
    }
    void shell() const
    {
        wall_fix(false);
        if (switched()) part(bg::MAIN, 186, 11);
        if (row() != C_DEATH && eyes()) b.at(bg::EyesTop, 186, 11, 1, row() == C_OPEN ? 0 : t());
    }
    void trim() const
    {
        if (row() == C_DEATH) return;
        if (v.cane >= 0) b.at(bg::Cane, 186, 20, 1, v.cane);
        part(bg::LADY_TOP, 186, 11, flash);
        teeth();
    }
    void teeth() const
    {
        if (row() != C_CHASE && row() != C_TOSS) return;
        if (v.mouth.clip == M_OPEN)
            b.at(bg::TeethOpen, 183, 8, 1, v.mouth.t);
        else if (v.mouth.clip == M_CLOSE)
            b.at(bg::TeethClose, 183, 8, 1, v.mouth.t);
        else
            part(bg::TEETH, 183, 8);
    }
    // Curva de posicion de `CastleWall (1)` en `castle_phase_2_death` (1 s en bucle), relativa al castillo.
    static SDL_FPoint wall_offset(float time)
    {
        struct Key { float t, x, y, inX, inY, outX, outY; };
        static constexpr Key K[] = {{0.f, -25, -55, 0, 0, 0, 0},
                                    {.5f, 18, -96, 50.823532f, 0, 50.823532f, 0},
                                    {17.f / 24, 27, -83, 0, 90, 0, 90},
                                    {20.f / 24, 21, -66, 0, 0, 0, 0}};
        const float u = std::fmod(std::max(0.f, time), 1.f);
        for (int i = 0; i < 3; ++i)
        {
            const Key &a = K[i], &c = K[i + 1];
            if (u >= c.t) continue;
            const float d = c.t - a.t, k = (u - a.t) / d, k2 = k * k, k3 = k2 * k;
            const float p0 = 2 * k3 - 3 * k2 + 1, m0 = (k3 - 2 * k2 + k) * d;
            const float p1 = -2 * k3 + 3 * k2, m1 = (k3 - k2) * d;
            return {p0 * a.x + m0 * a.outX + p1 * c.x + m1 * c.inX, p0 * a.y + m0 * a.outY + p1 * c.y + m1 * c.inY};
        }
        return {K[3].x, K[3].y};
    }
    // `CastleWall (1)`: el trozo de pared volteado que aparece al caer en la persecucion.
    void extra_wall() const
    {
        const int id = baroness_bg::castle_part[C_DEATH][bg::WALL];
        if (id < 0) return;
        const SpriteFrame &f = b.frame(id, t(), false);
        constexpr float SX = .3875f;
        const SDL_FPoint at = wall_offset(v.ko_t);
        const SDL_FRect dst{to_screen_fx(186 + at.x + f.ox * SX), to_screen_fy(11 + at.y + f.oy + f.h), f.w * SX,
                            float(f.h)};
        b.copy(f, dst, SDL_FLIP_VERTICAL);
    }
};
}
