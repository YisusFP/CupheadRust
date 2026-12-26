//! Pruebas de PlanePlayerWeaponManager / PlaneWeaponPeashot / PlaneWeaponBomb contra el C#.
use super::anim_plane_gen as pa;
use super::motor::PlaneBounds;
use super::projectiles::*;
use super::weapons::*;
use super::*;

const B: PlaneBounds = PlaneBounds { left: -640.0, right: 640.0, ground: -360.0, ceiling: 360.0 };
const DT: f32 = 1.0 / 60.0;

struct Rig {
    p: PlanePlayer,
    rng: u32,
    meter: f32,
    ars: Arsenal,
}

impl Rig {
    fn new(meter: f32) -> Self {
        let mut p = PlanePlayer::new();
        p.spawn(-300.0, 0.0);
        Rig { p, rng: 99, meter, ars: Arsenal::new() }
    }

    fn step(&mut self, inp: PlaneInput) -> Option<peashot::PeashotShot> {
        self.p.step(&inp, &B, &mut self.rng, &mut self.meter, &mut self.ars, DT)
    }

    fn idle(&mut self, n: usize) {
        for _ in 0..n {
            self.step(PlaneInput::default());
        }
    }

    fn ex_count(&self) -> usize {
        self.ars.ex.iter().filter(|e| e.active).count()
    }
}

fn ex() -> PlaneInput {
    PlaneInput { ex_pressed: true, ..Default::default() }
}

#[test]
fn ex_costs_one_card_plays_ex_anim_and_fires_after_it() {
    let mut r = Rig::new(10.0);
    // ex_cr del Animator lee motor.MoveDirection.y, que tras LevelStart es la del cuadro anterior
    // (el motor corre despues del WeaponManager): se sostiene arriba un cuadro antes del EX.
    r.step(PlaneInput { my: 1, ..Default::default() });
    r.step(PlaneInput { my: 1, ..ex() });
    assert_eq!(r.meter, 0.0, "stats.OnEx: -10");
    assert!(r.p.weapon_busy());
    assert_eq!(r.p.anim.state, pa::S_EX_UP);
    // Ex_Up dura 0.4583 s (27.5 cuadros): el disparo sale despues, nunca antes.
    let mut fired_at = None;
    for f in 1..60 {
        r.step(PlaneInput::default());
        if fired_at.is_none() && r.ex_count() == 1 {
            fired_at = Some(f);
        }
    }
    let f = fired_at.expect("el EX debe salir");
    assert!((28..=31).contains(&f), "cuadro del EX: {f}");
    // Ex_End (0.4167 s) mantiene el arma ocupada; luego vuelve a Ready.
    r.idle(30);
    assert!(!r.p.weapon_busy());
    assert_eq!(r.p.weapons.ex, ExState::Ready);
}

#[test]
fn ex_direction_follows_move_y() {
    let mut r = Rig::new(20.0);
    r.step(ex());
    assert_eq!(r.p.anim.state, pa::S_EX_DOWN, "MoveDirection.y <= 0 -> Ex_Down");
}

#[test]
fn ex_needs_a_card_and_is_blocked_by_shrink_and_parry() {
    let mut r = Rig::new(9.9);
    r.step(ex());
    assert!(!r.p.weapon_busy() && r.meter == 9.9);
    let mut r = Rig::new(10.0);
    r.step(PlaneInput { shrink_held: true, ..Default::default() });
    r.step(PlaneInput { shrink_held: true, ex_pressed: true, ..Default::default() });
    assert!(!r.p.weapon_busy(), "encogido no hay EX");
    let mut r = Rig::new(10.0);
    r.step(PlaneInput { parry_pressed: true, ..Default::default() });
    r.step(ex());
    assert!(!r.p.weapon_busy(), "durante el parry no hay EX");
}

#[test]
fn busy_weapon_blocks_parry_and_shrink() {
    let mut r = Rig::new(10.0);
    r.step(ex());
    r.step(PlaneInput { parry_pressed: true, shrink_held: true, ..Default::default() });
    assert!(!r.p.parrying() && !r.p.shrunk());
}

#[test]
fn full_meter_starts_super_instead_of_ex() {
    let mut r = Rig::new(50.0);
    r.step(ex());
    // super_cr: stats.OnSuper vacia la barra, el arma queda Inactive y StartSuper pausa al avion.
    assert!(r.p.weapons.in_super && r.p.weapon_busy());
    assert!(r.p.paused && r.p.world_paused());
    assert_eq!(r.meter, 0.0);
    assert_eq!(r.ex_count(), 0);
}

