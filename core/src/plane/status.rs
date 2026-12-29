// Port de PlanePlayerAnimationController.HandleShrunk, PlayerDamageReceiver y
// PlanePlayerColliderManager: encogerse, invulnerabilidad y caja de impacto del avion.

pub const SHRINK_COOLDOWN: f32 = 0.233_000_01;
pub const HIT_INVULNERABLE_TIME: f32 = 2.0;
pub const REVIVE_INVULNERABLE_TIME: f32 = 3.0;
pub const START_HEALTH: i32 = 3;

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum ShrinkState {
    Ready,
    Shrunk,
    Cooldown,
}

/// Caja de impacto (centro relativo al avion, tamano) del ColliderManager.
/// Los valores salen de `Player_Plane.prefab`, que pisa los que trae `PlanePlayerColliderManager.cs` (20/75x75 y
/// 20/45x45); las trazas de Steam dan los mismos (`p_box`).
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct HitBox {
    pub cx: f32,
    pub cy: f32,
    pub w: f32,
    pub h: f32,
}

pub const HITBOX_DEFAULT: HitBox = HitBox { cx: -10.0, cy: 15.0, w: 75.0, h: 50.0 };
pub const HITBOX_SHRUNK: HitBox = HitBox { cx: -11.0, cy: 8.0, w: 35.0, h: 14.0 };

#[derive(Clone, Copy, Debug)]
pub struct PlaneStatus {
    pub health: i32,
    pub shrink: ShrinkState,
    shrink_cooldown_left: f32,
    invulnerable: f32,
}

impl PlaneStatus {
    pub fn new() -> Self {
        PlaneStatus { health: START_HEALTH, shrink: ShrinkState::Ready, shrink_cooldown_left: 0.0, invulnerable: 0.0 }
    }

    pub fn shrunk(&self) -> bool {
        self.shrink == ShrinkState::Shrunk
    }

    pub fn invulnerable(&self) -> bool {
        self.invulnerable > 0.0
    }

    pub fn dead(&self) -> bool {
        self.health <= 0
    }

    pub fn hitbox(&self) -> HitBox {
        if self.shrunk() { HITBOX_SHRUNK } else { HITBOX_DEFAULT }
    }

    /// `busy`: parry o arma ocupada (bloquea encogerse). `shrink_pressed`: boton recien presionado;
    /// `shrink_held`: boton sostenido. Devuelve true el frame en que cambia a encogido o a normal.
    pub fn step(&mut self, shrink_pressed: bool, shrink_held: bool, busy: bool, dt: f32) -> bool {
        if self.invulnerable > 0.0 {
            self.invulnerable -= dt;
        }
        if self.shrink == ShrinkState::Cooldown {
            if self.shrink_cooldown_left <= 0.0 {
                self.shrink = ShrinkState::Ready;
            }
            self.shrink_cooldown_left -= dt;
        }
        if busy || self.shrink == ShrinkState::Cooldown {
            return false;
        }
        let mut changed = false;
        if self.shrink == ShrinkState::Ready && shrink_pressed {
            self.shrink = ShrinkState::Shrunk;
            changed = true;
        }
        if self.shrink == ShrinkState::Shrunk && !shrink_held {
            self.shrink = ShrinkState::Cooldown;
            self.shrink_cooldown_left = SHRINK_COOLDOWN;
            changed = true;
        }
        changed
    }

    /// PlayerDamageReceiver.TakeDamage: ignora el golpe si es invulnerable. Devuelve true si pego.
    pub fn take_damage(&mut self) -> bool {
        if self.invulnerable() || self.dead() {
            return false;
        }
        self.invulnerable = HIT_INVULNERABLE_TIME;
        self.health -= 1;
        true
    }

    /// PlayerDamageReceiver.TakeDamage con `Level.Current.Ending` (tras el K.O.): el receptor se vuelve
    /// invulnerable 2 s (Invulnerable(2f)) y avisa OnDamageTaken, pero PlayerStatsManager.TakeDamage sale
    /// antes de `Health--` porque el nivel ya termina. Devuelve true si el golpe entro.
    pub fn take_damage_ending(&mut self) -> bool {
        if self.invulnerable() || self.dead() {
            return false;
        }
        self.invulnerable = HIT_INVULNERABLE_TIME;
        true
    }

    /// Solo pruebas Golden Master (y el verificador A/V): reproduce un golpe recibido en Steam aunque el sim siga invulnerable.
    #[cfg(any(test, feature = "avcheck"))]
    pub fn clear_invulnerable(&mut self) {
        self.invulnerable = 0.0;
    }

    pub fn revive(&mut self, health: i32) {
        self.health = health;
        self.invulnerable = REVIVE_INVULNERABLE_TIME;
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn damage_grants_two_seconds_of_invulnerability() {
        let mut s = PlaneStatus::new();
        assert!(s.take_damage());
        assert_eq!(s.health, 2);
        assert!(!s.take_damage());
        for _ in 0..119 {
            s.step(false, false, false, 1.0 / 60.0);
        }
        assert!(s.invulnerable());
        for _ in 0..3 {
            s.step(false, false, false, 1.0 / 60.0);
        }
        assert!(s.take_damage());
        assert_eq!(s.health, 1);
    }

    #[test]
    fn shrink_press_hold_release_and_cooldown() {
        let mut s = PlaneStatus::new();
        assert!(s.step(true, true, false, 0.016));
        assert!(s.shrunk());
        assert_eq!(s.hitbox(), HITBOX_SHRUNK);
        assert!(!s.step(false, true, false, 0.016));
        assert!(s.step(false, false, false, 0.016));
        assert_eq!(s.shrink, ShrinkState::Cooldown);
        // durante el cooldown no se puede volver a encoger
        assert!(!s.step(true, true, false, 0.1));
        for _ in 0..30 {
            s.step(false, false, false, 0.016);
        }
        assert_eq!(s.shrink, ShrinkState::Ready);
        assert!(s.step(true, true, false, 0.016));
    }

    #[test]
    fn busy_blocks_shrinking() {
        let mut s = PlaneStatus::new();
        assert!(!s.step(true, true, true, 0.016));
        assert!(!s.shrunk());
    }

    #[test]
    fn dead_at_zero_health_and_revive_protects() {
        let mut s = PlaneStatus::new();
        for _ in 0..3 {
            s.invulnerable = 0.0;
            s.take_damage();
        }
        assert!(s.dead());
        s.revive(1);
        assert!(!s.dead() && s.invulnerable());
    }
}
