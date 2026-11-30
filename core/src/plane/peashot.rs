// Port de PlaneWeaponPeashot.cs + AbstractPlaneWeapon.cs (fireWeapon_cr / fireProjectile) y
// WeaponProperties.PlaneWeaponPeashot: disparo basico del avion y su version encogida.
use crate::levels::rand::{rand_int, rand_range};

pub const DAMAGE: f32 = 4.0;
pub const SPEED: f32 = 1800.0;
pub const RAPID_FIRE_RATE: f32 = 0.07;
pub const SHRUNK_DAMAGE_MULT: f32 = 0.5;
pub const Y_POSITIONS: [f32; 2] = [20.0, -20.0];
/// Random.Range(200, 350): sobrecarga int, maximo exclusivo.
pub const SHRUNK_DESTROY_MIN: i32 = 200;
pub const SHRUNK_DESTROY_MAX: i32 = 350;
/// AbstractProjectile.DestroyDistance por defecto (los prefabs del avion no lo cambian).
pub const DESTROY_DISTANCE: f32 = 3000.0;
/// AbstractProjectile.DestroyLifetime por defecto.
pub const DESTROY_LIFETIME: f32 = 20.0;

/// Player_Plane.prefab: BulletRoot en (54, 13); fireProjectile le suma (-10, 0).
pub const BULLET_ROOT: (f32, f32) = (54.0, 13.0);
/// fireProjectile: Random.Range(-5, 5) en x y en y.
pub const MUZZLE_JITTER: f32 = 5.0;

/// Plane_Weapon_Peashot_Basic.prefab: BoxCollider2D 36x19 con offset (32, 0).
pub const BASIC_BOX: (f32, f32, f32, f32) = (32.0, 0.0, 18.0, 9.5);
/// Plane_Weapon_Peashot_Shrunk.prefab: CircleCollider2D radio 6 con offset (2, 0).
pub const SHRUNK_CIRCLE: (f32, f32, f32) = (2.0, 0.0, 6.0);

// EX (WeaponProperties.PlaneWeaponPeashot.Ex)
pub const EX_DAMAGE: f32 = 15.0;
pub const EX_DAMAGE_DISTANCE: f32 = 100.0;
pub const EX_ACCELERATION: f32 = 2500.0;
pub const EX_MAX_SPEED: f32 = 1500.0;
pub const EX_FREEZE_TIME: f32 = 0.125;

/// Posicion de salida de un proyectil (AbstractPlaneWeapon.fireProjectile).
pub fn muzzle(px: f32, py: f32, rng: &mut u32) -> (f32, f32) {
    let jx = rand_range(rng, -MUZZLE_JITTER, MUZZLE_JITTER);
    let jy = rand_range(rng, -MUZZLE_JITTER, MUZZLE_JITTER);
    (px + BULLET_ROOT.0 - 10.0 + jx, py + BULLET_ROOT.1 + jy)
}

#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct PeashotShot {
    pub x: f32,
    pub y: f32,
    pub speed: f32,
    pub damage: f32,
    /// Distancia a la que muere (3000 normal; 200-349 encogido, con animacion de muerte).
    pub destroy_distance: f32,
    pub shrunk: bool,
}

/// Interruptores y temporizador de AbstractPlaneWeapon (firing.basic / firing.ex y `t`).
/// Las dos corrutinas fireWeapon_cr (Basic y Ex) comparten `t`.
#[derive(Clone, Copy, Debug)]
pub struct WeaponCore {
    pub t: f32,
    pub basic: bool,
    pub ex: bool,
}

/// Lo que dispararon las corrutinas en este FixedUpdate.
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub struct CoreFire {
    pub basic: bool,
    pub ex: bool,
    /// Se arranco endFiringAnimation_cr (IsShooting = false a los 1/6 s).
    pub end_anim: bool,
}

impl WeaponCore {
    pub const fn new() -> Self {
        // private float t = 1000f: el primer disparo sale de inmediato
        WeaponCore { t: 1000.0, basic: false, ex: false }
    }

