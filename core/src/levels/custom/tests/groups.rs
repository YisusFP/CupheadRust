//! Grupos de ataques: a quien eligen, cuando y como cambian con la fase.
use super::super::super::pattern::DeckMode;
use super::minions::duel;
use super::*;

/// Disparador manual que se reconoce por su radio; su hora no debe contar.
fn shot(r: f32, phase_mask: u8) -> TriggerSpec {
    TriggerSpec {
        at_time: 0.1,
        repeat_every: 0.1,
        speed: 300.0,
        radius: r,
        phase_mask,
        manual: true,
        ..TriggerSpec::NONE
    }
}

fn group(mode: DeckMode, members: &[u8]) -> GroupSpec {
    GroupSpec { at_time: 0.5, repeat_every: 0.25, mode, phase_mask: 0b11, ..GroupSpec::NONE }.with_members(members)
}

fn level(triggers: &[TriggerSpec], groups: &[GroupSpec]) -> LevelSpec {
    let d = duel();
    LevelSpec::new(d.arena, d.boss, triggers, &[], 77).with_groups(groups)
}

/// Juega `n` elecciones del nivel y devuelve que disparador salio en cada una.
fn picks(s: &mut GameState, n: usize) -> std::vec::Vec<u8> {
    let mut out = std::vec::Vec::new();
    for _ in 0..n * 60 {
        game(s).projs.clear();
        frame(s);
        out.extend(game_ref(s).projs.active().iter().filter(|p| p.kind != 0).map(|p| p.tag));
        if out.len() >= n {
            break;
        }
    }
    out
}

const THREE: [f32; 3] = [10.0, 11.0, 12.0];

fn three(mode: DeckMode, members: &[u8]) -> std::boxed::Box<GameState> {
    setup_with(&level(&THREE.map(|r| shot(r, 0b11)), &[group(mode, members)]))
}

#[test]
fn manual_triggers_wait_for_their_group_and_its_clock() {
    let mut s = setup_with(&level(&[shot(10.0, 0b11)], &[]));
    run(&mut s, 300);
    assert_eq!(game_ref(&s).fired, 0, "sin grupo, uno manual no dispara nunca");
    let mut s = three(DeckMode::Sequential, &[0, 1, 2]);
    run(&mut s, 28);
    assert_eq!(game_ref(&s).fired, 0);
    run(&mut s, 4);
    assert_eq!(game_ref(&s).fired, 1, "a los 0.5 s");
    run(&mut s, 60);
    assert_eq!(game_ref(&s).fired, 5, "y luego cuatro por segundo");
    // una sola vez, y un disparador normal sigue con su propio reloj
    let once = GroupSpec { repeat_every: 0.0, ..group(DeckMode::Bag, &[0]) };
    let clock = TriggerSpec { manual: false, at_time: 1.0, repeat_every: 0.0, ..shot(9.0, 0b11) };
    let mut s = setup_with(&level(&[shot(10.0, 0b11), clock], &[once]));
    assert_eq!(picks(&mut s, 9), [0, 1]);
}

#[test]
fn each_mode_picks_like_its_deck() {
    assert_eq!(picks(&mut three(DeckMode::Sequential, &[2, 0, 1]), 7), [2, 0, 1, 2, 0, 1, 2]);
    let p = picks(&mut three(DeckMode::NoRepeat, &[0, 1, 2]), 60);
    assert!(p.len() == 60 && p.windows(2).all(|w| w[0] != w[1]), "{p:?}");
    assert!((0..3).all(|t| p.contains(&t)));
    let p = picks(&mut three(DeckMode::Bag, &[0, 1, 2]), 60);
    for bag in p.chunks(3) {
        let mut b = bag.to_vec();
        b.sort_unstable();
        assert_eq!(b, [0, 1, 2], "{p:?}");
    }
    assert_ne!(p[..3], p[3..6], "la bolsa se baraja (semilla 77)");
    // repetir un miembro lo hace salir el doble
    let p = picks(&mut three(DeckMode::Bag, &[0, 0, 1]), 60);
    assert_eq!(p.iter().filter(|t| **t == 0).count(), 40);
    // mismo nivel, misma secuencia
    assert_eq!(p, picks(&mut three(DeckMode::Bag, &[0, 0, 1]), 60));
}

#[test]
fn only_members_of_the_phase_enter_the_deck_and_it_restarts_with_it() {
    let triggers = [shot(10.0, 0b01), shot(11.0, 0b11), shot(12.0, 0b10)];
    let mut s = setup_with(&level(&triggers, &[group(DeckMode::Sequential, &[0, 1, 2, 9])]));
    assert_eq!(picks(&mut s, 5), [0, 1, 0, 1, 0], "ni el de la otra fase ni el que no existe gastan turno");
    assert!(game_ref(&s).phase_t < 1.6, "cinco elecciones seguidas: 0.5 s + 4 x 0.25 s");
    apply_damage(&mut s, 50.0);
    let fired = game_ref(&s).fired;
    while game_ref(&s).transition > 0.0 {
        frame(&mut s);
    }
    assert_eq!(game_ref(&s).fired, fired, "la pausa apaga el grupo");
    assert_eq!(picks(&mut s, 4), [1, 2, 1, 2]);
    apply_damage(&mut s, 500.0);
    assert!(picks(&mut s, 3).is_empty(), "tras el K.O. no elige mas");
    // un grupo de otra fase, vacio o sin nadie elegible no hace nada
    let other = GroupSpec { phase_mask: 0b10, ..group(DeckMode::Bag, &[0]) };
    let empty = group(DeckMode::Bag, &[]);
    let mut s = setup_with(&level(&triggers, &[other, empty, group(DeckMode::NoRepeat, &[2, 50])]));
    assert!(picks(&mut s, 3).is_empty());
}

#[test]
fn corrupt_groups_stay_inside_their_tables() {
    let mut bad = level(&[shot(10.0, 0b11)], &[group(DeckMode::Bag, &[0; 9]); 9]);
    assert_eq!((bad.n_groups as usize, bad.groups[0].n_members as usize), (MAX_GROUPS, MAX_GROUP_MEMBERS));
    bad.n_groups = 255;
    bad.groups[0].n_members = 255;
    let ok = bad.sanitized();
    assert_eq!((ok.n_groups as usize, ok.groups[0].n_members as usize), (MAX_GROUPS, MAX_GROUP_MEMBERS));
    let mut s = setup_with(&bad);
    run(&mut s, 200);
    assert!(game_ref(&s).fired > 0);
}
