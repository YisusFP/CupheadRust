//! Calibracion contra Steam (dificultad Normal). Cada constante cita la traza `trace_flyinggenie_20261221_*`
//! y el cuadro donde se midio; las pruebas no abren archivos.
use super::steam_data::PLAYER_F424;
use super::*;
use crate::levels::common::{Minion, Proj};
use crate::levels::djimmi::consts::*;
use crate::levels::djimmi::objects::{Column, Mummy, Pyramid};
use crate::levels::djimmi::state::{DjimmiState, Stage};
use crate::levels::djimmi::{coffin, hits, pillars, shots, targets};
use crate::types::*;

fn near(got: (f32, f32), want: (f32, f32), tol: f32) {
    let ok = (got.0 - want.0).abs() <= tol && (got.1 - want.1).abs() <= tol;
    assert!(ok, "salio {got:?}, Steam {want:?}");
}

/// 213639: `chest_intro` en el cuadro 109 (213900: 108).
#[test]
fn chest_opens_on_the_steam_frame() {
    let mut st = fresh(DIFF_NORMAL);
    let mut frames = 0;
    while g(&mut st).stage == Stage::Intro && frames < 300 {
        frame(&mut st, &IDLE);
        frames += 1;
    }
    assert!((108..=110).contains(&frames), "cuadro {frames}");
}

/// 213639 f424 -> f520: gatito (MiniCat) persiguiendo al avion.
#[test]
fn mini_cat_homes_like_steam() {
    let mut st = fresh(DIFF_NORMAL);
    let s = g(&mut st);
    let k = shots::add(s, shots::T_MINI, false, (-480.72, -108.28), (MINI_SPEED, 0.0), MINI_R).unwrap();
    // persigue en los tres puntos siguientes (dura al menos 1.6 s)
    s.shots[k].bounces = 30;
    for i in 1..PLAYER_F424.len() {
        // el avion que ve el gatito es el del cuadro anterior en el .csv
        shots::update(s, PLAYER_F424[i - 1], DT);
        let want = match i {
            24 => (-401.1, -101.9),
            60 => (-296.2, -46.6),
            96 => (-249.7, 61.5),
            _ => continue,
        };
        near((s.shots[k].x, s.shots[k].y), want, 1.5);
    }
}

/// Momia `Classic` que nace en (527, `y`) con el sprite girado 3 grados: cuadros 6, 18, 30 y 42.
fn wave_matches(y: f32, want: [(f32, f32); 4]) {
    let mut st = fresh(DIFF_NORMAL);
    let s = g(&mut st);
    let (x, vx, vy) = (527.1, -399.45, -20.93);
    let body = Proj { kind: 1, x, y, vx, vy, r: MUMMY_BOX.3, ttl: 30.0, ..Default::default() };
    let m = Minion { alive: true, x, y, x0: x, y0: y, hp: 10.0, ..Default::default() };
    s.mummies.add(Mummy { m, body, kind: 0, pink: false });
    for f in 1..=42 {
        coffin::update_objects(s, (0.0, 0.0), DT);
        if f % 12 == 6 {
            let got = (s.mummies[0].m.x, s.mummies[0].m.y);
            near(got, want[f / 12], 2.5);
        }
    }
}

/// 213639 f3045: nace abajo y primero sube.
#[test]
fn low_mummy_waves_up_first() {
    wave_matches(-249.7, [(490.6, -244.7), (417.4, -234.7), (329.8, -255.2), (249.6, -260.0)]);
}

/// 213639 f3273: nace a media altura y primero baja.
#[test]
fn middle_mummy_waves_down_first() {
    wave_matches(49.7, [(487.8, 39.8), (409.4, 19.9), (327.8, 33.7), (247.9, 30.2)]);
}

/// Steam nunca marca una momia como parreable.
#[test]
fn no_mummy_is_pink() {
    assert_eq!(MUMMY_PINK_EVERY, 0);
}

/// 214216/214313/214623: radios y desfases de `FlyingGenie_Gem`; el desfase gira con la joya.
#[test]
fn gem_colliders_match_steam() {
    assert_eq!(GEM_SHAPES[4], (22.7, 10.0, 0.0));
    assert_eq!(GEM_SHAPES[0], (41.3, 4.5, 2.3));
    let up = Proj { vy: 100.0, bounces: 4, ..Default::default() };
    near(hits::gem_center(&up), (0.0, 10.0), 0.05);
}

