// Reglas del modo 1 HP y su guardado, con el codigo real de shared/. Uso en run.sh.
#include "challenge_mode.h"
#include <cstdio>
#include <cstring>
#include <vector>

static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::printf("FALLA %s:%d  %s\n", __FILE__, __LINE__, #c); ++failures; } } while (0)

static std::vector<unsigned char> slurp()
{
    std::vector<unsigned char> v(4096);
    FILE *f = std::fopen("build/saves.dat", "rb");
    v.resize(f ? std::fread(v.data(), 1, v.size(), f) : 0);
    if (f) std::fclose(f);
    return v;
}
static void spit(const std::vector<unsigned char> &v)
{
    FILE *f = std::fopen("build/saves.dat", "wb");
    std::fwrite(v.data(), 1, v.size(), f);
    std::fclose(f);
}

// Una partida a media isla 1, con compras.
static void play_isle1(SaveSlot &s, SlotProgress &p)
{
    s.used = true;
    p.map_flags = MAP_FLAG_KETTLE_INTRO | MAP_FLAG_TUT_DONE | MAP_FLAG_TUT_COIN;
    p.owned_weapons = 1;
    p.coins = 7;
    p.owned_charms = 2;
    p.equipped_charm = 1;
    slot_set_shots(p, 0, 2);
    record_root_pack_win(s, p, 9, 100);
    record_slime_win(s, p, 10, 90);
    profile_set_map_position(p, 12.5f, -3.25f);
}

static void rules()
{
    ChallengeSlot c{};
    const uint8_t boss = LEVEL_SLIME, run = LEVEL_FOREST, other = LEVEL_MAUSOLEUM;
    for (uint8_t mode = 0; mode < CHALLENGE_MODES; ++mode)
    {
        CHECK(challenge_one_hp(mode, boss) == (mode != CHALLENGE_OFF));
        CHECK(challenge_one_hp(mode, run) == (mode == CHALLENGE_ISLE));
        for (uint8_t level : {LEVEL_MAUSOLEUM, LEVEL_SHMUP_TUTORIAL, LEVEL_DICE_GATE})
            CHECK(!challenge_one_hp(mode, level));
        challenge_begin(c, mode);
        CHECK(challenge_death(c, other) == ChallengeDeath::Retry);
    }
    CHECK(!challenge_one_hp(200, boss)); // un modo desconocido es una partida normal
    challenge_begin(c, CHALLENGE_BOSS);
    CHECK(challenge_death(c, boss) == ChallengeDeath::Retry);
    challenge_begin(c, CHALLENGE_RUN);
    CHECK(challenge_death(c, boss) == ChallengeDeath::BackToStart && challenge_death(c, run) == ChallengeDeath::Retry);
    challenge_begin(c, CHALLENGE_ISLE);
    CHECK(challenge_death(c, boss) == ChallengeDeath::BackToStart); // isla 1: repetirla es empezar de cero
    c.checkpoint_world = 2;
    CHECK(challenge_death(c, boss) == ChallengeDeath::BackToIsle && challenge_death(c, run) == ChallengeDeath::BackToIsle);
}

static void by_boss()
{
    SaveSlot s{};
    SlotProgress p{};
    ChallengeSlot c{};
    challenge_begin(c, CHALLENGE_BOSS);
    play_isle1(s, p);
    const SlotProgress before = p;
    CHECK(challenge_apply_death(c, s, p, LEVEL_FROGS) == ChallengeDeath::Retry);
    CHECK(!std::memcmp(&before, &p, sizeof p) && c.attempts == 0);
    profile_travel(s, p, 2);
    CHECK(!challenge_reach_isle(c, p) && c.checkpoint_world == 0);
}

static void by_isle()
{
    SaveSlot s{};
    SlotProgress p{};
    ChallengeSlot c{};
    challenge_begin(c, CHALLENGE_ISLE);
    play_isle1(s, p);
    p.death_count = 4;
    CHECK(challenge_apply_death(c, s, p, LEVEL_FROGS) == ChallengeDeath::BackToStart);
    CHECK(!p.root_pack_cleared && !p.slime_cleared && p.coins == 0 && !p.map_valid && s.used && s.percent == 0);
    CHECK(p.map_flags == (MAP_FLAG_KETTLE_INTRO | MAP_FLAG_TUT_DONE) && p.death_count == 4 && c.attempts == 1);

    // Otra vez, ahora hasta la isla 2.
    play_isle1(s, p);
    profile_travel(s, p, 2);
    CHECK(challenge_reach_isle(c, p) && c.checkpoint_world == 2);
    const uint16_t coins = p.coins;
    record_isle2_win(s, p, ISLE2_CLOWN, 10, 80, false, true);
    p.coins = 0;
    p.owned_charms = 6;
    profile_set_map_position(p, 40, 40);
    profile_travel(s, p, 1); // volver a la 1 y regresar no mueve el punto de control
    CHECK(!challenge_reach_isle(c, p));
    profile_travel(s, p, 2, true);
    CHECK(!challenge_reach_isle(c, p));
    CHECK(challenge_apply_death(c, s, p, LEVEL_CIRCUS) == ChallengeDeath::BackToIsle);
    CHECK(p.root_pack_cleared && p.slime_cleared && p.isle2.cleared == 0 && p.coins == coins && p.owned_charms == 2);
    CHECK(profile_map_world(p) == 2 && !p.isle2.map_valid && s.world == 2 && c.attempts == 2);
    CHECK(s.percent == compute_completion_percent(p));

    record_isle2_win(s, p, ISLE2_CLOWN, 10, 80, false, true);
    profile_travel(s, p, 3);
    CHECK(challenge_reach_isle(c, p) && c.checkpoint_world == 3);
    record_isle3_win(s, p, ISLE3_BEE, 10, 80, false, true);
    CHECK(challenge_apply_death(c, s, p, LEVEL_PIRATE) == ChallengeDeath::BackToIsle);
    CHECK(p.isle2.cleared == 1u << ISLE2_CLOWN && p.isle3.cleared == 0 && profile_map_world(p) == 3);
}

static void whole_game()
{
    SaveSlot s{};
    SlotProgress p{};
    ChallengeSlot c{};
    challenge_begin(c, CHALLENGE_RUN);
    play_isle1(s, p);
    s.is_mugman = true;
    profile_travel(s, p, 2);
    CHECK(!challenge_reach_isle(c, p));
    CHECK(challenge_apply_death(c, s, p, LEVEL_FOREST) == ChallengeDeath::Retry && p.root_pack_cleared);
    CHECK(challenge_apply_death(c, s, p, LEVEL_CLOWN) == ChallengeDeath::BackToStart);
    CHECK(!p.root_pack_cleared && profile_map_world(p) == 1 && s.used && s.is_mugman && c.mode == CHALLENGE_RUN);
}

static void saving()
{
    MenuState ms{};
    ProfileProgress pp{};
    ms.language = 1;
    ms.master_vol = 7;
    play_isle1(ms.slots[0], pp.slots[0]);
    CHECK(title_menu_save_profile(ms, pp));
    const auto normal = slurp();
    CHECK(normal.size() == 397 && normal[12] == 12); // sin el modo, el archivo de siempre

    // Ranura 1 normal, 2 por isla con punto de control y 3 por partida.
    challenge_begin(pp.challenge[1], CHALLENGE_ISLE);
    challenge_begin(pp.challenge[2], CHALLENGE_RUN);
    play_isle1(ms.slots[1], pp.slots[1]);
    ms.slots[2].used = true;
    pp.challenge[2].attempts = 300;
    profile_travel(ms.slots[1], pp.slots[1], 2);
    CHECK(challenge_reach_isle(pp.challenge[1], pp.slots[1]));
    record_isle2_win(ms.slots[1], pp.slots[1], ISLE2_GRIM, 11, 75, true, true);
    CHECK(title_menu_save_profile(ms, pp));
    const auto full = slurp();
    CHECK(full.size() == 806 && full[12] == 13);
    CHECK(!std::memcmp(full.data(), normal.data(), 4)); // la ranura normal no cambia

    MenuState m2{};
    ProfileProgress q{};
    CHECK(read_profile_file(m2, q, "build/saves.dat") == ProfileRead::Complete);
    CHECK(m2.language == 1 && m2.master_vol == 7);
    CHECK(q.challenge[0].mode == CHALLENGE_OFF && q.challenge[1].mode == CHALLENGE_ISLE && q.challenge[2].mode == CHALLENGE_RUN);
    CHECK(q.challenge[2].attempts == 300 && q.challenge[1].checkpoint_world == 2 && q.challenge[2].checkpoint_world == 0);
    CHECK(q.slots[0].root_pack_cleared && q.slots[0].best_slime_grade == 10 && q.slots[0].map_x_cm == 1250);
    CHECK(q.slots[1].isle2.cleared == 1u << ISLE2_GRIM);
    CHECK(challenge_apply_death(q.challenge[1], m2.slots[1], q.slots[1], LEVEL_CLOWN) == ChallengeDeath::BackToIsle);
    CHECK(q.slots[1].isle2.cleared == 0 && q.slots[1].best_slime_grade == 10 && q.slots[1].coins == 7);
    CHECK(q.slots[1].best_time_s[CHK_LVL_VEGGIES] == 100 && slot_shot_b(q.slots[1]) == 2);

    // Guardar lo leido da el mismo archivo.
    CHECK(read_profile_file(m2, q, "build/saves.dat") == ProfileRead::Complete && title_menu_save_profile(m2, q) && slurp() == full);

    // Cortado o con el punto de control roto: se rechaza y la consola usa el respaldo.
    auto bad = full;
    bad.pop_back();
    spit(bad);
    CHECK(read_profile_file(m2, q, "build/saves.dat") == ProfileRead::Invalid);
    bad = full;
    bad[397 + 12 + 12] = 99;
    spit(bad);
    CHECK(read_profile_file(m2, q, "build/saves.dat") == ProfileRead::Invalid);

    // Las partidas v12 de hoy se leen igual y al volver a guardar no cambian.
    spit(normal);
    CHECK(read_profile_file(m2, q, "build/saves.dat") == ProfileRead::Complete && q.challenge[1].mode == CHALLENGE_OFF);
    CHECK(title_menu_save_profile(m2, q) && slurp() == normal);

    // Borrar la unica ranura con el modo regresa al formato normal.
    challenge_begin(q.challenge[0], CHALLENGE_BOSS);
    CHECK(title_menu_save_profile(m2, q) && slurp().size() == 806);
    m2.slots[0] = {};
    q.slots[0] = {};
    challenge_begin(q.challenge[0], CHALLENGE_OFF);
    CHECK(title_menu_save_profile(m2, q) && slurp().size() == 397);
}

// v14: el infierno, con y sin modo 1 HP.
static void hell()
{
    MenuState ms{};
    ProfileProgress pp{};
    for (int i = 0; i < 2; ++i)
        play_isle1(ms.slots[i], pp.slots[i]);
    SaveSlot &s = ms.slots[0];
    SlotProgress &p = pp.slots[0];
    profile_travel(s, p, 3);
    profile_set_map_position(p, 10.55f, 10.92f);
    CHECK(title_menu_save_profile(ms, pp) && slurp().size() == 397 && !profile_isle_started(p, 4));

    profile_travel(s, p, 4);
    CHECK(profile_map_world(p) == 4 && s.world == 4 && profile_unlocked_gates(p) == 0 && !std::strcmp(profile_map_track(p), "world4"));
    p.map_flags |= MAP_FLAG_HIDDEN_COIN; // 8 % justo: asi no hay redondeos
    const int before = compute_completion_percent(p);
    CHECK(record_isle4_win(s, p, ISLE4_DICE, 11, 421, false) && !record_isle4_win(s, p, ISLE4_DICE, 11, 421, false));
    CHECK(profile_unlocked_gates(p) == 1 && compute_completion_percent(p) == before + 3);
    CHECK(record_isle4_win(s, p, ISLE4_DEVIL, 9, 200, true) && compute_completion_percent(p) == before + 3 + 4 + 8);
    const uint16_t coins = p.coins;
    profile_take_map_coin(p);
    CHECK(p.coins == coins + 1 && profile_map_coin_taken(p) && !p.isle3.hidden_coin);
    profile_set_map_position(p, 3.64f, -0.73f);
    s.percent = compute_completion_percent(p);
    CHECK(title_menu_save_profile(ms, pp));
    const auto normal = slurp();
    CHECK(normal.size() == 878 && normal[12] == 14);

    MenuState m2{};
    ProfileProgress q{};
    CHECK(read_profile_file(m2, q, "build/saves.dat") == ProfileRead::Complete);
    CHECK(profile_map_world(q.slots[0]) == 4 && profile_map_world(q.slots[1]) == 1 && m2.slots[0].world == 4);
    CHECK(q.slots[0].isle4.grade[ISLE4_DICE] == 11 && q.slots[0].isle4.best_time_s[ISLE4_DICE] == 421);
    CHECK(q.slots[0].isle4.expert == 1u << ISLE4_DEVIL && q.slots[0].isle4.cleared == 3 && q.slots[0].isle4.hidden_coin);
    CHECK(m2.slots[0].percent == compute_completion_percent(p) && q.challenge[0].mode == CHALLENGE_OFF);
    float x, y;
    CHECK(profile_map_position(q.slots[0], x, y) && x > 3.63f && x < 3.65f && y > -0.74f && y < -0.72f);
    CHECK(title_menu_save_profile(m2, q) && slurp() == normal);

    // De regreso, la isla 3 donde se dejo; y el infierno se recuerda.
    profile_travel(m2.slots[0], q.slots[0], 3);
    CHECK(profile_map_position(q.slots[0], x, y) && x > 10.5f && profile_isle_started(q.slots[0], 4));
    CHECK(title_menu_save_profile(m2, q) && read_profile_file(m2, q, "build/saves.dat") == ProfileRead::Complete);
    CHECK(profile_map_world(q.slots[0]) == 3 && q.slots[0].isle4.cleared == 3);

    // 1 HP por isla: el punto de control del infierno vuelve a su entrada, sin el Rey Dado.
    challenge_begin(pp.challenge[1], CHALLENGE_ISLE);
    profile_travel(ms.slots[1], pp.slots[1], 4);
    CHECK(challenge_reach_isle(pp.challenge[1], pp.slots[1]));
    record_isle4_win(ms.slots[1], pp.slots[1], ISLE4_DICE, 10, 500, false);
    CHECK(title_menu_save_profile(ms, pp) && slurp().size() == 878);
    CHECK(read_profile_file(m2, q, "build/saves.dat") == ProfileRead::Complete && q.challenge[1].checkpoint_world == 4);
    CHECK(challenge_apply_death(q.challenge[1], m2.slots[1], q.slots[1], LEVEL_DEVIL) == ChallengeDeath::BackToIsle);
    CHECK(profile_map_world(q.slots[1]) == 4 && q.slots[1].isle4.cleared == 0 && q.slots[1].best_slime_grade == 10);

    auto bad = normal;
    bad.pop_back();
    spit(bad);
    CHECK(read_profile_file(m2, q, "build/saves.dat") == ProfileRead::Invalid);
}

extern "C" void menu_set_unlocked_filters(uint8_t) {}

int main()
{
    rules();
    by_boss();
    by_isle();
    whole_game();
    saving();
    hell();
    std::printf(failures ? "%d fallas\n" : "modo 1 HP: todo bien\n", failures);
    return failures != 0;
}
