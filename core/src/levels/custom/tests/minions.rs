//! Esbirros dentro de un nivel: aparicion, a quien le toca cada bala, contacto, parry y cambios de fase.
use super::super::super::minion::{MinionMove, MinionSpec};
use super::*;

/// Esbirro quieto en (0, 100), de 20 x 20 semiejes y 10 de vida, en la fase 0.
const STILL: MinionSpec = MinionSpec {
    phase_mask: 0b01,
    x: 0.0,
    y: 100.0,
    half_w: 20.0,
    half_h: 20.0,
    hp: 10.0,
    death_sfx: SFX_WORM_EXPLODE,
    ..MinionSpec::NONE
};

/// Jefe en (330, -60) con 100 de vida, dos fases y una pausa invulnerable de 1 s; sin tiros.
pub(super) fn duel() -> LevelSpec {
    let boss = BossSpec {
        max_hp: 100.0,
        thresholds: [0.5, 0.0, 0.0],
        transition_secs: [1.0, 0.0, 0.0],
        n_phases: 2,
        transition_invuln_mask: BossSpec::ALL_INVULN,
        ..SAMPLE_SPEC.boss
    };
    LevelSpec::new(SAMPLE_SPEC.arena, boss, &[], &[], 8)
}

fn with(minions: &[MinionSpec]) -> std::boxed::Box<GameState> {
    let mut s = setup_with(&duel().with_minions(minions));
    s.hp = 3;
    run(&mut s, 2);
    s
}

/// Una bala del jugador, con los mismos pasos que `weapons/bullets.rs` y `damage_boss`. True si dio en algo.
pub(super) fn bullet(s: &mut GameState, x: f32, y: f32, dmg: f32) -> bool {
    if !circle_hits(s, x, y, 5.0) || !vulnerable(s) {
        return false;
    }
    s.enemy.hit_flash = 0.125;
    apply_damage(s, dmg);
    true
}

pub(super) fn booms(s: &GameState) -> std::vec::Vec<(f32, f32)> {
    s.vfx.iter().filter(|v| v.active && v.kind == VFX_BOSS_EXPLO).map(|v| (v.x, v.y)).collect()
}

fn alive(s: &GameState) -> std::vec::Vec<u8> {
    game_ref(s).live_minions().map(|(_, m, _)| m.tag).collect()
}

fn boss_hp(s: &GameState) -> f32 {
    game_ref(s).life.hp
}

#[test]
fn minions_spawn_on_the_timeline_up_to_their_limit() {
    let wave = MinionSpec { at_time: 1.0, repeat_every: 0.5, max_alive: 2, ..STILL };
    let mut s = setup_with(&duel().with_minions(&[wave, MinionSpec { phase_mask: 0b10, ..STILL }]));
    for (t, n) in [(0.95, 0), (1.05, 1), (1.45, 1), (1.55, 2), (4.0, 2)] {
        while game_ref(&s).phase_t < t {
            frame(&mut s);
        }
        assert_eq!(alive(&s).len(), n, "t = {t}");
    }
    // al morir uno, el siguiente turno lo repone
    assert!(bullet(&mut s, 0.0, 100.0, 99.0));
    assert_eq!(alive(&s).len(), 1);
    run(&mut s, 32);
    assert_eq!(alive(&s), [0, 0]);
    // sin limite, el tope es el pool
    let mut s = with(&[MinionSpec { repeat_every: 0.05, ..STILL }]);
    run(&mut s, 200);
    assert_eq!(alive(&s).len(), MAX_MINIONS);
}

#[test]
fn bullets_hurt_the_minion_they_touch_and_never_the_boss() {
    let mut s = with(&[STILL]);
    assert!(bullet(&mut s, 0.0, 124.0, 4.0) && !bullet(&mut s, 0.0, 126.0, 4.0), "caja de 20 + bala de 5");
    let m = game_ref(&s).minions[0];
    assert!(m.hp == 6.0 && m.flash > 0.0);
    assert_eq!((boss_hp(&s), s.enemy.hit_flash), (100.0, 0.0), "ni vida ni destello del jefe");
    assert!(booms(&s).is_empty());
    s.sfx_flags = 0;
    assert!(bullet(&mut s, 0.0, 100.0, 6.0));
    assert_eq!((alive(&s).len(), booms(&s), boss_hp(&s)), (0, std::vec![(0.0, 100.0)], 100.0));
    assert!(s.sfx_flags & SFX_WORM_EXPLODE != 0);
    // muerto ya no tapa nada, y la siguiente bala vuelve a ser para el jefe
    assert!(!bullet(&mut s, 0.0, 100.0, 5.0) && bullet(&mut s, 330.0, -60.0, 5.0));
    assert_eq!(boss_hp(&s), 95.0);
    assert!(s.enemy.hit_flash > 0.0);
}

#[test]
fn a_minion_in_front_shields_the_boss() {
    let mut s = with(&[MinionSpec { from_boss: true, x: -100.0, y: 0.0, ..STILL }]);
    assert!(bullet(&mut s, 230.0, -60.0, 4.0), "toca a los dos");
    assert_eq!((boss_hp(&s), game_ref(&s).minions[0].hp), (100.0, 6.0));
    bullet(&mut s, 330.0, -60.0, 4.0);
    assert_eq!(boss_hp(&s), 96.0, "a un lado del esbirro si llega al jefe");
}

