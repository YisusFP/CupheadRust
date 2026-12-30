//! `HitFlash.cs` de los enemigos chicos (plantas de Cagney, aviones y flechas de Hilda): `Flash(0.1)` en cada golpe y
//! `flash_cr` mientras quede tiempo: 0.0416 s con el color del golpe y 0.0832 s sin el.

use crate::types::Enemy;

const LOOP: f32 = 0.0416 + 0.0832;

/// Una vuelta de `flash_cr` a 60 Hz: 3 cuadros con color (`hit_flash > 0.083`, lo que mira el dibujo) y 5 sin el.
pub const CYCLE: f32 = 8.0 / 60.0;

/// Golpe al jefe de Verduras, Goopy o Cagney (`Enemy.hit_flash`): una rafaga parpadea 3 si y 5 no, no con cada bala.
pub fn hit(e: &mut Enemy) {
    if e.hit_flash <= 0.0 {
        e.hit_flash = CYCLE;
    } else if e.hit_flash < 0.1 {
        e.flash_again = true; // `time` (0.1 s desde el golpe) aun corre al acabar la vuelta
    }
}

/// Fin de cada cuadro, despues de los golpes.
pub fn fade(e: &mut Enemy, dt: f32) {
    if e.hit_flash <= 0.0 && core::mem::take(&mut e.flash_again) {
        e.hit_flash = CYCLE;
    }
    e.hit_flash = if e.hit_flash > dt + 1e-4 { e.hit_flash - dt } else { 0.0 };
}

#[derive(Clone, Copy, Debug)]
pub struct HitFlash {
    seen: f32,
    left: f32,
}

impl HitFlash {
    pub const NEW: HitFlash = HitFlash { seen: 0.0, left: 0.0 };

    /// Un cuadro. El golpe se nota en que bajo la vida.
    pub fn step(&mut self, hp: f32, dt: f32) {
        self.left = (self.left - dt).max(0.0);
        if hp < self.seen && self.left <= 0.0 {
            self.left = LOOP;
        }
        self.seen = hp;
    }

    /// El sprite lleva el color del golpe.
    pub fn on(&self) -> bool {
        self.left > 0.0832
    }
}

#[test]
fn a_hit_tints_three_frames_and_fire_blinks() {
    let dt = 1.0 / 60.0;
    let mut f = HitFlash::NEW;
    f.step(20.0, dt);
    assert!(!f.on(), "nacer no es un golpe");
    let run = |f: &mut HitFlash, hp: &[f32]| hp.iter().map(|&h| { f.step(h, dt); f.on() as u8 }).collect::<Vec<_>>();
    assert_eq!(run(&mut f, &[16.0; 10]), [1, 1, 1, 0, 0, 0, 0, 0, 0, 0]);
    let burst: Vec<f32> = (0..16).map(|i| 15.0 - i as f32 * 0.5).collect();
    assert_eq!(run(&mut f, &burst), [1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0]);
}
