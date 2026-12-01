//! Proyectiles del avion que no son el peashot basico: EX del peashot (PlaneWeaponPeashotExProjectile)
//! y el almacen `Arsenal` (la bomba vive en bomb.rs). Solo movimiento y vida; las colisiones las
//! resuelve cada nivel con su lista de objetivos.
//! Un objetivo se identifica con un id < 32 que asigna el nivel (DamageReceiver).
pub use super::bomb::*;
use super::peashot::*;

/// DamageRate del EX: freezeTime + damageDistance / MaxSpeed (PlaneWeaponPeashot.fireEx).
pub const EX_DAMAGE_RATE: f32 = EX_FREEZE_TIME + EX_DAMAGE_DISTANCE / EX_MAX_SPEED;
/// Plane_Weapon_Peashot_Ex.prefab: BoxCollider2D 50x90 con offset (55, 0). No muere al golpear.
pub const EX_BOX: (f32, f32, f32, f32) = (55.0, 0.0, 25.0, 45.0);
/// anim_player_plane_weapon_peashot_ex_intro (0.2083 s): anima el BoxCollider2D de 0 a 0.1667 s con tangentes
/// planas, (offset.x, offset.y, size.x, size.y) de EX_INTRO_FROM a EX_INTRO_TO; el estado Loop tiene Write Defaults
/// y vuelve a EX_BOX. Steam 142434 f5106 (EX recien disparado): semiejes (22.06, 24.98).
pub const EX_INTRO_LEN: f32 = 0.208_333_34;
const EX_INTRO_KEY: f32 = 0.166_666_67;
const EX_INTRO_FROM: (f32, f32, f32, f32) = (6.072_998, 1.130_203_2, 36.377_075, 22.863_25);
const EX_INTRO_TO: (f32, f32, f32, f32) = (53.807_312, 1.130_294_8, 44.337_097, 50.707_55);

pub const MAX_PEA: usize = crate::types::MAX_BULLETS;
pub const MAX_EX: usize = 3;
pub const MAX_BOMBS: usize = 4;
pub const MAX_BOOMS: usize = 4;
pub const MAX_BEX: usize = 12;
const MAX_TIMERS: usize = 6;

/// DamageDealer.timers: un temporizador por receptor tocado.
#[derive(Clone, Copy, Debug, Default)]
pub struct HitTimers {
    ids: [u8; MAX_TIMERS],
    t: [f32; MAX_TIMERS],
    n: u8,
}

impl HitTimers {
    /// DamageDealer.DealDamage: un receptor nuevo arranca con t = damageRate (golpe inmediato);
    /// con damageRate 0 solo se golpea una vez; si no, hace falta t >= damageRate.
    pub fn try_hit(&mut self, id: u8, rate: f32) -> bool {
        let n = self.n as usize;
        let i = match self.ids[..n].iter().position(|&k| k == id) {
            Some(i) => {
                if rate == 0.0 {
                    return false;
                }
                i
            }
            None => {
                let i = if n < MAX_TIMERS { n } else { MAX_TIMERS - 1 };
                self.ids[i] = id;
                self.t[i] = rate;
                self.n = (i + 1) as u8;
                i
            }
        };
        if self.t[i] < rate {
            return false;
        }
        self.t[i] = 0.0;
        true
    }

    /// DamageDealer.FixedUpdate.
    pub fn step(&mut self, dt: f32) {
        for t in &mut self.t[..self.n as usize] {
            *t += dt;
        }
    }
}

/// Datos extra del peashot basico que no caben en `Bullet` (FFI): inicio y distancia de muerte.
#[derive(Clone, Copy, Debug, Default)]
pub struct PeaMeta {
    pub start_x: f32,
    pub destroy_distance: u16,
    pub shrunk: bool,
    /// Bits 0-1: Animator "Variant" = Random.Range(0, MaxVariants): 0 A, 1 B, 2 C (PlaneWeaponPeashot.fireBasic).
    /// Bit 7: AbstractProjectile.hasBeenRendered (BasicProjectile.DestroyedAfterLeavingScreen).
    /// Empaquetado para que PeaMeta siga ocupando 8 bytes (BlimpGame cabe en LEVEL_WORDS).
    pub variant: u8,
}

pub const PEA_SEEN: u8 = 0x80;

#[derive(Clone, Copy, Debug, Default)]
pub struct ExShot {
    pub x: f32,
    pub y: f32,
    pub start_x: f32,
    pub speed: f32,
    frozen_t: f32,
    pub life: f32,
    pub frozen: bool,
    pub active: bool,
    pub timers: HitTimers,
}

impl ExShot {
    /// PlaneWeaponPeashot.fireEx: speed = Clamp(motor.Velocity.x, 0, MaxSpeed).
    pub fn spawn(x: f32, y: f32, plane_vel_x: f32) -> Self {
        ExShot { x, y, start_x: x, speed: plane_vel_x.clamp(0.0, EX_MAX_SPEED), active: true, ..Default::default() }
    }

    /// FixedUpdate (temporizadores del DamageDealer y movimiento) + Update (vida y distancia).
    pub fn step(&mut self, dt: f32) {
        self.timers.step(dt);
        if self.frozen {
            self.frozen_t += dt;
            if self.frozen_t > EX_FREEZE_TIME {
                self.frozen = false;
                self.speed = EX_MAX_SPEED;
            }
        } else {
            self.speed = EX_MAX_SPEED.min(self.speed + EX_ACCELERATION * dt);
        }
        self.x += self.speed * dt;
        if (self.x - self.start_x).abs() >= DESTROY_DISTANCE || self.life >= DESTROY_LIFETIME {
            self.active = false;
        }
        self.life += dt;
    }

