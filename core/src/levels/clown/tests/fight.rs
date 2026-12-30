use super::*;

/// Dispara sin soltar apuntando a Beppi, y salta de vez en cuando.
fn bot(s: &GameState, n: usize) -> InputState {
    let (dx, dy) = (s.enemy.x - s.x, s.enemy.y - s.y - 60.0);
    let side = if dx.abs() < 120.0 { 0 } else { dx.signum() as i8 };
    let up = (dy > 90.0 && (side == 0 || dy > dx.abs() * 0.4)) as i8;
    InputState { shoot_held: true, lock_held: n % 90 < 60, ..pad(side, up, n % 90 == 70) }
}

/// Lo que se fue viendo en una pelea.
#[derive(Default, Debug, PartialEq)]
struct Log {
    /// Cuadro en que empezo cada fase.
    stages: Vec<usize>,
    won_at: usize,
    kinds: u32,
    hash: u64,
}

/// Una pelea entera con `game_update`: motor real del jugador, balas y combate. El jugador no se muere.
fn fight(difficulty: u8, seed: u32) -> (Box<GameState>, Log) {
    let mut s = start(difficulty, seed);
    let mut log = Log { stages: std::vec![0], ..Log::default() };
    let mut low = false;
    for n in 1..60 * 60 * 8 {
        s.hp = 3;
        let input = bot(&s, n);
        crate::game_update(&mut *s, &input, DT);
        let v = view(&s);
        assert!(s.x.is_finite() && s.y.is_finite() && v.x.is_finite() && v.y.is_finite());
        // al aterrizar el motor deja los pies donde cayeron y los pone en el suelo al cuadro siguiente
        assert!(s.y >= FLOOR - 0.01 || !low, "bajo el suelo: {}", s.y);
        low = s.y < FLOOR - 0.01;
        assert!(s.x >= X_BOUNDS.0 && s.x <= X_BOUNDS.1);
        assert!((v.n_pieces as usize) < v.pieces.len());
        for p in v.pieces() {
            assert!(p.x.is_finite() && p.y.is_finite());
            log.kinds |= 1 << p.kind as u32;
        }
        let g = game_ref(&s);
        assert!(g.ducks.used() < N_DUCKS && g.mobs.used() < N_MOBS, "{} {}", g.ducks.used(), g.mobs.used());
        assert!(g.shots.used() < N_SHOTS && g.gold.used() < N_GOLD, "{} {}", g.shots.used(), g.gold.used());
        if v.stage as usize == log.stages.len() {
            log.stages.push(n);
        }
        for f in [s.x, s.y, v.hp, v.x, v.y, v.pieces.iter().map(|p| p.x + p.y).sum()] {
            log.hash = (log.hash ^ f.to_bits() as u64).wrapping_mul(0x100_0000_01b3);
        }
        if s.level_won {
            log.won_at = n;
            return (s, log);
        }
    }
    panic!("no termino: fase {} con {} de vida", s.enemy.phase, s.enemy.hp);
}

const COMMON: [PieceKind; 5] =
    [PieceKind::Boss, PieceKind::Duck, PieceKind::Dog, PieceKind::GreenShoe, PieceKind::GoldShoe];
const COASTER: [PieceKind; 3] = [PieceKind::TrainCar, PieceKind::TrainRider, PieceKind::TrainEngine];
const LAST: [PieceKind; 3] = [PieceKind::Seat, PieceKind::Penguin, PieceKind::Baseball];

#[test]
fn regular_and_expert_go_through_the_four_phases() {
    for difficulty in [DIFF_NORMAL, DIFF_HARD] {
        let mut kinds = 0;
        for seed in 11..17 {
            let (s, log) = fight(difficulty, seed);
            assert_eq!(log.stages.len(), 4, "{log:?}");
            assert_eq!((s.enemy.hp, s.enemy.alive, s.enemy.phase), (0.0, false, 3));
            assert!(s.sfx_flags & SFX_KNOCKOUT != 0 && death_progress(&s) == 1.0);
            kinds |= log.kinds;
        }
        for k in COMMON.iter().chain(&COASTER).chain(&LAST) {
            assert!(kinds >> *k as u32 & 1 == 1, "nunca salio {k:?}");
        }
    }
}

#[test]
fn simple_ends_with_the_horse() {
    let (s, log) = fight(DIFF_EASY, 13);
    assert_eq!(log.stages.len(), 3, "{log:?}");
    assert_eq!((s.enemy.hp, s.enemy.max_hp, s.enemy.phase), (0.0, 1200.0, 2));
    assert!(COMMON.iter().all(|k| log.kinds >> *k as u32 & 1 == 1));
    assert!(COASTER.iter().chain(&LAST).all(|k| log.kinds >> *k as u32 & 1 == 0), "ni tren ni carrusel");
    // y despues del K.O. no aparece la fase 4
    let mut s = s;
    play(&mut s, 60 * 5, &pad(0, 0, false));
    assert!(game(&mut s).stage == HORSE && game(&mut s).life.ko_finished());
}

#[test]
fn the_same_seed_gives_the_same_fight() {
    let (a, b, c) = (fight(DIFF_NORMAL, 21).1, fight(DIFF_NORMAL, 21).1, fight(DIFF_NORMAL, 22).1);
    assert_eq!(a, b);
    assert_ne!(a.hash, c.hash);
}

