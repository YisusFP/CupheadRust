#[allow(unused_imports)]
use crate::math::sqrtf;
#[allow(unused_imports)]
use crate::rng::next_rand;
#[allow(unused_imports)]
use crate::types::*;

/// AbstractProjectile.Update consulta los limites de la camara. En la toma ampliada
/// del subsuelo el seguimiento vertical ya se actualizo al comprobar la salida.
/// El orden se deduce de los cuadros de Steam con movimiento de camara.
pub(crate) fn projectile_camera(
    previous: (f32, f32, f32),
    current: (f32, f32, f32),
) -> (f32, f32, f32) {
    if current.2 > 360.0 { current } else { previous }
}

mod bullets;
mod ex;
pub mod fx;
mod hits;
pub mod kinds;
pub mod loadout;
mod loadout_aim;
mod loadout_fire;
mod loadout_step;
pub mod sfx;
mod shoot;
mod super_ghost;
pub mod view;
#[cfg(target_os = "psp")]
pub mod probe;
pub(crate) use self::loadout_step::on_screen;
pub use self::loadout_step::update as update_loadout;

#[allow(unused_imports)]
pub use self::bullets::*;
#[allow(unused_imports)]
pub use self::ex::*;
#[allow(unused_imports)]
pub use self::hits::*;
#[allow(unused_imports)]
pub use self::shoot::*;
pub(crate) use self::super_ghost::{GhostTimers, hit_super_ghost};

#[cfg(test)]
std::thread_local! {
    /// Arnes Golden Master: saltar una vez el cuadro de proyectiles del jugador (ver golden_master.rs, parry).
    pub static SKIP_PLAYER_SHOTS: core::cell::Cell<bool> = const { core::cell::Cell::new(false) };
}

/// Solo en tests: true (una vez) si el arnes pidio saltar este cuadro de proyectiles del jugador.
pub fn take_skip_player_shots() -> bool {
    #[cfg(test)]
    {
        SKIP_PLAYER_SHOTS.with(|c| c.replace(false))
    }
    #[cfg(not(test))]
    {
        false
    }
}
