//! La pelea de principio a fin en las tres dificultades, y el cableado con el motor.
use super::super::airplane::Flight;
use super::super::guard::Step;
use super::*;

/// Lo que se llego a ver en una pelea.
#[derive(Default, PartialEq, Debug)]
struct Seen {
    bombs: bool,
    grunts: bool,
    triangle: bool,
    follower: bool,
    chain_shots: bool,
    saws: bool,
    bolts: bool,
}

/// Pelea entera haciendo `dps` de dano (por `apply_damage`) con el jugador flotando.
fn fight(difficulty: u8, seed: u32, dps: f32) -> (Box<GameState>, Seen, u32) {
    let mut s = start(difficulty, seed);
    let mut seen = Seen::default();
    let mut frame = 0;
    while !s.level_won && frame < 60 * 600 {
        frame += 1;
        let x = if (frame / 500) % 2 == 0 { -300.0 } else { 300.0 };
        apply_damage(&mut s, dps * DT);
        hover(&mut s, x, 100.0);
        let g = game_ref(&s);
        seen.bombs |= g.bombs.active().iter().any(|b| b.alive);
        seen.grunts |= g.grunts.active().iter().any(|b| b.alive);
        seen.triangle |= g.seeds.active().iter().any(|p| p.kind == 2);
        seen.follower |= g.followers.active().iter().any(|f| f.alive);
        seen.chain_shots |= g.spits.active().iter().any(|p| p.alive);
        seen.saws |= g.saws().iter().any(Option::is_some);
        seen.bolts |= g.bolts.active().iter().any(|b| b.alive);
        let v = BeeView::of(&s);
        assert!(
            v.n_platforms > 3 && (v.n_pieces as usize) < super::super::view::MAX_PIECES,
            "{frame}: {} {} {}",
            v.n_platforms,
            v.n_pieces,
            g.platforms.speed
        );
    }
    (s, seen, frame)
}

#[test]
fn normal_and_hard_go_from_the_guard_to_the_airplane_ko() {
    for (difficulty, hp) in [(DIFF_NORMAL, 1200.0), (DIFF_HARD, 1400.0)] {
        for seed in [7, 1234] {
            let (mut s, seen, frame) = fight(difficulty, seed, 8.0);
            assert!(s.level_won && s.enemy.max_hp == hp, "{difficulty}: {frame} {}", s.enemy.hp);
            assert!(seen.bombs && seen.grunts && seen.saws && seen.bolts, "{difficulty}: {seen:?}");
            assert!(seen.triangle && seen.follower && seen.chain_shots, "{difficulty}: {seen:?}");
            assert_eq!(game_ref(&s).plane.flight, Flight::Dead);
            let mut booms = 0;
            for _ in 0..300 {
                hover(&mut s, 0.0, 100.0);
                let seen = |v: &crate::Vfx| v.active && v.kind == VFX_BOSS_EXPLO && v.x.abs() < 640.0 && v.y < 360.0;
                booms += s.vfx.iter().filter(|v| seen(v)).count();
            }
            assert!(booms > 0, "las explosiones del K.O. salen en pantalla");
            assert!(game_ref(&s).life.ko_finished() && death_progress(&s) == 1.0);
            assert!(game_ref(&s).saws().iter().all(Option::is_none) && !hits_player(&mut s, 0.0, -200.0, 20.0, 40.0));
        }
    }
}

#[test]
fn easy_has_no_airplane_and_ends_with_the_endless_chain() {
    let (s, seen, frame) = fight(DIFF_EASY, 99, 6.0);
    assert!(s.level_won && s.enemy.max_hp == 1000.0, "{frame} {}", s.enemy.hp);
    assert!(seen.bombs && seen.grunts && seen.chain_shots && !seen.saws && !seen.bolts, "{seen:?}");
    assert!(seen.triangle || seen.follower);
    assert_eq!(game_ref(&s).plane.flight, Flight::Away);
}

#[test]
fn the_fight_is_deterministic() {
    let run = || {
        let (s, _, frame) = fight(DIFF_NORMAL, 5, 10.0);
        (frame, s.rng, s.enemy.hp, game_ref(&s).platforms.speed)
    };
    assert_eq!(run(), run());
}

