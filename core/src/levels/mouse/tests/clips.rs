//! Los clips de la vista contra los sprites que grabo `trace_mouse_20261221_222917_av.jsonl` (y `_222756`).
use super::super::cat::HeadClip;
use super::super::claw::{self, PawClip};
use super::super::ghosts::GhostStage;
use super::super::scenery::NEVER;
use super::super::view::{CanClip, GhostClip, RatClip, TopClip};
use super::*;

const NORMAL: &props::Props = &PROPS[DIFF_NORMAL as usize];

/// Gato ya fuera de la pared, con su primer patron elegido.
fn cat_stage(seed: u32, index_of: CatPattern) -> Box<GameState> {
    let mut s = start(DIFF_NORMAL, seed);
    loop {
        let cat = Cat::new(NORMAL, &mut s.rng);
        let g = game(&mut s);
        (g.stage, g.cat) = (Stage::Cat, cat);
        g.cat.start();
        // el indice inicial es al azar: se prueba hasta dar con el patron
        let mut probe = g.cat;
        let mut rng = 1;
        for _ in 0..305 {
            probe.step(NORMAL, &mut Ghosts::new(), &mut Pool::default(), &mut rng);
        }
        if probe.action == cat::CatAction::Cued(index_of) {
            return s;
        }
    }
}

#[test]
fn intro_plays_from_the_cards_and_ends_after_wallop() {
    let mut s = start(DIFF_NORMAL, 1);
    s.intro_state = INTRO_STATE_BATTLE;
    s.intro_timer = 0.5;
    assert_eq!(MouseView::of(&s).top_clip, TopClip::IntroStart);
    s.intro_timer = INTRO_CARD_START + INTRO_READY_LEN;
    let v = MouseView::of(&s);
    // (0) `Intro` va por el 0.936 de 125 cuadros
    assert_eq!((v.top_clip, v.can_clip), (TopClip::Intro, CanClip::Up));
    near(v.top_t as f32, 117.0, 2.5);
    s.intro_state = INTRO_STATE_FIGHT;
    for _ in 0..30 {
        level_tick(&mut s);
    }
    let v = MouseView::of(&s);
    assert_eq!((v.top_clip, v.can_clip, v.wheel), (TopClip::Nothing, CanClip::Idle, 255));
}

#[test]
fn the_fight_starts_with_wallop() {
    let mut s = start(DIFF_NORMAL, 3);
    s.intro_state = INTRO_STATE_SPAWN;
    game(&mut s).index = 2; // catapulta
    for _ in 0..70 {
        tick(&mut s);
    }
    let v = MouseView::of(&s);
    assert_eq!((v.top_clip, v.can_clip), (TopClip::CatapultIdle, CanClip::Move));
}

#[test]
fn catapult_rises_pumps_and_shoots_with_the_ball() {
    let mut s = start(DIFF_NORMAL, 3);
    game(&mut s).index = 2;
    let mut seen = Vec::new();
    let mut fired = Vec::new();
    for frame in 0..=620u16 {
        level_tick(&mut s);
        let v = MouseView::of(&s);
        if seen.last().is_none_or(|(c, _)| *c != v.top_clip) {
            seen.push((v.top_clip, frame));
        }
        if sprites(&s, SpriteKind::CatapultBall).iter().any(|b| b.t == 0) {
            fired.push((frame, v.top_clip, v.top_t));
            assert_eq!(v.catapult_y, 0.0);
        }
    }
    let order: Vec<TopClip> = seen.iter().map(|s| s.0).skip_while(|c| *c != TopClip::CatapultIdle).collect();
    use TopClip::{CatapultIdle as I, CatapultLoop as L, CatapultPump as P, CatapultShoot as S};
    assert_eq!(order[..9], [I, P, L, S, I, P, L, S, I]);
    // la bomba sale en el cuadro 5 (de 24 por segundo) de `Shoot`
    assert_eq!(fired, [(270, S, 12), (450, S, 12)]);
}

