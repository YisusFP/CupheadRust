//! Calibracion contra Steam (Normal). Cada numero cita traza y cuadro; `T` = `trace_bee_20261221_222556`.
use super::super::airplane::{Flight, MORPH};
use super::super::guard::Step;
use super::super::queen::Attack;
use super::*;

/// Cuadros de juego hasta el cuadro `to` de la traza.
fn until(s: &mut GameState, from: &mut u32, to: u32) {
    while *from < to {
        hover(s, -405.0, 100.0);
        *from += 1;
    }
}

#[test]
fn platforms_fall_like_t_frames_6_60_600() {
    let mut s = start(DIFF_NORMAL, 1);
    let mut f = 0;
    // fila que en el cuadro 0 esta en y = 495 (grupo 1, primera fila)
    for (frame, y) in [(6, 494.79), (60, 473.94), (600, -306.34)] {
        until(&mut s, &mut f, frame);
        let (_, top, _) = game_ref(&s).platforms.at(16).expect("sin huecos al empezar");
        close(top - 2.5, y, 2.0, "plataforma");
    }
}

#[test]
fn guard_and_first_grunt_like_t_frames_60_and_258() {
    let mut s = start(DIFF_NORMAL, 1);
    let mut f = 0;
    until(&mut s, &mut f, 59);
    assert_eq!(game_ref(&s).guard.x, 942.0);
    until(&mut s, &mut f, 60);
    close(game_ref(&s).guard.x, 937.10, 0.2, "primer paso");
    assert_eq!(game_ref(&s).guard.circle().map(|c| (c.1, c.2)), Some((-96.0, 120.0)));
    until(&mut s, &mut f, 258);
    let grunt = game_ref(&s).grunts.active()[0];
    close(grunt.x.abs(), 744.29, 2.0, "obrera");
}

#[test]
fn bomb_like_t_frames_258_and_492() {
    let mut s = start(DIFF_NORMAL, 1);
    hover(&mut s, -405.0, 100.0);
    // el ataque de T empieza en f175 con el policia en x = 372.26
    let g = game(&mut s);
    (g.guard.x, g.guard.step, g.guard.t) = (372.26, Step::Attack, 0);
    let mut f = 175;
    until(&mut s, &mut f, 258);
    let (x, y, r) = game_ref(&s).bombs.active()[0].circle();
    close(x, 188.0, 1.0, "bomba x");
    close(y, 47.0, 1.0, "bomba y");
    close(r, 37.34, 0.01, "radio");
    until(&mut s, &mut f, 492);
    // proyectil de 0 grados: x = 585.76 en f492 (sale en f439 en Steam)
    let bit = game_ref(&s).bits.active()[0];
    close(bit.x, 585.76, 1.5, "proyectil");
    close(bit.y, 62.0, 1.0, "proyectil y");
}

#[test]
fn spells_cast_322_frames_after_the_warning() {
    // T: aviso f2469, `attack_loop` f2791; 222117: aviso f1630, f1952
    for attack in [Attack::Follower, Attack::Triangle] {
        let mut s = start(DIFF_NORMAL, 6);
        let g = game(&mut s);
        (g.guard.step, g.life.phase, g.grunt_line.wait) = (Step::Gone, 1, 0);
        let mut rng = 5;
        g.start_attack(attack, &mut rng);
        g.order_phase = 1;
        let cast = |s: &GameState| {
            let g = game_ref(s);
            g.triangles.active().iter().any(|t| t.alive) || g.followers.active().iter().any(|f| f.alive)
        };
        let mut n = 0;
        while !cast(&s) && n < 600 {
            hover(&mut s, -405.0, 100.0);
            n += 1;
        }
        close(n as f32, 322.0, 2.0, "conjuro");
        if attack != Attack::Triangle {
            continue;
        }
        // 222117: rafagas en f2019, f2103 y f2188
        let mut volleys = [0u32; 3];
        let mut seen = 0;
        for k in 1..300 {
            hover(&mut s, -405.0, 100.0);
            let now = game_ref(&s).triangles.active()[0].volleys as usize;
            if now > seen {
                (volleys[seen], seen) = (k, now);
            }
        }
        for (got, want) in volleys.into_iter().zip([67.0, 151.0, 236.0]) {
            close(got as f32, want, 2.0, "rafaga");
        }
    }
}

