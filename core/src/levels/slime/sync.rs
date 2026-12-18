//! Golden Master (solo tests): decisiones al azar de `jump_cr` tomadas de la traza de Steam.
//! `SlimeLevelSlime.jump_cr` usa `UnityEngine.Random` (irreproducible) para el indice inicial del
//! `patternString` (`Random.Range(0, pattern.Length)`), `numJumps.RandomInt()` y los saltos `R` (`Rand.Bool()`).
//! El arnes (tests/golden_slime.rs) lee cada salto de Steam del `_av.jsonl` y lo deja aqui; Rust conserva su
//! propia RNG (las llamadas se hacen igual) y solo reemplaza el resultado, como el replay asistido de los
//! demas jefes con `boss_hp`.
use core::cell::RefCell;

/// Un salto grabado en Steam (`Slime` o `BigSlime`).
#[derive(Clone, Copy, Debug)]
pub struct SteamJump {
    pub big: bool,
    /// Primer cuadro con el collider en el aire (muestras cada ~6 cuadros).
    pub air: u32,
    /// Altura maxima vista sobre el suelo.
    pub peak: f32,
    /// Espera larga en el suelo antes del salto (token `D.5`); None si el salto abre el ciclo.
    pub long_ground: Option<bool>,
    /// Ciclo de jump_cr (cambia en cada punetazo / transformacion).
    pub cycle: u16,
}

#[derive(Default)]
pub struct JumpSync {
    pub frame: u32,
    pub jumps: Vec<SteamJump>,
    /// Lapida (SlimeLevelTombstone.move_cr): (primer cuadro de Move_*_Start/Move_*, direccion +1/-1).
    pub tomb_moves: Vec<(u32, i8)>,
    /// Lapida (smash_cr): (primer cuadro del golpe, offset de attackOffsetString que centro la lapida).
    pub tomb_smashes: Vec<(u32, f32)>,
}

thread_local! {
    pub static JUMP_SYNC: RefCell<Option<JumpSync>> = const { RefCell::new(None) };
}

/// Cuadros entre `take_off` (Continue -> Jump_Squish_End) y la primera muestra en el aire.
const AIR_LAG: i64 = 8;

fn nearest(sync: &JumpSync, big: bool, frame: i64, tol: i64) -> Option<usize> {
    sync.jumps
        .iter()
        .enumerate()
        .filter(|(_, j)| j.big == big && (j.air as i64 - frame).abs() <= tol)
        .min_by_key(|(_, j)| (j.air as i64 - frame).abs())
        .map(|(i, _)| i)
}

/// take_off: alto/bajo segun la altura del salto de Steam mas cercano.
pub(super) fn forced_high(big: bool, peak_high: f32, peak_low: f32) -> Option<bool> {
    JUMP_SYNC.with(|c| {
        let c = c.borrow();
        let sync = c.as_ref()?;
        let i = nearest(sync, big, sync.frame as i64 + AIR_LAG, 24)?;
        let p = sync.jumps[i].peak;
        Some((p - peak_high).abs() < (p - peak_low).abs())
    })
}

/// start_jump_cycle: (indice inicial del patron, numJumps) que reproducen los saltos de Steam del ciclo.
/// `peaks` = (alto, bajo) esperados para clasificar cada salto.
pub(super) fn forced_cycle(big: bool, pattern: &[u8], delays: &[f32], peaks: (f32, f32)) -> Option<(u8, i32)> {
    JUMP_SYNC.with(|c| {
        let c = c.borrow();
        let sync = c.as_ref()?;
        // Jump_Squish_Start + Loop + delay + Squish_End: el primer despegue llega ~36 cuadros despues.
        let first = nearest(sync, big, sync.frame as i64 + 36 + AIR_LAG, 40)?;
        let cycle = sync.jumps[first].cycle;
        let seq: Vec<(bool, Option<bool>)> = sync.jumps[first..]
            .iter()
            .filter(|j| j.big == big)
            .take_while(|j| j.cycle == cycle)
            .map(|j| ((j.peak - peaks.0).abs() < (j.peak - peaks.1).abs(), j.long_ground))
            .collect();
        let n = pattern.len();
        if n == 0 || seq.is_empty() {
            return None;
        }
        let mut best = (usize::MAX, 0u8);
        for start in 0..n {
            // jump_cr puede empezar en un token D: el primer salto espera 0.5 s (resolve_delay_tokens).
            let mut idx = start;
            let mut miss = 0usize;
            for &(high, long) in &seq {
                let mut was_long = false;
                for _ in 0..n {
                    if pattern[idx] != b'D' {
                        break;
                    }
                    was_long = delays[idx] > 0.0;
                    idx = (idx + 1) % n;
                }
                let tok = pattern[idx];
                if (tok == b'H' && !high) || (tok == b'L' && high) {
                    miss += 1;
                }
                match long {
                    Some(l) if l != was_long => miss += 2,
                    // espera desconocida (la muestra ya estaba en el aire): sin evidencia de D.5, se prefiere sin el
                    None if was_long => miss += 1,
                    _ => {}
                }
                idx = (idx + 1) % n;
            }
            if miss < best.0 {
                best = (miss, start as u8);
            }
        }
        if std::env::var_os("SLIME_SYNC").is_some() {
            std::println!("SLIME_CYCLE f{} big={big} seq={seq:?} start={} miss={}", sync.frame, best.1, best.0);
        }
        Some((best.1, (seq.len() as i32).clamp(5, 7)))
    })
}

/// move_cr: `MathUtils.RandomBool()` de la pasada que empieza dentro de `hold_frames`.
pub(super) fn forced_tomb_dir(hold_frames: f32) -> Option<i8> {
    JUMP_SYNC.with(|c| {
        let c = c.borrow();
        let sync = c.as_ref()?;
        let at = sync.frame as i64 + hold_frames as i64;
        sync.tomb_moves
            .iter()
            .filter(|m| (m.0 as i64 - at).abs() <= 40)
            .min_by_key(|m| (m.0 as i64 - at).abs())
            .map(|m| m.1)
    })
}

/// move_cr: `while (!wantsToSmash)` al terminar una pasada. waitForSmash_cr usa attackDelay.RandomFloat(); se
/// toma de Steam: hay golpe si la lapida de Steam golpea antes de lo que tarda otra pasada completa (~80 cuadros).
pub(super) fn forced_smash() -> Option<bool> {
    JUMP_SYNC.with(|c| {
        let c = c.borrow();
        let sync = c.as_ref()?;
        if sync.tomb_smashes.is_empty() {
            return None;
        }
        let f = sync.frame;
        Some(sync.tomb_smashes.iter().any(|s| s.0 > f && s.0 <= f + 95))
    })
}

/// StartIntro/move_cr: offsetIndex (Random.Range en StartIntro) tal que el proximo golpe de Steam use su offset.
pub(super) fn forced_tomb_offset() -> Option<f32> {
    JUMP_SYNC.with(|c| {
        let c = c.borrow();
        let sync = c.as_ref()?;
        let f = sync.frame;
        sync.tomb_smashes.iter().find(|s| s.0 > f && s.0 <= f + 600).map(|s| s.1)
    })
}
