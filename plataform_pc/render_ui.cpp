#include "render_anim.h"
#include <algorithm>

// Level.startBattle_cr: la tarjeta arranca tras 0.4 + 0.25 + 0.25 + LevelIntroTime(1s)
// (INTRO_CARD_START, en ffi_core.h) y su clip dura INTRO_CARD_LEN; "WALLOP!" entra en el
// evento StartLevel (INTRO_READY_LEN). LevelEnd.win_cr: la tarjeta de KO dura WIN_KO_LEN.
static const float INTRO_CARD_LEN = 2.0833333f;
static const float UI_CARD_SCALE = 1280.0f / 513.0f; // FightText nativo 513x289 escalado a 1280x720

static void draw_card(SDL_Renderer *r, const Sprite *pages, const SpriteFrame &f,
                      float cx, float cy, float scale, Uint8 alpha)
{
    if (!pages || !pages[f.page].tex)
        return;
    SDL_Texture *tex = pages[f.page].tex;
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    float w = (float)f.w * UI_CARD_SCALE * scale;
    float h = (float)f.h * UI_CARD_SCALE * scale;
    SDL_FRect dst = {cx - w * 0.5f, cy - h * 0.5f, w, h};
    SDL_SetTextureAlphaMod(tex, alpha);
    SDL_RenderCopyF(r, tex, &src, &dst);
    SDL_SetTextureAlphaMod(tex, 255);
}

void draw_ui_cards(SDL_Renderer *r, const GameState &state, const Sprite *pages)
{
    if (state.intro_state == 0)
    {
        // Aviso de inicio: "Ready?" y luego "WALLOP!"
        float t = state.intro_timer - INTRO_CARD_START;
        if (t < 0.0f || t >= INTRO_CARD_LEN)
            return;
        bool wallop = (t >= INTRO_READY_LEN);
        const SpriteFrame &f = UI_FRAMES[wallop ? UI_FRAME_WALLOP : UI_FRAME_READY];
        float local = wallop ? (t - INTRO_READY_LEN) : t;
        float len = wallop ? (INTRO_CARD_LEN - INTRO_READY_LEN) : INTRO_READY_LEN;
        float pop = std::min(1.0f, local / 0.18f);
        float tail = len - local;
        float alpha = pop;
        if (tail < 0.12f)
            alpha *= std::max(0.0f, tail / 0.12f);
        draw_card(r, pages, f, 640.0f, 341.0f, 1.0f + (1.0f - pop) * 0.35f,
                  (Uint8)(alpha * 255.0f));
    }
    else if (state.level_won && state.win_timer < WIN_KO_LEN)
    {
        float t = state.win_timer;
        float pop = std::min(1.0f, t / 0.15f);
        float tail = WIN_KO_LEN - t;
        float alpha = pop;
        if (tail < 0.15f)
            alpha *= std::max(0.0f, tail / 0.15f);
        draw_card(r, pages, UI_FRAMES[UI_FRAME_KO], 640.0f, 341.0f,
                  1.0f + (1.0f - pop) * 0.40f, (Uint8)(alpha * 255.0f));
    }
}
