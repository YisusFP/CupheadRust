// Parry, hurtbox y dano del avion (PlanePlayerDamageReceiver / PlanePlayerParryController)
// Extraido de player.rs (sin cambios de logica).
use super::*;

impl PlanePlayer {
    /// OnParrySuccess: enfriamiento, collider fuera y ParrySuccess en el Animator.
    pub fn parry_hit(&mut self) {
        use super::super::anim_plane_gen as pa;
        self.parry = ParryState::Cooldown;
        self.parry_cd = 0.0;
        self.parry_t = 0.0;
        self.anim.set_bool(pa::P_PARRYSUCCESS, true);
        // hit_cr: player_parry; PlayerStatsManager.OnParry: player_parry_power_up (o _full, ver el nivel).
        self.sfx |= super::super::sfx::PSFX_PARRY | super::super::sfx::PSFX_PARRY_POWER;
        // AbstractParryEffect.hit_cr: PauseManager.Pause/Unpause -> SetChildren(true) en orden del prefab.
        self.motor_after_anim = false;
    }

    /// Caja de impacto del ColliderManager. Devuelve (cx, cy, hw, hh). bomb_cr escala el transform.
    pub fn hurtbox(&self) -> (f32, f32, f32, f32) {
        let b = self.status.hitbox();
        let s = self.sup.box_scale;
        (self.motor.x + b.cx * s, self.motor.y + b.cy * s, b.w * 0.5 * s, b.h * 0.5 * s)
    }

    /// TakeDamage del PlayerDamageReceiver del avion. Devuelve true si el golpe entro.
    pub fn hit(&mut self) -> bool {
        if self.paused {
            return false; // PauseAll apago el PlayerDamageReceiver (`if (!base.enabled) return`)
        }
        if self.weapons.in_super {
            return self.hit_during_super();
        }
        if !self.status.take_damage() {
            return false;
        }
        motor::on_damage(&mut self.motor);
        self.sfx |= super::super::sfx::damage_taken(self.status.health);
        if self.status.dead() {
            self.dead_anim = 0.0;
        }
        true
    }

    /// Golpe recibido despues del K.O. (`Level.Current.Ending`): invulnerabilidad de 2 s y
    /// PlanePlayerMotor.onDamageTaken_cr (damageStun 0.15 s), sin perder vida.
    pub fn hit_ending(&mut self) -> bool {
        if !self.status.take_damage_ending() {
            return false;
        }
        motor::on_damage(&mut self.motor);
        self.sfx |= super::super::sfx::damage_taken(self.status.health);
        true
    }
}
