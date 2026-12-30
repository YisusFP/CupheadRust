#pragma once
// Cagney Carnation: manos, plantas, proyectiles y petalos. Solo lo incluye render_flower.cpp, dentro de su namespace y
// despues de draw_a/draw_f. Cada funcion dibuja una capa de scene_level_flower.unity (el orden lo pone draw_flower_world).

void draw_hands(SDL_Renderer *r, const Assets &a, const FlowerView &v, bool back)
{
    static const int FRONT[5] = {FL_X_HAND_F_START, FL_X_HAND_F_FIRST, FL_X_HAND_F_GROW, FL_X_HAND_F_SECOND, FL_X_HAND_F_RETRACT};
    static const int BACK[5] = {FL_X_HAND_B_START, FL_X_HAND_B_FIRST, FL_X_HAND_B_GROW, FL_X_HAND_B_SECOND, FL_X_HAND_B_RETRACT};
    for (int i = 0; i < FLOWER_MAX_HANDS; ++i)
    {
        const FlowerObj &o = v.hands[i];
        if (!o.alive || o.kind > 4)
            continue;
        draw_a(r, a, (back ? BACK : FRONT)[o.kind], o.age, o.x, HAND_Y);
    }
}

// Default:0 de las plantas: chomper vivo o el cuerpo que se deshace (la explosion va en Projectiles).
void draw_chompers(SDL_Renderer *r, const Assets &a, const FlowerView &v)
{
    for (int i = 0; i < FLOWER_MAX_CHOMPS; ++i)
    {
        const FlowerObj &o = v.chomps[i];
        if (!o.alive)
            continue;
        if (o.kind)
        {
            if (o.age < clip_len(FL_CHOMP_L1_5_DEATH))
                draw_a(r, a, FL_CHOMP_L1_5_DEATH, o.age, o.x, o.y);
            continue;
        }
        const float end = o.age - clip_len(FL_CHOMP_0_SPROUTSTART);
        if (end < 0) draw_a(r, a, FL_CHOMP_0_SPROUTSTART, o.age, o.x, GROUND);
        else if (end < clip_len(FL_CHOMP_1_SPROUTEND))
            draw_a(r, a, FL_CHOMP_1_SPROUTEND, end, o.x, GROUND);
        const float grow = o.age - 5.f / 24.f;
        if (grow >= 0)
        {
            const float scale = std::min(1.f, .3f + 6.f * grow);
            const auto &clip = FLOWER_ANIMS[FL_CHOMP_L1_2_IDLE1 + o.flag % 3];
            if (const SpriteFrame *ff = fl_frames())
                draw_f(r, fl_pages(a), ff[clip.start + pick(clip, grow)],
                       o.x, GROUND + (o.y - GROUND) * scale, scale, 0, 255, o.flag2 ? 50 : 0);
        }
    }
}

// Default:4: semillas de la ametralladora y mini flor.
void draw_seeds(SDL_Renderer *r, const Assets &a, const FlowerView &v)
{
    for (int i = 0; i < FLOWER_MAX_SEEDS; ++i)
    {
        const FlowerObj &o = v.seeds[i];
        if (!o.alive)
            continue;
        // kind 0 A venus, 1 B chomper, 2 C mini flor, 3 venus sin parry; flag2 = cual de sus tres caidas (Animator "Seed")
        static const int FALL[4] = {FL_SEED_4_VENUSFALLINGONE, FL_SEED_7_CHOMPERFALLINGONE, FL_SEED_10_MINIFLOWERFALLINGONE, FL_SEED_4_VENUSFALLINGONE};
        static const int LAND[4] = {FL_SEED_17_VENUSLANDING, FL_SEED_16_CHOMPERLANDING, FL_SEED_18_MINIFLOWERLAND, FL_SEED_17_VENUSLANDING};
        if (!o.flag)
            draw_a(r, a, FALL[o.kind & 3] + o.flag2 % 3, o.age, o.x, o.y);
        else
        {
            const float t = o.extra - 20.f / 24.f;
            if (t < 0 || o.kind == 1) draw_a(r, a, LAND[o.kind & 3], o.extra, o.x, o.y);
            else if (t < .5f) draw_a(r, a, FL_SEED_2_GROUNDBURSTSTART, t, o.x, GROUND);
            else draw_a(r, a, FL_SEED_1_GROUNDBURSTEND, t - .5f, o.x, GROUND);
        }
    }
    if (v.mini_alive && v.mini_alive < 3) // 3 = ya solo queda su explosion
        draw_a(r, a, FL_BASE_MINI + v.mini_state, v.mini_t, v.mini_x, v.mini_y, -v.mini_rot, (v.mini_friendly & 2) ? 40 : 0); // move_cr: giro z
}

