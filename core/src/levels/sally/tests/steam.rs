//! Cifras de `trace_sallystageplay_20261221_*` (Regular). Cada prueba cita traza y cuadro.
use super::super::diva::*;
use super::super::{angel, house, shots};
use super::*;

fn near(a: (f32, f32), b: (f32, f32), tol: f32) {
    assert!((a.0 - b.0).abs() <= tol && (a.1 - b.1).abs() <= tol, "{a:?} != {b:?}");
}

fn sally(s: &mut GameState) -> &mut Sally {
    &mut game(s).sally
}

/// Cuadros que pasan hasta que Sally cambia a la animacion `clip`.
fn until_clip(s: &mut GameState, clip: u8) -> u32 {
    for f in 1..1000 {
        float(s, -376.0, -120.0);
        if view(s).clip == clip {
            return f;
        }
    }
    panic!("nunca llego a la animacion {clip} (esta en {})", view(s).clip);
}

/// Cuadros hasta el aterrizaje (con o sin media vuelta).
fn until_land(s: &mut GameState) -> u32 {
    for f in 1..1000 {
        float(s, -376.0, -120.0);
        if matches!(view(s).clip, anim::C_LAND | anim::C_LAND_TURN) {
            return f;
        }
    }
    panic!("no aterrizo");
}

/// 224711: primer despegue en f69; el siguiente ataque sale en multiplos de 30 cuadros de reposo.
#[test]
fn first_attack_waits_for_the_idle_boundary() {
    for seed in 0..8 {
        let mut s = start(DIFF_NORMAL, seed);
        let mut at = 0;
        for f in 1..200 {
            float(&mut s, -410.0, -120.0);
            if view(&s).clip != anim::C_IDLE {
                at = f;
                break;
            }
        }
        assert_eq!(at, 69, "semilla {seed}");
    }
}

/// 224711 f1192..1229: patada desde x=623.78 con angulo 0.25 y 0.9 de una altura de 391.
#[test]
fn dive_kick_follows_the_trace() {
    let mut s = start(DIFF_NORMAL, 1);
    let g = sally(&mut s);
    (g.x, g.y, g.face) = (623.78, 404.95, -1.0);
    (g.vx, g.vy) = (-600.0 * crate::math::cosf(0.25), -600.0);
    g.enter(DIVE);
    for f in 1..=37 {
        float(&mut s, 100.0, -120.0);
        let v = view(&s);
        match f {
            1 => near((v.x, v.y), (614.03, 394.95), 0.6),
            9 => near((v.x, v.y), (536.58, 315.01), 0.6),
            // collider hijo, f1200 (ya en el bucle)
            12 => {
                let b = game_ref(&s).sally.boxes()[0].unwrap();
                near((b.x - v.x, b.y - v.y), (19.8, -84.2), 0.1);
                let (hw, hh) = b.extents();
                near((hw, hh), (124.9, 159.4), 0.3);
            }
            _ => {}
        }
    }
    // f1229: aterriza en (274.87, 44.91)
    let v = view(&s);
    near((v.x, v.y), (274.87, 44.91), 0.6);
    assert!(matches!(v.clip, anim::C_LAND | anim::C_LAND_TURN));
}

/// 224711 f563..762: teletransporte completo.
#[test]
fn teleport_keeps_the_trace_timing() {
    let mut s = start(DIFF_NORMAL, 1);
    sally(&mut s).enter(TP_UMB);
    assert_eq!(until_clip(&mut s, anim::C_TP_OUT), 22); // 1389 -> 1411
    assert_eq!(until_clip(&mut s, anim::C_TP_IN), 37); // 597 -> 634
    assert_eq!(view(&s).y, 860.0);
    assert_eq!(until_clip(&mut s, anim::C_TP_LOOP), 20); // 634 -> 654
    let fall = until_clip(&mut s, anim::C_TP_END); // 654 -> 699
    assert!((41..=52).contains(&fall), "{fall}");
    assert_eq!(view(&s).y, 180.0);
    let end = until_land(&mut s); // 699 -> 745
    assert!((45..=47).contains(&end), "{end}");
    assert_eq!(view(&s).y, 53.0);
}