#[test]
fn a_huge_hit_never_skips_a_phase() {
    for difficulty in 0..3 {
        let mut s = start(difficulty, 7);
        let last = game(&mut s).last_stage();
        for stage in 0..last {
            while game(&mut s).stage != stage || game(&mut s).exit > 0.0 {
                update(&mut s, DT);
            }
            apply_damage(&mut s, 1e6);
            apply_damage(&mut s, 1e6);
            assert!(!s.level_won && s.enemy.hp > 0.0 && game(&mut s).life.phase == stage + 1);
        }
        while game(&mut s).stage != last {
            update(&mut s, DT);
        }
        apply_damage(&mut s, 1e6);
        assert!(s.level_won && s.enemy.hp == 0.0);
    }
}

#[test]
fn the_knockout_clears_the_arena_and_explodes() {
    let mut s = at_stage(DIFF_NORMAL, SWING, 3);
    let g = game(&mut s);
    g.train.call(SWING);
    while game(&mut s).live_mobs().count() < 2 {
        update(&mut s, DT);
    }
    // el jugador va en un columpio
    let i = (0..N_SEATS).find(|i| game(&mut s).seat(*i).is_some_and(|p| p.x.abs() < 300.0)).unwrap();
    let p = game(&mut s).seats[i];
    (s.x, s.y, s.ground_y, s.grounded, s.hp) = (p.x, p.top_y(), p.top_y(), true, 3);
    s.sfx_flags = 0;
    let ball = Proj { kind: 1, tag: BALL, x: -300.0, y: -100.0, vx: 500.0, r: 27.0, ..Proj::default() };
    game(&mut s).shots.clear();
    game(&mut s).shots.add(ball);
    assert!(circle_hits(&mut s, -10.0, 120.0, 5.0) && game(&mut s).target == Target::Boss);
    apply_damage(&mut s, 1e6);
    assert!(s.level_won && !s.enemy.alive && s.sfx_flags & SFX_KNOCKOUT != 0);
    assert!(game(&mut s).mobs.used() == 0 && !vulnerable(&s) && !circle_hits(&mut s, -10.0, 120.0, 5.0));
    let x = s.x;
    for _ in 0..60 {
        update(&mut s, DT);
        platforms_before_player(&mut s);
    }
    assert!(close(s.x - x, 600.0, 11.0) && s.grounded, "el columpio lo sigue llevando, al doble: {}", s.x - x);
    // los pinguinos caen con el, pero la pelota que ya volaba sigue (Steam 4398..4530)
    assert!(close(game(&mut s).shots[0].x, 200.0, 10.0), "{:?}", game(&mut s).shots[0]);
    for _ in 0..60 * 3 {
        update(&mut s, DT);
    }
    assert!(game(&mut s).life.ko_finished() && s.hp == 3);
}

#[test]
fn difficulty_and_view_cross_the_ffi() {
    let mut s = test_state(1);
    let mut v = core::mem::MaybeUninit::<ClownView>::uninit();
    assert_eq!(crate::clown_view(&*s, v.as_mut_ptr()), 0, "otro nivel");
    crate::game_init_clown(core::ptr::null_mut(), 1);
    crate::game_init_clown(&mut *s, 1);
    assert_eq!(crate::clown_view(core::ptr::null(), v.as_mut_ptr()), 0);
    assert_eq!(crate::clown_view(&*s, core::ptr::null_mut()), 0);
    for (difficulty, hp, phases) in [(DIFF_EASY, 1200.0, 3), (DIFF_NORMAL, 1550.0, 4), (DIFF_HARD, 1850.0, 4)] {
        crate::game_set_difficulty(&mut *s, difficulty);
        assert_eq!((s.enemy.hp, s.enemy.max_hp, game(&mut s).life.n_phases), (hp, hp, phases));
        assert_eq!(crate::clown_view(&*s, v.as_mut_ptr()), 1);
        let v = unsafe { v.assume_init_ref() };
        assert_eq!((v.difficulty, v.hp, v.stage, v.dead, v.vulnerable), (difficulty, hp, CAR, false, true));
        assert_eq!(v.pieces().len(), 2);
    }
    assert!(size_of::<ClownState>() <= crate::levels::LEVEL_WORDS * 8);
    std::println!("ClownState: {} B, ClownView: {} B", size_of::<ClownState>(), size_of::<ClownView>());
}

#[test]
fn the_intro_waits_for_the_cards() {
    let mut s = test_state(1);
    crate::game_init_clown(&mut *s, 1);
    s.intro_state = INTRO_STATE_BATTLE;
    let x = s.enemy.x;
    update_intro(&mut s, 1.0);
    assert_eq!(s.enemy.x, x);
    s.intro_state = INTRO_STATE_SPAWN;
    for _ in 0..30 {
        update_intro(&mut s, DT);
    }
    assert!(!pieces(&s, PieceKind::Duck).is_empty());
    s.x = 300.0;
    assert_eq!(camera_target(&s), 40.0);
}

#[test]
fn only_the_head_and_the_horse_explode_on_their_way_out() {
    // (LevelBossDeathExploder) una cada 0.3 s, hasta el final de la salida o hasta que el caballo baja
    for (stage, bursts) in [(CAR, 0..=0), (BALLOON, 11..=12), (HORSE, 26..=27)] {
        let mut s = at_stage(DIFF_NORMAL, stage, 4);
        let rng = s.rng;
        s.vfx.iter_mut().for_each(|v| v.active = false);
        game(&mut s).start_exit();
        let mut n = 0;
        while game(&mut s).stage == stage {
            let mut g = *game(&mut s);
            g.step_exit(DT, &mut 1);
            g.step_bursts(&mut s, DT);
            *game(&mut s) = g;
            n += s.vfx.iter().filter(|v| v.active && v.kind == VFX_BOSS_EXPLO).count();
            s.vfx.iter_mut().for_each(|v| v.active = false);
        }
        assert!(bursts.contains(&n), "fase {stage}: {n}");
        assert_eq!(s.rng, rng, "no toca el azar de la pelea");
    }
}