#[test]
fn chain_like_t_from_frame_1447() {
    let mut s = start(DIFF_NORMAL, 6);
    let g = game(&mut s);
    (g.guard.step, g.life.phase, g.order_phase, g.grunt_line.wait) = (Step::Gone, 1, 1, 0);
    let mut rng = 5;
    g.start_attack(Attack::Chain, &mut rng);
    let mut f = 1447;
    until(&mut s, &mut f, 1543);
    close(game_ref(&s).chain_body().expect("cuerpo"), 455.57, 2.0, "cuerpo f1543");
    until(&mut s, &mut f, 1700);
    close(game_ref(&s).chain_body().expect("cuerpo"), -100.0, 0.5, "abajo");
    assert_eq!(game_ref(&s).head(), Some((0.0, -100.0)));
    until(&mut s, &mut f, 1818);
    let spit = game_ref(&s).spits.active()[0];
    close(spit.x + 0.0, 158.0, 2.0, "bala x f1818");
    close(spit.y, -228.0, 1.0, "bala y");
    // una cada 91 cuadros, alternando lados
    until(&mut s, &mut f, 1909);
    let second = game_ref(&s).spits.active().iter().find(|p| p.alive && p.side < 0).expect("segunda");
    assert!(second.t <= 5, "{}", second.t);
    until(&mut s, &mut f, 2400);
    assert!(game_ref(&s).chain_body().is_some());
    until(&mut s, &mut f, 2412);
    assert!(game_ref(&s).chain_body().is_none(), "T f2408");
    // T: el aviso siguiente es en f2469
    until(&mut s, &mut f, 2471);
    assert_eq!(game_ref(&s).queen.act, Act::Warning);
}

#[test]
fn airplane_enters_like_t_frames_3392_to_4190() {
    let mut s = start(DIFF_NORMAL, 6);
    let g = game(&mut s);
    (g.guard.step, g.life.phase, g.grunt_line.wait) = (Step::Gone, 2, 0);
    g.start_morph();
    let mut f = 3392;
    until(&mut s, &mut f, 3643);
    close(game_ref(&s).queen.y, 230.0, 2.0, "la reina baja");
    assert_eq!(MORPH, 4055 - 3392);
    until(&mut s, &mut f, 4100);
    close(game_ref(&s).plane.y - 148.3, -797.21, 8.0, "caja f4100");
    until(&mut s, &mut f, 4195);
    close(game_ref(&s).plane.y, -55.6, 2.0, "avion arriba");
    assert!(game_ref(&s).platforms.target == 150.0, "fase 3 acelera hacia abajo a 150 px/s");
    assert!(game_ref(&s).platforms.speed > 100.0 && game_ref(&s).platforms.dy < 0.0, "sigue bajando como en Steam");
    assert!(
        matches!(game_ref(&s).plane.flight, Flight::Idle | Flight::SawStart | Flight::Turbine),
        "sin pausa de 90 cuadros al terminar la entrada: {:?}",
        game_ref(&s).plane.flight
    );
}

#[test]
fn the_queen_leaves_and_dives_like_t_frames_3972_to_4050() {
    let mut s = start(DIFF_NORMAL, 6);
    let g = game(&mut s);
    (g.guard.step, g.life.phase, g.grunt_line.wait) = (Step::Gone, 2, 0);
    g.start_morph();
    let mut f = 3392;
    // altura de su transform: sube, se frena y cae
    for (frame, y) in [(3906, 380.0), (3972, 433.3), (3990, 648.1), (4002, 708.1), (4026, 296.9), (4050, -735.1)] {
        until(&mut s, &mut f, frame);
        close(game_ref(&s).queen.y, y, 10.0, "reina");
    }
}

#[test]
fn the_final_dive_leaves_five_puffs() {
    let mut s = start(DIFF_NORMAL, 6);
    let g = game(&mut s);
    (g.guard.step, g.life.phase, g.grunt_line.wait) = (Step::Gone, 2, 0);
    g.start_morph();
    let mut puffs = 0;
    for _ in 0..MORPH + 10 {
        hover(&mut s, 0.0, 100.0);
        let v = BeeView::of(&s);
        puffs += v.fx[..v.n_fx as usize].iter().filter(|f| f.kind == FxKind::Puff as u8 && f.t == 0).count();
    }
    assert_eq!(puffs, 5);
}

