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
    if (!pages)
        return;
    SDL_Rect src = {f.x, f.y, f.w, f.h};
    SDL_FRect dst = {640.0f + (float)f.ox * sx, 360.0f + (float)f.oy * sy, (float)f.w * sx, (float)f.h * sy};
    if (pages[f.page].tex)
        SDL_RenderCopyF(r, pages[f.page].tex, &src, &dst);
#ifdef __ANDROID__
    else
    {
        extern void android_card_draw(SDL_Renderer *, int, const SpriteFrame &, const SDL_FRect &);
        int id = 0;
        for (const auto &frame : UI_FRAMES)
        {
            if (&f == &frame) return android_card_draw(r, id, f, dst);
            ++id;
        }
        for (const auto &frame : RG_UI_FRAMES)
        {
            if (&f == &frame) return android_card_draw(r, id, f, dst);
            ++id;
        }
    }
#endif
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

void draw_ui_cards(SDL_Renderer *r, const GameState &state, const Assets &assets)
{
    if (state.level_id == LEVEL_DICE_GATE || state.level_id == LEVEL_SHMUP_TUTORIAL)
        return;

    const bool is_rg = level_is_run_and_gun(state.level_id);

    if (is_rg)
    {
        const int k = platforming_intro_frame(&state);
        if (k >= 0 && k < 28)
        {
            static const int RUNGUN_SEQ[28] = {
                0, 1, 2, 3, 4, 5, 6, 7,
                8, 9, 8, 9, 8, 9, 8, 9, 8, 9, 8, 9, 8, 9, 8, 9,
                10, 11, 12, 13
            };
            draw_ui_frame(r, assets.rg_ui, RG_UI_FRAMES[RG_UI_LEVEL_TEXT_RUNGUN_0000 + RUNGUN_SEQ[k]], 1.0f, 1.0f);
        }
        const float bravo_t = platforming_exit_time(&state);
        if (bravo_t >= 0.0f && bravo_t < 27.0f / 24.0f)
        {
            int bf = std::min(26, (int)(bravo_t * 24.0f));
            draw_ui_frame(r, assets.rg_ui, RG_UI_FRAMES[RG_UI_LEVEL_BRAVO_0000 + bf], 1.0f, 1.0f);
        }
    }
    else
    {
        float card_t = -1.0f;
        if (state.intro_state == INTRO_STATE_BATTLE)
            card_t = state.intro_timer - INTRO_CARD_START;
        else if (state.fight_time < (INTRO_CARD_LEN - INTRO_READY_LEN))
            card_t = INTRO_READY_LEN + state.fight_time;
#ifndef __PSP__
        // El tablero del Rey Dado no lleva tarjeta; sale al empezar la pelea final, con el jugador ya suelto.
        if (state.level_id == LEVEL_KING_DICE)
        {
            CourtView v;
            card_t = king_dice_view(&state, &v) && v.battle ? v.battle_t : -1.0f;
        }
#endif
        if (card_t >= 0.0f && card_t < INTRO_CARD_LEN)
        {
            const SpriteAnimDef &anim = UI_ANIMS[UI_ANIM_READY];
            int local = pick_anim_frame(anim, card_t, false);
            draw_ui_frame(r, assets.ui, UI_FRAMES[anim.start + local], UI_CARD_SX, UI_CARD_SY);
        }
        else if (state.level_won && state.win_timer < WIN_KO_LEN && !level_is_mausoleum(state.level_id))
        {
            const SpriteAnimDef &anim = UI_ANIMS[UI_ANIM_KO];
            int local = pick_anim_frame(anim, state.win_timer, false);
            draw_ui_frame(r, assets.ui, UI_FRAMES[anim.start + local], UI_CARD_SX, UI_CARD_SY);
        }
    }

    // El cambio a resultados puede ocurrir en la siguiente presentacion. Mantener
    // negro el ultimo cuadro, incluso si varios ticks cruzaron el final del fundido.
    if (state.level_won && state.win_timer >= 3.425f)
    {
        float a = std::min(1.0f, (state.win_timer - 3.425f) / 3.0f);
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(r, 0, 0, 0, (Uint8)(a * 255.0f));
        SDL_Rect scr = {0, 0, 1280, 720};
        SDL_RenderFillRect(r, &scr);
    }

#ifndef __PSP__
    if (state.level_id == LEVEL_KING_DICE)
        return; // al tablero se entra con fundido; desde el mapa, el iris lo pone la transicion
#endif
    if (state.intro_state == INTRO_STATE_BATTLE && state.intro_timer < IRIS_TIME)
        draw_iris(r, assets.ui, state.intro_timer / IRIS_TIME, true);
}
