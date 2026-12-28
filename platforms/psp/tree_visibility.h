#pragma once
#include <cmath>

// Only the PSP tree renderer uses this list. Preserve sorting order and
// leave the final pixel-accurate test to blit() and tree_window_draw().
struct TreeVisibleDecor {
    int index[TREE_DECOR_COUNT], front, count;
    float x, y, zoom;

    void update(float cx, float cy, float z) {
        constexpr float margin = 160.f;
        if (z == zoom && std::fabs(cx-x) <= margin && std::fabs(cy-y) <= margin) return;
        x = cx;
        y = cy;
        zoom = z;
        count = 0;
        for (int i=0; i<TREE_DECOR_COUNT; ++i) {
            if (i == TREE_DECOR_FRONT) front = count;
            const auto& d = TREE_DECOR[i];
            // Masks have already been compiled into row spans at level load.
            if (d.mat == 1) continue;
            if (d.mover < 0) {
                const auto& s = tree_nat_orig(d.spr);
                const float w = s.w * std::fabs(d.sx), h = s.h * std::fabs(d.sy);
                const float pad = 1.f + (d.rot != 0.f ? (w > h ? w : h) : 0.f);
                // A camera displacement moves the sprite by (speed-1)*delta.
                // Allow that full displacement until the next list rebuild.
                const float dy = d.spy-1.f;
                const float top = d.y + dy*y + s.oy*d.sy + (d.sy < 0 ? h : 0.f);
                const float ry = 360.f/z + margin*std::fabs(dy) + pad;
                if (top < -ry || top-h > ry) continue;
                if (!d.copies) {
                    const float dx = d.spx-1.f;
                    const float left = d.x + dx*x + s.ox*d.sx - (d.sx < 0 ? w : 0.f);
                    const float rx = 640.f/z + margin*std::fabs(dx) + pad;
                    if (left > rx || left+w < -rx) continue;
                }
            }
            index[count++] = i;
        }
    }
};
