//! Golden Master (solo tests): sorteos de `UnityEngine.Random` de Cagney tomados de la traza de Steam.
//! `AbstractLevelState` elige la lista de patrones y su `patternIndex` inicial al azar, y
//! `FlowerLevelFlower.LevelInit` sortea los indices de laser (T/B), manos y semillas. El arnes
//! (tests/golden_flower_sync.rs) lee del `_av.jsonl` cada ataque de Steam (sprite de `Level/FlowerMan`) y
//! Rust solo reemplaza el resultado: sus llamadas a la RNG no cambian.
use core::cell::RefCell;

/// Ataque de Steam: 0 laser arriba, 1 laser abajo, 2 manos (PodHands), 3 ametralladora.
#[derive(Clone, Copy, Debug)]
pub struct SteamAttack {
    pub frame: u32,
    pub kind: u8,
    /// Manos: proyectil de cada apertura en orden (b'B' boomerang, b'S' semillas; 0 = no se vio).
    pub pods: [u8; 8],
    pub n_pods: u8,
    /// Laser: cuadros que duro en Steam (156 o 157, o 163 si la carga espero otra vuelta del clip).
    pub len: u32,
}

#[derive(Default)]
pub struct FlowerSync {
    pub frame: u32,
    pub attacks: Vec<SteamAttack>,
    /// Laser que eligio el director para el ataque en curso (arriba = true).
    pub laser: Option<bool>,
    /// El laser en curso es de los que cargaron una vuelta mas.
    pub late: bool,
    /// Fase 2: escupitajos de Steam por episodio (1 o 2 polenes seguidos), en orden.
    pub spits: Vec<u8>,
    /// Ya se ajusto el primer episodio de polen.
    pub first_spit_done: bool,
    /// Ataque de manos en curso (indice en `attacks`) y aperturas ya usadas.
    pub pod: Option<(usize, u8)>,
}

thread_local! {
    pub static FLOWER_SYNC: RefCell<Option<FlowerSync>> = const { RefCell::new(None) };
}

/// Proximo ataque de Steam que empieza dentro de la ventana del director (hesitate + transicion del Animator).
/// Ventana: hesitate de hasta 3 s + espera del Idle (exit 0.61/0.65 de una vuelta de 1 s) + muestreo.
pub(super) fn next_attack() -> Option<u8> {
    FLOWER_SYNC.with(|c| {
        let mut c = c.borrow_mut();
        let s = c.as_mut()?;
        let f = s.frame as i64;
        let i = s.attacks.iter().position(|a| (a.frame as i64) >= f - 6 && (a.frame as i64) <= f + 260)?;
        s.pod = (s.attacks[i].kind == 2).then_some((i, 0));
        s.late = s.attacks[i].kind < 2 && s.attacks[i].len >= 160;
        Some(s.attacks[i].kind)
    })
}

/// StartPotHands: attackCountTarget (podHandsAttackCountTarget sorteado en find_s_cr) = aperturas de Steam.
pub(super) fn pod_target() -> Option<i32> {
    FLOWER_SYNC.with(|c| {
        let c = c.borrow();
        let s = c.as_ref()?;
        let (i, _) = s.pod?;
        let n = s.attacks[i].n_pods;
        (n > 0).then_some(n as i32)
    })
}

/// SpawnProjectile: attackType de esta apertura (currentPodHandsAttack sorteado en find_s_cr).
pub(super) fn pod_type() -> Option<u8> {
    FLOWER_SYNC.with(|c| {
        let mut c = c.borrow_mut();
        let s = c.as_mut()?;
        let (i, k) = s.pod?;
        s.pod = Some((i, k + 1));
        let a = &s.attacks[i];
        (k < a.n_pods && a.pods[k as usize] != 0).then_some(a.pods[k as usize])
    })
}

/// Laser_Attack_Pause: en 8 de 26 laseres de Steam `anticHold` acaba un cuadro despues del cambio de vuelta.
pub(super) fn late_laser() -> bool {
    FLOWER_SYNC.with(|c| c.borrow().as_ref().is_some_and(|s| s.late))
}

pub(super) fn set_laser(t: Option<bool>) {
    FLOWER_SYNC.with(|c| {
        if let Some(s) = c.borrow_mut().as_mut() {
            s.laser = t;
        }
    });
}

pub(super) fn take_laser() -> Option<bool> {
    FLOWER_SYNC.with(|c| c.borrow_mut().as_mut().and_then(|s| s.laser.take()))
}

/// pollenAttack_cr: pollenAttackCount (Random.Range en LevelInit) tal que la cuenta de cada episodio coincide con
/// Steam. Un token `D` espera y repite la cuenta anterior. El primer episodio no cuenta: attackCount viene
/// de las manos de la fase 1 (StartPotHands lo pone en 0) y puede sumar un escupitajo mas.
pub(super) fn pollen_start(tokens: &str, current: u8) -> Option<u8> {
    FLOWER_SYNC.with(|c| {
        let c = c.borrow();
        let s = c.as_ref()?;
        if s.spits.is_empty() {
            return None;
        }
        let toks: Vec<Option<u8>> =
            tokens.split(',').map(|t| if t.starts_with('D') { None } else { t.parse().ok() }).collect();
        let n = toks.len();
        if n == 0 {
            return None;
        }
        let mut best = (usize::MAX, current);
        for start in 0..n {
            let mut miss = 0;
            let mut last = 1u8;
            for (k, &want) in s.spits.iter().enumerate() {
                let got = toks[(start + k) % n].unwrap_or(last);
                last = got;
                // el primer episodio arrastra attackCount de las manos de la fase 1: no se compara
                if k > 0 && got.min(2) != want {
                    miss += 1;
                }
            }
            if miss < best.0 {
                best = (miss, start as u8);
            }
        }
        Some(best.1)
    })
}

/// Primer episodio de polen: escupitajos de Steam (attackCount arrastrado de la fase 1, no grabado).
pub(super) fn first_spits() -> Option<u8> {
    FLOWER_SYNC.with(|c| {
        let mut c = c.borrow_mut();
        let s = c.as_mut()?;
        if s.first_spit_done {
            return None;
        }
        s.first_spit_done = true;
        s.spits.first().copied()
    })
}