// Player:100: los brotes salen por delante de Cuphead.
void draw_sprouts(SDL_Renderer *r, const Assets &a, const FlowerView &v)
{
    for (int i = 0; i < FLOWER_MAX_SPROUTS; ++i)
    {
        const FlowerObj &o = v.sprouts[i];
        if (!o.alive)
            continue;
        const int id = FL_X_SPROUT_A + o.kind;
        const float tail = o.age - clip_len(id);
        if (tail < 0) draw_a(r, a, id, o.age, o.x, GROUND);
        else draw_a(r, a, FL_SEED_L1_5_GROUNDBURST, tail, o.x, GROUND);
    }
}

void draw_acorns(SDL_Renderer *r, const Assets &a, const FlowerView &v)
{
    for (int i = 0; i < FLOWER_MAX_BULS; ++i)
    {
        const FlowerObj &o = v.buls[i];
        if (!o.alive)
            continue;
        const int clip = o.flag2 ? FL_BUL_2_FLOWERBULLETPOOF : (o.flag ? FL_BUL_1_IDLE : FL_BUL_0_SPIN);
        draw_a(r, a, clip, o.age, o.x, o.y, -(o.extra + PI_F) * FlowerAngle(180) / PI_F);
    }
}

void draw_venus(SDL_Renderer *r, const Assets &a, const FlowerView &v)
{
    for (int i = 0; i < FLOWER_MAX_VENUS; ++i)
    {
        const FlowerObj &o = v.venus[i];
        if (!o.alive)
            continue;
        const FlowerAngle ang = -(o.extra + PI_F) * FlowerAngle(180) / PI_F; // transform.right apunta contra el avance
        if (o.kind)
            draw_a(r, a, FL_VENUS_5_DEATH, o.age, o.x, o.y, ang);
        else if (o.age < clip_len(FL_VENUS_0_SPAWN))
            draw_a(r, a, FL_VENUS_0_SPAWN, o.age, o.x, o.y);
        else if (o.age < 10.f / 24.f)
            draw_a(r, a, o.flag >= 3 ? FL_VENUS_2_PATHBSTART : FL_VENUS_1_PATHASTART, o.age - .25f, o.x, o.y);
        else
        {
            static const int bite[] = {FL_VENUS_3_PATHACHOMP1, FL_VENUS_7_PATHACHOMP2, FL_VENUS_8_PATHACHOMP3,
                                       FL_VENUS_4_PATHBCHOMP1, FL_VENUS_9_PATHBCHOMP2, FL_VENUS_10_PATHBCHOMP3};
            draw_a(r, a, bite[o.flag % 6], o.age - 10.f / 24.f, o.x, o.y, ang, o.flag2 ? 50 : 0);
        }
    }
}

