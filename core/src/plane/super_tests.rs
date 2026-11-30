//! Pruebas de PlaneSuperBomb (AbstractPlaneSuper.cs, PlaneSuperBomb.cs, WeaponProperties.PlaneSuperBomb,
//! anim_super_bomb_start / anim_super_bomb_explode) y de lo que hace el avion alrededor del super.
use super::motor::PlaneBounds;
use super::projectiles::Arsenal;
use super::super_bomb::*;
use super::*;

const B: PlaneBounds = PlaneBounds { left: -640.0, right: 640.0, ground: -360.0, ceiling: 360.0 };
const DT: f32 = 1.0 / 60.0;

struct Rig {
    p: PlanePlayer,
    meter: f32,
    ars: Arsenal,
}

impl Rig {
    /// Avion con la barra llena que acaba de pulsar EX: StartSuper en el FixedUpdate del arma.
    fn pressed() -> Self {
        let mut r = Rig { p: PlanePlayer::new(), meter: 50.0, ars: Arsenal::new() };
        r.p.spawn(-100.0, 20.0);
        r.step(PlaneInput { ex_pressed: true, ..Default::default() });
        r
    }

    fn step(&mut self, inp: PlaneInput) {
        let mut rng = 7u32;
        self.p.step(&inp, &B, &mut rng, &mut self.meter, &mut self.ars, DT);
    }

    /// Un cuadro del nivel: pausa del juego (solo el Animator del super) o FixedUpdate + Update.
    fn frame(&mut self) -> u8 {
        if self.p.world_paused() {
            return self.p.super_intro_step(DT);
        }
        self.step(PlaneInput::default());
        self.p.post_step(DT)
    }

    /// Cuadros hasta que el super devuelve el evento `ev` (el cuadro de la pulsacion ya animo el Start).
    fn frames_until(&mut self, ev: u8) -> u32 {
        let mut n = 1;
        while self.frame() & ev == 0 {
            n += 1;
            assert!(n < 1000, "el evento {ev} nunca llego");
        }
        n
    }
}

#[test]
fn radius_curve_matches_explode_clip_keys() {
    assert_eq!(radius_at(0.0), 120.0);
    assert!((radius_at(1.0 / 6.0) - 200.0).abs() < 1e-3);
    assert!((radius_at(0.5) - 300.0).abs() < 1e-3);
    assert_eq!(radius_at(1.0), 300.0);
    let mut prev = 0.0;
    for i in 0..30 {
        let r = radius_at(i as f32 / 60.0);
        assert!(r >= prev, "el radio solo crece: {r} < {prev}");
        prev = r;
    }
}

#[test]
fn press_pauses_game_and_player_and_empties_meter() {
    let mut r = Rig::pressed();
    assert!(r.p.world_paused() && r.p.paused && r.p.weapons.in_super);
    assert_eq!(r.meter, 0.0, "stats.OnSuper");
    assert!(!r.p.hit(), "PauseAll apaga el PlayerDamageReceiver");
    // El motor no corre en el cuadro de la pulsacion ni durante la intro.
    let x = r.p.motor.x;
    r.p.super_intro_step(DT);
    r.step(PlaneInput { mx: 1, ..Default::default() });
    assert_eq!(r.p.motor.x, x);
}

#[test]
fn end_intro_animation_at_1_125_s_resumes_with_motor_first() {
    let mut r = Rig::pressed();
    r.p.super_intro_step(DT); // Animator del cuadro de la pulsacion
    let mut n = 1;
    while r.p.world_paused() {
        r.p.super_intro_step(DT);
        n += 1;
    }
    assert_eq!(n, 68, "EndIntroAnimation (1.125 s) cae en el cuadro 68 de la intro");
    assert!(!r.p.paused, "StartCountdown: UnpauseAll");
    assert!(!r.p.motor_after_anim, "PauseManager.Unpause enciende el motor antes que HandleShrunk");
    assert!(r.p.weapon_busy(), "durante la cuenta el arma sigue Inactive");
}

#[test]
fn countdown_lasts_3_s_then_fire_explode_and_reappear() {
    let mut r = Rig::pressed();
    r.frames_until(EV_COUNTDOWN);
    // super_cr suma Delta 181 veces hasta t >= 3 (una ya en EndIntroAnimation).
    assert_eq!(r.frames_until(EV_FIRE), 181);
    assert!(r.p.paused && r.p.weapon_busy(), "Fire: PauseAll; el WeaponManager aun no vio Ending");
    let (cx, cy, rad) = r.p.sup.collider().expect("collider encendido al explotar");
    assert_eq!((cx, cy), (r.p.motor.x - 10.0, r.p.motor.y + 10.0));
    assert!(rad > 120.0 && rad < 200.0);
    r.frame();
    assert!(!r.p.weapons.in_super && !r.p.weapon_busy(), "super_cr del arma ve Ending un cuadro despues");
    // PlayerReappear a 0.5417 s del clip Explode (el clip ya avanzo un cuadro al explotar).
    assert_eq!(r.frames_until(EV_REAPPEAR), 31);
    assert!(!r.p.paused && !r.p.motor_after_anim);
    assert!(r.p.sup.boom && r.p.sup.boom_scale > 1.0, "StartBoomScale a 0.4167 s");
    r.frames_until(EV_DIE);
    assert!(!r.p.super_active());
}

#[test]
fn hit_during_countdown_explodes_early_without_losing_health() {
    let mut r = Rig::pressed();
    r.frames_until(EV_COUNTDOWN);
    for _ in 0..20 {
        r.frame();
    }
    assert!(r.p.hit(), "el receptor acepta el golpe");
    assert_eq!(r.p.status.health, 3, "PlayerStatsManager.TakeDamage: State != Ready");
    assert!(r.p.invulnerable() && r.p.motor.stun > 0.0, "2 s de invulnerabilidad y damageStun");
    assert!(r.frame() & EV_FIRE != 0, "earlyExplosion: Fire en el siguiente Update");
}

#[test]
fn collider_turns_off_at_0_79_s_and_boom_grows_1_15_per_24th() {
    let mut r = Rig::pressed();
    r.frames_until(EV_COUNTDOWN);
    r.frames_until(EV_FIRE);
    let mut on = 1;
    while r.p.sup.collider().is_some() {
        r.frame();
        on += 1;
    }
    assert_eq!(on, 48, "m_Enabled = 0 a 0.7917 s (47.5 cuadros)");
    let s0 = r.p.sup.boom_scale;
    for _ in 0..5 {
        r.frame();
    }
    // 5 cuadros = 0.0833 s = 2 pasos de 1/24 s.
    assert!((r.p.sup.boom_scale / s0 - BOOM_GROWTH * BOOM_GROWTH).abs() < 1e-3);
}

#[test]
fn shake_scales_the_plane_hurtbox_late_in_the_countdown() {
    let mut r = Rig::pressed();
    r.frames_until(EV_COUNTDOWN);
    for _ in 0..60 {
        r.frame();
    }
    assert_eq!(r.p.sup.player_scale, 1.0, "antes de 0.4 * 3 s no tiembla");
    let mut max = 1.0f32;
    for _ in 0..100 {
        r.frame();
        max = max.max(r.p.sup.player_scale);
    }
    assert!((max - 1.34).abs() < 1e-6, "el temblor rapido llega a 1.34");
}
