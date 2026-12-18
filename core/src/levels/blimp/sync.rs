//! Replay asistido (solo tests): decisiones de `UnityEngine.Random` de la jefa tomadas de la traza de Steam.
//! El arnes (`tests/golden_blimp_sync.rs`) carga el primer cuadro visible de cada ataque de Hilda en el
//! _av.jsonl; el port sigue llamando a su RNG (no cambia el flujo) y solo sustituye el resultado.
//! - `nextPattern_cr`: Tornado o Shoot (indice inicial al azar de `AbstractLevelState`).
//! - Esperas al azar que deciden cuando se ve el siguiente ataque: `initalAttackDelayRange` (intro_cr),
//!   `shoot.hesitateAfterAttackRange` (shoot_cr), `taurus/sagittarius.attackDelayRange` y
//!   `gemini.spawnerDelay` (waitLoopTime). Se eligen para que el ataque se vea en la fila de Steam.

pub const K_SHOOT: u8 = 0;
pub const K_TORNADO: u8 = 1;
pub const K_DASH: u8 = 2;
pub const K_TAURUS: u8 = 3;
pub const K_SAG: u8 = 4;
pub const K_GEMINI: u8 = 5;

/// Segundos entre el fin de la espera y el primer sprite del ataque. Calibrado en 130144 y 142434: disparo
/// (WaitForSeconds(0.5) de shoot_cr, menos la muestra), tornado (0.2 s) y Tauro (transicion a Taurus_Attack).
const LEAD: [f32; 6] = [0.4, 0.2, 0.0, 0.5, 0.0, 0.0];

#[derive(Default)]
pub struct BlimpSync {
    pub frame: u32,
    /// (primer cuadro visible, K_*) de cada ataque de la jefa, en orden. Muestras cada 6 cuadros.
    pub attacks: Vec<(u32, u8)>,
    pub intro_fixed: bool,
}

std::thread_local! {
    pub static BLIMP_SYNC: core::cell::RefCell<Option<BlimpSync>> = const { core::cell::RefCell::new(None) };
}

/// Proximo ataque de la jefa visto en Steam desde el cuadro actual (ventana hacia adelante `ahead`).
fn next(ahead: u32) -> Option<(u32, u8, u32)> {
    BLIMP_SYNC.with(|c| {
        let c = c.borrow();
        let s = c.as_ref()?;
        let f = s.frame;
        s.attacks.iter().find(|a| a.0 + 3 > f && a.0 <= f + ahead).map(|a| (a.0, a.1, f))
    })
}

/// Patron de `nextPattern_cr` que uso Steam (Some(true) = Tornado) si el siguiente ataque es tornado o disparo.
pub fn next_is_tornado() -> Option<bool> {
    let (_, k, _) = next(240)?;
    match k {
        K_SHOOT => Some(false),
        K_TORNADO => Some(true),
        _ => None,
    }
}

/// Espera (s) para que el siguiente ataque de tipo `kinds` se vea en el cuadro de Steam, acotada a `range`.
/// `done` = parte de la espera ya transcurrida. None si el siguiente ataque de Steam es de otro tipo.
pub fn wait_for(kinds: &[u8], range: (f32, f32), done: f32) -> Option<f32> {
    let (at, k, f) = next(900)?;
    if !kinds.contains(&k) {
        return None;
    }
    // la muestra cae entre 0 y 5 cuadros despues del cambio real
    let secs = (at as f32 - 2.5 - f as f32) / 60.0 - LEAD[k as usize] + done;
    Some(secs.clamp(range.0, range.1))
}

/// intro_cr: la espera inicial se sortea durante las tarjetas (antes de la fila 0); se corrige una sola vez
/// en la primera fila de la traza. Devuelve el nuevo resto de la espera.
pub fn intro_remaining(range: (f32, f32), remaining: f32, drawn: f32) -> Option<f32> {
    let first = BLIMP_SYNC.with(|c| c.borrow_mut().as_mut().map(|s| !core::mem::replace(&mut s.intro_fixed, true)))?;
    if !first {
        return None;
    }
    let done = drawn - remaining;
    let total = wait_for(&[K_SHOOT, K_TORNADO], range, done)?;
    Some(total - done)
}
