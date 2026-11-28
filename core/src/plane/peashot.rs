// Port de PlaneWeaponPeashot.cs + WeaponProperties.PlaneWeaponPeashot (disparo basico del avion).

pub const DAMAGE: f32 = 4.0;
pub const SPEED: f32 = 1800.0;
pub const RAPID_FIRE_RATE: f32 = 0.07;
pub const SHRUNK_DAMAGE_MULT: f32 = 0.5;
pub const Y_POSITIONS: [f32; 2] = [20.0, -20.0];
pub const SHRUNK_DESTROY_MIN: f32 = 200.0;
pub const SHRUNK_DESTROY_MAX: f32 = 350.0;

// EX (WeaponProperties.PlaneWeaponPeashot.Ex)
pub const EX_DAMAGE: f32 = 15.0;
pub const EX_DAMAGE_DISTANCE: f32 = 100.0;
pub const EX_ACCELERATION: f32 = 2500.0;
pub const EX_MAX_SPEED: f32 = 1500.0;
pub const EX_FREEZE_TIME: f32 = 0.125;

#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct PeashotShot {
    pub x: f32,
    pub y: f32,
    pub speed: f32,
    pub damage: f32,
    /// 0 = sin limite de distancia (disparo normal)
    pub destroy_distance: f32,
}

#[derive(Clone, Copy, Debug, Default)]
pub struct Peashot {
    timer: f32,
    current_y: usize,
}

impl Peashot {
    pub fn new() -> Self {
        // t = 1000 en el original: el primer disparo sale de inmediato
        Peashot { timer: 1000.0, current_y: 0 }
    }

    /// `rand01` en [0,1) se usa solo para la distancia de destruccion del disparo encogido.
    /// Devuelve los disparos creados en este paso (rapid fire: puede ser mas de uno si dt es grande).
    pub fn step(&mut self, firing: bool, shrunk: bool, px: f32, py: f32, rand01: f32, dt: f32) -> Option<PeashotShot> {
        self.timer += dt;
        if !firing || self.timer < RAPID_FIRE_RATE {
            return None;
        }
        self.timer = 0.0;
        let off = Y_POSITIONS[self.current_y];
        self.current_y = (self.current_y + 1) % Y_POSITIONS.len();
        let mut shot = PeashotShot { x: px, y: py + off, speed: SPEED, damage: DAMAGE, destroy_distance: 0.0 };
        if shrunk {
            shot.damage *= SHRUNK_DAMAGE_MULT;
            shot.y += off * -0.5;
            shot.destroy_distance = SHRUNK_DESTROY_MIN + rand01 * (SHRUNK_DESTROY_MAX - SHRUNK_DESTROY_MIN);
        }
        Some(shot)
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn first_shot_is_immediate_and_alternates_height() {
        let mut p = Peashot::new();
        let a = p.step(true, false, 0.0, 0.0, 0.0, 0.016).unwrap();
        assert_eq!(a.y, 20.0);
        assert!(p.step(true, false, 0.0, 0.0, 0.0, 0.016).is_none());
        let mut b = None;
        for _ in 0..6 {
            b = b.or(p.step(true, false, 0.0, 0.0, 0.0, 0.016));
        }
        assert_eq!(b.unwrap().y, -20.0);
    }

    #[test]
    fn no_fire_without_input() {
        let mut p = Peashot::new();
        assert!(p.step(false, false, 0.0, 0.0, 0.0, 0.1).is_none());
    }

    #[test]
    fn shrunk_halves_damage_and_offset_and_limits_distance() {
        let mut p = Peashot::new();
        let s = p.step(true, true, 10.0, 5.0, 0.5, 0.016).unwrap();
        assert_eq!(s.damage, 2.0);
        assert_eq!(s.y, 5.0 + 20.0 - 10.0);
        assert!((s.destroy_distance - 275.0).abs() < 1e-3);
    }
}