/// 224711 f87..172: rodada y caida.
#[test]
fn double_jump_keeps_the_trace_timing() {
    let mut s = start(DIFF_NORMAL, 1);
    let g = sally(&mut s);
    g.jump = b'2';
    g.from = (340.0, 53.0);
    g.to = (0.0, 291.0);
    g.enter(RISE);
    assert_eq!(until_clip(&mut s, anim::C_ROLL_TRANS), 14); // 87 -> 101
    near((view(&s).x, view(&s).y), (340.0, 314.85), 0.2);
    assert_eq!(until_clip(&mut s, anim::C_ROLL), 12); // 101 -> 113
    assert_eq!(until_clip(&mut s, anim::C_FALL), 38); // 113 -> 151
    let fall = until_land(&mut s); // 151 -> 172
    assert!((19..=25).contains(&fall), "{fall}");
}

/// `_shots.csv` de 224711: el rayo nacido en f4062 toca fondo en f4174 (y=-232.53) y vuelve a subir.
#[test]
fn lightning_bounces_off_the_floor_like_the_trace() {
    let mut s = start(DIFF_NORMAL, 1);
    let a = 325.548_f32.to_radians();
    let p = Proj {
        kind: 1,
        tag: shots::BOLT,
        x: -287.07,
        y: 453.87,
        vx: 650.0 * crate::math::cosf(a),
        vy: 650.0 * crate::math::sinf(a),
        r: a - core::f32::consts::TAU,
        ttl: 30.0,
        ..Proj::default()
    };
    game(&mut s).shots.add(p);
    for f in 1..=222 {
        float(&mut s, -600.0, -120.0);
        let at = |s: &GameState| pieces(s, PieceKind::Bolt)[0];
        match f {
            66 => near((at(&s).x, at(&s).y), (302.52, 49.39), 1.0),
            112 => near((at(&s).x, at(&s).y), (713.45, -232.53), 1.0),
            222 => near((at(&s).x, at(&s).y), (1696.10, 441.61), 1.5),
            _ => {}
        }
    }
}

/// 232012: ratones desde los dos `SpawnPoint` (mirando a la derecha en x=-43.6) cayendo a 430 px/s.
#[test]
fn umbrella_mice_spawn_at_the_trace_points() {
    let mut s = start(DIFF_NORMAL, 1);
    let g = sally(&mut s);
    (g.x, g.y, g.face) = (-43.6, 53.0, 1.0);
    g.enter(UMB_SPIN);
    for f in 1..=60 {
        float(&mut s, 300.0, -120.0);
        if f == 30 {
            let m = pieces(&s, PieceKind::Mouse);
            assert_eq!(m.len(), 2);
            // el pool ya los movio un cuadro
            near((m[0].x, m[0].y + 7.17), (54.4, 183.0), 0.3);
            near((m[1].x, m[1].y + 7.17), (-116.6, 189.0), 0.3);
        }
    }
}

/// 232116: la ventana de monja abre en f2433 y la regla sale hacia f2477 (`ShootRuler`, 45 cuadros).
#[test]
fn nun_ruler_leaves_45_frames_after_the_window_opens() {
    let mut s = start(DIFF_NORMAL, 1);
    apply_damage(&mut s, 400.0);
    game(&mut s).secret = true;
    let mut open = None;
    for f in 1..3000 {
        float(&mut s, -300.0, -120.0);
        if open.is_none() && !pieces(&s, PieceKind::Window).is_empty() {
            open = Some((f, pieces(&s, PieceKind::Window)[0]));
        }
        if let Some(r) = pieces(&s, PieceKind::Ruler).first() {
            let (at, w) = open.unwrap();
            assert_eq!(f - at, 44, "la ventana se ve desde su cuadro 1");
            assert!(house::WINDOWS.contains(&(w.x, w.y)));
            assert!((crate::math::sqrtf(r.vx * r.vx + r.vy * r.vy) - 380.0).abs() < 0.1);
            return;
        }
    }
    panic!("sin regla");
}

/// 224711: `death_ph2_start` en f3431, la diosa quieta en (-353, 147) hacia f3780 y su primer meteoro en f3879.
#[test]
fn goddess_entrance_and_first_attack_match_the_trace() {
    let mut s = start(DIFF_NORMAL, 4);
    apply_damage(&mut s, 800.0);
    let (mut death, mut rest, mut meteor) = (0, 0, 0);
    for f in 1..800 {
        float(&mut s, -300.0, -120.0);
        let v = view(&s);
        if death == 0 && !v.sally_visible {
            death = f;
        }
        if rest == 0 && v.angel_phase == angel::FIGHT {
            rest = f;
            near((v.angel_x, v.angel_y), (-353.0, 147.0), 0.1);
        }
        if meteor == 0 && !pieces(&s, PieceKind::Meteor).is_empty() {
            meteor = f;
        }
    }
    assert!((340..=352).contains(&rest), "{rest}"); // 349 en Steam
    assert!((440..=456).contains(&meteor), "{meteor}"); // 448 en Steam
}

