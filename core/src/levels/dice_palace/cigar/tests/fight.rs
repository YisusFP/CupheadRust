//! La pelea entera: con los controles de las trazas, en las tres dificultades, y lo que las trazas no ensenan.
use super::*;

/// Los controles de Steam por `game_update`: el jugador salta entre los ceniceros igual que alli, nada lo toca y sus balas le
/// pegan al jefe en el mismo cuadro. Como en `golden_master`, la barra sale de la traza y con ella el cuadro de cada EX; el
/// retroceso que deja se corrige, porque depende del `deltaTime` real (`golden_ev.rs`).
#[test]
fn the_recorded_player_wins_the_same_fight() {
    for (name, turns) in RUNS {
        let Some(t) = trace::load(name) else { continue };
        let end = knockout(&t);
        let ghosts = births(&t, "_CigaretteGhost");
        let mut s = start_run(turns);
        crate::game_set_weapon(&mut *s, WEAPON_PEASHOT, WEAPON_NONE);
        s.hp = t.rows[0].hp;
        let (mut risen, mut slips, mut air, mut won) = (0, 0, 0, None);
        // vida de mas o de menos: la de ahora, cuantas veces cambio y la mayor
        let (mut apart, mut changes, mut most) = (0.0f32, 0, 0.0f32);
        for (k, r) in t.rows.iter().enumerate() {
            game(&mut s).haunt.x = ghosts.get(risen).map_or(0.0, |b| b.1.0);
            s.super_meter = r.meter;
            let ex_pressed = t.rows.get(k + 1).is_some_and(|n| n.meter < r.meter - 5.0);
            let was = game(&mut s).smoker.x;
            crate::game_update(&mut *s, &InputState { ex_pressed, ..r.input }, DT);
            copy_wait(&mut s, &t, k, was);
            assert_eq!(s.hp, r.hp, "{name} f{k}: lo toco algo");
            if s.level_won {
                won = Some(k + 1);
                break;
            }
            if k < end {
                let d = boss_hp(&s) - r.boss;
                changes += ((d - apart).abs() > 0.01) as u32;
                (apart, most) = (d, most.max(d.abs()));
            }
            risen += game(&mut s).ghosts.active().iter().any(|g| g.on && g.t < 1.5 * DT) as usize;
            slips += ((s.x - r.at.0).abs() > 0.05) as u32;
            s.x = r.at.0;
            air += (s.grounded != r.grounded || (s.y - r.at.1).abs() > 0.05) as u32;
        }
        let won = won.expect("K.O.");
        let left = t.rows[end - 1].boss;
        std::println!(
            "{name}: K.O. en {won} (Steam {end}, le quedaba {left}), vida a {most} como mucho en {changes} cambios, x corregida \
             {slips} veces, y distinta {air}"
        );
        assert!(slips <= 3 && air == 0, "{name}: {slips} {air}");
        // dispara cada 8 cuadros: una bala que roza la caja cuando encoge o se enciende mueve el K.O. eso mismo
        assert!(won.abs_diff(end) <= 9 && most < 12.4, "{name}: K.O. {won} ({end}), vida a {most}");
    }
}

fn boss_hp(s: &GameState) -> f32 {
    game_ref(s).life.hp
}

/// `<= 0`: 700 de vida son 175 balas de 4 justas. La cabeza carga cartas sin quitar vida y el cenicero del foso solo frena.
#[test]
fn only_the_body_hurts_and_he_falls_at_zero() {
    let mut s = start(DIFF_NORMAL, 4);
    let g = game(&mut s);
    (g.smoker.clip, g.smoker.t) = (smoker::ATTACK, 0.5);
    let (x, y, ..) = g.smoker.head().unwrap();
    assert!(circle_hits(&mut s, x, y, 5.0) && target_damageable(&s), "la cabeza carga cartas");
    apply_damage(&mut s, 4.0);
    assert!(circle_hits(&mut s, 0.0, -300.0, 5.0) && !target_damageable(&s), "el cenicero frena la bala");
    apply_damage(&mut s, 4.0);
    assert_eq!(boss_hp(&s), 700.0);
    assert!(!circle_hits(&mut s, 0.0, 100.0, 5.0));
    let (x, y, ..) = game(&mut s).smoker.body().unwrap();
    game(&mut s).ghosts.add(Ghost::new(0.0, DT));
    for shot in 1..=175 {
        assert!(!s.level_won && circle_hits(&mut s, x, y, 5.0) && vulnerable(&s), "bala {shot}");
        apply_damage(&mut s, 4.0);
    }
    assert!(s.level_won && !vulnerable(&s) && !circle_hits(&mut s, x, y, 5.0));
    let was = game(&mut s).ghosts[0].y;
    (0..60).for_each(|_| update(&mut s, DT));
    let g = game(&mut s);
    assert!(g.ghosts[0].y > was + 200.0, "Steam f1986 a f2124: humo y fantasmas siguen");
    assert_eq!((g.smoker.clip, g.cues[Cue::Death as usize]), (smoker::DEATH_LOOP, 1));
    assert!(g.cues[Cue::DeathEnd as usize] >= 2);
}

