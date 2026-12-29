//! El modo entero por la FFI, como lo hara la plataforma. Al jefe se le pega por los enganches de siempre.
use super::*;
use crate::levels::boss::test_state;
use crate::levels::dice_palace::run::{beat, play_board};
use std::boxed::Box;
use std::vec::Vec;

const DT: f32 = 1.0 / 60.0;
const IDLE: InputState = unsafe { core::mem::zeroed() };

fn init_level(s: &mut GameState, level: u8, seed: u32) {
    let init: extern "C" fn(*mut GameState, u32) = match level {
        LEVEL_VEGGIES => crate::game_init,
        LEVEL_SLIME => crate::game_init_slime,
        LEVEL_BLIMP => crate::game_init_blimp,
        LEVEL_FLOWER => crate::game_init_flower,
        LEVEL_FROGS => crate::game_init_frogs,
        LEVEL_BARONESS => crate::game_init_baroness,
        LEVEL_DJIMMI => crate::game_init_djimmi,
        LEVEL_CLOWN => crate::game_init_clown,
        LEVEL_GRIM => crate::game_init_grim,
        LEVEL_WALLY => crate::game_init_wally,
        LEVEL_BEE => crate::game_init_bee,
        LEVEL_PIRATE => crate::game_init_pirate,
        LEVEL_SALLY => crate::game_init_sally,
        LEVEL_MOUSE => crate::game_init_mouse,
        LEVEL_ROBOT => crate::game_init_robot,
        LEVEL_MERMAID => crate::game_init_mermaid,
        LEVEL_TRAIN => crate::game_init_train,
        LEVEL_DEVIL => crate::game_init_devil,
        _ => {
            assert_eq!(crate::game_init_dice(s, level, seed), 1, "nivel {level}");
            return;
        }
    };
    init(s, seed);
}

/// Carga lo que pide `rush_level`, con el amuleto puesto antes de `rush_enter`.
fn open(run: &mut RushRun, charm: u8, seed: u32) -> Box<GameState> {
    let mut s = test_state(seed);
    init_level(&mut s, rush_level(run), seed);
    assert_eq!(s.level_id, rush_level(run), "se cargo otro nivel");
    crate::game_set_difficulty(&mut *s, run.difficulty);
    crate::game_set_weapon(&mut *s, WEAPON_PEASHOT, WEAPON_NONE);
    crate::game_set_charm(&mut *s, charm);
    rush_enter(&mut *s, run);
    s
}

fn new_run(mode: u8, difficulty: u8) -> RushRun {
    let mut run = RushRun::new(0, 0, 0);
    rush_reset(&mut run, mode, difficulty, 7);
    run
}

/// Final de una pelea sin jugarla: `hp` y cartas con las que acaba el jugador.
fn finish(s: &mut GameState, run: &mut RushRun, hp: i32, meter: f32, time: f32) -> u8 {
    (s.hp, s.super_meter, s.fight_time) = (hp, meter, time);
    s.level_won = hp > 0;
    rush_leave(s, run)
}

fn levels_of(mode: u8) -> Vec<u8> {
    let mut out = [0; RUSH_MAX_BOSSES];
    let n = rush_route(mode, out.as_mut_ptr(), out.len() as u32) as usize;
    out[..n].to_vec()
}

#[test]
fn each_isle_has_its_bosses_and_the_long_one_has_them_all() {
    assert_eq!([0, 1, 2, 3].map(|m| levels_of(m).len()), [5, 5, 7, 19]);
    let isles: Vec<u8> = (0..3).flat_map(levels_of).collect();
    let all = levels_of(RUSH_ALL);
    assert_eq!(all[..17], isles[..]);
    assert_eq!(all[17..], [LEVEL_KING_DICE, LEVEL_DEVIL]);
    assert!(!all.iter().any(|&l| crate::levels::is_platforming(l)), "sin run and gun");
    assert_eq!(rush_route(RUSH_ALL, core::ptr::null_mut(), 0), 19, "solo contar");
}

