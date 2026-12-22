// dispatch_tick_audio: reparte los bits de sonido de un tick fijo a cada nivel (antes en main.cpp).
#include "audio_internal.h"
#include <algorithm>
#include <cmath>

namespace
{
struct Cues
{
    const SoundClip *bank = nullptr;
    unsigned mask = 0, psfx = 0;
    bool plane = false, shrunk = false;
    int stage = 0, action = 0;
    bool intro = false, crash = false, inflate = false;
    unsigned spinning = 0;
    unsigned count[64] = {};
    void cue(int index, bool trigger) { if (trigger) mask |= 1u << index; }

    template<class View> void pieces(const View &v)
    {
        for (size_t j=0; j<std::min<size_t>(v.n_pieces, sizeof(v.pieces)/sizeof(v.pieces[0])); ++j)
            if (v.pieces[j].kind < 64) ++count[v.pieces[j].kind];
    }
};

Cues isle2_cues(const GameState &state, const SoundBank &bank)
{
    static Cues last;
    static int previous_level = -1;
    static float previous_time = 0;
    if (previous_level != state.level_id || state.world_time < previous_time)
        last = {};
    previous_time = state.world_time;
    previous_level = state.level_id;
    Cues c;
    auto spawn = [&](int k) { return c.count[k] > last.count[k]; };
    switch (state.level_id)
    {
    case LEVEL_CLOWN:
    {
        ClownView v = {};
        if (!clown_view(&state, &v)) break;
        c.bank = bank.sfx_clown;
        c.stage = v.stage;
        c.pieces(v);
        c.action = v.action;
        c.cue(0, !v.stage && c.action == 2 && last.action != 2);
        c.cue(1, spawn(CLOWN_PIECE_TRAIN_ENGINE));
        c.cue(2, spawn(CLOWN_PIECE_DOG));
        c.cue(3, spawn(CLOWN_PIECE_GREEN_SHOE) || spawn(CLOWN_PIECE_GOLD_SHOE));
        c.cue(4, spawn(CLOWN_PIECE_PENGUIN));
        c.cue(5, c.stage == 3 && last.stage != 3);
        c.intro = state.world_time >= 1.42f;
        c.crash = !v.stage && v.transition > 0;
        c.inflate = c.crash && v.transition <= 1.29f;
        for (size_t j=0; j<std::min<size_t>(v.n_pieces,CLOWN_MAX_PIECES); ++j)
            if (v.pieces[j].kind==CLOWN_PIECE_DUCK && v.pieces[j].t>0) ++c.spinning;
        c.cue(6, c.inflate && !last.inflate);
        c.cue(8, c.intro && !last.intro && !v.stage);
        c.cue(9, !v.stage && c.action==4 && last.action!=4);
        c.cue(10, c.crash && !last.crash);
        c.cue(11, c.spinning > last.spinning);
        c.cue(12, spawn(CLOWN_PIECE_BASEBALL));
        c.cue(7, v.dead && last.action != -1);
        if (v.dead) c.action = -1;
        break;
    }
    case LEVEL_BARONESS:
    {
        BaronessView v = {};
        if (!baroness_view(&state, &v)) break;
        c.bank = bank.sfx_baroness;
        c.stage = v.stage;
        c.pieces(v);
        c.action = v.gate;
        c.cue(0, v.gate==2 && last.action!=2);
        c.cue(1, v.gate==4 && last.action!=4);
        c.cue(2, v.stage==2 && last.stage!=2);
        c.cue(3, spawn(10));
        c.cue(4, spawn(14));
        c.cue(5, spawn(9));
        c.cue(6, spawn(12));
        c.cue(7, spawn(13));
        break;
    }
    case LEVEL_GRIM:
    {
        GrimView v = {};
        if (!grim_view(&state, &v)) break;
        c.bank = bank.sfx_grim;
        c.stage = v.stage;
        c.pieces(v);
        for (int j=0; j<v.n_pieces && j<GRIM_MAX_PIECES; ++j)
            if (v.pieces[j].kind==6 && v.pieces[j].state==3) ++c.count[11];
        c.cue(0,spawn(3));
        c.cue(1,spawn(4));
        c.cue(2,spawn(5));
        c.cue(3,v.stage==1 && last.stage!=1);
        c.cue(4,spawn(11));
        c.cue(5,v.stage==2 && last.stage!=2);
        c.cue(6,spawn(8));
        c.cue(7,spawn(10));
        break;
    }
    case LEVEL_DJIMMI:
    {
        DjimmiView v = {};
        if (!djimmi_view(&state, &v)) break;
        c.bank = bank.sfx_djimmi;
        c.stage = v.stage;
        c.pieces(v);
        c.plane = true;
        c.shrunk = v.plane_shrunk!=0;
        c.psfx = v.psfx;
        c.cue(0,v.stage==1 && last.stage!=1);
        c.cue(1,spawn(12));
        c.cue(2,spawn(6));
        c.cue(3,spawn(2));
        c.cue(4,spawn(16));
        c.cue(5,spawn(4));
        c.cue(6,spawn(19) || spawn(23));
        c.cue(7,spawn(25));
        break;
    }
    case LEVEL_WALLY:
    {
        WallyView v = {};
        if (!wally_view(&state, &v)) break;
        c.bank = bank.sfx_wally;
        c.stage = v.stage;
        c.pieces(v);
        c.plane = true;
        c.shrunk = v.plane_shrunk!=0;
        c.psfx = v.psfx;
        c.action = v.act;
        c.cue(0,spawn(1));
        c.cue(1,spawn(2));
        c.cue(2,v.form==0 && v.act==5 && last.action!=5);
        c.cue(3,spawn(4));
        c.cue(4,spawn(5));
        c.cue(5,spawn(6) || spawn(7));
        c.cue(6,v.form>=3 && v.act==1 && last.action!=1);
        c.cue(7,v.dead && last.action!=-1);
        if (v.dead) c.action=-1;
        break;
    }
    default: break;
    }
    last = c;
    return c;
}
}

