//! Los estados de animacion que dibuja la plataforma, contra los tiempos medidos en Steam.
use super::super::anim::{self, CastleClip, GumClip, LadyClip, MouthClip};
use super::super::fx::FxKind;
use super::*;

fn clips(s: &GameState) -> (u8, u8) {
    let v = view(s);
    (v.castle.clip, v.lady.clip)
}

#[test]
fn intro_plays_behind_the_cards_and_opens_the_gate() {
    let mut s = test_state(3);
    crate::game_init_baroness(&mut *s, 3);
    let v = view(&s);
    assert!(v.clock < -2.0, "negativo en las tarjetas: {}", v.clock);
    assert_eq!(clips(&s), (CastleClip::Idle as u8, LadyClip::Intro as u8));
    let mut seen = [false; 2];
    for _ in 0..600 {
        play(&mut s, 1);
        seen[0] |= view(&s).lady.clip == LadyClip::Intro as u8;
        seen[1] |= view(&s).castle.clip == CastleClip::OpenLoop as u8;
    }
    assert_eq!(seen, [true, true]);
}

#[test]
fn transformation_goes_through_every_clip_in_order() {
    let mut s = start(DIFF_NORMAL, 12);
    let g = game(&mut s);
    (g.castle.released, g.castle.gate, g.mini_dealt) = (3, Gate::Shut, g.mini_total);
    let (mut castle, mut lady) = (Vec::new(), Vec::new());
    let mut cane = false;
    for _ in 0..(anim::CHASE_INTRO_SECS * 60.0) as usize + 4 {
        play(&mut s, 1);
        let v = view(&s);
        cane |= v.cane >= 0.0;
        if castle.last() != Some(&v.castle.clip) {
            castle.push(v.castle.clip);
        }
        if lady.last() != Some(&v.lady.clip) {
            lady.push(v.lady.clip);
        }
    }
    use CastleClip as C;
    let want = [C::Idle, C::Tr4, C::Tr5, C::Tr6, C::Tr7, C::Tr8, C::Tr9, C::Tr10, C::Tr11, C::Chase];
    assert_eq!(castle, want.map(|c| c as u8));
    use LadyClip as L;
    let want = [L::ToIdle1, L::ToIdle2, L::Grab, L::Pull, L::Break, L::Hidden];
    assert_eq!(lady, want.map(|c| c as u8));
    assert!(cane);
}

#[test]
fn head_shows_the_shot_twenty_frames_after_popping_up() {
    let mut s = start(DIFF_NORMAL, 4);
    game(&mut s).baroness.active = true;
    let mut ready = None;
    for n in 0..900 {
        play(&mut s, 1);
        let v = view(&s);
        if v.lady.clip == LadyClip::Idle as u8 && ready.is_none() {
            ready = Some(n);
        }
        if v.lady.clip == LadyClip::Shoot as u8 {
            let waited = n - ready.expect("primero asoma");
            assert!((19..=21).contains(&waited), "{waited}");
            return;
        }
    }
    panic!("no disparo");
}

#[test]
fn gumball_turns_and_opens_its_lid() {
    let mut s = alone(DIFF_NORMAL, mini::GUMBALL, 5);
    let mut seen = [false; 11];
    let mut faces = [false; 2];
    for _ in 0..2400 {
        play(&mut s, 1);
        let v = view(&s);
        if v.boss_id != mini::GUMBALL {
            break;
        }
        seen[v.boss.clip as usize] = true;
        faces[(v.boss_face < 0.0) as usize] = true;
    }
    for c in [GumClip::Run, GumClip::Open, GumClip::TurnOpen] {
        assert!(seen[c as usize], "{c:?} {seen:?}");
    }
    assert_eq!(faces, [true, true]);
}

#[test]
fn chase_mouth_opens_for_the_mint_and_the_head_toss_plays() {
    let mut s = start(DIFF_NORMAL, 12);
    let g = game(&mut s);
    (g.castle.released, g.castle.gate, g.mini_dealt) = (3, Gate::Shut, g.mini_total);
    secs(&mut s, anim::CHASE_INTRO_SECS + 0.1);
    let (mut open, mut close, mut toss) = (false, false, false);
    for _ in 0..1500 {
        play(&mut s, 1);
        let v = view(&s);
        open |= v.mouth.clip == MouthClip::Open as u8;
        close |= v.mouth.clip == MouthClip::Close as u8;
        toss |= v.castle.clip == CastleClip::Toss as u8;
    }
    assert!(open && close && toss, "{open} {close} {toss}");
    assert!(view(&s).scroll < view(&s).clock);
}

#[test]
fn dead_beans_leave_a_burst_and_the_fight_clock_keeps_running_after_the_ko() {
    let mut s = start(DIFF_NORMAL, 4);
    game(&mut s).beans_spawner.on = true;
    for _ in 0..600 {
        play(&mut s, 1);
        if game_ref(&s).beans.active().iter().any(|b| b.alive) {
            break;
        }
    }
    let b = *game_ref(&s).beans.active().iter().find(|b| b.alive).expect("sale una gomita");
    let b = b.shape();
    for _ in 0..40 {
        shoot_at(&mut s, b.x, b.y, 100.0);
    }
    let v = view(&s);
    let burst = |k: FxKind| v.pieces().iter().any(|p| p.kind == PieceKind::Fx && p.variant == k as u8);
    assert!(burst(FxKind::Bean) || burst(FxKind::PinkBean));

    let g = game(&mut s);
    (g.castle.released, g.castle.gate, g.mini_dealt, g.life.dead) = (3, Gate::Shut, g.mini_total, true);
    let before = view(&s).clock;
    secs(&mut s, 0.5);
    let v = view(&s);
    assert!(v.clock > before + 0.4 && v.ko_t > 0.4, "{} {}", v.clock, v.ko_t);
    assert_eq!(v.castle.clip, CastleClip::Death as u8);
}
