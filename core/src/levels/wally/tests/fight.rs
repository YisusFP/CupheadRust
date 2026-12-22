//! Pelea completa: el dano llega a ritmo fijo y el avion no muere.
use super::*;
use crate::levels::wally::view::{MAX_PIECES, WallyView};

/// Corre hasta el K.O.; devuelve los estados vistos, los cuadros y la vista tomada cada segundo.
fn play(diff: u8, seed: u32) -> (std::vec::Vec<usize>, u32, std::vec::Vec<WallyView>) {
    let mut s = new_fight(diff, seed);
    let (mut seen, mut views) = (std::vec![MAIN], std::vec::Vec::new());
    for f in 0..60 * 600u32 {
        game(&mut s).rig.plane.status.health = 3;
        let move_y = if (f / 45) % 2 == 0 { 1 } else { -1 };
        let input = InputState { move_y, shoot_held: true, jump_pressed: f % 37 == 0, ..idle_input() };
        frame(&mut s, &input);
        if f % 6 == 0 {
            if let Some((x, y)) = game_ref(&s).target_center(0) {
                if circle_hits(&mut s, x, y, 1.0) {
                    apply_damage(&mut s, 7.0);
                }
            }
        }
        let id = game_ref(&s).state_id();
        if seen.last() != Some(&id) {
            seen.push(id);
        }
        if f % 60 == 0 {
            let v = WallyView::of(&s);
            assert!((v.n_pieces as usize) <= MAX_PIECES);
            assert!(v.pieces.iter().take(v.n_pieces as usize).all(|p| p.x.is_finite() && p.y.is_finite()));
            views.push(v);
        }
        if s.level_won {
            return (seen, f, views);
        }
    }
    panic!("sin K.O. en 10 minutos: {seen:?} hp {}", game_ref(&s).life.hp);
}

#[test]
fn full_fights_reach_ko_and_are_deterministic() {
    for (diff, states) in [
        (DIFF_EASY, &[MAIN, GENERIC, WHISTLE, HOUSE_DEATH][..]),
        (DIFF_NORMAL, &[MAIN, GENERIC, WHISTLE, HOUSE_DEATH, REVIVAL][..]),
        (DIFF_HARD, &[MAIN, WHISTLE, HOUSE_DEATH, REVIVAL][..]),
    ] {
        let a = play(diff, 1234);
        let b = play(diff, 1234);
        assert_eq!(a.0, states);
        assert_eq!(a.1, b.1);
        assert!(a.2 == b.2, "misma semilla, misma pelea");
        let pieces: u32 = a.2.iter().map(|v| v.n_pieces as u32).sum();
        assert!(pieces > 50);
    }
}

#[test]
fn ffi_entry_points_and_difficulty_change() {
    let mut s = Box::new(core::mem::MaybeUninit::<GameState>::zeroed());
    crate::game_init_wally(s.as_mut_ptr(), 3);
    let mut s = unsafe { s.assume_init() };
    let mut out = Box::new(WallyView::of(&s));
    assert_eq!(crate::wally_view(&*s, &mut *out), 1);
    assert_eq!(out.max_hp, game_ref(&s).life.max_hp);
    assert_eq!(crate::wally_view(&*s, core::ptr::null_mut()), 0);
    crate::game_set_difficulty(&mut *s, DIFF_HARD);
    assert_eq!(game_ref(&s).life.max_hp, 2800.0);
    assert!(crate::levels::hooks(LEVEL_WALLY).is_some());
}