#[test]
fn cat_head_leans_and_turns_like_steam() {
    // ataque en 3575 (`attackDelay` = 60 cuadros); centro del collider en cada cuadro
    let mut c = Cat::new(NORMAL, &mut 1);
    c.start();
    c.t = 400;
    let mut at = |left: bool, frame: u16| {
        (c.action, c.a) = (cat::CatAction::Claw { left }, frame - 3575 + 60);
        c.head(NORMAL).unwrap().center()
    };
    let steam = [
        (3580, -10.1, 190.5),
        (3586, -19.0, 182.0),
        (3598, -36.0, 165.5),
        (3610, -45.7, 156.1),
        (3622, -48.1, 153.7),
        (3640, -46.1, 155.7),
        (3664, -37.3, 164.3),
        (3688, -25.5, 175.7),
        (3712, -12.1, 188.6),
        (3736, -3.3, 196.9),
        (3760, 0.0, 200.0),
    ];
    for (frame, x, y) in steam {
        let p = at(true, frame);
        near(p.0, x, 2.5);
        near(p.1, y, 2.5);
    }
    // con la derecha el giro va al reves respecto a la cabeza reflejada
    let p = at(false, 3622);
    near(p.0, 79.7, 0.5);
    near(p.1, 150.3, 0.5);
}

#[test]
fn cat_waits_for_its_clip_and_never_attacks_mid_blink() {
    // (3387) `Idle_Right`; (3514) zarpazo izquierdo al acabar la segunda vuelta de `Idle_Right`
    let mut s = cat_stage(5, CatPattern::LeftClaw);
    let mut began = 0;
    let mut blinked = false;
    for t in 1..=4000u16 {
        level_tick(&mut s);
        let v = MouseView::of(&s);
        blinked |= v.blinking;
        assert!(!v.blinking || matches!(v.head_clip, HeadClip::Idle | HeadClip::IdleBack));
        if began == 0 && v.head_clip == HeadClip::ClawStart {
            began = t;
        }
    }
    let first = began - 300;
    assert!([28, 28 + 95].iter().any(|w| first.abs_diff(*w) <= 2), "{first}");
    assert!(blinked);
}

#[test]
fn jail_timing_matches_without_counting_parry_pauses() {
    // (3857) `Jail_Start`; (3879) fantasmas; (4113) patron siguiente = 185 + 60 cuadros, sin los 11 de un parry
    let mut s = cat_stage(9, CatPattern::GhostMouse);
    let (mut jail, mut ghosts, mut free) = (0, 0, 0);
    for t in 1..=1500u16 {
        level_tick(&mut s);
        let clip = MouseView::of(&s).head_clip;
        if jail == 0 && clip == HeadClip::JailStart {
            jail = t;
        }
        if ghosts == 0 && game_ref(&s).ghosts.list[0].stage != GhostStage::Unspawned {
            ghosts = t;
        }
        if jail > 0 && free == 0 && matches!(clip, HeadClip::Idle) {
            free = t;
        }
    }
    assert_eq!((ghosts - jail, free - jail), (22, 185));
}

#[test]
fn ghosts_attack_at_the_end_of_idle_a_and_regular_balls_are_all_pink() {
    for (difficulty, every) in [(DIFF_NORMAL, 1), (DIFF_HARD, 2)] {
        let mut s = start(difficulty, 6);
        let mut rng = 3;
        let p = &PROPS[difficulty as usize];
        let g = game(&mut s);
        g.stage = Stage::Cat;
        g.cat.start();
        g.ghosts.spawn(p, &mut rng);
        let mut balls = Vec::new();
        let mut last = Vec::new();
        for _ in 0..80 * 30 {
            game(&mut s).cat.t = 0; // solo los fantasmas
            level_tick(&mut s);
            let now = sprites(&s, SpriteKind::Ghost);
            for (a, b) in now.iter().zip(&last) {
                let (a, b): (&MouseSprite, &MouseSprite) = (a, b);
                if a.state == GhostClip::AttackStart as u8 && b.state != a.state {
                    assert_eq!((b.state, b.t), (GhostClip::IdleA as u8, 29)); // (3944 -> 3974)
                }
            }
            last = now;
            let born = sprites(&s, SpriteKind::GhostBall).into_iter().find(|b| b.t == 0 && b.state == 0);
            balls.extend(born.map(|b| b.pink));
        }
        assert!(balls.len() >= 6, "{}", balls.len());
        for (i, pink) in balls.iter().enumerate() {
            assert_eq!(*pink, (i + 1) % every == 0, "bola {i}");
        }
    }
}