void dispatch_tick_audio(AudioEngine &audio, const SoundBank &bank, const GameState &state,
                                bool &prev_shoot, bool &prev_cry, KoAudio &ko, IntroAudio &intro,
                                float dt)
{
    uint32_t flags = state.sfx_flags;
    uint32_t dflags = state.devil.sfx_flags;
    uint32_t p3flags = state.devil.sfx_p3_flags;
    uint32_t sflags = state.slime.sfx_flags;
    uint32_t fflags = 0;
    uint32_t floops = 0;
    uint32_t wflags = 0;
    uint32_t bflags = 0;
    uint32_t bloops = 0;
    uint32_t bpsfx = 0;
    uint32_t bploops = 0;
    bool blimp_shrunk = false;
    bool blimp_engine = false;
    uint8_t blimp_super = 0;
    if (state.level_id == LEVEL_FLOWER)
    {
        FlowerView wv;
        if (flower_view(&state, &wv))
            wflags = wv.sfx;
    }
    if (state.level_id == LEVEL_FROGS)
    {
        FrogsView fv;
        if (frogs_view(&state, &fv))
        {
            fflags = fv.sfx;
            floops = fv.loops;
        }
    }
    if (state.level_id == LEVEL_BLIMP)
    {
        BlimpView bv;
        if (blimp_view(&state, &bv))
        {
            bflags = bv.sfx;
            bloops = bv.loops;
            blimp_shrunk = (bv.plane_flags & 1) != 0;
            // PlanePlayerAudioController: PlayLoop en Start y ningun Stop (sigue con el K.O. y al morir).
            blimp_engine = true;
            blimp_super = bv.super_phase;
            bpsfx = bv.psfx;
            bploops = bv.ploops;
        }
    }
    const Cues cues = isle2_cues(state, bank);
    if (cues.plane)
    {
        blimp_engine = true;
        blimp_shrunk = cues.shrunk;
        bpsfx = cues.psfx;
        for (const auto &shot : state.bullets)
            if (shot.active && std::abs(shot.x - state.x) < 220.f) bploops |= 1;
    }
    static uint32_t s_blimp_loops = 0;
    static const SoundClip *s_blimp_loop_clip[32] = {};
    static bool s_blimp_shrunk = false;
    static bool s_blimp_engine = false;
    static uint8_t s_blimp_super = 0;
    static bool s_blimp_tick = false;
    if (g_blimp_audio_resync)
    {
        // Los clips ya no suenan: se olvida lo que estaba activo para que todo bucle vigente vuelva a empezar.
        g_blimp_audio_resync = false;
        s_blimp_loops = 0;
        for (const SoundClip *&c : s_blimp_loop_clip)
            c = nullptr;
        s_blimp_engine = false;
        s_blimp_tick = false;
        if (state.level_id == LEVEL_BLIMP || cues.plane)
            prev_shoot = false; // el bucle de disparo tambien se corto
    }
    const bool blimp_tick = (blimp_super == 2); // PlaneSuperBomb: PlayLoop en EndIntroAnimation, Stop en Fire
    // Hilda Berg: el bucle de disparo lo lleva el core (PlayLoop en fireBasic, Stop en EndBasic, tambien con el EX).
    // Tierra: el bucle de la voz 0 depende del arma activa (Peashooter / Spread / Chaser).
    static const SoundClip *s_wloop = nullptr;
    const bool is_plane_lvl = (state.level_id == LEVEL_BLIMP || state.level_id == LEVEL_DJIMMI || state.level_id == LEVEL_WALLY || state.level_id == LEVEL_ROBOT || state.level_id == LEVEL_MERMAID);
    const uint32_t wsfx = is_plane_lvl ? 0u : game_weapon_sfx(&state);
    float wloop_vol = 0.0f;
    const SoundClip *wloop = is_plane_lvl ? nullptr : weapon_sfx_loop(state, wsfx, &bank.sfx_shoot_loop, &wloop_vol);
    if (!prev_shoot)
        s_wloop = nullptr; // la voz 0 se corto (reinicio, cambio de nivel)
    bool is_shooting = is_plane_lvl ? (bploops & 1) != 0 : wloop != nullptr;
    bool shoot_changed = (is_shooting != prev_shoot) || (!is_plane_lvl && wloop != s_wloop);

    // VeggiesLevelOnion.StopCrying(): el llanto se corta al entrar en Sad_Cry_Break
    // (evento StopCrying en t=0), al morir y al pasar a la zanahoria. El clip dura 10s,
    // asi que hay que silenciarlo explicitamente o sigue sonando en la fase 2.
    bool crying = (state.level_id == LEVEL_VEGGIES && state.enemy.alive && state.enemy.phase == 1 && state.enemy.anim_id == 1);
    if (prev_cry && !crying)
    {
        if (audio.dev)
            SDL_LockAudioDevice(audio.dev);
        audio_stop_clip(&audio, &bank.sfx_onion_crying);
        if (audio.dev)
            SDL_UnlockAudioDevice(audio.dev);
    }
    prev_cry = crying;

    bool blimp_changed = (bflags != 0) || (bpsfx != 0) || (bloops != s_blimp_loops) || (blimp_shrunk != s_blimp_shrunk) ||
                         (blimp_engine != s_blimp_engine) || (blimp_super != s_blimp_super) || (blimp_tick != s_blimp_tick);

    bool lock = cues.mask || (flags != 0) || (dflags != 0) || (p3flags != 0) || (sflags != 0) || (wflags != 0) || (fflags != 0) || blimp_changed || shoot_changed;
    if (lock && audio.dev)
        SDL_LockAudioDevice(audio.dev);

    for (int k=0; k<13; ++k)
        if (cues.mask & (1u << k)) play_clip(audio, cues.bank[k], 0.65f);
    play_ground_sfx(audio, bank, state, flags);
    play_devil_sfx(audio, bank, state, dflags, p3flags);
    play_frogs_sfx(audio, bank, fflags, floops);
    play_flower_sfx(audio, bank, state, wflags);
    play_slime_sfx(audio, bank, state, sflags);
    if (is_plane_lvl || s_blimp_loops != 0 || s_blimp_engine || s_blimp_tick)
    {
        // Hilda Berg: bits 0..26 corresponden a BLIMP_SFX[0..26]; los loops activos van en bloops.
        for (int k = 0; k < 27; ++k)
        {
            const uint32_t bit = 1u << k;
            if ((bflags & bit) && !(bloops & bit) && BLIMP_SFX[k].count > 0)
                play_variant(audio, bank.sfx_blimp[k], BLIMP_SFX[k].count, BLIMP_SFX[k].vol * 0.62f);
            if ((bloops & bit) && !(s_blimp_loops & bit) && BLIMP_SFX[k].count > 0)
            {
                s_blimp_loop_clip[k] = pick_variant(bank.sfx_blimp[k], BLIMP_SFX[k].count);
                if (s_blimp_loop_clip[k])
                    audio_play_sfx_loop_unlocked(&audio, s_blimp_loop_clip[k], BLIMP_SFX[k].vol * 0.62f);
            }
            else if (!(bloops & bit) && (s_blimp_loops & bit))
            {
                if (s_blimp_loop_clip[k])
                    audio_stop_clip(&audio, s_blimp_loop_clip[k]);
                s_blimp_loop_clip[k] = nullptr;
            }
        }
        s_blimp_loops = bloops;
        if (is_plane_lvl && blimp_shrunk != s_blimp_shrunk)
        {
            const int idx = blimp_shrunk ? 28 : 30; // plane_shrink / plane_expand
            play_variant(audio, bank.sfx_blimp[idx], BLIMP_SFX[idx].count, BLIMP_SFX[idx].vol * 0.62f);
        }
        s_blimp_shrunk = blimp_shrunk;
        if (blimp_engine && !s_blimp_engine)
            audio_play_sfx_loop_unlocked(&audio, &bank.sfx_blimp_plane[BLIMP_PLANE_ENGINE][0],
                                         BLIMP_PLANE_SFX[BLIMP_PLANE_ENGINE].vol * 0.85f);
        else if (!blimp_engine && s_blimp_engine)
            audio_stop_clip(&audio, &bank.sfx_blimp_plane[BLIMP_PLANE_ENGINE][0]);
        s_blimp_engine = blimp_engine;
        // PlaneSuperBomb / AbstractPlaneSuper (130144_av: +player_super_beam_start, +L:ticktock, -ticktock y
        // +player_plane_bomb_explosion en el mismo cuadro del golpe que adelanta la explosion).
        if (blimp_super == 1 && s_blimp_super == 0)
            play_variant(audio, bank.sfx_blimp_plane[BLIMP_PLANE_SUPER_START],
                         BLIMP_PLANE_SFX[BLIMP_PLANE_SUPER_START].count, BLIMP_PLANE_SFX[BLIMP_PLANE_SUPER_START].vol);
        if (blimp_tick && !s_blimp_tick)
            audio_play_sfx_loop_unlocked(&audio, &bank.sfx_blimp_plane[BLIMP_PLANE_TICKTOCK][0],
                                         BLIMP_PLANE_SFX[BLIMP_PLANE_TICKTOCK].vol);
        else if (!blimp_tick && s_blimp_tick)
            audio_stop_clip(&audio, &bank.sfx_blimp_plane[BLIMP_PLANE_TICKTOCK][0]);
        if (blimp_super == 3 && s_blimp_super == 2)
            play_clip(audio, bank.sfx_blimp_plane[BLIMP_PLANE_BOMB_EXPLOSION][0],
                      BLIMP_PLANE_SFX[BLIMP_PLANE_BOMB_EXPLOSION].vol);
        s_blimp_tick = blimp_tick;
        s_blimp_super = blimp_super;
        // Sonidos del jugador (bits de BlimpView.psfx = filas de BLIMP_PLAYER_SFX, core/src/plane/sfx.rs).
        for (int k = 0; k < BLIMP_PLAYER_COUNT; ++k)
            if ((bpsfx & (1u << k)) && BLIMP_PLAYER_SFX[k].count > 0)
                play_variant(audio, bank.sfx_blimp_player[k], BLIMP_PLAYER_SFX[k].count < 16 ? BLIMP_PLAYER_SFX[k].count : 16,
                             BLIMP_PLAYER_SFX[k].vol);
    }
    if (shoot_changed)
    {
        if (state.level_id == LEVEL_BLIMP || cues.plane)
        {
            audio_set_shoot_loop_unlocked(&audio, &bank.sfx_blimp_plane[BLIMP_PLANE_FIRE_LOOP][0], is_shooting,
                                          BLIMP_PLANE_SFX[BLIMP_PLANE_FIRE_LOOP].vol);
            if (!is_shooting)
                play_variant(audio, bank.sfx_blimp_plane[BLIMP_PLANE_FIRE_END],
                             BLIMP_PLANE_SFX[BLIMP_PLANE_FIRE_END].count,
                             BLIMP_PLANE_SFX[BLIMP_PLANE_FIRE_END].vol);
        }
        else
        {
            audio.voices[0].active = false;
            if (wloop == &bank.sfx_shoot_loop)
                play_clip(audio, bank.sfx_shoot, 0.18f * WEAPON_SFX_GAIN); // player_default_fire_start
            if (wloop)
                audio_set_shoot_loop_unlocked(&audio, wloop, true, wloop_vol);
            s_wloop = wloop;
        }
        prev_shoot = is_shooting;
    }
    weapon_sfx_play(audio, wsfx & 0xFFFFu);
    if (lock && audio.dev)
        SDL_UnlockAudioDevice(audio.dev);
    // Forest Follies: forest_enemies_tick avanza tambien el estado visual de los enemigos (una vez por tick)
    if (state.level_id == LEVEL_FOREST)
        play_forest_sfx(audio, bank, forest_enemies_tick(state));
    if (state.level_id == LEVEL_TREE)
    {
        uint32_t loops = 0;
        const uint32_t ts = tree_enemies_tick(state, &loops);
        play_tree_sfx(audio, bank, ts, loops);
    }

    play_super_beam_sfx(audio, bank, state, dt);
    if (state.level_id == LEVEL_MAUSOLEUM)
        mausoleum_tick_audio(audio, state, 1.0f);
    if (state.level_id == LEVEL_DICE_GATE)
        dice_gate_tick_audio(audio, state, 1.0f);

    const bool is_rg = (state.level_id == LEVEL_FOREST || state.level_id == LEVEL_TREE);
    const bool skip_announcer = (is_rg || state.level_id == LEVEL_MAUSOLEUM || state.level_id == LEVEL_SHMUP_TUTORIAL
                                 || state.level_id == LEVEL_DICE_GATE);

    // Level.startBattle_cr: "Ready?" en 0.4s y "Wallop!" justo al pasar a INTRO_STATE_SPAWN.
    if (!skip_announcer && !intro.ready && (state.intro_state != INTRO_STATE_BATTLE || state.intro_timer >= INTRO_ANNOUNCE_READY))
    {
        intro.ready = true;
        g_sfx_variant = (uint32_t)(state.rng ^ (uint32_t)SDL_GetPerformanceCounter());
        if (audio.dev)
            SDL_LockAudioDevice(audio.dev);
        play_variant(audio, bank.sfx_announcer_ready, 5, 0.36f); // 0.75 * Announcer(-7dB)
        if (audio.dev)
            SDL_UnlockAudioDevice(audio.dev);
    }
    if (!skip_announcer && !intro.begin && state.intro_state != INTRO_STATE_BATTLE)
    {
        intro.begin = true;
        g_sfx_variant = (uint32_t)((state.rng >> 3) ^ (uint32_t)SDL_GetPerformanceCounter());
        if (audio.dev)
            SDL_LockAudioDevice(audio.dev);
        play_variant(audio, bank.sfx_announcer_begin, 5, 0.36f); // 0.75 * Announcer(-7dB)
        if (audio.dev)
            SDL_UnlockAudioDevice(audio.dev);
    }

    sync_ambient_loops(audio, bank, state, intro);

    // PlatformingLevelEnd.win_cr: Run & Gun reproduce "BRAVO!" al cruzar EXIT_X; jefes reproducen KNOCKOUT!.
    if (is_rg)
    {
        if (!ko.active && platforming_exit_time(&state) >= 0.0f)
        {
            ko.active = true;
            ko.sting_played = true;
            g_sfx_variant = (uint32_t)(state.rng ^ (uint32_t)SDL_GetPerformanceCounter());
            if (audio.dev)
                SDL_LockAudioDevice(audio.dev);
            play_variant(audio, bank.sfx_bravo, 4, 0.50f);
            if (audio.dev)
                SDL_UnlockAudioDevice(audio.dev);
        }
    }
    else if (!ko.active && state.level_id != LEVEL_MAUSOLEUM && state.level_id != LEVEL_SHMUP_TUTORIAL
             && state.level_id != LEVEL_DICE_GATE && (state.level_won || (flags & SFX_KNOCKOUT)))
    {
        ko.active = true;
        ko.timer = 0.0f;
        ko.sting_played = false;
        if (audio.dev)
            SDL_LockAudioDevice(audio.dev);
        play_clip(audio, bank.sfx_ko_voice, 0.45f); // 1.00 * Announcer(-7dB)
        if (audio.dev)
            SDL_UnlockAudioDevice(audio.dev);
    }
    if (ko.active && !ko.sting_played)
    {
        ko.timer += dt;
        if (ko.timer >= 1.4f)
        {
            ko.sting_played = true;
            if (audio.dev)
                SDL_LockAudioDevice(audio.dev);
            play_clip(audio, bank.sfx_defeat_sting, 0.39f); // 0.75 * Music_Sting(-5.7dB)
            if (audio.dev)
                SDL_UnlockAudioDevice(audio.dev);
        }
    }
}