/// Sin traza (en las tres el jugador siempre esta del lado del centro): si queda entre el cenicero y el borde, el jefe sale de
/// espaldas al centro, escupe hacia fuera y antes de irse vuelve a su sitio.
#[test]
fn he_turns_to_a_player_behind_him() {
    for (on_right, player, away, home) in [(true, 610.0, 442.0, 370.0), (false, -610.0, -474.0, -398.0)] {
        let mut s = start(DIFF_NORMAL, 2);
        s.x = player;
        let b = |s: &GameState| game_ref(s).smoker;
        while !(b(&s).clip == smoker::IDLE && b(&s).on_right == on_right && b(&s).x != 377.0) {
            update(&mut s, DT);
        }
        assert_eq!((b(&s).x, b(&s).behind, b(&s).turned), (away, true, on_right));
        game(&mut s).spits.clear();
        while game(&mut s).spits.active().is_empty() {
            update(&mut s, DT);
        }
        let spit = game(&mut s).spits[0];
        assert!(spit.dir == player.signum() && (spit.x - away) * spit.dir > 0.0, "sale hacia el borde");
        while b(&s).behind {
            update(&mut s, DT);
        }
        assert_eq!((b(&s).clip, b(&s).x, b(&s).turned), (smoker::VANISH, home, !on_right));
    }
}

/// Sin traza (nadie se cae): de los ceniceros no se baja con abajo + salto, y al caminar fuera se cae al foso, que quita un
/// golpe y lanza hacia arriba.
#[test]
fn there_is_no_floor_between_the_ash_trays() {
    let mut s = start(DIFF_NORMAL, 7);
    let down = InputState { move_y: -1, jump_pressed: true, jump_held: true, ..IDLE_INPUT };
    crate::game_update(&mut *s, &down, DT);
    assert!(s.y >= TRAYS[0].1, "abajo + salto no lo atraviesa");
    (0..90).for_each(|_| crate::game_update(&mut *s, &IDLE_INPUT, DT));
    assert!(s.grounded && s.y == TRAYS[0].1);
    let right = InputState { move_x: 1, ..IDLE_INPUT };
    let (edge, hp) = (TRAYS[0].0 + TRAYS[0].2 + 25.01, s.hp);
    let (mut left_at, mut lowest) = (None, 0.0f32);
    while s.hp == hp {
        // sin humo ni fantasmas: solo cuenta el foso
        game(&mut s).spits.clear();
        game(&mut s).ghosts.clear();
        crate::game_update(&mut *s, &right, DT);
        if !s.grounded && left_at.is_none() {
            left_at = Some(s.x);
        }
        lowest = lowest.min(s.y);
        assert!(lowest > PIT_Y - 60.0, "se fue por el foso");
    }
    near(left_at.unwrap(), edge, 9.0, "suelta el cenicero");
    let mut highest = s.y;
    for _ in 0..60 {
        crate::game_update(&mut *s, &IDLE_INPUT, DT);
        highest = highest.max(s.y);
    }
    assert!(s.hp == hp - 1 && highest > -128.0, "un golpe y arriba: vida {}, {highest}", s.hp);
}

/// Peleas enteras con un jugador quieto: todo lo que puede tocarlo aparece y nada se sale de su sitio ni llena su lista.
#[test]
fn whole_fights_run_in_the_three_difficulties() {
    for (difficulty, hp) in [(DIFF_EASY, 700.0), (DIFF_NORMAL, 700.0), (DIFF_HARD, 850.0)] {
        for seed in [1, 5, 99] {
            let mut s = start(difficulty, seed);
            let (mut frames, mut hits, mut most) = (0, 0, (0, 0));
            while !s.level_won {
                frames += 1;
                assert!(frames < 60 * 240);
                (s.hp, s.invuln_timer) = (3, 1.0);
                crate::game_update(&mut *s, &IDLE_INPUT, DT);
                hits += hits_player(&mut s, -430.0, -65.98, 25.0, 52.5) as u32;
                let g = game(&mut s);
                assert_eq!(g.life.max_hp, hp);
                let (spits, ghosts) = (g.spits.active(), g.ghosts.active());
                most.0 = most.0.max(spits.iter().filter(|s| s.on).count());
                most.1 = most.1.max(ghosts.iter().filter(|g| g.on).count());
                let v = CigarView::of(&s);
                assert!(v.pieces.iter().all(|p| p.x.abs() < 1200.0 && p.t >= 0.0 && p.y.is_finite()));
                assert!(v.x.abs() < 480.0 && v.t >= 0.0);
                if frames % 10 == 0 {
                    apply_damage(&mut s, 4.0);
                }
            }
            let cues = game(&mut s).cues;
            assert!(cues[..=Cue::Death as usize].iter().all(|&c| c > 0), "{cues:?}");
            assert!(hits > 30 && most.0 < N_SPITS && most.1 < N_GHOSTS, "{hits} {most:?}");
        }
    }
}
