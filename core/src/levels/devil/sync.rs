//! Golden Master (solo tests): ataques de la fase 1 tomados de Steam. `AbstractLevelState` sortea la lista de
//! patrones y su `patternIndex`, y `DevilLevelSittingDevil.LevelInit` sortea `isSpiderAttackNext`; `dragon_cr`
//! sortea el lado (`Rand.Bool()`). El arnes (tests/golden_devil_sync.rs) lee el clip de `Sitting_Devil` de las
//! filas A de `_boss.csv` y Rust solo reemplaza el resultado: sus llamadas a la RNG no cambian.
use core::cell::RefCell;

/// Ataque de Steam: 0 arana, 1 dragon izquierda, 2 dragon derecha, 3 aplauso (Ram), 4 trinche.
#[derive(Clone, Copy, Debug)]
pub struct SteamAttack {
    pub frame: u32,
    pub kind: u8,
    /// Aplauso: cuadros del clip `ram_morph` (clap.delay.RandomFloat() + brazos); 0 si no se vio.
    pub ram_frames: u32,
}

#[derive(Default)]
pub struct DevilSync {
    pub frame: u32,
    pub attacks: Vec<SteamAttack>,
    pub dragon_left: Option<bool>,
    /// Aplauso en curso: cuadros de `ram_morph` en Steam.
    pub ram_frames: Option<u32>,
}

thread_local! {
    pub static DEVIL_SYNC: RefCell<Option<DevilSync>> = const { RefCell::new(None) };
}

/// Ataque de Steam que empieza cerca de este cuadro (el siguiente patron sale en cuanto el diablo vuelve a Idle).
pub(super) fn next_attack() -> Option<u8> {
    DEVIL_SYNC.with(|c| {
        let mut c = c.borrow_mut();
        let s = c.as_mut()?;
        let f = s.frame as i64;
        let a = *s.attacks.iter().find(|a| (a.frame as i64) >= f - 30 && (a.frame as i64) <= f + 400)?;
        s.ram_frames = (a.kind == 3 && a.ram_frames > 0).then_some(a.ram_frames);
        Some(a.kind)
    })
}

pub(super) fn set_dragon_left(l: bool) {
    DEVIL_SYNC.with(|c| {
        if let Some(s) = c.borrow_mut().as_mut() {
            s.dragon_left = Some(l);
        }
    });
}

pub(super) fn take_dragon_left() -> Option<bool> {
    DEVIL_SYNC.with(|c| c.borrow_mut().as_mut().and_then(|s| s.dragon_left.take()))
}

/// clap_cr: `WaitForSeconds(clap.delay.RandomFloat())` tal que `ram_morph` dure lo mismo que en Steam
/// (`arms_secs` = brazos que entran, aplauden y salen antes de `Ram_End`).
pub(super) fn ram_delay(arms_secs: f32) -> Option<f32> {
    DEVIL_SYNC.with(|c| {
        let mut c = c.borrow_mut();
        let n = c.as_mut()?.ram_frames.take()?;
        Some(n as f32 / 60.0 - arms_secs)
    })
}