#[test]
fn health_and_cards_travel_into_every_boss_and_reach_its_own_counter() {
    let mut run = new_run(RUSH_ALL, DIFF_NORMAL);
    for (i, level) in levels_of(RUSH_ALL).into_iter().enumerate() {
        let mut s = open(&mut run, CHARM_NONE, 3);
        assert_eq!((run.boss as usize, s.level_id), (i, level));
        // un golpe antes: con 2 vidas y 23 de cartas en cada jefe, tambien en avion y tras un cuadro de juego
        let want = if i == 0 { (3, 0.0) } else { (2 + run.extra_life as i32, 23.0) };
        assert_eq!((s.hp, s.super_meter), want, "nivel {level}");
        for _ in 0..240 {
            crate::game_update(&mut *s, &IDLE, DT);
        }
        assert_eq!(s.hp, want.0, "nivel {level}: la vida cambia sola");
        let won = finish(&mut s, &mut run, 2, 23.0, 60.0);
        assert_eq!(won, if i == 18 { RUSH_WON } else { RUSH_NEXT }, "nivel {level}");
    }
    assert_eq!(rush_level(&run), RUSH_NO_LEVEL);
    assert_eq!(run.splits, [60.0; RUSH_MAX_BOSSES]);
    assert_eq!(run.hits, 1 + 3, "el primer golpe y las tres vidas de regalo");
}

#[test]
fn only_a_new_isle_gives_a_life_and_never_past_what_the_hud_draws() {
    let mut run = new_run(RUSH_ALL, DIFF_NORMAL);
    let (mut gifts, mut hp) = (Vec::new(), 3);
    while rush_level(&run) != RUSH_NO_LEVEL {
        let mut s = open(&mut run, CHARM_NONE, 5);
        hp += run.extra_life as i32;
        if run.extra_life {
            gifts.push(s.level_id);
        }
        assert_eq!(s.hp, hp);
        finish(&mut s, &mut run, hp, 0.0, 1.0);
    }
    assert_eq!(gifts, [LEVEL_BARONESS, LEVEL_BEE, LEVEL_KING_DICE]);
    assert_eq!((run.status, run.hp), (RUSH_WON, 6));

    let mut run = new_run(RUSH_ALL, DIFF_NORMAL);
    for _ in 0..5 {
        finish(&mut open(&mut run, CHARM_NONE, 5), &mut run, 9, 0.0, 1.0);
    }
    assert_eq!((run.hp, run.extra_life), (9, false));

    for mode in RUSH_ISLE_1..=RUSH_ISLE_3 {
        let mut run = new_run(mode, DIFF_NORMAL);
        while rush_level(&run) != RUSH_NO_LEVEL {
            let mut s = open(&mut run, CHARM_NONE, 5);
            assert!(s.hp == 3 && !run.extra_life);
            finish(&mut s, &mut run, 3, 0.0, 1.0);
        }
        assert_eq!(run.status, RUSH_WON);
    }
}

#[test]
fn a_heart_charm_counts_once_not_on_every_boss() {
    let mut run = new_run(RUSH_ISLE_2, DIFF_NORMAL);
    let mut s = open(&mut run, CHARM_HEALTH_UP_1, 5);
    assert_eq!(s.hp, 4);
    finish(&mut s, &mut run, 2, 0.0, 1.0);
    assert_eq!(open(&mut run, CHARM_HEALTH_UP_1, 5).hp, 2);
}

#[test]
fn a_fight_is_counted_once_however_often_it_is_asked() {
    let mut run = new_run(RUSH_ISLE_1, DIFF_NORMAL);
    let mut s = open(&mut run, CHARM_NONE, 5);
    assert_eq!(rush_leave(&*s, &mut run), RUSH_PLAYING);
    (s.parries_count, s.super_used) = (3, 1);
    for _ in 0..5 {
        assert_eq!(finish(&mut s, &mut run, 3, 10.0, 80.0), RUSH_NEXT);
    }
    assert_eq!((run.boss, run.splits[0], run.parries, run.supers), (1, 80.0, 3, 1));
}

#[test]
fn dying_ends_the_run_and_a_retry_starts_over() {
    let mut run = new_run(RUSH_ISLE_1, DIFF_HARD);
    finish(&mut open(&mut run, CHARM_NONE, 5), &mut run, 1, 30.0, 40.0);
    let mut s = open(&mut run, CHARM_NONE, 5);
    assert_eq!(finish(&mut s, &mut run, 0, 30.0, 12.0), RUSH_LOST);
    assert_eq!((rush_level(&run), run.boss, run.hits), (RUSH_NO_LEVEL, 1, 3));
    rush_reset(&mut run, RUSH_ISLE_1, DIFF_HARD, 9);
    let s = open(&mut run, CHARM_NONE, 5);
    assert_eq!((s.level_id, s.hp, s.super_meter, s.difficulty), (LEVEL_VEGGIES, 3, 0.0, DIFF_HARD));
}