    /// fireWeapon_cr(Basic) y luego fireWeapon_cr(Ex), tras WaitForFixedUpdate.
    /// Basic: si `t < rapidFireRate` solo suma tiempo (y solo si es el arma actual);
    /// si no, dispara cuando `firing.basic`. Ex dispara en cuanto `firing.ex` y pone t = 0.
    pub fn step(&mut self, rate: f32, rapid: bool, current: bool, dt: f32) -> CoreFire {
        let mut out = CoreFire::default();
        if self.t < rate {
            if current {
                self.t += dt;
            }
        } else if self.basic {
            out.basic = true;
            if !rapid {
                self.basic = false;
                out.end_anim = true;
            }
            self.t = 0.0;
        }
        if self.ex {
            out.ex = true;
            self.ex = false;
            out.end_anim = true;
            self.t = 0.0;
        }
        out
    }
}

impl Default for WeaponCore {
    fn default() -> Self {
        Self::new()
    }
}

/// Peashot: alterna la altura (+20 / -20) en cada disparo basico.
#[derive(Clone, Copy, Debug, Default)]
pub struct Peashot {
    pub core: WeaponCore,
    current_y: usize,
}

impl Peashot {
    pub fn new() -> Self {
        Peashot { core: WeaponCore::new(), current_y: 0 }
    }

    /// PlaneWeaponPeashot.fireBasic: crea la bala en la boca y le aplica la altura alternada.
    pub fn fire_basic(&mut self, shrunk: bool, px: f32, py: f32, rng: &mut u32) -> PeashotShot {
        let (mx, my) = muzzle(px, py, rng);
        let off = Y_POSITIONS[self.current_y];
        self.current_y = (self.current_y + 1) % Y_POSITIONS.len();
        let mut shot = PeashotShot {
            x: mx,
            y: my + off,
            speed: SPEED,
            damage: DAMAGE,
            destroy_distance: DESTROY_DISTANCE,
            shrunk,
        };
        if shrunk {
            shot.damage *= SHRUNK_DAMAGE_MULT;
            shot.y += off * -0.5;
            shot.destroy_distance = rand_int(rng, SHRUNK_DESTROY_MIN, SHRUNK_DESTROY_MAX) as f32;
        }
        shot
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    const DT: f32 = 1.0 / 60.0;

    #[test]
    fn cadence_is_six_fixed_frames_like_fire_weapon_cr() {
        // t < 0.07 solo suma: 4*dt = 0.0667 < 0.07, 5*dt = 0.0833 -> dispara al 6.o cuadro.
        let mut c = WeaponCore::new();
        c.basic = true;
        let mut frames = Vec::new();
        for f in 0..20 {
            if c.step(RAPID_FIRE_RATE, true, true, DT).basic {
                frames.push(f);
            }
        }
        assert_eq!(frames, vec![0, 6, 12, 18]);
    }

    #[test]
    fn timer_only_runs_for_the_current_weapon_and_ex_resets_it() {
        let mut c = WeaponCore::new();
        c.t = 0.0;
        for _ in 0..10 {
            c.step(RAPID_FIRE_RATE, true, false, DT);
        }
        assert_eq!(c.t, 0.0);
        c.t = 0.05;
        c.ex = true;
        let f = c.step(RAPID_FIRE_RATE, true, true, DT);
        assert!(f.ex && f.end_anim && !f.basic);
        assert_eq!(c.t, 0.0);
    }

    #[test]
    fn muzzle_is_bullet_root_minus_ten_with_jitter() {
        let mut rng = 1234;
        for _ in 0..100 {
            let (x, y) = muzzle(0.0, 0.0, &mut rng);
            assert!((39.0..=49.0).contains(&x), "x={x}");
            assert!((8.0..=18.0).contains(&y), "y={y}");
        }
    }

    #[test]
    fn alternates_height_and_shrunk_halves_damage_and_offset() {
        let mut p = Peashot::new();
        let mut rng = 7;
        let a = p.fire_basic(false, 0.0, 0.0, &mut rng);
        let b = p.fire_basic(false, 0.0, 0.0, &mut rng);
        assert!(a.y > 20.0 && b.y < 0.0);
        assert_eq!(a.damage, 4.0);
        assert_eq!(a.destroy_distance, 3000.0);
        let s = p.fire_basic(true, 0.0, 0.0, &mut rng);
        assert_eq!(s.damage, 2.0);
        // +20 y luego -10: queda entre 8+10 y 18+10
        assert!((18.0..=28.0).contains(&s.y), "y={}", s.y);
        assert!((200.0..350.0).contains(&s.destroy_distance) && s.destroy_distance.fract() == 0.0);
    }
}
