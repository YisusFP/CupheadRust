// Pantalla previa del Randomizer en PC: dibujo sobre el mapa y teclado. La logica esta en core/src/randomizer/setup.rs.
#include <SDL.h>
#include <algorithm>

#include "app.h"
#include "ffi_randomizer.h"
#include "randomizer_pc.h"

namespace
{
const char *tr(const App &app, const char *es, const char *en) { return app.menu_state.language == 0 ? en : es; }

// Un codigo copiado con Ctrl+C o de un chat.
uint8_t paste(RandoSetup &setup)
{
    char *text = SDL_GetClipboardText();
    if (!text)
        return RANDO_ACT_NONE;
    uint8_t act = RANDO_ACT_NONE;
    for (const char *c = text; *c && c - text < 32; ++c)
        act = std::max(act, rando_setup_type(&setup, static_cast<uint8_t>(*c)));
    SDL_free(text);
    return act;
}
} // namespace

const char *rando_error_text(const App &app, uint8_t error)
{
    switch (error)
    {
    case RANDO_BAD_CHECK: return tr(app, "Hay alg\xC3\xBAn s\xC3\xADmbolo mal copiado", "There is a typo in the code");
    case RANDO_BAD_VERSION: return tr(app, "Ese c\xC3\xB3" "digo es de otra versi\xC3\xB3n del modo", "That code is from another version");
    default: return tr(app, "Ese c\xC3\xB3" "digo no sirve", "That code is not valid");
    }
}

void rando_setup_draw(App &app, const RandoSetup &s)
{
    SDL_Renderer *r = app.renderer;
    const BitmapFontBank &fonts = app.map_assets.fonts;
    const SDL_Color gold = {244, 200, 92, 255}, cream = {240, 228, 200, 255}, dim = {170, 156, 132, 255}, red = {236, 96, 72, 255};
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, 12, 8, 6, 214);
    const SDL_Rect panel = {270, 90, 740, 540};
    SDL_RenderFillRect(r, &panel);
    SDL_SetRenderDrawColor(r, gold.r, gold.g, gold.b, 255);
    SDL_RenderDrawRect(r, &panel);
    bmf_draw_text(r, fonts, BMF_VOGUE_EXTRABOLD, "RANDOMIZER", 640.0f, 140.0f, 52.0f, gold);

    const char *yes = tr(app, "S\xC3\x8D", "YES"), *no = "NO";
    const struct
    {
        const char *label, *value;
    } rows[] = {
        {tr(app, "Armas al azar", "Random weapons"), s.options & RANDO_OPT_WEAPONS ? yes : no},
        {tr(app, "S\xC3\xBAper al azar", "Random super"), s.options & RANDO_OPT_SUPER ? yes : no},
        {tr(app, "Amuleto al azar", "Random charm"), s.options & RANDO_OPT_CHARM ? yes : no},
        {tr(app, "Semilla", "Seed"), nullptr},
        {tr(app, "Empezar", "Start"), ""},
    };
    float y = 224.0f;
    for (uint8_t i = 0; i < 5; ++i, y += 62.0f)
    {
        const SDL_Color col = i == s.row ? gold : cream;
        if (i == RANDO_ROW_START)
        {
            bmf_draw_text(r, fonts, BMF_VOGUE_EXTRABOLD, rows[i].label, 640.0f, y + 10.0f, 40.0f, col);
            continue;
        }
        bmf_draw_text(r, fonts, BMF_VOGUE_EXTRABOLD, rows[i].label, 330.0f, y, 32.0f, col, false);
        if (rows[i].value)
        {
            bmf_draw_text_right(r, fonts, BMF_VOGUE_EXTRABOLD, rows[i].value, 950.0f, y, 32.0f, col);
            continue;
        }
        for (int c = 0; s.code[c]; ++c) // uno por casilla, para que no baile al editarlo
        {
            const char one[2] = {s.code[c], 0};
            const float x = 676.0f + 26.0f * static_cast<float>(c);
            const bool here = s.editing && c == s.pos;
            bmf_draw_text(r, fonts, BMF_VOGUE_EXTRABOLD, one, x, y, 32.0f, here ? gold : s.editing ? cream : col);
            if (here)
            {
                SDL_SetRenderDrawColor(r, gold.r, gold.g, gold.b, 255);
                const SDL_FRect mark = {x - 11.0f, y + 20.0f, 22.0f, 3.0f};
                SDL_RenderFillRectF(r, &mark);
            }
        }
    }
    const char *hint = s.error ? rando_error_text(app, s.error)
        : s.editing ? tr(app, "Escribe el c\xC3\xB3" "digo o p\xC3\xA9galo con Ctrl+V. Enter: aceptar. Esc: cancelar", "Type the code or paste it with Ctrl+V. Enter: accept. Esc: cancel")
        : s.row == RANDO_ROW_SEED ? tr(app, "Izquierda o derecha: otra semilla. Aceptar: escribir una. Ctrl+C: copiar", "Left or right: new seed. Confirm: type one. Ctrl+C: copy")
        : s.row == RANDO_ROW_START ? tr(app, "Quien use el mismo c\xC3\xB3" "digo juega el mismo reto", "Anyone with the same code plays the same challenge")
                                   : tr(app, "Si no es al azar, lo eliges t\xC3\xBA en el mapa", "If it is not random, you choose it on the map");
    bmf_draw_text(r, fonts, BMF_MEMPHIS_MEDIUM, hint, 640.0f, 588.0f, bmf_fit(BMF_MEMPHIS_MEDIUM, hint, 24.0f, 690.0f), s.error ? red : dim);
}

bool rando_setup_key(RandoSetup &setup, const SDL_KeyboardEvent &event, uint8_t &act)
{
    const SDL_Keycode key = event.keysym.sym;
    if (event.keysym.mod & (KMOD_CTRL | KMOD_GUI))
    {
        if (key == SDLK_c)
            SDL_SetClipboardText(setup.code);
        else if (key == SDLK_v && setup.editing)
            act = paste(setup);
        return true;
    }
    if (!setup.editing)
        return false; // las teclas de los menus
    // Z, X, C y las demas son simbolos del codigo: aqui solo mandan las flechas, Enter y Esc.
    MenuInput in = {};
    in.up = key == SDLK_UP;
    in.down = key == SDLK_DOWN;
    in.left = key == SDLK_LEFT || key == SDLK_BACKSPACE;
    in.right = key == SDLK_RIGHT;
    in.confirm = (key == SDLK_RETURN || key == SDLK_KP_ENTER) && !event.repeat;
    in.back = key == SDLK_ESCAPE;
    if (in.up || in.down || in.left || in.right || in.confirm || in.back)
        act = rando_setup_update(&setup, &in);
    else if ((key >= '0' && key <= '9') || (key >= 'a' && key <= 'z'))
        act = rando_setup_type(&setup, static_cast<uint8_t>(key));
    return true;
}
