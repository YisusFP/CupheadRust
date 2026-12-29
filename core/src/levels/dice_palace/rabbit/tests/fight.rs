//! La pelea por `game_update`: con los botones de Steam y con un jugador quieto.
use super::steam::Fight;
use super::*;

/// Los botones de la traza por el juego entero. Jugador, balas, plataforma y golpes son los del port; cada cuadro se mide
/// cuanto se aparta el jugador y se vuelve a poner en su sitio. El EX se cuenta aparte: en Steam dispara y retrocede (3,8 px
/// por cuadro) con el reloj de su animacion, un cuadro antes o despues. La pausa del parry dura lo que duro alli.
fn play(name: &str, fight: Option<Fight>) {
    let Some(f) = fight else { return };
    let mut s = f.start();
    (s.hp, s.super_meter) = (f.t.rows[0].hp, f.t.rows[0].meter);
    let (mut moved, mut in_ex, mut air, mut hp_off, mut parries, mut boss) = (Vec::new(), 0, 0, 0, Vec::new(), 0.0f32);
    for (k, row) in f.t.rows.iter().enumerate().take(f.ko) {
        let step = game_ref(&s).boss.step;
        // si el parry salio un cuadro antes, espera a la pausa de Steam
        let early = parries.last() == Some(&k) && f.t.rows[k + 1].paused;
        s.hitstop_timer = if row.paused || early { DT } else { 0.0 };
        s.sfx_flags &= !SFX_PARRY;
        let ex = s.ex_timer > 0.0;
        crate::game_update(&mut *s, &row.input, DT);
        if s.sfx_flags & SFX_PARRY != 0 {
            parries.push(k + 1);
        }
        if game_ref(&s).boss.step != step {
            f.deal(game(&mut s), k + 1);
        }
        if (s.x - row.at.0).hypot(s.y - row.at.1) > 1.0 {
            if ex {
                in_ex += 1;
            } else {
                moved.push(k);
            }
        }
        (s.x, s.y) = row.at;
        air += (s.grounded != row.grounded) as usize;
        hp_off += (s.hp != row.hp) as usize;
        boss = boss.max((s.enemy.hp - row.boss).abs());
    }
    std::println!(
        "{name}: {} cuadros; jugador a mas de 1 px en {} ({in_ex} en un EX; el resto {moved:?}), aire/suelo distinto {air}, vida distinta {hp_off}, \
         vida del jefe hasta {boss:.1}, parrys {parries:?}",
        f.ko,
        moved.len() + in_ex
    );
    assert!(moved.len() <= 8 && in_ex <= 30 && air <= 1 && hp_off <= 1, "{moved:?} {air} {hp_off}");
    let steam: Vec<usize> = f.t.rows.iter().enumerate().filter(|(k, r)| r.parry && *k < f.ko).map(|r| r.0).collect();
    assert_eq!(parries.len(), steam.len());
    assert!(parries.iter().zip(&steam).all(|(a, b)| a.abs_diff(*b) <= 1), "{parries:?} {steam:?}");
    // dos toques del EX (8,33) en vuelo
    assert!(boss < 16.7, "{boss}");
}

#[test]
fn the_steam_buttons_replay_the_whole_fight() {
    play("A", Fight::a());
    play("B", Fight::b());
}

/// La camara de Steam, sin contar las sacudidas de los golpes y los EX.
#[test]
fn the_camera_follows_like_in_steam() {
    let Some(f) = Fight::b() else { return };
    let path = std::format!("{}/src/tests/traces/trace_{B}_boss.csv", env!("CARGO_MANIFEST_DIR"));
    let text = std::fs::read_to_string(path).unwrap();
    let steam: Vec<f32> = text
        .lines()
        .filter(|l| l.contains(",K,camera,"))
        .map(|l| l.split(',').nth(3).unwrap().parse().unwrap())
        .collect();
    let mut s = f.start();
    near(s.cam_x, steam[0], 0.05, "en WALLOP!");
    let mut off = 0;
    for k in 0..f.ko - 1 {
        s.x = f.t.rows[k].at.0;
        if !f.t.rows[k].paused {
            crate::vfx::update_camera(&mut s, DT);
        }
        off += ((s.cam_x - steam[k + 1]).abs() > 1.0) as usize;
    }
    std::println!("camara a mas de 1 px en {off} de {}", f.ko);
    assert!(off * 10 < f.ko, "{off}");
}

/// Las balas de Steam que llegan al conejo: las que dan en el cuerpo bajan su vida y las que dan en la chistera, no.
#[test]
fn the_hat_stops_bullets_without_taking_damage() {
    let mut s = start(DIFF_NORMAL, 3);
    // A: a la altura de los pies del jugador en el suelo, las balas mueren en x = 363 sin quitar vida
    assert!(!circle_hits(&mut s, 325.7, -240.0, PEASHOT_RADIUS));
    assert!(circle_hits(&mut s, 363.2, -240.0, PEASHOT_RADIUS) && !target_damageable(&s));
    apply_damage(&mut s, 4.0);
    assert_eq!(game_ref(&s).life.hp, 700.0);
    assert!(circle_hits(&mut s, 363.2, 0.0, PEASHOT_RADIUS) && target_damageable(&s) && vulnerable(&s));
    apply_damage(&mut s, 4.0);
    assert_eq!(game_ref(&s).life.hp, 696.0);
    assert!(hits_player(&mut s, 330.0, -239.99, 25.0, 52.5) && hits_player(&mut s, 350.0, 100.0, 25.0, 52.5));
}

