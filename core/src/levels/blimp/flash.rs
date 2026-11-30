//! HitFlash.cs de BlimpLady y MoonLady (escena: damageColor (0.603, 0.957, 1), includeSelf; la jefa tambien
//! tiñe SagCloudTop/SagCloudBottom/GeminiTop). DamageReceiver.OnDamageTaken -> Flash(0.1): `time = 0.1` y, si
//! no estaba parpadeando, flash_cr: mientras time > 0 { color 0.0416 s; normal 0.0832 s }. Update resta
//! CupheadTime.Delta a `time`. A 60 Hz: 3 cuadros teñidos y 5 normales por vuelta.
//! OnDamageTaken llega aunque la luna ignore el daño en Morph (su propio handler sale antes).

const FLASH_TIME: f32 = 0.1;
const ON_WAIT: f32 = 0.0416;
const OFF_WAIT: f32 = 0.0832;

/// Bits de `flags`.
const FLASHING: u8 = 1;
/// SetColor(1) (teñido) en la vuelta actual; la espera es ON_WAIT o OFF_WAIT segun este bit.
const ON: u8 = 2;
/// flash_cr empezo en la fisica de este cuadro: su primera espera ya sumo el Delta del cuadro.
const FRESH: u8 = 4;
/// OnDamageTaken en la fisica de este cuadro (se aplica en `update`, que trae el Delta).
const HIT: u8 = 8;

#[derive(Clone, Copy)]
pub struct HitFlash {
    time: f32,
    /// CupheadTime.WaitForSeconds: suma de Delta de la espera actual.
    wait_t: f32,
    flags: u8,
}

impl HitFlash {
    pub const NEW: HitFlash = HitFlash { time: 0.0, wait_t: 0.0, flags: 0 };

    /// Teñido (SetColor(1)) en este cuadro.
    pub fn on(&self) -> bool {
        self.flags & ON != 0
    }

    fn set(&mut self, bit: u8, v: bool) {
        self.flags = if v { self.flags | bit } else { self.flags & !bit };
    }

    fn take(&mut self, bit: u8) -> bool {
        let v = self.flags & bit != 0;
        self.flags &= !bit;
        v
    }

    /// OnDamageTaken (fisica): Flash() corre con el Delta del cuadro en `update`.
    pub fn hit(&mut self) {
        self.flags |= HIT;
    }

    /// Flash(): la corrutina arranca en el acto (SetColor(1) y primera suma de la espera).
    pub fn flash(&mut self, dt: f32) {
        self.time = FLASH_TIME;
        if self.flags & FLASHING == 0 {
            self.flags |= FLASHING;
            self.loop_top(dt);
            self.flags |= FRESH;
        }
    }

    fn loop_top(&mut self, dt: f32) {
        if self.time > 0.0 {
            self.set(ON, true);
            self.wait_t = dt;
        } else {
            self.flags &= !(FLASHING | ON);
        }
    }

    /// Update (time -= Delta) y luego la corrutina (las corrutinas corren despues de Update).
    pub fn update(&mut self, dt: f32) {
        if self.take(HIT) {
            self.flash(dt);
        }
        self.time -= dt;
        if self.flags & FLASHING == 0 || self.take(FRESH) {
            return;
        }
        let wait = if self.on() { ON_WAIT } else { OFF_WAIT };
        if self.wait_t < wait {
            self.wait_t += dt;
        } else if self.on() {
            self.set(ON, false);
            self.wait_t = dt;
        } else {
            self.loop_top(dt);
        }
    }
}

impl super::state::BlimpGame {
    /// Golpe al DamageReceiver de la jefa (o de la luna, que la reemplaza).
    pub fn boss_flash(&mut self) {
        if self.moon_started { self.moon_flash.hit() } else { self.lady_flash.hit() }
    }

    pub fn flash_update(&mut self, dt: f32) {
        self.lady_flash.update(dt);
        self.moon_flash.update(dt);
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn single_hit_tints_three_frames_then_stops() {
        let dt = 1.0f32 / 60.0;
        let mut f = HitFlash::NEW;
        f.flash(dt);
        let mut seq = Vec::new();
        f.update(dt);
        seq.push(f.on());
        for _ in 0..10 {
            f.update(dt);
            seq.push(f.on());
        }
        // cuadros F, F+1, F+2 teñidos; en F+3 vuelve al color normal y time ya es <= 0 al acabar la espera.
        assert_eq!(&seq[..4], &[true, true, true, false]);
        assert!(seq[4..].iter().all(|on| !on));
        assert_eq!(f.flags & FLASHING, 0);
    }

    #[test]
    fn sustained_fire_blinks_three_on_five_off() {
        let dt = 1.0f32 / 60.0;
        let mut f = HitFlash::NEW;
        let mut seq = Vec::new();
        for _ in 0..24 {
            f.flash(dt); // un golpe por cuadro mantiene time > 0
            f.update(dt);
            seq.push(f.on() as u8);
        }
        assert_eq!(seq[..16], [1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0]);
    }
}