#[test]
fn the_guard_leaves_when_his_health_share_is_gone() {
    let mut s = start(DIFF_NORMAL, 3);
    for _ in 0..90 {
        hover(&mut s, -300.0, 100.0);
    }
    assert!(game_ref(&s).guard.circle().is_some());
    apply_damage(&mut s, 264.0); // 936 / 1200 = 0.78: todavia no baja de ahi
    assert_eq!(s.enemy.phase, 0);
    apply_damage(&mut s, 1.0);
    hover(&mut s, -300.0, 100.0);
    assert!(s.enemy.phase == 1 && game_ref(&s).guard.step == Step::Leave && !vulnerable(&s));
    // se despide 2 s, se va volando y entra la reina
    let mut n = 0;
    while game_ref(&s).queen.act == Act::Idle && n < 1200 {
        hover(&mut s, -300.0, 100.0);
        n += 1;
    }
    assert!(n > 120 && game_ref(&s).guard.step == Step::Gone, "{n}");
}

#[test]
fn real_shots_reach_the_guard() {
    let mut s = start(DIFF_NORMAL, 11);
    crate::game_set_weapon(&mut *s, WEAPON_PEASHOT, WEAPON_NONE);
    for _ in 0..600 {
        let y = game_ref(&s).guard.y;
        (s.x, s.y, s.y_norm, s.grounded, s.hp, s.invuln_timer, s.facing) = (-300.0, y - 20.0, 0.0, false, 3, 1.0, 1);
        play(&mut s, true);
    }
    assert!(s.enemy.hp < 1150.0, "hp {}", s.enemy.hp);
}

#[test]
fn standing_on_a_platform_rides_it_and_can_drop_into_the_honey() {
    let mut s = start(DIFF_NORMAL, 4);
    for _ in 0..90 {
        s.invuln_timer = 1.0;
        play(&mut s, false);
    }
    assert!(s.grounded && can_drop_through(&s), "y {}", s.y);
    let before = s.y;
    for _ in 0..30 {
        s.invuln_timer = 1.0;
        play(&mut s, false);
    }
    close(before - s.y, 50.0 * 0.65, 8.0, "baja con la plataforma");
    drop_through(&mut s);
    assert!(!s.grounded && !can_drop_through(&s));
    // debajo no queda nada hasta la miel, o cae en otra fila
    s.invuln_timer = 0.0;
    let hp = s.hp;
    for _ in 0..180 {
        play(&mut s, false);
    }
    assert!(s.grounded || s.hp < hp, "y {} hp {}", s.y, s.hp);
    assert_eq!(floor_y(), -1438.0);
}

#[test]
fn pink_bits_parry_and_followers_survive_the_parry() {
    let mut s = start(DIFF_NORMAL, 8);
    let g = game(&mut s);
    g.seeds.add(Proj { kind: 2, x: 0.0, y: 0.0, r: 20.0, ttl: 5.0, ..Proj::default() });
    g.followers.add(super::super::queen::Follower { alive: true, t: 90, x: 300.0, y: 0.0, ..Default::default() });
    (s.x, s.y, s.parry_timer, s.grounded) = (0.0, 0.0, 0.2, false);
    assert!(try_parry(&mut s, 0.0) && game_ref(&s).seeds.active()[0].kind == 0);
    (s.x, s.parry_timer) = (300.0, 0.2);
    let meter = s.super_meter;
    assert!(try_parry(&mut s, 0.0));
    close(s.super_meter - meter, EX_COST * 0.25, 0.01, "cuarto de carta");
    s.parry_timer = 0.2;
    assert!(!try_parry(&mut s, 0.0), "espera 0.4 s");
    assert!(game_ref(&s).followers.active()[0].alive);
}

#[test]
fn view_and_difficulty_reset() {
    let mut s = start(DIFF_HARD, 2);
    let mut v = Box::new(BeeView::of(&s));
    assert_eq!(crate::bee_view(&*s, &mut *v), 1);
    assert!(v.phase == 0 && v.guard_x == 942.0 && s.enemy.max_hp == 1400.0);
    crate::game_set_difficulty(&mut *s, DIFF_EASY);
    assert_eq!(s.enemy.max_hp, 1000.0);
    let other = test_state(1);
    assert_eq!(crate::bee_view(&*other, &mut *v), 0);
}

