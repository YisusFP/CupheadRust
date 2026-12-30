use super::*;

/// El carrusel ya abierto, sin tren ni pinguinos.
pub(super) fn open() -> Box<GameState> {
    let mut s = at_stage(DIFF_NORMAL, SWING, 1);
    while !game(&mut s).swing_open() || game(&mut s).t < 9.0 {
        update(&mut s, DT);
    }
    quiet(&mut s);
    s
}

fn quiet(s: &mut GameState) {
    let g = game(s);
    g.train = Coaster::default();
    g.mobs.clear();
    g.shots.clear();
    g.script.clear();
}

/// `n` cuadros del juego completo, sin que salga nada mas.
pub(super) fn calm(s: &mut GameState, n: usize, input: &InputState) {
    for _ in 0..n {
        quiet(s);
        play(s, 1, input);
    }
}

#[test]
fn it_rises_like_in_steam_and_can_be_hit_on_the_way() {
    let mut s = at_stage(DIFF_NORMAL, SWING, 1);
    // empezo a subir en el 3197
    let steam = [(3216, -1393.36), (3264, -1240.88), (3324, -870.9), (3396, -356.95), (3468, -30.4), (3516, 1.9)];
    let mut frame = 3197;
    for (f, y) in steam {
        while frame < f {
            update(&mut s, DT);
            frame += 1;
        }
        assert!(close(s.enemy.y, y, 4.0), "({f}) {} en vez de {y}", s.enemy.y);
        let (x, y) = (s.enemy.x, s.enemy.y);
        assert!(circle_hits(&mut s, x, y, 2.0) && vulnerable(&s));
        assert!(!hits_player(&mut s, x, y, 60.0, 60.0), "tocarlo no lastima");
    }
}

#[test]
fn penguins_follow_every_train() {
    for difficulty in [DIFF_NORMAL, DIFF_HARD] {
        let p = &PROPS[difficulty as usize].swing;
        let mut s = at_stage(difficulty, SWING, 5);
        game(&mut s).train.call(SWING);
        let (mut waves, mut was_front, mut balls) = (0, false, 0);
        for _ in 0..60 * 60 {
            update(&mut s, DT);
            let g = *game(&mut s);
            if was_front && !g.train.in_front() {
                waves += 1;
                assert_eq!(g.live_mobs().count(), 0, "el tren atropella a los que quedaban");
            }
            was_front = g.train.in_front();
            assert!(g.live_mobs().count() <= 4);
            assert!(g.live_mobs().all(|(_, m)| m.foe.hp == p.enemy_hp && close(m.foe.y, -156.1, 158.1)));
            balls = balls.max(pieces(&s, PieceKind::Baseball).len());
        }
        assert!(waves >= 4 && balls > 0, "{waves} tandas, {balls} pelotas");
    }
}

#[test]
fn a_rolling_penguin_cannot_be_damaged() {
    let mut s = open();
    game(&mut s).spawn_penguin(1150.0);
    let mut rolled = 0;
    // sigue en la boca: ni se ve ni se toca
    for _ in 0..30 {
        assert!(game(&mut s).mobs[0].box_now().is_none());
        let mut g = *game(&mut s);
        g.step_mobs(&mut s, (0.0, FLOOR), DT);
        *game(&mut s) = g;
    }
    let spot = loop {
        let mut g = *game(&mut s);
        g.step_mobs(&mut s, (0.0, FLOOR), DT);
        *game(&mut s) = g;
        let m = game(&mut s).mobs[0];
        assert!(circle_hits(&mut s, m.foe.x, m.foe.y, 2.0) && hurts_at(&mut s, m.foe.x, m.foe.y));
        // rodando su caja baja (Steam 4116: centro en -182.2, radio 36)
        if m.penguin.clip == penguin::Clip::Roll {
            assert!(close(m.foe.y, -182.2, 0.1) && !hurts_at(&mut s, m.foe.x, -140.0));
        }
        if target_damageable(&s) {
            break m.foe.x;
        }
        apply_damage(&mut s, 5.0);
        assert_eq!(game(&mut s).mobs[0].foe.hp, 13.0);
        rolled += 1;
        assert!(rolled < 200);
    };
    // Steam: el de 1150 se detiene en 552.2
    assert!(close(spot, 552.2, 0.1), "{spot}");
    let hp = s.enemy.hp;
    assert!(circle_hits(&mut s, spot, -156.1, 2.0));
    apply_damage(&mut s, 20.0);
    assert!(game(&mut s).mobs[0].is_free() && s.enemy.hp == hp);
}

#[test]
fn a_ball_waits_and_then_flies_straight_at_the_player() {
    let mut s = open();
    game(&mut s).spawn_penguin(775.0); // se para en 177.2
    let player = (110.8, 19.54);
    let (mut arrived, mut first) = (0i32, None);
    for n in 0..60 * 6 {
        let mut g = *game(&mut s);
        g.step_mobs(&mut s, player, DT);
        g.step_shots(&mut s, player, DT);
        *game(&mut s) = g;
        if arrived == 0 && game(&mut s).mobs[0].penguin.there {
            arrived = n;
        }
        let Some(b) = pieces(&s, PieceKind::Baseball).first().copied() else { continue };
        let start = *first.get_or_insert((n, b));
        match n - start.0 {
            // `BulletRoot`: 50 px a su derecha y 41 arriba
            0..=19 => assert!(close(b.x, 185.0, 0.01) && close(b.y, -32.92, 0.01), "espera quieta"),
            // (4314) y (4338): [178.7, -8.7] y [128.6, 184.9]
            22 => assert!(close(b.x, 178.7, 0.3) && close(b.y, -8.7, 0.3), "{} {}", b.x, b.y),
            46 => assert!(close(b.x, 128.6, 0.5) && close(b.y, 184.9, 0.5), "{} {}", b.x, b.y),
            60 => break,
            _ => {}
        }
    }
    // Steam: nace en el 4080, llega en el 4146 y suelta la pelota en el 4292
    let ball = first.unwrap().0;
    assert!(arrived.abs_diff(66) <= 1 && ball.abs_diff(212) <= 1, "{arrived} {ball}");
}