/// Cae con cero justo (`DealDamage`: `health <= 0`) y las calaveras salen volando 60 cuadros a 41,7 px (B f1710-f1769).
#[test]
fn the_knockout_flings_the_skulls() {
    let mut s = start(DIFF_NORMAL, 9);
    while game_ref(&s).ring.stage != ring::Stage::Spin {
        update(&mut s, DT);
    }
    apply_damage(&mut s, 699.0);
    assert!(!s.level_won);
    apply_damage(&mut s, 1.0);
    assert!(s.level_won && game_ref(&s).boss.clip == boss::DEATH && !vulnerable(&s));
    assert_eq!(game_ref(&s).cues[Cue::Death as usize], 1);
    let mut before: Vec<_> = game_ref(&s).ring.orbs().collect();
    let mut frames = 0;
    loop {
        update(&mut s, DT);
        let now: Vec<_> = game_ref(&s).ring.orbs().collect();
        if now.is_empty() {
            break;
        }
        before.iter().zip(&now).for_each(|(a, b)| near((a.0 - b.0).hypot(a.1 - b.1), 41.67, 0.05, "calavera"));
        assert!(!hits_player(&mut s, now[0].0, now[0].1, 25.0, 52.5), "ya no lastiman");
        (before, frames) = (now, frames + 1);
    }
    assert!((59..=61).contains(&frames), "{frames}");
}

/// Abajo + salto atraviesa la plataforma; al caer sobre ella se hunde y rebota (A f38-f48).
#[test]
fn the_platform_sinks_and_can_be_dropped_through() {
    let mut s = start(DIFF_NORMAL, 2);
    (s.x, s.y, s.grounded, s.y_norm) = (-200.0, 0.0, false, 0.0);
    while !s.grounded {
        crate::game_update(&mut *s, &IDLE_INPUT, DT);
    }
    let low = (0..30).fold(f32::MAX, |low, _| {
        crate::game_update(&mut *s, &IDLE_INPUT, DT);
        low.min(s.y)
    });
    near(low, -69.94, 0.01, "fondo del rebote");
    near(s.y, -64.94, 0.01, "con el jugador encima");
    assert!(can_drop_through(&s));
    let down = InputState { move_y: -1, jump_pressed: true, jump_held: true, ..IDLE_INPUT };
    crate::game_update(&mut *s, &down, DT);
    assert!(!s.grounded && !can_drop_through(&s));
    for _ in 0..60 {
        crate::game_update(&mut *s, &IDLE_INPUT, DT);
    }
    near(s.y, FLOOR, 0.01, "acaba en el suelo");
}

/// Peleas enteras con un jugador quieto: salen los dos ataques, lastiman, y nadie se sale de su sitio.
#[test]
fn whole_fights_run_in_the_three_difficulties() {
    for (difficulty, hp, pinks) in [(DIFF_EASY, 700.0, 2), (DIFF_NORMAL, 700.0, 2), (DIFF_HARD, 850.0, 1)] {
        for seed in [1, 5, 99] {
            let mut s = start(difficulty, seed);
            let (mut hits, mut rings, mut rows, mut frames) = (0, 0, 0, 0);
            while !s.level_won {
                frames += 1;
                assert!(frames < 60 * 240);
                (s.hp, s.invuln_timer) = (3, 1.0);
                let before = *game_ref(&s);
                crate::game_update(&mut *s, &IDLE_INPUT, DT);
                let g = game_ref(&s);
                assert_eq!(g.life.max_hp, hp);
                if g.boss.step != before.boss.step && g.boss.step == Step::CardsCharge {
                    rows += 1;
                    assert_eq!(g.cards.iter().filter(|c| c.pink).count(), pinks);
                }
                rings += (g.cues[Cue::RingBurst as usize] != before.cues[Cue::RingBurst as usize]) as u32;
                let (px, py) = player_center(&s);
                hits += hits_player(&mut s, px, py, 25.0, 52.5) as u32;
                let v = RabbitView::of(&s);
                let seen = &v.pieces[..v.n_pieces as usize];
                assert!(seen.iter().all(|p| p.x.abs() < 1000.0 && p.t >= 0.0 && (0.0..=1.0).contains(&p.alpha)));
                if frames % 20 == 0 {
                    apply_damage(&mut s, 4.0);
                }
            }
            assert!(hits > 20 && rings > 3 && rows > 3, "{hits} {rings} {rows}");
        }
    }
}