#[test]
fn king_dice_is_one_boss_with_his_board_and_minibosses() {
    let mut run = RushRun { boss: 17, hp: 2, super_meter: 20.0, ..new_run(RUSH_ALL, DIFF_NORMAL) };
    let s = open(&mut run, CHARM_NONE, 5);
    assert_eq!((s.level_id, s.hp, s.super_meter), (LEVEL_KING_DICE, 2, 20.0));
    assert!(!dice_palace::skips_player_intro(&s), "la primera vez saluda");
    assert_eq!(rush_leave(&*s, &mut run), RUSH_PLAYING, "aun no toca ninguna casilla");
    for (i, level) in [LEVEL_DICE_HORSE, LEVEL_DICE_BOOZE].into_iter().enumerate() {
        // lo que deja el tablero cuando el dado cae en una casilla
        (run.inside, run.mini, run.status) = (false, level, RUSH_NEXT);
        (run.hub.hp, run.hub.super_meter) = (run.hp, run.super_meter);
        let mut m = open(&mut run, CHARM_NONE, 5);
        assert_eq!((m.level_id, m.hp), (level, 2 - i as i32));
        assert_eq!(finish(&mut m, &mut run, 1, 20.0, 30.0), RUSH_NEXT);
        assert_eq!((rush_level(&run), run.boss), (LEVEL_KING_DICE, 17), "de vuelta al tablero");
        let s = open(&mut run, CHARM_NONE, 5);
        assert!(s.hp == 1 && dice_palace::skips_player_intro(&s));
    }
    let mut s = open(&mut run, CHARM_NONE, 5);
    assert_eq!(finish(&mut s, &mut run, 1, 0.0, 50.0), RUSH_NEXT);
    assert_eq!((rush_level(&run), run.splits[17]), (LEVEL_DEVIL, 110.0));
}

/// Con dos vidas el novio de Sally celebraba en el primer cuadro un golpe que no hubo.
#[test]
fn sally_does_not_mistake_a_low_health_entry_for_a_hit() {
    let church = |hp: i32| {
        let mut run = RushRun { boss: 2, hp: hp as u8, ..new_run(RUSH_ISLE_3, DIFF_NORMAL) };
        let mut s = open(&mut run, CHARM_NONE, 5);
        for _ in 0..420 {
            s.invuln_timer = 1.0;
            crate::game_update(&mut *s, &IDLE, DT);
        }
        s.level_data
    };
    // Lo unico que puede cambiar entre entrar con 3 y con 2 es el propio contador.
    let differ = church(3).iter().zip(church(2).iter()).filter(|(a, b)| a != b).count();
    assert!(differ <= 1, "{differ} palabras distintas");
}

/// Golpea lo que haya en pantalla como una bala: primero toca y luego lastima (cada jefe recuerda que le tocaron).
fn sweep(s: &mut GameState) {
    let h = crate::levels::hooks(s.level_id).unwrap();
    for i in 0..15 * 9 {
        let (x, y) = ((i % 15 - 7) as f32 * 90.0, (i / 15 - 4) as f32 * 90.0);
        if !s.level_won && (h.circle_hits)(s, x, y, 30.0) && (h.target_damageable)(s) {
            (h.apply_damage)(s, 4.0);
        }
    }
}

/// `set_start_hp` solo actua antes de empezar; aqui repone la vida a media pelea.
fn refill(s: &mut GameState, hp: i32) {
    let clocks = (s.world_time, s.fight_time);
    (s.world_time, s.fight_time) = (0.0, 0.0);
    set_start_hp(s, hp);
    (s.world_time, s.fight_time) = clocks;
}

/// No caen con el jugador quieto (parrys a mitad de la pelea, el hoyo del Diablo): se juega el principio y se dan por ganados.
const NEED_A_PLAYER: [u8; 3] = [LEVEL_FROGS, LEVEL_TRAIN, LEVEL_DEVIL];