/// 224711: `puppet_death` en f5155, el angel arranca en x=-503 en f5457 y llega a +503 hacia f5670.
#[test]
fn finale_crosses_the_stage_like_the_trace() {
    let mut s = start(DIFF_NORMAL, 4);
    apply_damage(&mut s, 800.0);
    for _ in 0..600 {
        float(&mut s, -300.0, -120.0);
    }
    apply_damage(&mut s, 410.0);
    for f in 1..=512 {
        float(&mut s, -300.0, -120.0);
        let v = view(&s);
        match f {
            182 => near((v.angel_x, v.angel_y), (v.angel_x, 860.0), 1.0),
            302 => near((v.angel_x, v.angel_y), (-503.0, 289.0), 1.0),
            512 => near((v.angel_x, v.angel_y), (503.0, 289.0), 1.0),
            _ => {}
        }
    }
    assert_eq!(view(&s).stage, 3);
}

/// 224711 f1630 -> f2049 (coche) y 232116 f1648 -> f1963 (sacerdote): el telon.
#[test]
fn curtain_waits_longer_on_the_normal_route() {
    for (secret, frames) in [(false, 419), (true, 315)] {
        let mut s = start(DIFF_NORMAL, 1);
        game(&mut s).secret = secret;
        sally(&mut s).enter(EXIT);
        until_clip(&mut s, anim::C_GONE);
        let gone = until_clip(&mut s, anim::C_INTRO2);
        assert!((gone as i32 - frames).abs() <= 1, "{gone}");
        assert_eq!(view(&s).x.abs(), 840.0);
        assert_eq!(until_clip(&mut s, anim::C_IDLE), 123); // 2049 -> 2172
        near((view(&s).x.abs(), view(&s).y), (340.0, 53.0), 0.1);
    }
}

/// 224711 f68: `BoxCollider2D` de Sally al final del reposo (n=0.96768), centro y=-107.42 y semiejes 40 x 146.05.
#[test]
fn idle_body_box_follows_the_anim_curve() {
    let (ox, oy, hw, hh) = anim::CLIPS[anim::C_IDLE as usize].body(0.967_678 * 0.5).unwrap();
    near((ox, 53.0 + oy), (0.0, -107.42), 0.6);
    near((hw, hh), (40.0, 146.05), 0.6);
}

#[test]
fn heart_waits_for_its_intro_like_the_trace() {
    // `trace_sallystageplay_20261221_224711`: cuadros desde que sale -> (x, y)
    let trace =
        [(16, 146.07, 39.41), (24, 138.67, 42.73), (32, 118.68, 138.51), (40, 98.59, 174.99), (48, 78.51, 135.94)];
    let mut s = start(DIFF_NORMAL, 3);
    let g = game(&mut s);
    let p = g.props();
    shots::heart(&mut g.shots, (146.07, 39.41), 1.0, p);
    let mut at = 0;
    for (n, x, y) in trace {
        while at < n {
            game(&mut s).step_shots((-600.0, -200.0), DT);
            at += 1;
        }
        let heart = pieces(&s, PieceKind::Heart)[0];
        near((heart.x, heart.y), (x, y), 1.5);
    }
}

#[test]
fn the_puppet_husband_stays_until_the_finale() {
    let mut s = start(DIFF_NORMAL, 5);
    let g = game(&mut s);
    (g.secret, g.angel.husband, g.angel.phase) = (true, true, 2);
    g.angel.deity_hp = 5.0;
    let p = g.props();
    shots::meteor(&mut g.shots, 600.0, p);
    g.target = Target::Husband;
    apply_damage(&mut s, 8.0);
    let g = game(&mut s);
    assert!(g.angel.husband && g.angel.deity_hp <= 0.0);
    // roto, queda la estrella; al empezar el final se va con lo demas
    g.target = Target::Meteor(0);
    apply_damage(&mut s, 900.0);
    assert_eq!(pieces(&s, PieceKind::Star).len(), 1);
    let g = game(&mut s);
    (g.stage, g.life.phase) = (2, 3);
    g.advance_stage();
    assert!(!g.angel.husband);
    for _ in 0..180 {
        game(&mut s).step_shots((-600.0, -200.0), DT);
    }
    assert!(pieces(&s, PieceKind::Star).is_empty());
}
