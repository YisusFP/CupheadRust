//! PlanePlayer + PlaneSuperBomb: lo que el avion hace alrededor del super (PauseAll/UnpauseAll,
//! PlanePlayerWeaponManager.super_cr y el golpe con PlayerStatsManager.State == Super).
use super::super::motor;
use super::super::super_bomb::*;
use super::PlanePlayer;

impl PlanePlayer {
    /// StartSuper en el FixedUpdate del WeaponManager: crea el super en el avion, PauseManager.Pause
    /// (el juego se congela mientras dure la intro) y PauseAll.
    pub(super) fn begin_super(&mut self) {
        self.sup.start(self.motor.x, self.motor.y);
        self.paused = true;
    }

    /// FixedUpdate con PauseAll: ningun componente del avion corre. onDamageTaken_cr si sigue (las
    /// corrutinas no se detienen al apagar el componente) y cuenta con CupheadTime.Delta.
    pub(super) fn paused_step(&mut self, dt: f32) {
        if !self.sup.intro() && self.motor.stun > 0.0 {
            self.motor.stun = (self.motor.stun - dt).max(0.0);
        }
    }

    /// Golpe con el super en curso: PlayerDamageReceiver da 2 s de invulnerabilidad y lanza
    /// OnDamageTaken (damageStun del motor y earlyExplosion), pero PlayerStatsManager.TakeDamage no
    /// resta vida porque State != Ready.
    pub(super) fn hit_during_super(&mut self) -> bool {
        if !self.status.take_damage_ending() {
            return false;
        }
        motor::on_damage(&mut self.motor);
        self.sfx |= crate::plane::sfx::damage_taken(self.status.health);
        self.sup.on_damage_taken();
        true
    }

    /// El super tiene el juego en pausa (de StartSuper a EndIntroAnimation).
    pub fn world_paused(&self) -> bool {
        self.sup.intro()
    }

    /// Hay un super en escena (de StartSuper a su evento Die).
    pub fn super_active(&self) -> bool {
        self.sup.phase != SuperPhase::Off
    }

    /// Cuadro con el juego en pausa: solo avanza el Animator del super (IgnoreGlobal). En
    /// EndIntroAnimation (StartCountdown) llegan PauseManager.Unpause y UnpauseAll: Unpause vuelve a
    /// encender los componentes en el orden del prefab (Motor antes que AnimationController), asi que
    /// desde aqui el motor corre antes que HandleShrunk, igual que tras un parry.
    pub fn super_intro_step(&mut self, dt: f32) -> u8 {
        let ev = self.sup.intro_step(dt);
        if ev & EV_COUNTDOWN != 0 {
            self.paused = false;
            self.motor_after_anim = false;
        }
        ev
    }

    /// Update + Animator de un cuadro con el juego en marcha (despues de las colisiones):
    /// super_cr del WeaponManager (ve State == Ending un cuadro despues de Fire, porque su corrutina
    /// empezo antes que la del super), super_cr y Animator del super. Fire hace PauseAll y
    /// PlayerReappear UnpauseAll (mismo orden de componentes: el motor sigue antes que HandleShrunk).
    pub fn post_step(&mut self, dt: f32) -> u8 {
        if self.weapons.in_super && self.sup.ending {
            let shrunk = self.status.shrunk();
            self.weapons.finish_super(self.shoot_down, shrunk);
        }
        let ev = self.sup.update(self.motor.x, self.motor.y, dt);
        self.apply_super_events(ev);
        ev
    }

    /// Fire en el mismo cuadro si un golpe recibido despues del Update activo earlyExplosion
    /// (solo lo necesita el arnes Golden Master, que aplica los golpes de Steam al final del cuadro).
    pub fn super_fire_if_early(&mut self, dt: f32) -> u8 {
        let ev = self.sup.fire_if_early(self.motor.x, self.motor.y, dt);
        self.apply_super_events(ev);
        ev
    }

    fn apply_super_events(&mut self, ev: u8) {
        if ev & EV_FIRE != 0 {
            self.paused = true;
        }
        if ev & EV_REAPPEAR != 0 {
            self.paused = false;
            self.motor_after_anim = false;
        }
    }
}
