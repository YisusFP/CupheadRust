//! Trayectorias y ritmos contra Steam (Normal). Cada constante cita traza y cuadro de `trace_dragon_20261221_*`.
use super::super::clouds;
use super::super::dragon::Meteor;
use super::super::marchers::{JUMP, JUMPER, Marcher};
use super::*;

/// Juega `frames` cuadros sin que nada dane al jugador.
fn idle_frames(s: &mut GameState, frames: u32) {
    for _ in 0..frames {
        float_at(s, -200.0, 0.0);
        play(s, &pad(0, 0, false, false));
    }
}

#[test]
fn meteors_fly_the_steam_path() {
    let mut s = start(DIFF_NORMAL, 1);
    let g = game(&mut s);
    g.meteors.add(Meteor::new(400.0, 1.0, -1.0));
    // 215715 f768..f780: el meteoro que baja, nacido 32 cuadros antes del primero
    let mut age = 0;
    for (frame, x, y) in [(32, 98.67, -300.0), (38, 58.7, -289.7), (44, 18.7, -251.6)] {
        while age < frame {
            game(&mut s).meteors.active_mut()[0].step(DT);
            age += 1;
        }
        let m = game_ref(&s).meteors.all()[0].body;
        assert!((m.x - x).abs() < 1.5 && (m.y - y).abs() < 1.5, "f{frame}: ({}, {}) Steam ({x}, {y})", m.x, m.y);
    }
}

#[test]
fn the_first_rings_leave_the_eyes_at_the_steam_frame() {
    // 215844: `peashot_in` en f87, primer anillo en f158-f159
    let mut s = start(DIFF_NORMAL, 9);
    let mut frame = 0;
    while pieces(&s, PieceKind::Ring).is_empty() {
        idle_frames(&mut s, 1);
        frame += 1;
        assert!(frame < 240);
    }
    // el patron elegido abre con 0.5 (todos los de Normal)
    assert!((155..=163).contains(&frame), "primer anillo en f{frame}");
    let ring = pieces(&s, PieceKind::Ring)[0];
    assert!((ring.x - 427.0).abs() < 12.0 && (ring.y - 255.4).abs() < 6.0, "{ring:?}");
}

#[test]
fn clouds_ramp_up_and_cross_the_screen_like_in_steam() {
    // 215844 nube 8: x = 560 en f0, 480.3 en f90, 208.2 en f190
    let mut s = start(DIFF_NORMAL, 2);
    let x = |s: &GameState| game_ref(s).clouds.pool.all()[7].x;
    idle_frames(&mut s, 90);
    assert!((x(&s) - 480.3).abs() < 2.0, "{}", x(&s));
    idle_frames(&mut s, 100);
    assert!((x(&s) - 208.15).abs() < 2.0, "{}", x(&s));
    // no se hunden al pisarlas (215844 f0-f144: jugador en y = -150.9975)
    assert!(clouds::floor_y() < -400.0);
}

/// El salto de 215844 f2286-f2322: sale de x = 199 hacia la izquierda con (570, 1460).
#[test]
fn a_fire_marcher_jump_follows_the_steam_arc() {
    let mut s = start(DIFF_NORMAL, 3);
    let mut m = Marcher::default();
    (m.kind, m.mode) = (JUMPER, JUMP);
    (m.body.x, m.body.y, m.body.vx, m.body.vy) = (199.0 - 20.0, -229.0, -570.0, 1460.0);
    game(&mut s).marchers.add(m);
    let mut age = 0;
    // cuadros desde el despegue (f2282)
    for (frame, x, y) in [(4, 141.0, -136.0), (10, 84.0, 0.0), (22, -29.0, 180.0), (40, -200.0, 293.0)] {
        while age < frame {
            game(&mut s).step_marchers((-200.0, 0.0), DT);
            age += 1;
        }
        let (cx, cy, r) = game_ref(&s).marchers.all()[0].circle();
        assert!((cx - x).abs() < 3.0 && (cy - y).abs() < 6.0, "f{frame}: ({cx}, {cy}) Steam ({x}, {y})");
        assert!(r == 38.55);
    }
}

#[test]
fn the_heads_only_attack_on_their_steam_marks() {
    let mut s = start(DIFF_NORMAL, 6);
    reach(&mut s, HEADS_STAGE);
    // 215844: las cabezas arrancan en f3899 y atacan en f3942 (43) y f4060 (71 de la segunda vuelta): eventos en los
    // cuadros 17 y 28 del clip de 24 Hz
    let (mut clock, mut was, mut shots) = (0.0, 0.0, Vec::new());
    for _ in 0..2400 {
        idle_frames(&mut s, 1);
        let g = game_ref(&s);
        clock = g.t;
        if g.heads.windup > 0.0 && was <= 0.0 {
            shots.push((clock * 60.0 + 0.5) as u32 % 90);
        }
        was = g.heads.windup;
    }
    assert!(clock > 14.0 && shots.len() >= 5, "{shots:?}");
    assert!(shots.iter().all(|&m| [13, 43, 70, 71].contains(&m)), "{shots:?}");
}
