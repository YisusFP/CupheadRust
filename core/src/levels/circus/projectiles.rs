//! Seno y coseno de cada collider girado de la escena, calculados una vez (como `tree/projectiles.rs`). La malla `Batch`
//! del arbol no se incluye: cuenta las paredes de la camara y aqui las balas las atraviesan.
use super::scene_gen::COLLIDERS;
use core::sync::atomic::{AtomicBool, AtomicU32, Ordering};

static READY: AtomicBool = AtomicBool::new(false);
static AXES: [[AtomicU32; 2]; COLLIDERS.len()] = [const { [AtomicU32::new(0), AtomicU32::new(0)] }; COLLIDERS.len()];

fn trig(rad: f32) -> (f32, f32) {
    (crate::math::sinf(rad), crate::math::cosf(rad))
}

/// La escena es fija: varias partidas a la vez escriben los mismos bits.
pub(super) fn prepare() {
    if READY.load(Ordering::Acquire) {
        return;
    }
    for (c, pair) in COLLIDERS.iter().zip(&AXES).filter(|(c, _)| c.rot != 0.0) {
        let (s, co) = trig(c.rot.to_radians());
        pair[0].store(s.to_bits(), Ordering::Relaxed);
        pair[1].store(co.to_bits(), Ordering::Relaxed);
    }
    READY.store(true, Ordering::Release);
}

/// (seno, coseno) del collider `id`; el piso del nivel y las paredes de la camara no estan en la tabla.
#[inline]
pub(super) fn axes(id: usize, rad: f32) -> (f32, f32) {
    if id >= AXES.len() || !READY.load(Ordering::Acquire) {
        return trig(rad);
    }
    let pair = &AXES[id];
    (f32::from_bits(pair[0].load(Ordering::Relaxed)), f32::from_bits(pair[1].load(Ordering::Relaxed)))
}
