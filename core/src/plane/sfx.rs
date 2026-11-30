//! Sonidos del jugador en los niveles de avion (bit i = fila i de `BLIMP_PLAYER_SFX` en
//! `plataform_pc/blimp_sfx_table.h`, generado por `tools/pack_blimp_audio.py` con las keys de
//! `Plane_Audio.prefab`). El avion y sus armas los acumulan en `PlanePlayer::sfx` /
//! `WeaponManager::sfx`; el nivel los junta en `BlimpGame::psfx` al final de cada `game_update`.

/// BasicProjectile.OnCollisionDie (tag PlayerProjectile) contra un DamageReceiver encendido.
pub const PSFX_SHOOT_HIT: u32 = 1 << 0;
/// BasicProjectile.OnCollisionDie contra un collider sin DamageReceiver (projectileMissImpactSFX).
pub const PSFX_PEASHOT_MISS: u32 = 1 << 1;
/// PlaneWeaponPeashotExProjectile.OnDealDamage (cada mordida del EX).
pub const PSFX_EX_CHOMP: u32 = 1 << 2;
/// PlanePlayerWeaponManager.ex_cr al empezar.
pub const PSFX_SPECIAL_FIRE: u32 = 1 << 3;
/// PlanePlayerAnimationController.ex_cr con dir == "Up".
pub const PSFX_UP_EX: u32 = 1 << 4;
/// PlanePlayerWeaponManager.ex_cr al llegar a States.Ex.Fire (BeginEx).
pub const PSFX_UP_EX_END: u32 = 1 << 5;
/// PlanePlayerAudioController.OnDamageTaken (info.damage > 0).
pub const PSFX_PLANE_HIT: u32 = 1 << 6;
/// change_pitch_cr: player_damage_crack_level1..4 (bits 7..10).
pub const PSFX_CRACK1: u32 = 1 << 7;
/// Evento SoundPlaneParry en t = 0 de anim_player_plane_parry (cada intento de parry).
pub const PSFX_PLANE_PARRY: u32 = 1 << 11;
/// AbstractParryEffect.hit_cr: player_parry.
pub const PSFX_PARRY: u32 = 1 << 12;
/// PlayerStatsManager.OnParry: player_parry_power_up (el nivel lo cambia a _full si la barra quedo llena).
pub const PSFX_PARRY_POWER: u32 = 1 << 13;
pub const PSFX_PARRY_POWER_FULL: u32 = 1 << 14;
/// LevelHUDPlayerSuper: una carta de la barra se llena (Cuphead_Spin_A) o la barra llega al super.
pub const PSFX_POWER_INCREMENT: u32 = 1 << 15;
/// LevelBossDeathExploder.go_cr: level_explosion_boss_death al empezar las explosiones del K.O.
pub const PSFX_BOSS_DEATH: u32 = 1 << 16;
pub const PSFX_COUNT: usize = 17;
/// Duracion de player_parry_power_increment_cuphead (16317 muestras a 22050 Hz).
pub const POWER_INCREMENT_LEN: f32 = 0.74;

/// OnDamageTaken del avion: player_plane_hit y, si sigue vivo, el crujido segun `Health` tras el golpe
/// (1 -> level4, 2 -> level3, 3 -> level2, otro -> level1). En State == Super y durante Ending la vida
/// no baja pero el evento suena igual (Steam 130144: crack_level4 cuatro veces con 1 HP).
pub fn damage_taken(health: i32) -> u32 {
    if health <= 0 {
        return PSFX_PLANE_HIT;
    }
    let level = match health {
        1 => 4,
        2 => 3,
        3 => 2,
        _ => 1,
    };
    PSFX_PLANE_HIT | (PSFX_CRACK1 << (level - 1))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn crack_level_follows_health_after_hit() {
        assert_eq!(damage_taken(2), PSFX_PLANE_HIT | (PSFX_CRACK1 << 2)); // 3 -> 2: crack_level3
        assert_eq!(damage_taken(1), PSFX_PLANE_HIT | (PSFX_CRACK1 << 3)); // 2 -> 1: crack_level4
        assert_eq!(damage_taken(0), PSFX_PLANE_HIT); // muerte: sin change_pitch_cr
        assert_eq!(damage_taken(4), PSFX_PLANE_HIT | PSFX_CRACK1);
    }
}