#[test]
fn saws_like_t_frame_5082() {
    // T f5082 (28 cuadros tras `saw_continue`, f5054): avion en x = 23
    let mut s = start(DIFF_NORMAL, 6);
    let g = game(&mut s);
    (g.plane.x, g.plane.y, g.plane.right) = (23.0, -55.6, true);
    (g.plane.flight, g.plane.swipe_t) = (Flight::Swipe, 28);
    let want = [(251.0, 267.0), (358.0, 74.0), (261.0, -203.0)];
    for (saw, (x, y)) in game_ref(&s).saws().into_iter().zip(want) {
        let saw = saw.expect("las tres fuera");
        close(saw.x, x, 2.0, "sierra x");
        close(saw.y, y, 2.0, "sierra y");
    }
    close(game_ref(&s).saws()[0].map_or(0.0, |s| s.hw), 189.0, 1.5, "radio de A");
}

#[test]
fn turbine_bolt_like_221933_frames_5082_to_5364() {
    // 221933: bala del pylon derecho en (101, -164) en f5082, con el avion en x = -137.6
    let mut s = start(DIFF_NORMAL, 6);
    let g = game(&mut s);
    g.bolts.add(super::super::airplane::Bolt { alive: true, side: 1, x: 101.0, y: -164.0, ..Default::default() });
    let (mut right, mut low) = (0.0f32, 1000.0f32);
    let mut f = 5082;
    until(&mut s, &mut f, 5088);
    close(game_ref(&s).bolts.active()[0].y, -115.0, 2.0, "sube a 500 px/s");
    while f < 5364 {
        let next = f + 1;
        until(&mut s, &mut f, next);
        let b = game_ref(&s).bolts.active()[0];
        right = right.max(b.x);
        if b.stage > 0 {
            low = low.min(b.y);
        }
    }
    close(right, 1110.0, 12.0, "vuelta por la derecha");
    close(low, -36.0, 8.0, "punto bajo del ovalo");
}

#[test]
fn the_guard_blows_up_for_two_seconds_like_t_frame_1024() {
    let mut s = start(DIFF_NORMAL, 3);
    for _ in 0..200 {
        hover(&mut s, -300.0, 100.0);
    }
    apply_damage(&mut s, 265.0);
    let (at, mut blasts, mut shaking) = ((game_ref(&s).guard.x, game_ref(&s).guard.y), 0, 0);
    let mut seen = 0;
    for _ in 0..160 {
        hover(&mut s, -300.0, 100.0);
        let fresh = |v: &&crate::Vfx| v.active && v.kind == VFX_BOSS_EXPLO && v.anim_time < 1.5 * DT;
        for v in s.vfx.iter().filter(fresh) {
            seen += 1;
            // T: x 21, y -257 con el policia en (266, -126); solo hacia abajo y a la izquierda, y a 280 px como mucho
            let (dx, dy) = (v.x - at.0 + 45.0, v.y - at.1 - 30.0);
            assert!((-281.0..=0.5).contains(&dx) && (-281.0..=0.5).contains(&dy), "{dx} {dy}");
        }
        blasts = blasts.max(seen);
        shaking += u32::from(s.shake_timer < s.shake_duration);
    }
    assert!((7..=14).contains(&blasts), "una cada 0.3 s: {blasts}");
    // T: la camara tiembla de f1024 a f1159
    assert!((120..=145).contains(&shaking), "{shaking}");
}

#[test]
fn the_head_shakes_the_camera_like_t_frames_1614_and_2329() {
    let mut s = start(DIFF_NORMAL, 6);
    let g = game(&mut s);
    (g.guard.step, g.life.phase, g.order_phase, g.grunt_line.wait) = (Step::Gone, 1, 1, 0);
    let mut rng = 5;
    g.start_attack(Attack::Chain, &mut rng);
    let mut shakes = std::vec::Vec::new();
    let mut left = std::vec::Vec::new();
    for f in 1448..2470i32 {
        hover(&mut s, -405.0, 100.0);
        if s.shake_amount == 20.0 && s.shake_duration > 0.0 && s.shake_timer <= DT {
            shakes.push(f);
        }
        let n = game_ref(&s).spits_left();
        if left.last().is_none_or(|&(_, last)| last != n) {
            left.push((f, n));
        }
    }
    assert!(shakes.first().is_some_and(|f| (1611..=1616).contains(f)), "{shakes:?}");
    assert!(shakes.last().is_some_and(|f| (2326..=2331).contains(f)), "{shakes:?}");
    // T: `bee_chain_head_spit_delay` suena en f1809, f1899... f2171, y ya no con el ultimo escupitajo (f2262)
    assert_eq!(left.len(), 7, "{left:?}");
    assert!((left[1].0 - 1809).abs() <= 4 && (left[6].0 - 2262).abs() <= 4 && left[6].1 == 0, "{left:?}");
}

