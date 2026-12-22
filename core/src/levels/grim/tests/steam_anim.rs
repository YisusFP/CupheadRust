//! Los `Animator` contra Steam (Normal), de las filas `A` y los sprites grabados en `trace_dragon_20261221_*`. Los
//! cuadros en que el juego se detuvo por un parry (10 u 11 cada uno) no cuentan como tiempo de animacion.
use super::super::anim::Clip;
use super::super::clouds::Cloud;
use super::super::heads::TorchStep;
use super::super::marchers::*;
use super::super::view::cloud_state;
use super::*;

/// Avanza un cuadro sin que nada dane al jugador.
fn tick(s: &mut GameState) {
    float_at(s, -200.0, 0.0);
    play(s, &pad(0, 0, false, false));
}

/// Cuanto dura en cuadros cada clip de la fase 1.
fn clip_lengths(s: &mut GameState, frames: u32) -> Vec<(u8, u32)> {
    let mut seen: Vec<(u8, u32)> = Vec::from([(game_ref(s).clip, 0)]);
    let mut t = 0.0;
    for _ in 0..frames {
        tick(s);
        let g = game_ref(s);
        if g.clip != seen[seen.len() - 1].0 || g.clip_t < t {
            seen.push((g.clip, 0));
        }
        t = g.clip_t;
        seen.last_mut().unwrap().1 += 1;
    }
    seen.pop(); // el ultimo quedo a medias
    seen
}

#[test]
fn every_dragon_clip_lasts_as_long_as_in_steam() {
    for seed in 1..9 {
        let mut s = start(DIFF_NORMAL, seed);
        apply_damage(&mut s, 1700.0 * 0.12); // segundo tramo: meteoros y anillos
        let seen = clip_lengths(&mut s, 3000);
        assert!(seen.len() > 20);
        // 215844 f0-f8 y f8-f87
        assert_eq!(seen[0], (Clip::Intro as u8, 7));
        assert!((79..=81).contains(&seen[1].1), "{:?}", seen[1]);
        for &(clip, n) in &seen[2..] {
            let laps = |lap: u32| (n + 1) % lap <= 2;
            let ok = match clip {
                c if c == Clip::PeashotIn as u8 || c == Clip::PeashotOut as u8 => (39..=41).contains(&n),
                // 215844 f127-f429: siete vueltas y dos parries
                c if c == Clip::PeashotIdle as u8 => laps(40),
                // 215844 f481-f601, f1073-f1233; 215715 f1513-f1593
                c if c == Clip::Idle as u8 => laps(40) && (79..=161).contains(&n),
                // 215844 f601-f621, f621-f721, f721-f731, f731-f753, f753-f771, f1053-f1073
                c if c == Clip::MeteorStart as u8 || c == Clip::MeteorOut as u8 => (19..=21).contains(&n),
                c if c == Clip::MeteorLoop as u8 => (99..=101).contains(&n),
                c if c == Clip::MeteorEnd as u8 => (9..=11).contains(&n),
                c if c == Clip::MeteorAttack as u8 => (22..=23).contains(&n),
                c if c == Clip::MeteorBack as u8 => (17..=18).contains(&n),
                _ => false,
            };
            assert!(ok, "semilla {seed}: clip {clip} dura {n} cuadros");
        }
    }
}

#[test]
fn the_middle_head_warns_and_burns_like_in_steam() {
    let mut s = start(DIFF_NORMAL, 8);
    reach(&mut s, HEADS_STAGE);
    let mut frame = 0;
    while game_ref(&s).heads.torch == TorchStep::Wait {
        tick(&mut s);
        frame += 1;
        assert!(frame < 1200);
    }
    // arranca al acabar una vuelta de las cabezas (cuadro 87.5 de 90)
    let mark = (game_ref(&s).t * 60.0 + 0.5) as u32 % 90;
    assert!((87..=89).contains(&mark), "{mark}");
    let (mut lit, mut turns) = (false, Vec::new());
    let mut age = 0;
    while game_ref(&s).heads.torch != TorchStep::Wait {
        tick(&mut s);
        age += 1;
        let on = matches!(game_ref(&s).torch_clock(), Some((true, _)));
        if on != lit {
            turns.push(age);
            lit = on;
        }
    }
    // 215844: el aviso empieza en f4617; `Torch` prende en f4769 y f4927 y se apaga en f4829 y f4987
    assert_eq!(turns.len(), 4);
    for (got, steam) in turns.iter().zip([152_i32, 212, 310, 370]) {
        assert!((*got - steam).abs() <= 3, "{turns:?}");
    }
}

#[test]
fn clouds_sink_in_two_frames_and_rise_in_seven() {
    // `cloud_platform_*_on` y `_off`
    let f = anim::FRAME;
    assert_eq!(cloud_state(true, 0.0).0, 1);
    assert_eq!(cloud_state(true, 2.0 * f).0, 2);
    assert_eq!(cloud_state(false, 6.9 * f).0, 3);
    assert_eq!(cloud_state(false, 7.1 * f).0, 0);
    let mut s = start(DIFF_NORMAL, 7);
    for _ in 0..12 {
        play(&mut s, &pad(0, 0, false, false));
    }
    let held: Vec<Cloud> = game_ref(&s).clouds.pool.active().iter().filter(|c| c.held).copied().collect();
    assert_eq!(held.len(), 1);
    assert_eq!((held[0].x, held[0].y), (game_ref(&s).clouds.pool.all()[0].x, -161.0));
}

#[test]
fn the_breath_only_stops_between_laps() {
    // 215844 f2076-f2141: seis cuadros de salida, vueltas enteras de seis y siete para recogerse
    let mut s = start(DIFF_NORMAL, 4);
    reach(&mut s, MARCH_STAGE);
    let (mut was, mut since) = (game_ref(&s).breath.stage, 0);
    let mut lengths = Vec::new();
    for _ in 0..1500 {
        tick(&mut s);
        since += 1;
        let now = game_ref(&s).breath.stage;
        if now != was && !matches!(now, BREATH_FADE | SMOKE_FADE) {
            lengths.push((was, since));
            (was, since) = (now, 0);
        }
    }
    assert!(lengths.len() > 12);
    for (stage, n) in lengths.into_iter().skip(1) {
        let ok = match stage {
            BREATH_WARN | SMOKE_START => (15..=16).contains(&n),
            BREATH_END | SMOKE_END => (17..=18).contains(&n),
            BREATH_FIRE => (n + 1) % 15 <= 2,
            SMOKE_LOOP => (n + 1) % 20 <= 2,
            _ => (15..=17).contains(&n),
        };
        assert!(ok, "etapa {stage}: {n} cuadros");
    }
}
