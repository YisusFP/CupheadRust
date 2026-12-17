// Memoria de The Devil: solo se tiene cargado lo que se ve y lo que viene.
// Fondos: devil_bg (sala del trono) vive hasta que el jugador cae al infierno; devil_bg2 grupo 1 (cueva)
// solo durante la subida y grupo 0 (infierno) desde que aparece (DevilTransView del core).
// devil_p1_atlas (Diablo sentado) y devil_p3_atlas (cabeza gigante) estan agrupados por ataque/fase
// (tools/repack_devil_atlas.py). Cada cuadro se calcula:
//  - "necesario": grupos de lo que se dibuja ahora (si falta, se carga de golpe: mejor un tiron que un hueco);
//  - "proximo": grupos de lo que el core avisa que viene (devil_upcoming): se cargan en segundo plano.
// Todo lo demas se libera. Las paginas estan en QOI (sin perdida, se decodifica rapido): un hilo
// decodifica como mucho 2 paginas por delante y se sube una por cuadro.
#include "assets.h"
#include "qoi_streamer.h"

namespace
{
QoiStream g_s(QOI_MAX_STREAM_PAGES, false);
QoiGroupAtlas g_p1, g_p3, g_bg1, g_bg2;
const int BG1_FIRST[1] = {0};
const int BG1_COUNT[1] = {DEVIL_BG_ATLAS_PAGES};

void bind(Assets &as)
{
    g_p1 = {as.devil_p1, DEVIL_P1_ATLAS_PAGES, DEVIL_P1_GROUP_COUNT_N, DEVIL_P1_GROUP_FIRST, DEVIL_P1_GROUP_COUNT,
            DEVIL_P1_ANIM_GROUP, DEVIL_P1_ANIM_COUNT, "assets/devil_p1_atlas_%d.qoi", {}};
    g_p3 = {as.devil_p3, DEVIL_P3_ATLAS_PAGES, DEVIL_P3_GROUP_COUNT_N, DEVIL_P3_GROUP_FIRST, DEVIL_P3_GROUP_COUNT,
            DEVIL_P3_ANIM_GROUP, DEVIL_P3_ANIM_COUNT, "assets/devil_p3_atlas_%d.qoi", {}};
    g_bg1 = {as.devil_bg, DEVIL_BG_ATLAS_PAGES, 1, BG1_FIRST, BG1_COUNT, nullptr, 0, "assets/devil_bg_atlas_%d.qoi", {}};
    g_bg2 = {as.devil_bg2, DEVIL_BG2_ATLAS_PAGES, 2, DEVIL_BG2_GROUP_FIRST, DEVIL_BG2_GROUP_COUNT, nullptr, 0,
             "assets/devil_bg2_atlas_%d.qoi", {}};
}

// Grupos de lo que render_devil.cpp dibuja este cuadro.
void needed(const GameState &state, bool *n1, bool *n3)
{
    const DevilState &d = state.devil;
    qoi_mark(g_p1, n1, DEVIL_MUGSHOT_P1); // retratos de la pantalla final
    if (!d.underground && d.boss_state == 7)
    {
        qoi_mark(g_p3, n3, DEVIL_P3_HEAD_BODY); // la cabeza gigante sube por la cueva
        qoi_mark(g_p3, n3, d.p3_head_anim);
    }
    if (!d.underground)
    {
        qoi_mark(g_p1, n1, DEVIL_P1_IDLE); // grupo comun: diablillos, llamas, humo
        qoi_mark(g_p1, n1, d.body_anim);
        if (d.trident_parts_on)
            qoi_mark(g_p1, n1, DEVIL_P1_TRIDENT_BODY);
        if (d.boss_state == 6)
            qoi_mark(g_p1, n1, DEVIL_P1_DEATH_JUMP);
        if (d.arm_state != 0)
            qoi_mark(g_p1, n1, d.arm_anim);
        if (d.spider_active)
            qoi_mark(g_p1, n1, d.spider_anim);
        if (d.dragon_state != 0)
            qoi_mark(g_p1, n1, DEVIL_P1_DRAGON_ATK);
        if (d.hole_open || d.boss_state == 7)
            qoi_mark(g_p1, n1, DEVIL_P1_HOLE_FRONT);
        return;
    }
    qoi_mark(g_p3, n3, DEVIL_P3_HEAD_BODY); // grupo comun: cuello, plataformas, proyectiles
    qoi_mark(g_p3, n3, DEVIL_P3_TEAR_C);    // grupo p3_extras: lagrimas C..F, chip pieces C/D, swooper spin
    qoi_mark(g_p3, n3, d.p3_head_anim);
    if (d.p3_head_anim == DEVIL_P3_HEAD_BOMB_L || d.p3_head_anim == DEVIL_P3_HEAD_BOMB_R)
        qoi_mark(g_p3, n3, DEVIL_P3_HEAD_BOMB_MASK);
    if (d.p3_head_anim == DEVIL_P3_HEAD_TRANS_A || d.p3_head_anim == DEVIL_P3_HEAD_TRANS_B)
        qoi_mark(g_p3, n3, DEVIL_P3_HEAD_LINES);
    if (d.p3_head_anim == DEVIL_P3_HEAD_CRY_START)
        qoi_mark(g_p3, n3, DEVIL_P3_HEAD_TEARS_INTRO);
    if (d.p3_head_anim == DEVIL_P3_HEAD_CRY)
        qoi_mark(g_p3, n3, DEVIL_P3_HEAD_TEARS_LYR);
    if (d.boss_state == 9)
        qoi_mark(g_p3, n3, DEVIL_P3_FAT_TRANS);
    for (int i = 0; i < MAX_DEVIL_HANDS; i++)
    {
        const DevilHand &h = d.hands[i];
        if (h.state_id != 0 && h.state_id != 5)
        {
            qoi_mark(g_p3, n3, h.demon_anim);
            qoi_mark(g_p3, n3, h.hand_anim);
        }
    }
}

} // namespace