#[test]
fn paw_and_planks_use_the_clips_of_the_trace() {
    let mut s = start(DIFF_HARD, 2);
    let hard = &PROPS[DIFF_HARD as usize];
    let g = game(&mut s);
    (g.stage, g.cat.on, g.cat.t) = (Stage::Cat, true, 0);
    g.cat.paw.attack(true);
    let mut planks = Vec::new();
    for t in 1..=260u16 {
        game(&mut s).cat.t = 0;
        level_tick(&mut s);
        let v = MouseView::of(&s);
        // 3576 `initial`, 3588 y 3594 `hit`/`main`, 3630 `outro`; la raiz en -775 al primer golpe
        match t {
            1 => assert_eq!(v.paw_clip, PawClip::Raise),
            15 => {
                assert_eq!(v.paw_clip, PawClip::Hit);
                near(v.paw_x, -775.0, 0.5);
                assert_eq!((s.shake_amount, s.shake_duration), (15.0, 1.0)); // (3589)
            }
            22 => assert_eq!(v.paw_clip, PawClip::Slap),
            57 => assert_eq!(v.paw_clip, PawClip::LeaveStart),
            70 => assert_eq!(v.paw_clip, PawClip::Leave),
            _ => {}
        }
        if sprites(&s, SpriteKind::Debris).iter().any(|d| d.t == 0) {
            planks.push(t);
        }
    }
    // Expert: `objectSpawnDelay` 0.6 en vez de 0.65
    assert_eq!((planks.len(), hard.debris_delay), (7, 0.6));
    near((planks[6] - planks[0]) as f32, 6.0 * 36.5, 1.0);
    assert!(!sprites(&s, SpriteKind::Fx).is_empty() || sprites(&s, SpriteKind::Debris).len() < 7);
    assert_eq!(claw::claw_frames(NORMAL), 250);
}

#[test]
fn shakes_make_the_shelf_items_hop_and_the_cat_peeks_between_thresholds() {
    let mut s = start(DIFF_NORMAL, 11);
    level_tick(&mut s);
    assert_eq!(MouseView::of(&s).hop_t, NEVER);
    crate::vfx::trigger_shake(&mut s, 5.0, 0.5);
    for want in [0, 1, 2] {
        level_tick(&mut s);
        crate::vfx::update_shake(&mut s, DT);
        assert_eq!(MouseView::of(&s).hop_t, want);
    }
    assert_eq!(MouseView::of(&s).peek_t, NEVER);
    game(&mut s).life.hp = 0.86 * 2000.0;
    level_tick(&mut s);
    let v = MouseView::of(&s);
    assert_eq!((v.peek_t, v.peek_side & 2), (0, 0));
    assert!(v.peek_angle.abs() <= 20.0);
}

#[test]
fn the_rat_cranks_while_the_scissor_moves() {
    let mut s = start(DIFF_EASY, 1);
    let g = game(&mut s);
    (g.stage, g.life.phase) = (Stage::Broken, 1);
    g.broken = Broken::new(1.0);
    let mut seen: Vec<RatClip> = Vec::new();
    for _ in 0..500 {
        level_tick(&mut s);
        let clip = MouseView::of(&s).rat_clip;
        if seen.last() != Some(&clip) {
            seen.push(clip);
        }
    }
    use RatClip::*;
    assert_eq!(seen[..9], [Down, UpStart, UpLoop, UpEnd, Up, DownStart, DownLoop, DownEnd, Down]);
    // K.O. en Simple: la tijera no para y el raton se vuelve loco
    let mut turns = 0;
    let mut up = MouseView::of(&s).scissor_up;
    apply_damage(&mut s, 9999.0);
    for _ in 0..200 {
        level_tick(&mut s);
        let v = MouseView::of(&s);
        assert_eq!(v.rat_clip, Dying);
        turns += (v.scissor_up != up) as u32;
        up = v.scissor_up;
    }
    assert!(s.level_won && turns >= 5, "{turns}");
}