/// La palmada espera a que el Animator acabe de rodar y de mecerse: el mismo pinguino tarda mas o menos segun a donde fue.
#[test]
fn claps_wait_for_the_animator() {
    for (goal, arrives, shoots) in [(1150.0, 99, 232), (775.0, 66, 212), (375.0, 78, 212), (50.0, 105, 232)] {
        let mut s = open();
        game(&mut s).spawn_penguin(goal);
        let (mut there, mut ball) = (0, 0);
        for n in 0..400 {
            let mut g = *game(&mut s);
            g.step_mobs(&mut s, (0.0, 0.0), DT);
            *game(&mut s) = g;
            there = if there == 0 && g.mobs[0].penguin.there { n } else { there };
            if g.shots.used() > 0 {
                ball = n;
                break;
            }
        }
        // Steam: 4031 -> 4130 -> 4263, 4080 -> 4146 -> 4292, 4129 -> 4207 -> 4341
        assert!(i32::abs(there - arrives) <= 1 && i32::abs(ball - shoots) <= 1, "{goal}: {there} {ball}");
    }
}

/// Al aplaudir su caja brinca con el (4386: centro en -95.2 en vez de -156.1).
#[test]
fn a_clapping_penguin_jumps() {
    let mut s = open();
    game(&mut s).spawn_penguin(1150.0);
    let (mut top, mut rest) = (f32::MIN, 0.0);
    for _ in 0..300 {
        let mut g = *game(&mut s);
        g.step_mobs(&mut s, (0.0, 0.0), DT);
        *game(&mut s) = g;
        match g.mobs[0].penguin.clip {
            penguin::Clip::Clap => top = top.max(g.mobs[0].foe.y),
            penguin::Clip::End => rest = g.mobs[0].foe.y,
            _ => {}
        }
    }
    assert!(close(rest, -156.1, 0.1) && close(top, -95.5, 1.5), "{rest} {top}");
}

#[test]
fn spawning_penguins_never_hit_player_on_center_swing() {
    let mut s = open();
    game(&mut s).spawn_penguin(1150.0);
    // Columpio central en SEAT_TOP = 19.5, justo sobre PENGUIN_X = 42.2.
    let (swing_x, swing_y) = (42.2, 19.5);
    let (py, hw, hh) = player_hurtbox(swing_y, true, false, false);
    for _ in 0..90 {
        assert!(
            !hits_player(&mut s, swing_x, py, hw, hh),
            "un pinguino recien salido no debe tocar al jugador sobre el columpio central"
        );
        let mut g = *game(&mut s);
        g.step_mobs(&mut s, (swing_x, swing_y), DT);
        *game(&mut s) = g;
    }
}

/// La cara tarda en hacer caso (acaba la vuelta de su reposo), abre la boca un segundo y suelta uno cada 0.8 s.
#[test]
fn the_mouth_opens_on_its_own_beat() {
    let mut waits = Vec::new();
    for late in 0..40 {
        let mut s = open();
        for _ in 0..late {
            update(&mut s, DT);
            quiet(&mut s);
        }
        game(&mut s).call_penguins();
        let (mut opens, mut births, mut shuts) = (None, Vec::new(), None);
        for n in 0..60 * 6 {
            let before = pieces(&s, PieceKind::Penguin).len();
            update(&mut s, DT);
            let attack = view(&s).attack_t;
            if attack >= 0.0 && opens.is_none() {
                opens = Some(n);
            }
            if pieces(&s, PieceKind::Penguin).len() > before {
                births.push(n);
            }
            if attack < 0.0 && opens.is_some() && shuts.is_none() {
                shuts = Some(n);
            }
        }
        let opens = opens.expect("abre la boca");
        waits.push(opens);
        // Steam: 3971 abre, 4031 / 4080 / 4129 / 4177 nacen y 4226 cierra
        assert_eq!(births[0] - opens, 60);
        assert!(births.windows(2).all(|w| w[1] - w[0] == 49), "{births:?}");
        assert!((49..=50).contains(&(shuts.unwrap() - births[births.len() - 1])));
    }
    waits.sort();
    assert!(waits[0] <= 1 && (38..=40).contains(&waits[39]), "{waits:?}");
}

#[test]
fn a_penguin_goes_through_its_four_acts() {
    let mut s = open();
    game(&mut s).call_penguins();
    let (mut mouth, mut acts) = (0, 0u8);
    for _ in 0..60 * 6 {
        update(&mut s, DT);
        for p in pieces(&s, PieceKind::Penguin) {
            assert!(p.t.is_finite() && p.t >= -1e-3);
            assert!(p.act != 0 || p.vx == 0.0, "en la boca su dibujo no se mueve");
            acts |= 1 << p.act;
            mouth += (p.act == 0 && p.half_w == 0.0 && acts == 1) as i32;
        }
    }
    // sin caja los primeros 30 cuadros
    assert!((30..=31).contains(&mouth) && acts == 0b1111, "{mouth} {acts:b}");
}
