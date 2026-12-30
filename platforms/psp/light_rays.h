#pragma once
// Rayos de luz de 'Ruse of an Ooze' (LightRay.cs + shader LightRay), como platforms/pc/slime_rays.cpp: dos texturas que se
// deslizan en sentidos opuestos, recortadas por la mascara del rayo. En PSP van en los colores de una rejilla de vertices
// (light_ray_table.h, de pack_light_rays.py) y la mascara es la textura: una pasada y nada que subir. Lo incluye gu_world.cpp.
#include "light_ray_table.h"

struct LightRays {
    static constexpr float speed = .03f;  // LightRay.speed de la escena.
    struct Ray { int step = -1; uint32_t color[(LIGHT_RAY_ROWS + 1) * (LIGHT_RAY_MOST + 1)]; } rays[5];

    static int alpha(const uint8_t *row, float u) {
        u -= floorf(u);
        const float at = u * LIGHT_RAY_COLS;
        const int i = int(at) % LIGHT_RAY_COLS;
        const float a = row[i], b = row[(i + 1) % LIGHT_RAY_COLS];
        return int(a + (b - a) * (at - floorf(at)));
    }

    // P = A * (1 - B.a) + B, ya con el alfa del SpriteRenderer. La salida premultiplicada del shader, sobre el fondo, es una
    // mezcla normal con el color medio de las dos.
    static void shade(uint32_t *color, const LightRayMask &shape, float wide, float t, float opacity) {
        for (int r = 0; r <= LIGHT_RAY_ROWS; ++r) {
            const auto &above = shape.span[r ? r - 1 : 0], &below = shape.span[r < LIGHT_RAY_ROWS ? r : r - 1];
            const int from = std::min(above[0], below[0]), to = std::max(above[1], below[1]);
            for (int c = from; c <= to; ++c) {
                const float u = wide * c / shape.cols;
                const int glow = alpha(LIGHT_RAY_GLOW[r], u + .25f * t * speed);
                const int veil = alpha(LIGHT_RAY_SHADOW[r], u - t * speed) * (255 - glow) / 255;
                const int sum = veil + glow, div = sum ? sum : 1;
                uint32_t rgb = 0;
                for (int k = 0; k < 3; ++k)
                    rgb |= uint32_t((LIGHT_RAY_SHADOW_RGB[k] * veil + LIGHT_RAY_GLOW_RGB[k] * glow) / div) << (8 * k);
                color[r * (shape.cols + 1) + c] = rgb | uint32_t(sum * opacity) << 24;
            }
        }
    }

    void draw(SDL_Renderer *r, int light, float time, const SDL_FRect &dst, float angle, const SDL_FPoint &pivot) {
        static constexpr float opacity[] = {.759f, .866f, .478f, .516f, .903f};
        static constexpr float offset[] = {.13f, .47f, .71f, .29f, .88f}; // Los de PC; en el original salen al azar.
        const int i = light - 1, kind = i == 4 ? 3 : i, frame = SLIME_BG_ANIMS[LIGHT_RAY_MASK_A + kind].start;
        if (slime_bg_nat_count(frame) != 1) return;
        const auto &part = slime_bg_nat_parts(frame)[0];
        auto *mask = art.isle2_bg[part.page].tex;
        if (!mask) return;
        // LightRay.cs: el rayo abarca (ancho / alto) / 2,3232484 de la textura.
        const float wide = float(dst.w) / float(dst.h) / 2.3232484f;
        const auto &shape = LIGHT_RAY_MASKS[kind];
        Ray &ray = rays[i];
        // t avanza a saltos de 1/24 s. Cada rayo salta en su propio cuadro, asi que nunca se recalculan los cinco juntos.
        const int step = int(time * 24.f + i * .2f);
        if (step != ray.step) {
            ray.step = step;
            shade(ray.color, shape, wide, 4.f * offset[i] / speed + step / 24.f, opacity[i]);
        }
        gu_shaded_grid(r, mask, {part.x, part.y, part.w, part.h}, dst, angle, pivot,
                       shape.cols, LIGHT_RAY_ROWS, LIGHT_RAY_KNOTS, shape.span, ray.color);
    }
};
static LightRays light_rays;

void slime_ray_draw(SDL_Renderer *r, int light, float time, const SDL_FRect &dst, float angle, const SDL_FPoint &pivot) {
    light_rays.draw(r, light, time, dst, angle, pivot);
}