void devil_assets_reset(Assets &as)
{
    qoi_stream_stop(g_s);
    bind(as);
    for (int i = 0; i < DEVIL_P1_ATLAS_PAGES; i++)
        free_sprite(as.devil_p1[i]);
    for (int i = 0; i < DEVIL_P3_ATLAS_PAGES; i++)
        free_sprite(as.devil_p3[i]);
    for (int i = 0; i < DEVIL_BG_ATLAS_PAGES; i++)
        free_sprite(as.devil_bg[i]);
    for (int i = 0; i < DEVIL_BG2_ATLAS_PAGES; i++)
        free_sprite(as.devil_bg2[i]);
}

void devil_assets_initial(SDL_Renderer *r, Assets &as)
{
    devil_assets_reset(as);
    // Lo que se ve al empezar: sala del trono, comun, intro y retratos.
    qoi_load_group_sync(g_s, r, g_bg1, 0);
    qoi_load_group_sync(g_s, r, g_p1, DEVIL_P1_ANIM_GROUP[DEVIL_P1_IDLE]);
    qoi_load_group_sync(g_s, r, g_p1, DEVIL_P1_ANIM_GROUP[DEVIL_P1_INTRO]);
    qoi_load_group_sync(g_s, r, g_p1, DEVIL_P1_ANIM_GROUP[DEVIL_MUGSHOT_P1]);
}

void devil_assets_step(SDL_Renderer *r, Assets &as, const GameState &state)
{
    if (state.level_id != LEVEL_DEVIL)
        return;
    g_p1.pages = as.devil_p1;
    g_p3.pages = as.devil_p3;
    g_bg1.pages = as.devil_bg;
    g_bg2.pages = as.devil_bg2;
    bool n1[16] = {}, w1[16] = {}, n3[16] = {}, w3[16] = {};
    needed(state, n1, n3);
    DevilUpcoming up;
    if (devil_upcoming(&state, &up))
    {
        for (int i = 0; i < up.n1; i++)
            qoi_mark(g_p1, w1, up.p1[i]);
        for (int i = 0; i < up.n3; i++)
        {
            qoi_mark(g_p3, w3, up.p3[i]);
            if (up.p3[i] == DEVIL_P3_HEAD_BOMB_L || up.p3[i] == DEVIL_P3_HEAD_BOMB_R)
                qoi_mark(g_p3, w3, DEVIL_P3_HEAD_BOMB_MASK);
            if (up.p3[i] == DEVIL_P3_HEAD_TRANS_A || up.p3[i] == DEVIL_P3_HEAD_TRANS_B)
                qoi_mark(g_p3, w3, DEVIL_P3_HEAD_LINES);
            if (up.p3[i] == DEVIL_P3_HEAD_CRY_START)
                qoi_mark(g_p3, w3, DEVIL_P3_HEAD_TEARS_INTRO);
        }
        if (up.n3 > 0)
        {
            qoi_mark(g_p3, w3, DEVIL_P3_HEAD_BODY); // grupo comun de la cabeza
            qoi_mark(g_p3, w3, DEVIL_P3_TEAR_C);
        }
    }
    // Fondos (ver DevilTransView en core/src/levels/devil/transition.rs)
    const DevilState &d = state.devil;
    DevilTransView tv = {};
    devil_transition_view(&state, &tv);
    bool nb1[1] = {tv.phase1_on && !d.underground}, wb1[1] = {false};
    bool nb2[2] = {tv.p2_alpha > 0.0f, tv.phase1_on && (d.boss_state == 7 || d.underground)};
    bool wb2[2] = {d.boss_state == 7, d.boss_state == 6};
    qoi_step_atlas(g_s, r, g_bg1, nb1, wb1);
    qoi_step_atlas(g_s, r, g_bg2, nb2, wb2);
    qoi_step_atlas(g_s, r, g_p1, n1, w1);
    qoi_step_atlas(g_s, r, g_p3, n3, w3);
    if (g_s.group < 0 && !qoi_start_wanted(g_s, g_bg2, wb2) && !qoi_start_wanted(g_s, g_p1, w1))
        qoi_start_wanted(g_s, g_p3, w3);
    qoi_stream_pump(g_s, r);
}
