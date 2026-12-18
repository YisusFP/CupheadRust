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
    /// Fase 2 (cabeza gigante): (primer cuadro del clip, 0 bomba / 1 calavera, bomba a la izquierda).
    pub head: Vec<(u32, u8, bool)>,
    /// Bomba que se pidio en el ultimo NextPattern: lado de Steam.
    pub head_left: Option<bool>,
    /// Fase 3: primer cuadro de cada `whince_start` (swooper_spawn_cr pone IsWhincing).
    pub whince: Vec<u32>,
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

/// Adelanto medio (s) entre el fin de `hesitate` y el clip del ataque: la cabeza lo empieza al terminar su vuelta de
/// Idle (Has Exit Time, P3_IDLE_LOOP = 20/24 s), en promedio media vuelta despues.
const HEAD_IDLE_LEAD: f32 = 10.0 / 24.0;

/// Ataque de la cabeza que Steam muestra en los proximos ~1.5 s (el trigger espera el final de la vuelta de Idle).
fn head_next(f: i64) -> Option<(usize, (u32, u8, bool))> {
    DEVIL_SYNC.with(|c| {
        let c = c.borrow();
        let s = c.as_ref()?;
        s.head.iter().enumerate().find(|(_, a)| (a.0 as i64) >= f - 10 && (a.0 as i64) <= f + 90).map(|(i, a)| (i, *a))
    })
}

/// devilPattern_cr -> NextPattern de la cabeza: 0 BombEye, 1 SkullEye (y guarda el lado de la bomba).
pub(super) fn head_attack() -> Option<u8> {
    let f = DEVIL_SYNC.with(|c| c.borrow().as_ref().map(|s| s.frame as i64))?;
    let (_, a) = head_next(f)?;
    DEVIL_SYNC.with(|c| {
        if let Some(s) = c.borrow_mut().as_mut() {
            s.head_left = (a.1 == 0).then_some(a.2);
        }
    });
    Some(a.1)
}

/// eye_cr: `bombOnLeft = Rand.Bool()` del ataque pedido.
pub(super) fn head_bomb_left() -> Option<bool> {
    DEVIL_SYNC.with(|c| c.borrow_mut().as_mut().and_then(|s| s.head_left.take()))
}

/// eye_cr: `hesitate.RandomFloat()` tal que el ataque siguiente empiece en el cuadro de Steam (acotado al rango).
pub(super) fn head_hesitate(range: (f32, f32)) -> Option<f32> {
    let f = DEVIL_SYNC.with(|c| c.borrow().as_ref().map(|s| s.frame as i64))?;
    let (i, _) = head_next(f)?;
    let next = DEVIL_SYNC.with(|c| {
        let c = c.borrow();
        let s = c.as_ref()?;
        // tras el ultimo ataque, hands_cr espera este hesitate: apunta a que la espera inicial de los murcielagos
        // (initialSpawnDelay, 2..3 s) quede a la mitad antes del primer whince de Steam
        match s.head.get(i + 1) {
            Some(a) => Some((a.0 as f32 / 60.0, true)),
            None => s.whince.first().map(|&w| (w as f32 / 60.0 - 2.5 + HEAD_IDLE_LEAD, false)),
        }
    })?;
    let secs = next.0 - f as f32 / 60.0 - HEAD_IDLE_LEAD;
    // un ataque muy lejano es de otra fase (el cambio de fase corta el patron): no se fuerza
    (!next.1 || secs < range.1 + 1.0).then(|| secs.clamp(range.0, range.1))
}

/// swooper_spawn_cr: espera (initialSpawnDelay o spawnDelay) hasta el siguiente whince de Steam, acotada al rango.
pub(super) fn swoop_delay(range: (f32, f32)) -> Option<f32> {
    DEVIL_SYNC.with(|c| {
        let c = c.borrow();
        let s = c.as_ref()?;
        let w = *s.whince.iter().find(|&&w| w > s.frame + 30)?;
        Some(((w - s.frame) as f32 / 60.0).clamp(range.0, range.1))
    })
}