#[test]
fn the_view_shows_blasts_trails_pops_and_the_ko_clock() {
    let mut s = start(DIFF_NORMAL, 11);
    let mut seen = [false; 6];
    let mut hive = BeeView::of(&s).hive;
    let mut changed = false;
    for frame in 0..60 * 200 {
        if s.level_won {
            break;
        }
        apply_damage(&mut s, 14.0 * DT);
        // de vez en cuando se revienta una obrera
        let g = game(&mut s);
        if let Some(i) = g.grunts.active().iter().position(|b| b.alive && b.case_t == 0) {
            if frame % 30 == 0 {
                g.target = Target::Grunt(i as u8);
                apply_damage(&mut s, 100.0);
            }
        }
        hover(&mut s, 0.0, 100.0);
        let v = BeeView::of(&s);
        for f in &v.fx[..v.n_fx as usize] {
            seen[f.kind as usize] = true;
        }
        changed |= v.hive != hive;
        hive = v.hive;
        assert!(v.hive.iter().all(|&h| h < 9) && v.mid < 4 && v.ko_t == 0);
        assert!((v.n_platforms as usize) <= super::super::view::MAX_PLATFORMS);
    }
    assert!(s.level_won);
    assert_eq!(seen, [false, true, true, true, true, true], "explosion, reventon, estelas y humo");
    assert!(changed, "los paneles cambian al dar la vuelta");
    for _ in 0..90 {
        hover(&mut s, 0.0, 100.0);
    }
    // el motor congela el nivel mientras dura la tarjeta de K.O.
    assert_eq!(BeeView::of(&s).ko_t, 90 - (WIN_KO_LEN * 60.0) as u16);
}

/// La cabeza de la cadena sigue los tiempos de `spit_start` y de cada escupitajo (222556: primer disparo f1815).
#[test]
fn the_hanging_head_spits_on_the_beat() {
    use super::super::chain::HeadClip;
    let mut state = start(1, 1);
    let g = game(&mut state);
    g.queen.enter(Act::Chain);
    let mut shots = 0;
    for t in 1..900u16 {
        g.queen.t = t;
        let (clip, since) = g.head_clip();
        shots += u16::from(clip == HeadClip::Attack && since == 6);
        match t {
            208 => assert_eq!(clip, HeadClip::Closed),
            209 => assert_eq!((clip, since), (HeadClip::SpitStart, 0)),
            361 => assert_eq!(clip, HeadClip::Delay),
            // la bala sale 6 cuadros despues de empezar el clip
            368 => assert_eq!((clip, since), (HeadClip::Attack, 6)),
            840 => assert_eq!(clip, HeadClip::End),
            860 => assert_eq!(clip, HeadClip::EndLoop),
            _ => {}
        }
    }
    assert_eq!(shots, 6);
}

/// `platforms/pc/bee_audio.h` toca el disparo cuando la pieza dice que acaba de salir: una vez por bala o rafaga.
#[test]
fn every_shot_announces_itself_once() {
    let mut s = start(DIFF_HARD, 7);
    let (mut bolts, mut volleys, mut triangles) = (0, 0, 0);
    for frame in 0..60 * 400 {
        if s.level_won {
            break;
        }
        apply_damage(&mut s, 5.0 * DT);
        hover(&mut s, if (frame / 500) % 2 == 0 { -300.0 } else { 300.0 }, 100.0);
        for p in BeeView::of(&s).pieces() {
            match p.kind {
                PieceKind::Bolt if p.t == 1 => {
                    assert!(p.angle == 90.0 && p.y < 0.0, "{frame}: una bala que ya iba de vuelta dice que sale");
                    bolts += 1;
                }
                PieceKind::Triangle => {
                    triangles += u32::from(p.t == 1);
                    volleys += u32::from(p.h == 0.0);
                }
                _ => {}
            }
        }
    }
    let each = u32::from(game_ref(&s).props().triangle.volleys);
    assert!(s.level_won && bolts > 0 && triangles > 0);
    assert!(volleys > 0 && volleys <= triangles * each, "{volleys} rafagas de {triangles} triangulos");
}