/// Pelea hasta el K.O. sin que el jugador pierda vida. Papas, Goopy y el Diablo no usan `hooks`: ahi van balas de verdad.
fn knock_out(s: &mut GameState, hp: i32) {
    if dice_palace::is_palace(s.level_id) {
        return beat(s, hp);
    }
    for _ in 0..60 * 240 {
        if s.level_won {
            return;
        }
        s.level_won = NEED_A_PLAYER.contains(&s.level_id) && s.fight_time > 5.0;
        s.invuln_timer = 1.0;
        refill(s, hp); // el avion no mira `invuln_timer`
        if s.intro_state == INTRO_STATE_FIGHT {
            match crate::levels::hooks(s.level_id) {
                Some(_) => sweep(s),
                None => s.bullets[0] = Bullet { active: true, x: s.enemy.x, y: s.enemy.y, vx: 0.0, vy: 0.0 },
            }
        }
        crate::game_update(s, &IDLE, DT);
    }
    panic!("nivel {}: no cae (fase {}, vida {})", s.level_id, s.enemy.phase, s.enemy.hp);
}

#[test]
fn the_long_rush_can_be_played_from_the_first_boss_to_the_last_knockout() {
    let mut run = new_run(RUSH_ALL, DIFF_NORMAL);
    let mut seen = Vec::new();
    for load in 0..60 {
        let mut s = open(&mut run, CHARM_NONE, 11 + load);
        let hp = s.hp;
        if seen.last() != Some(&s.level_id) {
            seen.push(s.level_id);
        }
        if s.level_id == LEVEL_KING_DICE {
            play_board(&mut s, 1 + (load % 3) as u8);
        }
        if crate::dice_hub_next(&*s) == 0 {
            assert_eq!(rush_leave(&*s, &mut run), RUSH_PLAYING, "nivel {}: acabo antes de tiempo", s.level_id);
            knock_out(&mut s, hp);
        }
        match rush_leave(&*s, &mut run) {
            RUSH_NEXT => assert!(run.hp as i32 >= hp, "nivel {}: pierde vida en el camino", s.level_id),
            end => {
                assert_eq!((end, s.level_id), (RUSH_WON, LEVEL_DEVIL));
                break;
            }
        }
    }
    let bosses: Vec<u8> = seen.iter().copied().filter(|&l| l < LEVEL_DICE_BOOZE).collect();
    let mut firsts = bosses.clone();
    firsts.dedup();
    assert_eq!(firsts, levels_of(RUSH_ALL), "{seen:?}");
    assert!(seen.iter().filter(|&&l| l >= LEVEL_DICE_BOOZE).count() >= 3, "sin minijefes: {seen:?}");
    assert!(run.splits.iter().all(|&t| t > 0.0), "{:?}", run.splits);
    assert_eq!(run.hits, 0);
}

/// `shared/ffi_rush.h` repite la medida y los valores de aqui.
#[test]
fn the_cpp_header_matches() {
    let header = include_str!("../../../shared/ffi_rush.h");
    let has = |text: std::string::String| assert!(header.contains(&text), "falta en ffi_rush.h: {text}");
    has(std::format!("sizeof(RushRun) == {}", core::mem::size_of::<RushRun>()));
    has(std::format!("offsetof(RushRun, hub) == {}", core::mem::offset_of!(RushRun, hub)));
    has(std::format!("offsetof(RushRun, mode) == {}", core::mem::offset_of!(RushRun, mode)));
    has(std::format!("offsetof(RushRun, extra_life) == {}", core::mem::offset_of!(RushRun, extra_life)));
    has(std::format!("RUSH_MAX_BOSSES = {RUSH_MAX_BOSSES};"));
    let bytes = [
        ("ISLE_1", RUSH_ISLE_1),
        ("ISLE_2", RUSH_ISLE_2),
        ("ISLE_3", RUSH_ISLE_3),
        ("ALL", RUSH_ALL),
        ("PLAYING", RUSH_PLAYING),
        ("NEXT", RUSH_NEXT),
        ("WON", RUSH_WON),
        ("LOST", RUSH_LOST),
    ];
    bytes.iter().for_each(|(name, v)| has(std::format!("uint8_t RUSH_{name} = {v};")));
}
