//! Pruebas de PlanePlayer (movimiento, disparo, encogerse, parry y vida).
use super::*;

const B: PlaneBounds = PlaneBounds { left: -640.0, right: 640.0, ground: -360.0, ceiling: 360.0 };
const DT: f32 = 1.0 / 60.0;

fn st(p: &mut PlanePlayer, mx: i8, my: i8, shrink: bool, parry: bool, fire: bool) -> Option<PeashotShot> {
    let inp = PlaneInput { mx, my, shrink_held: shrink, parry_pressed: parry, firing: fire, ..Default::default() };
    let (mut rng, mut meter, mut ars) = (1u32, 0.0f32, Arsenal::new());
    p.step(&inp, &B, &mut rng, &mut meter, &mut ars, DT)
}

#[test]
fn plane_moves_right_and_shoots() {
    let mut p = PlanePlayer::new();
    p.spawn(-300.0, 0.0);
    let mut shots = 0;
    for i in 0..60 {
        if st(&mut p, 1, 0, false, false, true).is_some() {
            shots += 1;
        }
        let _ = i;
    }
    assert!(p.motor.x > -299.0);
    assert!(shots >= 8, "disparos {}", shots);
    assert!(!p.shrunk());
}

#[test]
fn holding_shrink_shrinks_and_slows_nothing() {
    let mut p = PlanePlayer::new();
    p.spawn(0.0, 0.0);
    st(&mut p, 0, 0, true, false, false);
    assert!(p.shrunk());
    let hb = p.hurtbox();
    assert_eq!(hb.2, 22.5);
    st(&mut p, 0, 0, false, false, false);
    assert!(!p.shrunk());
}

#[test]
fn jump_parries_for_the_parry_clip_and_blocks_shrink() {
    let mut p = PlanePlayer::new();
    p.spawn(0.0, 0.0);
    st(&mut p, 0, 0, false, true, false);
    assert!(p.parrying());
    st(&mut p, 0, 0, true, false, false);
    assert!(!p.shrunk(), "no se encoge durante el parry");
    for _ in 0..30 {
        st(&mut p, 0, 0, false, false, false);
    }
    assert!(!p.parrying(), "el collider solo dura 0.2 s");
    // Hasta acabar el clip y los 0.3 s de enfriamiento no se puede volver a parrear.
    st(&mut p, 0, 0, false, true, false);
    let again = p.parrying();
    for _ in 0..60 {
        st(&mut p, 0, 0, false, false, false);
    }
    st(&mut p, 0, 0, false, true, false);
    assert!(!again && p.parrying());
}

#[test]
fn three_hits_kill_and_invulnerability_blocks() {
    let mut p = PlanePlayer::new();
    p.spawn(0.0, 0.0);
    assert!(p.hit());
    assert!(!p.hit());
    for _ in 0..125 {
        st(&mut p, 0, 0, false, false, false);
    }
    assert!(p.hit());
    for _ in 0..125 {
        st(&mut p, 0, 0, false, false, false);
    }
    assert!(p.hit());
    assert!(p.dead());
}