/// 213639 f4138, f4260 y f4490: la caja del jefe durante la hipnosis, la transformacion y ya como marioneta.
#[test]
fn boss_box_follows_the_transformation() {
    let mut st = fresh(DIFF_NORMAL);
    let s = g(&mut st);
    let mut check = |stage: Stage, st: f32, at: (f32, f32), want: hits::Rect| {
        (s.stage, s.st, s.bx, s.by) = (stage, st, at.0, at.1);
        assert_eq!(hits::boss_box(s), Some(want));
    };
    check(Stage::Morph, 0.1, GENIE, (418.0, -27.0, 100.0, 200.0));
    check(Stage::Morph, 2.1, MORPH_POS, (382.0, 40.0, 75.0, 225.0));
    check(Stage::Marionette, 0.0, (373.7, MORPH_POS.1), (425.0, 17.5, 75.0, 175.0));
}

/// 213639: las balas `GeminiProjectile` duran 17 cuadros hacia abajo y 14 hacia arriba.
#[test]
fn spread_bullets_are_short_lived() {
    for (vy, frames) in [(-590.0_f32, 17), (590.0, 14)] {
        let mut st = fresh(DIFF_NORMAL);
        let s = g(&mut st);
        shots::add(s, shots::T_SPREAD, false, (0.0, 0.0), (0.0, vy), SPREAD_HALF.0);
        let mut alive = 0;
        while s.shots.active().iter().any(|p| p.kind != 0) && alive < 60 {
            shots::update(s, (0.0, 0.0), DT);
            alive += 1;
        }
        assert!((frames..=frames + 1).contains(&alive), "{alive}");
    }
}

/// 213900 f8500..f9009: el titere pequeño dispara en circulo, 8 direcciones, un tiro cada ~63.5 cuadros.
#[test]
fn tiny_puppet_fires_a_full_circle() {
    let mut st = fresh(DIFF_NORMAL);
    let s = g(&mut st);
    s.stage = Stage::Giant;
    s.clockwise = false;
    s.tiny = crate::levels::djimmi::objects::Tiny {
        on: true,
        x: -227.2,
        y: 148.5,
        hp: 100.0,
        stage: 2,
        aim: 6,
        cue: crate::levels::djimmi::marionette::tiny_cue(s),
        ..Default::default()
    };
    let (mut seen, mut last, mut at) = (0, 0usize, [(0.0, 0.0); 9]);
    for f in 0..700 {
        crate::levels::djimmi::giant::update_objects(s, DT);
        if s.shots.used() > seen && seen < 9 {
            let p = s.shots[seen];
            at[seen] = (p.x, p.y);
            if seen > 0 {
                assert!((62..=66).contains(&(f - last)), "periodo {}", f - last);
            }
            (seen, last) = (seen + 1, f);
        }
    }
    assert_eq!(seen, 9);
    // abajo, abajo-izquierda (sentido horario) ... y vuelve a abajo
    near(at[0], (-228.9, -54.6), 1.0);
    near(at[2], (-299.5, 9.4), 1.0);
    near(at[4], (-230.9, 78.4), 1.0);
    near(at[8], at[0], 0.1);
}

/// 213900 (rebotador): sube hasta y = 278, baja hasta -233 y no pasa de 141 px a la izquierda de la columna.
#[test]
fn bouncer_uses_the_measured_walls() {
    let mut st = fresh(DIFF_NORMAL);
    until(&mut st, Stage::Treasure, 10.0);
    hurt_to(&mut st, 0.85);
    until(&mut st, Stage::Pillars, 60.0);
    let (mut top, mut low, mut right) = (-999.0_f32, 999.0_f32, -9999.0_f32);
    for _ in 0..900 {
        heal(&mut st);
        frame(&mut st, &IDLE);
        for c in g(&mut st).columns.active().iter().filter(|c| c.on && c.ball) {
            (top, low, right) = (top.max(c.by), low.min(c.by), right.max(c.bx));
        }
    }
    assert!((270.0..=278.5).contains(&top) && (-233.5..=-225.0).contains(&low), "{top} {low}");
    assert!(right <= BALL_RIGHT + 0.1, "{right}");
}

/// Cuadros desde ahora hasta que `done` se cumple (tope 1200).
fn frames_until(st: &mut GameState, done: impl Fn(&DjimmiState) -> bool) -> u32 {
    for f in 0..1200 {
        if done(g(st)) {
            return f;
        }
        heal(st);
        frame(st, &IDLE);
    }
    panic!("no se cumplio");
}

/// 213900: `Chest_Outro` f5073, primera columna f5295.
#[test]
fn first_column_appears_222_frames_after_the_chest_closes() {
    let mut st = fresh(DIFF_NORMAL);
    until(&mut st, Stage::Treasure, 10.0);
    hurt_to(&mut st, 0.85);
    until(&mut st, Stage::TreasureExit, 60.0);
    let n = frames_until(&mut st, |s| s.columns.active().iter().any(|c| c.on));
    assert!((221..=225).contains(&n), "{n}");
}