#[test]
fn player_can_go_above_255_and_ride_high_platforms() {
    let mut s = start(DIFF_NORMAL, 1);
    let g = game(&mut s);
    g.platforms.target = 150.0;
    let high = (0..super::super::platforms::N_PLATFORMS)
        .find_map(|i| g.platforms.at(i).filter(|&(_, top, _)| (285.0..=400.0).contains(&top)))
        .expect("plataforma alta");
    (s.x, s.y, s.y_norm, s.grounded, s.invuln_timer) = (high.0, high.1 + 5.0, 0.0, false, 1.0);
    play(&mut s, false);
    assert!(s.y > 280.0, "no debe clavar al jugador en y = 255: {}", s.y);
    assert!(s.grounded && (s.y - high.1).abs() < 4.0, "debe poder pararse sobre plataformas altas: {} vs {}", s.y, high.1);
}

#[test]
fn morph_and_spell_hitboxes_match_steam_222556() {
    let mut s = start(DIFF_NORMAL, 6);
    let g = game(&mut s);
    (g.guard.step, g.life.phase, g.grunt_line.wait) = (Step::Gone, 2, 0);
    g.start_morph();
    let box_of = |s: &GameState| {
        let g = game_ref(s);
        let b = g.boss_parts()[1].map(|p| match p.shape {
            Shape::Box { hw, hh } => (p.x, p.y, hw, hh),
            Shape::Circle { r } => (p.x, p.y, r, r),
        });
        (g.queen.t, g.queen.y, b)
    };
    let mut checked = 0;
    for _ in 0..MORPH {
        hover(&mut s, -405.0, 100.0);
        let (t, y, b) = box_of(&s);
        match t {
            89 | 543 | 600 => {
                assert!(b.is_none(), "morph t={t}: debe estar apagado {b:?}");
                checked += 1;
            }
            90 | 320 => {
                let (cx, cy, hw, hh) = b.expect("morph encendido");
                close(cx, -50.0, 0.1, "morph cx");
                close(cy, y + 60.0, 0.5, "morph cy");
                close(hw, 80.0, 0.1, "morph hw");
                close(hh, 135.0, 0.5, "morph hh");
                checked += 1;
            }
            328 | 542 => {
                let (cx, cy, hw, hh) = b.expect("morph encendido");
                close(cx, -50.0, 0.1, "morph cx");
                close(cy, y + 10.0, 0.5, "morph cy");
                close(hw, 80.0, 0.1, "morph hw");
                close(hh, 150.0, 0.5, "morph hh");
                checked += 1;
            }
            _ => {}
        }
    }
    assert_eq!(checked, 7);

    let q = &mut game(&mut s).queen;
    (q.x, q.side) = (-290.0, -1.0);
    q.enter(Act::ChargeEnd);
    assert_eq!(q.spell_box(), Some((-490.0, 206.4, 132.5, 183.6)));
    q.enter(Act::AttackLoop);
    assert_eq!(q.spell_box(), Some((-490.0, 213.6, 132.5, 176.4)));
    q.enter(Act::AttackEnd);
    assert_eq!(q.spell_box(), Some((-490.0, 236.9, 132.5, 150.6)));
    q.t = 10;
    let (cx, cy, hw, hh) = q.spell_box().expect("shrink t=10");
    for (got, want) in [(cx, -490.0), (cy, 374.9), (hw, 132.5), (hh, 12.6)] {
        close(got, want, 0.01, "shrink t=10");
    }
}

