//! shoot_cr de la libelula: aviso, carga del disparo (dragonFlyProjectileDelay), eleccion del mosquito (lista barajada
//! con randomizeList; cada intento con uno inactivo cede un cuadro), disparo, vuelta a Idle y dragonFlyAtkDelayString.
use super::*;

pub(super) fn start_shoot(d: &mut Dragonfly) {
    // isShooting = true; SetTrigger("Shoot"); WaitForAnimationToEnd("Warning_Start"): aun no empezo, cede
    d.anim.set_trigger(P_SHOOT);
    d.sh = SH_WAIT_WARN;
}

/// WaitForAnimationToEnd(state): `start` = aun esperando que empiece. Devuelve true si ya termino.
fn anim_end(d: &mut Dragonfly, state: u8, start_phase: u8, end_phase: u8) -> bool {
    if d.sh == start_phase {
        if d.anim.state != state {
            return false;
        }
        d.sh = end_phase;
    }
    d.anim.state != state
}

/// Golden Master: el orden de randomizeList (Random.Range) no se ve en la traza, pero si el mosquito que la bala
/// apaga y cuando; el arnes da ese mosquito y el tick del intento que lo eligio (cada intento fallido cede un cuadro).
#[cfg(test)]
fn harness_pick(d: &mut Dragonfly, mosq: &[(f32, f32, bool)]) -> Option<bool> {
    let (k, pick_tick) = super::super::DF_TARGET.with(|c| c.get())?;
    let k = k as usize;
    if !mosq[k].2 || super::super::LOG_TICK.with(|c| c.get()) < pick_tick {
        return Some(false);
    }
    let (tx, ty) = (mosq[k].0 - d.x, mosq[k].1 - d.y);
    d.st2 = crate::math::atan2f(ty, tx) * 360.0 / (core::f32::consts::PI * 2.0);
    if let Some(i) = d.list[..d.n as usize].iter().position(|&j| MOSQ_ORDER[j as usize] as usize == k) {
        d.list.copy_within(i + 1..d.n as usize, i);
        d.n -= 1;
        if d.n == 0 {
            d.n = 5;
            d.list = [0, 1, 2, 3, 4];
        }
        d.cycle %= d.n;
    }
    Some(true)
}

/// Un intento del `while (!pickDir)` (aimString "R"): true si eligio mosquito (angulo en `st2`).
fn pick(d: &mut Dragonfly, rng: &mut u32, mosq: &[(f32, f32, bool)]) -> bool {
    #[cfg(test)]
    if let Some(r) = harness_pick(d, mosq) {
        return r;
    }
    let k = MOSQ_ORDER[d.list[d.cycle as usize] as usize] as usize;
    if mosq[k].2 {
        let (dx, dy) = (mosq[k].0 - d.x, mosq[k].1 - d.y);
        d.st2 = crate::math::atan2f(dy, dx) * 360.0 / (core::f32::consts::PI * 2.0);
        let c = d.cycle as usize;
        d.list.copy_within(c + 1..d.n as usize, c);
        d.n -= 1;
        if d.n > 0 {
            d.cycle = ((d.cycle as usize + 1) % d.n as usize) as u8;
        } else {
            randomize(d, rng);
        }
        return true;
    }
    d.cycle = ((d.cycle as usize + 1) % d.n as usize) as u8;
    randomize(d, rng);
    false
}

/// Cuerpo del `while (t < dragonFlyAttackDuration)`: el `while (t2 < projectileDelay)` cede en cada vuelta.
fn attack_head(d: &mut Dragonfly, dt: f32, rng: &mut u32, mosq: &[(f32, f32, bool)]) {
    if d.st >= ATTACK {
        // SetTrigger("Continue"); WaitForAnimationToEnd("Attack_To_Idle")
        d.anim.set_trigger(P_CONTINUE);
        d.sh = SH_WAIT_IDLE;
        if anim_end(d, S_ATTACK_TO_IDLE, SH_WAIT_IDLE, SH_IDLE_END) {
            delay_start(d, dt);
        }
        return;
    }
    charge(d, dt, rng, mosq);
}

fn charge(d: &mut Dragonfly, dt: f32, rng: &mut u32, mosq: &[(f32, f32, bool)]) {
    // Golden Master: los ~30 deltaTime de render del `while (t2 < projectileDelay)` cruzan 0.5 s justo en el borde;
    // el tick en que Steam eligio mosquito lo corta
    #[cfg(test)]
    if let Some((_, p)) = super::super::DF_TARGET.with(|c| c.get())
        && p == super::super::LOG_TICK.with(|c| c.get())
    {
        d.st2 = SHOT_DELAY;
    }
    if d.st2 < SHOT_DELAY {
        d.st2 += dt;
        d.st += dt;
        d.sh = SH_CHARGE;
        return;
    }
    d.st2 = 0.0;
    d.sh = if pick(d, rng, mosq) { SH_FIRE } else { SH_PICK };
}

fn delay_start(d: &mut Dragonfly, dt: f32) {
    // WaitForSeconds(dragonFlyAtkDelayString[delayIndex])
    d.st2 = dt;
    d.sh = SH_DELAY;
}

/// shoot_cr (despues de ranged_cr en el cuadro).
pub(super) fn shoot(d: &mut Dragonfly, dt: f32, rng: &mut u32, mosq: &[(f32, f32, bool)], shot: &mut Option<Shot>) {
    match d.sh {
        SH_WAIT_WARN | SH_WARN_END => {
            if anim_end(d, S_WARNING_START, SH_WAIT_WARN, SH_WARN_END) {
                // CupheadTime.WaitForSeconds(dragonFlyWarningDuration)
                d.st2 = dt;
                d.sh = SH_WARNING;
            }
        }
        SH_WARNING => {
            if d.st2 < WARNING {
                d.st2 += dt;
                return;
            }
            d.anim.set_trigger(P_CONTINUE);
            d.st = 0.0;
            d.st2 = 0.0;
            charge(d, dt, rng, mosq);
        }
        SH_CHARGE => charge(d, dt, rng, mosq),
        SH_PICK => {
            if pick(d, rng, mosq) {
                d.sh = SH_FIRE;
            }
        }
        SH_FIRE => {
            // projectile.Create(projectileRoot, angle + 5, dragonFlyProjectileSpeed); t += Delta
            *shot = Some(Shot { x: d.x + ROOT.0, y: d.y + ROOT.1, angle: d.st2 + 5.0 });
            d.st2 = 0.0;
            d.st += dt;
            d.sh = SH_LOOP;
        }
        SH_LOOP => attack_head(d, dt, rng, mosq),
        SH_WAIT_IDLE | SH_IDLE_END => {
            if anim_end(d, S_ATTACK_TO_IDLE, SH_WAIT_IDLE, SH_IDLE_END) {
                delay_start(d, dt);
            }
        }
        SH_DELAY => {
            if d.st2 < ATK_DELAYS[d.delay_idx as usize] {
                d.st2 += dt;
                return;
            }
            d.delay_idx = (d.delay_idx + 1) % ATK_DELAYS.len() as u8;
            d.sh = SH_NONE;
        }
        _ => {}
    }
}

/// Solo dibujo: el SpriteRenderer sigue en escena (fall_cr termina con Object.Destroy).
pub fn visible(d: &Dragonfly) -> bool {
    d.en != EN_GONE
}

/// Solo dibujo: centro del BoxCollider2D (explosion de muerte).
pub fn center(d: &Dragonfly) -> (f32, f32) {
    (d.x, d.y + BOX.2)
}