/// 213639: la primera momia sale 86 cuadros despues de `goop_intro`, que llega 139 tras aterrizar.
#[test]
fn coffin_opening_times_match_steam() {
    let mut st = fresh(DIFF_NORMAL);
    until(&mut st, Stage::Treasure, 10.0);
    hurt_to(&mut st, 0.85);
    until(&mut st, Stage::Coffin, 60.0);
    frames_until(&mut st, |s| s.coffin.open);
    let n = frames_until(&mut st, |s| s.coffin.spawned > 0);
    assert!((84..=88).contains(&n), "{n}");
}

/// 213639: esfinge que sale en f203, llega en f303 y se parte en f417; la de f401 llega en f459 y se parte en f535.
#[test]
fn sphinx_splits_at_the_end_of_its_loop() {
    for (arrive, split) in [(100.0_f32, 214.0_f32), (58.0, 134.0)] {
        let got = crate::levels::djimmi::treasure::split_time(arrive / 60.0) * 60.0;
        assert!((got - split).abs() < 1.0, "{got} {split}");
    }
}

/// Steam 213639/213900/214623: caja de Djimmi gigante constante [520, -80, 175, 300] y daño activo en GiantIntro.
#[test]
fn giant_box_and_transition_match_steam() {
    let mut st = fresh(DIFF_NORMAL);
    let s = g(&mut st);
    (s.stage, s.st, s.bx, s.by, s.skipped) = (Stage::Giant, 1.0, GIANT_ROOT.0, GIANT_ROOT.1, false);
    assert_eq!(hits::boss_box(s), Some((520.0, -80.0, 175.0, 300.0)));
    (s.stage, s.st, s.bx, s.by) = (Stage::GiantIntro, 1.2, 434.6, -100.0);
    assert_eq!(hits::boss_box(s), Some((485.9, 17.5, 75.0, 175.0)));
    s.st = 100.8;
    (s.bx, s.by) = GIANT_ROOT;
    assert_eq!(hits::boss_box(s), Some((520.0, -80.0, 175.0, 300.0)));
    s.skipped = true;
    s.st = 1.2;
    assert_eq!(hits::boss_box(s), None);
}

/// Steam 213900 f9046 y 214623 f6592: las piramides bloquean balas del jugador con su triangulo una vez solidas.
#[test]
fn pyramids_block_player_bullets_like_steam() {
    let mut st = fresh(DIFF_NORMAL);
    let s = g(&mut st);
    s.stage = Stage::Giant;
    s.pyramids[0] = Pyramid { x: -10.5, y: -231.4, ..Default::default() };
    s.pyramids[1] = Pyramid { x: 86.3, y: -45.5, ..Default::default() };
    s.pyramids[2] = Pyramid { x: -500.0, y: 200.0, ..Default::default() };
    s.orbit_t = 0.5;
    assert!(!targets::solid(s, (-31.5, -233.4, 8.0, 8.0)));
    s.orbit_t = PYRAMID_FADE + 0.1;
    assert!(targets::solid(s, (-31.5, -233.4, 8.0, 8.0)));
    assert!(targets::solid(s, (78.7, -54.9, 8.0, 8.0)));
    // esquina superior vacia fuera del triangulo
    assert!(!targets::solid(s, (-75.0, -170.0, 5.0, 5.0)));
}

/// Steam / Unity: `health < 0f` destruye cabezas y momias, no `<= 0f`.
#[test]
fn heads_and_mummies_die_only_below_zero() {
    let mut st = fresh(DIFF_NORMAL);
    until(&mut st, Stage::Treasure, 10.0);
    let hp = g(&mut st).props.head_hp;
    let mhp = g(&mut st).props.mummy_hp;
    let c = Column { on: true, heads: 1, x: 200.0, hp: [hp; 5], ..Default::default() };
    g(&mut st).stage = Stage::Pillars;
    g(&mut st).columns.add(c);
    targets::damage(&mut st, targets::ID_HEAD, hp);
    assert!(pillars::block_alive(&g(&mut st).columns[0], 0));
    assert!(targets::target(g(&mut st), targets::ID_HEAD).is_some());
    targets::damage(&mut st, targets::ID_HEAD, 0.1);
    assert!(!pillars::block_alive(&g(&mut st).columns[0], 0));
    let mut m = Mummy::default();
    m.m.alive = true;
    m.m.hp = mhp;
    g(&mut st).coffin.x = 500.0;
    g(&mut st).mummies.add(m);
    targets::damage(&mut st, targets::ID_MUMMY, mhp);
    assert!(g(&mut st).mummies[0].m.alive);
    targets::damage(&mut st, targets::ID_MUMMY, 0.1);
    assert!(!g(&mut st).mummies[0].m.alive);
}