#[test]
fn ex_pressed_while_busy_is_buffered_for_0_134_s() {
    let mut r = Rig::new(30.0);
    r.step(ex());
    // pulsar justo antes de que acabe Ex_End: entra en cuanto el arma queda libre
    let mut n = 0;
    while r.p.weapon_busy() {
        n += 1;
        let inp = if n == 52 { ex() } else { PlaneInput::default() };
        r.step(inp);
        assert!(n < 200);
    }
    r.step(PlaneInput::default());
    assert!(r.p.weapon_busy(), "el EX guardado arranca solo (n={n})");
    assert_eq!(r.meter, 10.0);
}

#[test]
fn shooting_stops_on_release_and_restarts_on_hold() {
    let mut r = Rig::new(0.0);
    let fire = PlaneInput { firing: true, ..Default::default() };
    assert!(r.step(fire).is_some(), "t = 1000: primer disparo inmediato");
    let mut shots = 1;
    for _ in 0..59 {
        if r.step(fire).is_some() {
            shots += 1;
        }
    }
    assert_eq!(shots, 10, "un disparo cada 6 cuadros");
    r.idle(3);
    assert!(!r.p.weapons.is_shooting);
}

#[test]
fn bomb_switch_rate_and_shrunk_falls_back_to_peashot() {
    let mut r = Rig::new(0.0);
    r.step(PlaneInput { switch_pressed: true, ..Default::default() });
    assert_eq!(r.p.weapons.current, WEAPON_PEASHOT, "sin desbloquear no cambia");
    r.p.bomb_unlocked = true;
    r.step(PlaneInput { switch_pressed: true, ..Default::default() });
    assert_eq!(r.p.weapons.current, WEAPON_BOMB);
    let fire = PlaneInput { firing: true, ..Default::default() };
    let mut at = Vec::new();
    for f in 0..80 {
        let before = r.ars.bombs.iter().filter(|b| b.active).count();
        r.step(fire);
        let after = r.ars.bombs.iter().filter(|b| b.active).count();
        if after > before {
            at.push(f);
        }
    }
    assert_eq!(at.len(), 3, "bombas en {at:?}");
    assert!(at[1] - at[0] >= 36 && at[1] - at[0] <= 37, "0.6 s: {at:?}");
    // Encogido con la bomba: StartBasic dispara el peashot y al soltar vuelve la bomba.
    let shrink_fire = PlaneInput { firing: true, shrink_held: true, ..Default::default() };
    r.step(shrink_fire);
    let mut pea = false;
    for _ in 0..10 {
        pea |= r.step(shrink_fire).is_some();
    }
    assert!(pea && r.p.weapons.current == WEAPON_PEASHOT);
    assert_eq!(r.p.weapons.changed, [WEAPON_BOMB, 1], "encogerse no avisa al marcador");
    r.step(fire);
    r.step(fire);
    assert_eq!(r.p.weapons.current, WEAPON_BOMB);
}

#[test]
fn bomb_ex_fires_two_waves_six_then_three() {
    let mut r = Rig::new(10.0);
    r.p.bomb_unlocked = true;
    r.step(PlaneInput { switch_pressed: true, ..Default::default() });
    r.step(ex());
    let count = |r: &Rig| r.ars.bex.iter().filter(|b| b.active).count();
    let mut first = None;
    for f in 0..60 {
        r.step(PlaneInput::default());
        if first.is_none() && count(&r) > 0 {
            first = Some(f);
            assert_eq!(count(&r), 6);
            let rots: Vec<f32> = r.ars.bex.iter().filter(|b| b.active).map(|b| b.rotation).collect();
            assert_eq!(rots[0], -90.0);
            assert!((rots[5] - 60.0).abs() < 1e-3, "Lerp(0,180,5/6)-90 = 60: {rots:?}");
        }
    }
    assert!(first.is_some());
    assert_eq!(r.ars.bex.iter().filter(|b| b.active || b.t > 0.0).count(), 9);
}

#[test]
fn motor_runs_after_handle_shrunk_until_the_first_pause() {
    // Desde LevelStart el motor va despues de HandleShrunk: el cuadro de la pulsacion ya usa 720.
    let mut r = Rig::new(0.0);
    let x0 = r.p.motor.target_x;
    r.step(PlaneInput { mx: 1, shrink_held: true, ..Default::default() });
    assert!((r.p.motor.target_x - x0 - 720.0 * DT).abs() < 1e-3);
    // Tras un parry acertado (PauseManager.Unpause) el motor va primero: la pulsacion usa 520.
    let mut r = Rig::new(0.0);
    r.p.parry_hit();
    let x0 = r.p.motor.target_x;
    r.step(PlaneInput { mx: 1, shrink_held: true, ..Default::default() });
    assert!((r.p.motor.target_x - x0 - 520.0 * DT).abs() < 1e-3);
}