// Capa Projectiles: sombra y polen 0, boomerang 1, venus 4, explosiones de mini flor y chomper 5 y 6.
void draw_projectiles(SDL_Renderer *r, const Assets &a, const FlowerView &v)
{
    for (int i = 0; i < FLOWER_MAX_BOOMS; ++i)
        if (v.booms[i].alive && v.booms[i].kind != 2)
            draw_a(r, a, FL_X_BOOM_SHADOW, v.booms[i].age, v.booms[i].x, GROUND);
    for (int i = 0; i < FLOWER_MAX_POLLEN; ++i)
    {
        const FlowerObj &o = v.pollen[i];
        if (!o.alive)
            continue;
        // giro de 420 grados/s a 24 fotogramas por segundo
        const FlowerAngle ang = std::floor(o.age * 24.0f) * (FlowerAngle(420) / 24);
        draw_a(r, a, o.kind ? FL_POLLEN_1_PINKIDLE : FL_POLLEN_0_IDLE, o.age, o.x, o.y, ang);
    }
    for (int i = 0; i < FLOWER_MAX_BOOMS; ++i)
        if (v.booms[i].alive)
            draw_a(r, a, FL_BOOM_0_IDLE, v.booms[i].age, v.booms[i].x, v.booms[i].y);
    draw_venus(r, a, v);
    if (v.mini_alive > 1 && v.mini_t < clip_len(FL_X_MINI_DEATH_EXPLO))
    {
        // FlowerLevelMiniFlowerSpawn.Die: la explosion nace con un giro al azar
        const FlowerAngle ang = std::fabs(std::fmod(v.mini_x * 37.0f + v.mini_y * 53.0f, 360.0f));
        draw_a(r, a, FL_X_MINI_DEATH_EXPLO, v.mini_t, v.mini_x, v.mini_y, ang);
    }
    for (int i = 0; i < FLOWER_MAX_CHOMPS; ++i)
    {
        const FlowerObj &o = v.chomps[i];
        const float t = o.age - (0.0625f + 1.0f / 60.0f); // evento del clip Death; plants.rs CHOMP_BLAST
        if (o.alive && o.kind && t >= 0.0f)
            draw_a(r, a, FL_X_CHOMP_DEATH_EXPLO, t, o.x, o.y);
    }
}

// Flower_Puff: escala x -1 del prefab, LookAt2D al jugador y espejo Y al azar (Effect.randomMirrorY)
void draw_puffs(SDL_Renderer *r, const Assets &a, const FlowerView &v)
{
    for (int i = 0; i < FLOWER_MAX_PUFFS; ++i)
    {
        const FlowerObj &o = v.puffs[i];
        if (!o.alive)
            continue;
        const SpriteFrame *pf = fl_puff_frames();
        if (!pf)
            continue;
        const SpriteAnimDef &d = FLOWER_PUFF_ANIMS[FLP_PUFF];
        const int k = std::max(0, std::min((int)d.count - 1, (int)(o.age * d.fps)));
        const SpriteFrame &f = pf[d.start + k];
        SDL_Texture *tex = fl_puff_pages(a)[f.page].tex;
        if (!tex)
            continue;
        const float x = to_screen_fx(o.x), y = to_screen_fy(o.y);
        const bool fy = o.flag != 0;
        const float dx = x - f.ox - f.w, dy = fy ? (y - f.oy - f.h) : (y + f.oy);
        const SDL_Rect src = {f.x, f.y, f.w, f.h};
        const SDL_FRect dst = {dx, dy, (float)f.w, (float)f.h};
        const SDL_FPoint pivot = {x - dx, y - dy};
        const int fl = SDL_FLIP_HORIZONTAL | (fy ? SDL_FLIP_VERTICAL : 0);
        SDL_RenderCopyExF(r, tex, &src, &dst, -o.extra * FlowerAngle(180) / PI_F, &pivot, (SDL_RendererFlip)fl);
    }
}

// Petalos: variantes 1-4 los que suelta el polen (capa Effects); 5-10 los de una planta al morir (Default:6).
void draw_petals(SDL_Renderer *r, const Assets &a, const GameState &state, bool plants)
{
    static const struct { int clip; float life; } PETAL[] = {
        {FL_X_LEAF_A, 0.8f}, {FL_X_LEAF_B, 1.0f}, {FL_X_MINI_PETAL_A, 0.8f},
        {FL_X_MINI_PETAL_B, 1.0f}, {FL_X_MINI_PETAL_BLUE_A, 0.8f}, {FL_X_MINI_PETAL_BLUE_B, 1.0f}};
    const auto *fx = flower_pollen_fx(&state);
    if (!fx)
        return;
    for (const auto &p : fx->petals)
    {
        if (!p.variant || p.variant > 10 || (p.variant > 4) != plants)
            continue;
        const int id = plants ? PETAL[p.variant - 5].clip : FL_X_PETAL_A + p.variant - 1;
        const float left = plants ? 1.0f - p.age / PETAL[p.variant - 5].life : (3.5f - p.age) * 0.5f;
        const auto &clip = FLOWER_ANIMS[id];
        draw_f(r, fl_pages(a), fl_frames()[clip.start + pick(clip, p.age)], p.x, p.y, 1.f, 0.,
               (Uint8)(255.f * std::min(1.f, std::max(0.f, left))));
    }
}