#[test]
fn follower_and_triangle_match_unity_spawn_and_aim() {
    let mut s = start(DIFF_NORMAL, 1);
    let center_y = crate::player_combat_box(&s).0;
    let g = game(&mut s);
    (g.guard.step, g.life.phase, g.order_phase, g.grunt_line.wait) = (Step::Gone, 1, 1, 0);
    g.start_attack(Attack::Follower, &mut 5);
    g.queen.side = -1.0;
    g.queen.enter(Act::AttackStart);
    g.queen.t = 12;
    hover(&mut s, -405.0, 100.0);
    let f = game_ref(&s).followers.active()[0];
    assert!(f.alive && f.x <= 5.001 && f.y <= 159.001, "Random.Range(-1,1): ({}, {})", f.x, f.y);
    // tras intro sigue partiendo desde 0° y gira gradualmente hacia player.center
    let g = game(&mut s);
    g.followers[0].t = 59;
    g.followers[0].heading = 0.0;
    hover(&mut s, -405.0, 100.0);
    assert!(game_ref(&s).followers[0].heading.abs() < 5.0, "heading {}", game_ref(&s).followers[0].heading);
    // triangulo nace en player.center sin recortar y = 240
    let mut s2 = start(DIFF_NORMAL, 1);
    (s2.x, s2.y, s2.grounded) = (189.7, 302.5, false);
    let g2 = game(&mut s2);
    (g2.guard.step, g2.life.phase, g2.order_phase, g2.grunt_line.wait) = (Step::Gone, 1, 1, 0);
    g2.start_attack(Attack::Triangle, &mut 5);
    g2.queen.enter(Act::AttackStart);
    g2.queen.t = 12;
    hover(&mut s2, 189.7, 302.5);
    let expected_cy = crate::player_combat_box(&s2).0;
    let tri = game_ref(&s2).triangles.active()[0];
    assert!(
        tri.alive && (tri.x - 189.7).abs() < 0.1 && (tri.y - expected_cy).abs() < 0.5 && tri.y > 300.0,
        "{:?} vs {expected_cy}",
        (tri.x, tri.y)
    );
    let _ = center_y;
}

#[test]
fn briefcase_falls_with_ease_out_sine_like_222556() {
    let mut s = start(DIFF_NORMAL, 1);
    let g = game(&mut s);
    (g.guard.step, g.grunt_line.wait) = (Step::Gone, 0);
    g.grunts.add(super::super::guard::Grunt { alive: true, dir: 1, x: 0.0, y: 0.0, hp: 8.0, flash: 0.0, case_t: 1 });
    let mut dys = [0.0f32; 5];
    for frame in 1..=76u32 {
        hover(&mut s, -405.0, 100.0);
        if let Some(pos) = [15, 30, 45, 60, 75].iter().position(|&k| k == frame) {
            dys[pos] = game_ref(&s).grunts.active()[0].y;
        }
    }
    // Steam 222556 id=-1454682: [226.3, 260.1, 129.4, -204.6, -579.5]
    for ((got, want), tol) in dys.into_iter().zip([226.3, 260.1, 129.4, -204.6, -579.5]).zip([25.0, 30.0, 30.0, 30.0, 30.0]) {
        close(got, want, tol, "maletin");
    }
}

/// Contrasta directamente las trazas de Steam en disco (si estan presentes) contra las invariantes del port.
#[test]
fn steam_trace_222556_matches_bee_fixes() {
    let dir = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let main_path = dir.join("trace_bee_20261221_222556.csv");
    let boss_path = dir.join("trace_bee_20261221_222556_boss.csv");
    if !main_path.exists() || !boss_path.exists() {
        return;
    }
    let main = std::fs::read_to_string(&main_path).unwrap();
    let mut lines = main.lines().filter(|l| !l.starts_with('#') && !l.is_empty());
    let y_col = lines.next().unwrap().split(',').position(|c| c == "y").unwrap();
    let max_y = lines
        .filter_map(|l| l.split(',').nth(y_col)?.parse::<f32>().ok())
        .fold(f32::NEG_INFINITY, f32::max);
    assert!(max_y > 350.0, "Steam supera y=255 (max={max_y})");

    let boss = std::fs::read_to_string(&boss_path).unwrap();
    let plat_y = |frame: &str| -> std::vec::Vec<f32> {
        boss.lines()
            .filter(|l| l.starts_with(frame) && l.contains(",L,2,"))
            .filter_map(|l| l.split(',').nth(4)?.parse::<f32>().ok())
            .collect()
    };
    let (a, b) = (plat_y("4500,"), plat_y("4560,"));
    assert!(!a.is_empty() && a.iter().any(|&y1| b.iter().any(|&y2| (y2 - y1 + 150.0).abs() < 1.0)));

    let mut q_off = (false, false);
    for l in boss.lines() {
        if l.starts_with("3481,B,QueenBee;") && l.ends_with(",0,BoxCollider2D") {
            q_off.0 = true;
        }
        if l.starts_with("3935,B,QueenBee;") && l.ends_with(",0,BoxCollider2D") {
            q_off.1 = true;
        }
    }
    assert_eq!(q_off, (true, true), "QueenBee box apagada en warning_2 y fly_down");
}
