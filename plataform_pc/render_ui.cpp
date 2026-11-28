#include "render_anim.h"
#include <algorithm>

// Level.startBattle_cr: anim_level_intro_play (50 frames @ 24fps = 2.0833s);
// el evento StartLevel ("WALLOP!") cae en 0.9167s y libera al jugador.
// anim_level_win_outro dura 27 frames @ 24fps = 1.125s.
static const float UI_CARD_SX = 1280.0f / 513.0f;
static const float UI_CARD_SY = 720.0f / 289.0f;
static const float IRIS_SCALE = 1280.0f / 512.0f;
static const float IRIS_TIME = 0.6666667f;

static void draw_ui_frame(SDL_Renderer *r, const Sprite *pages, const SpriteFrame &f, float sx, float sy)
{
    if (!pages || !pages[f.page].tex)
        return;
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    SDL_FRect dst = {640.0f + (float)f.ox * sx, 360.0f + (float)f.oy * sy, (float)f.w * sx, (float)f.h * sy};
    SDL_RenderCopyF(r, pages[f.page].tex, &src, &dst);
}

void draw_iris(SDL_Renderer *r, const Sprite *pages, float norm_progress, bool opening)
{
    float p = std::max(0.0f, std::min(1.0f, norm_progress));
    const SpriteAnimDef &ia = UI_ANIMS[UI_ANIM_IRIS];
    int local = opening ? (int)(p * (float)(ia.count - 1) + 0.001f)
                        : ((ia.count - 2) - (int)(p * (float)(ia.count - 1) - 0.001f));
    if (local < 0) local = 0;
    if (local >= ia.count) local = ia.count - 1;
    if (opening && local >= ia.count - 1)
        return;
    draw_ui_frame(r, pages, UI_FRAMES[ia.start + local], IRIS_SCALE, IRIS_SCALE);
}

void draw_ui_cards(SDL_Renderer *r, const GameState &state, const Sprite *pages)
{
    float card_t = -1.0f;
    if (state.intro_state == INTRO_STATE_BATTLE)
        card_t = state.intro_timer - INTRO_CARD_START;
    else if (state.fight_time < (INTRO_CARD_LEN - INTRO_READY_LEN))
        card_t = INTRO_READY_LEN + state.fight_time;

    if (card_t >= 0.0f && card_t < INTRO_CARD_LEN)
    {
        const SpriteAnimDef &anim = UI_ANIMS[UI_ANIM_READY];
        int local = pick_anim_frame(anim, card_t, false);
        draw_ui_frame(r, pages, UI_FRAMES[anim.start + local], UI_CARD_SX, UI_CARD_SY);
    }
    else if (state.level_won && state.win_timer < WIN_KO_LEN)
    {
        const SpriteAnimDef &anim = UI_ANIMS[UI_ANIM_KO];
        int local = pick_anim_frame(anim, state.win_timer, false);
        draw_ui_frame(r, pages, UI_FRAMES[anim.start + local], UI_CARD_SX, UI_CARD_SY);
    }

    if (state.level_won && state.win_timer >= 3.425f && state.win_timer < 6.425f)
    {
        float a = std::min(1.0f, (state.win_timer - 3.425f) / 3.0f);
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(r, 0, 0, 0, (Uint8)(a * 255.0f));
        SDL_Rect scr = {0, 0, 1280, 720};
        SDL_RenderFillRect(r, &scr);
    }

    if (state.intro_state == INTRO_STATE_BATTLE && state.intro_timer < IRIS_TIME)
        draw_iris(r, pages, state.intro_timer / IRIS_TIME, true);
}