    /// Collider (offset x, offset y, semiancho, semialto) segun el tiempo del clip (`life`, ya avanzado este cuadro).
    pub fn collider(&self) -> (f32, f32, f32, f32) {
        if self.life >= EX_INTRO_LEN {
            return EX_BOX;
        }
        let s = (self.life / EX_INTRO_KEY).clamp(0.0, 1.0);
        let h = s * s * (3.0 - 2.0 * s); // Hermite con tangentes 0
        let (a, b) = (EX_INTRO_FROM, EX_INTRO_TO);
        let lerp = |p: f32, q: f32| p + (q - p) * h;
        (lerp(a.0, b.0), lerp(a.1, b.1), lerp(a.2, b.2) * 0.5, lerp(a.3, b.3) * 0.5)
    }

    /// OnDealDamage: se congela (speed 0) durante FreezeTime.
    pub fn on_deal_damage(&mut self) {
        self.frozen = true;
        self.speed = 0.0;
        self.frozen_t = 0.0;
    }
}

/// Proyectiles vivos del avion (los guarda el nivel).
#[derive(Clone, Copy, Debug)]
pub struct Arsenal {
    pub pea: [PeaMeta; MAX_PEA],
    pub ex: [ExShot; MAX_EX],
    pub bombs: [BombShot; MAX_BOMBS],
    pub booms: [Boom; MAX_BOOMS],
    pub bex: [BombExShot; MAX_BEX],
}

impl Arsenal {
    pub fn new() -> Self {
        Arsenal {
            pea: [PeaMeta::default(); MAX_PEA],
            ex: [ExShot::default(); MAX_EX],
            bombs: [BombShot::default(); MAX_BOMBS],
            booms: [Boom::default(); MAX_BOOMS],
            bex: [BombExShot::default(); MAX_BEX],
        }
    }

    pub fn add_ex(&mut self, s: ExShot) {
        if let Some(e) = self.ex.iter_mut().find(|e| !e.active) {
            *e = s;
        }
    }

    pub fn add_bomb(&mut self, s: BombShot) {
        if let Some(e) = self.bombs.iter_mut().find(|e| !e.active) {
            *e = s;
        }
    }

    pub fn add_boom(&mut self, x: f32, y: f32) {
        if let Some(e) = self.booms.iter_mut().find(|e| !e.active) {
            *e = Boom { x, y, t: 0.0, hit: 0, active: true };
        }
    }

    pub fn add_bex(&mut self, s: BombExShot) {
        if let Some(e) = self.bex.iter_mut().find(|e| !e.active) {
            *e = s;
        }
    }
}

impl Default for Arsenal {
    fn default() -> Self {
        Self::new()
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    const DT: f32 = 1.0 / 60.0;

    #[test]
    fn ex_damage_rate_matches_fire_ex() {
        assert!((EX_DAMAGE_RATE - 0.191_666_67).abs() < 1e-6);
    }

    #[test]
    fn hit_timers_follow_damage_dealer() {
        let mut h = HitTimers::default();
        assert!(h.try_hit(3, EX_DAMAGE_RATE), "primer golpe inmediato");
        assert!(!h.try_hit(3, EX_DAMAGE_RATE));
        // 11 cuadros = 0.1833 < 0.1917; al 12.o vuelve a golpear
        for _ in 0..11 {
            h.step(DT);
        }
        assert!(!h.try_hit(3, EX_DAMAGE_RATE));
        h.step(DT);
        assert!(h.try_hit(3, EX_DAMAGE_RATE));
        // damageRate 0: un solo golpe por receptor
        let mut z = HitTimers::default();
        assert!(z.try_hit(1, 0.0));
        z.step(10.0);
        assert!(!z.try_hit(1, 0.0));
        assert!(z.try_hit(2, 0.0));
    }

    #[test]
    fn ex_collider_follows_intro_clip_then_prefab() {
        let mut e = ExShot::spawn(0.0, 0.0, 0.0);
        let (_, _, hw0, hh0) = e.collider();
        assert!((hw0 - 18.19).abs() < 0.01 && (hh0 - 11.43).abs() < 0.01, "clave 0: {hw0} {hh0}");
        // Steam 142434 f5106: (22.06, 24.98) cae en la curva con el mismo tiempo para los dos ejes.
        let found = (0..=20).any(|k| {
            e.life = k as f32 / 120.0;
            let (_, _, hw, hh) = e.collider();
            (hw - 22.06).abs() < 0.1 && (hh - 24.98).abs() < 0.4
        });
        assert!(found, "la muestra de Steam no esta en la curva del clip");
        e.life = EX_INTRO_LEN;
        assert_eq!(e.collider(), EX_BOX, "Loop: Write Defaults -> collider del prefab");
    }

    #[test]
    fn ex_accelerates_freezes_eight_frames_then_full_speed() {
        let mut e = ExShot::spawn(0.0, 0.0, 300.0);
        e.step(DT);
        assert!((e.speed - (300.0 + 2500.0 * DT)).abs() < 1e-3);
        for _ in 0..60 {
            e.step(DT);
        }
        assert_eq!(e.speed, EX_MAX_SPEED);
        e.on_deal_damage();
        let x0 = e.x;
        for _ in 0..7 {
            e.step(DT);
        }
        assert_eq!(e.x, x0, "congelado: timeSinceFrozen > 0.125 al 8.o cuadro");
        e.step(DT);
        assert!((e.x - (x0 + EX_MAX_SPEED * DT)).abs() < 1e-3);
        assert_eq!(ExShot::spawn(0.0, 0.0, -50.0).speed, 0.0, "Clamp(Velocity.x, 0, MaxSpeed)");
    }
}
