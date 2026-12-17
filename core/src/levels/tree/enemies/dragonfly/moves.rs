//! Corrutinas de movimiento de la libelula: enter_cr, sine_cr (subir/bajar) y camera_locking_cr.
use super::*;

pub(super) fn enter(d: &mut Dragonfly, dt: f32) {
    match d.en {
        EN_WAIT_LOCK if d.flags & F_LOCKED != 0 => {
            d.en = EN_RISE;
            d.t = 0.0;
            rise(d, dt);
        }
        EN_RISE => rise(d, dt),
        EN_SINE => {
            if d.sh == SH_NONE && dt != 0.0 {
                d.sine_t += dt;
                d.y += crate::math::sinf(d.sine_t / 0.5);
            }
        }
        EN_FALL_WAIT => {
            // Golden Master: los 1.5 s de WaitForSeconds suman ~90 deltaTime de render (no grabados): el cuadro en
            // que acaban sale de Steam (primer paso de la caida)
            #[cfg(test)]
            if let Some(end) = super::super::DF_FALL.with(|c| c.get()) {
                if end {
                    d.wait.t = d.wait.time;
                } else {
                    d.wait.t = 0.0;
                }
            }
            if d.wait.poll(dt) {
                d.en = EN_FALL;
                d.t = 0.0;
                fall(d, dt);
            }
        }
        EN_FALL => fall(d, dt),
        _ => {}
    }
}

pub(super) fn rise(d: &mut Dragonfly, dt: f32) {
    if d.t < RISE_TIME {
        let val = ease_in_out_sine(d.t / RISE_TIME);
        d.x += (START.0 - d.x) * val;
        d.y += (START.1 - d.y) * val;
        d.t += dt;
        return;
    }
    d.x = START.0;
    d.y = START.1;
    // sine_cr hasta su primer yield
    d.en = EN_SINE;
    if d.sh == SH_NONE && dt != 0.0 {
        d.sine_t += dt;
        d.y += crate::math::sinf(d.sine_t / 0.5);
    }
}

pub(super) fn fall(d: &mut Dragonfly, dt: f32) {
    let floor = -360.0 * super::super::super::scene_gen::CAMERA_ZOOM - 200.0;
    if d.y > floor {
        d.y += d.t * dt;
        d.t -= FALL_GRAVITY * dt;
    } else {
        d.en = EN_GONE;
        d.flags |= F_GONE;
    }
}

/// camera_locking_cr (empieza un cuadro despues de Start).
pub(super) fn lock(d: &mut Dragonfly, pc: (f32, f32)) -> u8 {
    if d.flags & F_LOCK_CHECK == 0 {
        d.flags |= F_LOCK_CHECK;
        return 0;
    }
    if d.flags & F_PASSED != 0 {
        return 0;
    }
    if d.flags & F_LOCKED == 0 {
        if pc.0 - d.x > -LOCK_DISTANCE {
            d.flags |= F_LOCKED;
            return EV_LOCK;
        }
    } else if pc.0 - PASS_X > 0.0 {
        d.flags = (d.flags & !F_LOCKED) | F_PASSED;
        return EV_UNLOCK;
    }
    0
}