#[test]
fn shared_life_takes_from_the_boss_only_what_the_minion_had() {
    let mut s = with(&[MinionSpec { shares_boss_hp: true, ..STILL }]);
    bullet(&mut s, 0.0, 100.0, 4.0);
    assert_eq!((boss_hp(&s), s.enemy.hit_flash), (96.0, 0.125));
    bullet(&mut s, 0.0, 100.0, 50.0);
    assert_eq!((boss_hp(&s), alive(&s).len()), (90.0, 0), "le quedaban 6");
    // el dano compartido tambien cambia de fase y tambien mata
    let mut s = with(&[MinionSpec { shares_boss_hp: true, hp: 60.0, ..STILL }]);
    bullet(&mut s, 0.0, 100.0, 55.0);
    assert_eq!((game_ref(&s).life.phase, alive(&s).len()), (1, 0), "explota: no es de la fase 1");
    let mut s = with(&[MinionSpec { shares_boss_hp: true, hp: 500.0, ..STILL }]);
    bullet(&mut s, 0.0, 100.0, 300.0);
    assert!(s.level_won && alive(&s).is_empty());
}

#[test]
fn phase_change_keeps_only_the_minions_of_the_new_phase() {
    let both = MinionSpec { phase_mask: 0b11, x: -200.0, ..STILL };
    let mut s = with(&[STILL, both]);
    apply_damage(&mut s, 50.0);
    assert_eq!((alive(&s), booms(&s)), (std::vec![1], std::vec![(0.0, 100.0)]));
    // en la pausa el jefe es invulnerable, pero el esbirro no
    assert!(!bullet(&mut s, 330.0, -60.0, 5.0));
    assert!(bullet(&mut s, -200.0, 100.0, 4.0));
    run(&mut s, 1);
    assert!(!vulnerable(&s), "el objetivo de una bala no pasa al siguiente cuadro");
    assert_eq!((boss_hp(&s), game_ref(&s).minions[1].hp), (50.0, 6.0));
    while game_ref(&s).transition > 0.0 {
        frame(&mut s);
    }
    run(&mut s, 2);
    assert_eq!(alive(&s), [1, 1], "el de la fase nueva vuelve a su linea de tiempo");
    apply_damage(&mut s, 500.0);
    assert!(s.level_won && alive(&s).is_empty() && booms(&s).len() == 3);
    run(&mut s, 60);
    assert!(alive(&s).is_empty());
}

#[test]
fn contact_is_optional_and_parry_destroys_only_pink_ones() {
    let calm = MinionSpec { contact: false, x: -200.0, ..STILL };
    let pink = MinionSpec { parryable: true, x: 200.0, ..STILL };
    let mut s = with(&[STILL, calm, pink]);
    for _ in 0..2 {
        assert!(hits_player(&mut s, 44.0, 100.0, 25.0, 50.0) && !hits_player(&mut s, 46.0, 100.0, 25.0, 50.0));
    }
    assert!(!hits_player(&mut s, -200.0, 100.0, 25.0, 50.0));
    assert!(alive(&s).len() == 3, "tocarlo no lo mata");
    (s.x, s.parry_timer) = (0.0, 0.1);
    assert!(!try_parry(&mut s, 100.0));
    s.x = 200.0 - 20.0 - PARRY_RADIUS + 1.0; // el borde de la caja, no el centro, manda
    assert!(try_parry(&mut s, 100.0));
    assert_eq!((alive(&s), booms(&s), s.parries_count), (std::vec![0, 1], std::vec![(200.0, 100.0)], 1));
    assert_eq!(boss_hp(&s), 100.0);
}

#[test]
fn they_leave_quietly_when_time_runs_out_or_the_pit_swallows_them() {
    let brief = MinionSpec { ttl: 0.5, ..STILL };
    let faller = MinionSpec { x: 100.0, motion: MinionMove::Fall { gravity: 900.0, vx: 0.0 }, ..STILL };
    let mut spec = duel().with_minions(&[brief, faller]);
    for hazard in [false, true] {
        spec.arena.hazard_floor = hazard;
        let mut s = setup_with(&spec);
        run(&mut s, 180);
        assert_eq!(alive(&s).len(), !hazard as usize, "con suelo normal el que cae se queda de pie");
        assert!(booms(&s).is_empty());
        if !hazard {
            assert_eq!(game_ref(&s).minions[1].y, GROUND_Y + 20.0);
        }
    }
}

#[test]
fn damage_without_a_bullet_first_always_goes_to_the_boss() {
    let mut s = with(&[MinionSpec { hp: 40.0, ..STILL }]);
    assert!(bullet(&mut s, 0.0, 100.0, 4.0));
    // un golpe directo despues (Super Art) no hereda el objetivo de la ultima bala
    apply_damage(&mut s, 10.0);
    assert_eq!((boss_hp(&s), game_ref(&s).minions[0].hp), (90.0, 36.0));
    // tampoco si el golpe al esbirro no llego a contar: jugador muerto, o el esbirro ya no estaba
    assert!(circle_hits(&mut s, 0.0, 100.0, 5.0));
    s.hp = 0;
    apply_damage(&mut s, 4.0);
    s.hp = 3;
    apply_damage(&mut s, 10.0);
    assert_eq!((boss_hp(&s), game_ref(&s).minions[0].hp), (80.0, 36.0));
    assert!(circle_hits(&mut s, 0.0, 100.0, 5.0));
    game(&mut s).minions[0].alive = false;
    apply_damage(&mut s, 4.0);
    apply_damage(&mut s, 10.0);
    assert_eq!(boss_hp(&s), 70.0);
    // cada bala vuelve a apuntar: dos seguidas al mismo esbirro son dos golpes suyos
    let mut s = with(&[MinionSpec { hp: 40.0, ..STILL }]);
    assert!(bullet(&mut s, 0.0, 100.0, 4.0) && bullet(&mut s, 0.0, 100.0, 4.0));
    assert_eq!((boss_hp(&s), game_ref(&s).minions[0].hp), (100.0, 32.0));
}
