//! Ayudas del arnes Golden Master para el super del avion (PlaneSuperBomb) en trazas de Steam.
//!
//! - La fila se escribe en el postfix de PlanePlayerMotor.FixedUpdate. En el FixedUpdate de la pulsacion,
//!   PlanePlayerWeaponManager corre antes que el motor y StartSuper hace PauseAll: el motor ya no corre en
//!   ese cuadro, asi que la fila de la pulsacion no existe (por eso `ex` sale 0 en la primera fila de la
//!   cuenta). Tampoco hay filas en la intro (PauseManager.Pause: CupheadTime.FixedDelta == 0) ni en la
//!   explosion (PauseAll hasta PlayerReappear). La pulsacion se deduce de `super_meter`: con la barra
//!   llena (50) cae a ~0, cosa que un EX (-10) no puede hacer.
//! - Golpe durante la cuenta: PlayerStatsManager.TakeDamage no resta vida (State == Super) pero el receptor
//!   da 2 s de invulnerabilidad: `p_box.enabled` pasa a 0 en la fila siguiente sin que baje `hp`. Ese golpe
//!   llega en la fisica del cuadro de la fila (tras el motor) y super_cr explota en el Update del mismo cuadro.
//! - El Animator y las corrutinas de Unity corren con Time.deltaTime (variable), no con el paso fijo: la
//!   ventana de la explosion en FixedUpdate puede variar un tick, igual que el damageStun. Con la vida del
//!   jefe sincronizada eso no cambia ninguna columna comparada.
use super::TraceRow;
use crate::levels::blimp;
use crate::plane::super_bomb::{FAST_SHAKE, SuperPhase};
use crate::types::*;

/// Limite de cuadros sin filas (la intro dura 1.125 s y la explosion 0.5417 s de clip).
const MAX_GAP: u32 = 600;

/// La barra paso de llena a casi vacia en esta fila: hubo un super en un FixedUpdate sin fila.
pub(super) fn super_pressed(prev_meter: Option<f32>, row: &TraceRow) -> bool {
    let (Some(prev), Some(cur)) = (prev_meter, row.super_meter) else { return false };
    prev >= SUPER_METER_MAX && cur < prev - EX_COST - 0.5
}

/// Reproduce el FixedUpdate de la pulsacion (sin fila) y la intro en pausa; deja la barra de la fila.
pub(super) fn press_super(state: &mut GameState, row: &TraceRow, prev_meter: f32) {
    // Con el motor antes que el WeaponManager (tras un parry o un super) la pulsacion ya tiene fila
    // (`ex` = 1, el motor se movio) y StartSuper corrio en ella: solo queda la intro en pausa.
    if !blimp::super_paused(state) {
        state.super_meter = prev_meter;
        let press = InputState { ex_pressed: true, ..row.input };
        crate::game_update(state, &press, row.dt);
    }
    let mut n = 0;
    while blimp::super_paused(state) && n < MAX_GAP {
        crate::game_update(state, &row.input, row.dt);
        n += 1;
    }
    if let Some(sm) = row.super_meter {
        state.super_meter = sm;
    }
}

/// bomb_cr (temblor de la cuenta) corre en Update con Time.deltaTime real: cada escala dura 5 o 6 filas
/// (1/12 s) o 2-3 (1/24 s) segun el refresco de Steam, que la traza no graba. Como el damageStun, se
/// toma de `p_box` (tamaño / caja base) y Rust sigue con su propia corrutina; la secuencia de escalas y
/// su arranque a 0.4 x 3 s se auditan en `super_shake_matches_steam_130144`.
pub(super) fn sync_shake(state: &mut GameState, row: &TraceRow) {
    let Some(b) = row.p_box else { return };
    let pl = &mut blimp::game(state).plane;
    if pl.sup.phase != SuperPhase::Countdown {
        return;
    }
    if let Some(s) = steam_shake_scale(b.hw, pl.shrunk()) {
        pl.sup.player_scale = s;
    }
}

/// Escala de bomb_cr que explica el ancho de `p_box` (None si no es ninguna de las del C#).
pub(super) fn steam_shake_scale(hw: f32, shrunk: bool) -> Option<f32> {
    let base = if shrunk { blimp::PLANE_SHRUNK_HITBOX.2 } else { blimp::PLANE_HITBOX.2 };
    FAST_SHAKE.iter().copied().find(|k| (hw / base - k).abs() < 1e-3)
}

/// Cuadros de la explosion (PauseAll hasta PlayerReappear): el mundo sigue y el motor no.
pub(super) fn run_explosion(state: &mut GameState, row: &TraceRow) {
    let mut n = 0;
    while blimp::game_ref(state).plane.paused && !blimp::super_paused(state) && n < MAX_GAP {
        crate::game_update(state, &row.input, row.dt);
        n += 1;
    }
}

/// Golpe de Steam durante la cuenta del super (p_box se apaga en la fila siguiente sin perder vida):
/// se aplica al terminar el cuadro de la fila `i` y el super explota en ese mismo cuadro.
pub(super) fn super_hit(state: &mut GameState, rows: &[TraceRow], i: usize) {
    let Some(next) = rows.get(i + 1) else { return };
    let (Some(a), Some(b)) = (rows[i].p_box, next.p_box) else { return };
    if !(a.enabled && !b.enabled) || next.hp != rows[i].hp {
        return;
    }
    let pl = &mut blimp::game(state).plane;
    if pl.sup.phase != SuperPhase::Countdown {
        return;
    }
    pl.status.clear_invulnerable();
    if pl.hit() {
        pl.super_fire_if_early(rows[i].dt);
    }
}

/// Golpes del super de Rust a la jefa hasta ahora (para auditar contra `boss_hp` de Steam).
pub(super) fn boss_hits(state: &GameState) -> u16 {
    blimp::game_ref(state).plane.sup.boss_hits
}

/// La traza 110454 usa el Super: el arma y la pausa coinciden con Steam fila a fila (lo comprueba el
/// arnes) y la explosion da 3 golpes de 38 antes de que reaparezca el avion (Steam: -114 entre las filas
/// 1824 y 1825) y el cuarto 15 cuadros despues. En Steam ese cuarto golpe se ve en `boss_hp` de la fila
/// 1840 (cayo en la fisica del cuadro 1839); en Rust cae en el cuadro 1838, un tick antes, porque el
/// Animator de Steam corre con el deltaTime real (no grabado) y su ventana en FixedUpdate varia un tick.
/// `s.3` cuenta los golpes al terminar el cuadro de la fila.
#[test]
fn super_bomb_explosion_matches_steam_110454() {
    let path =
        std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces/trace_blimp_20261129_110454.csv");
    let Ok(csv) = std::fs::read_to_string(path) else { return };
    let mut samples = Vec::new();
    super::replay_trace_audit("110454", &csv, &mut samples).unwrap();
    let hits_at = |frame: u32| samples.iter().find(|s| s.0 == frame).map(|s| s.3).unwrap();
    assert_eq!(hits_at(1824), 0, "la cuenta no daña");
    assert_eq!(hits_at(1825), 3, "3 golpes durante la explosion (Steam: boss_hp -114 = 3 x 38)");
    let fourth = samples.iter().find(|s| s.3 == 4).map(|s| s.0).expect("cuarto golpe");
    assert!((1838..=1839).contains(&fourth), "cuarto golpe en el cuadro {fourth} (Steam: cuadro 1839)");
    assert_eq!(samples.last().unwrap().3, 4, "el collider se apaga a 0.7917 s: solo 4 golpes");
}

/// Temblor de bomb_cr en 130144 (super pulsado en la fila 2296, cuenta desde 2297, golpe en 2447):
/// arranca a 0.4 x 3 s (Rust y Steam a 1 fila), las escalas siguen la secuencia del C#
/// (1 / 1.184 / 1.09 hasta 0.7 x 3 s y luego 1 / 1.184 / 1.09 / 1.34 / 1.09 / 1.184) y cada una dura
/// 1/12 s (5-6 filas) o 1/24 s (2-3 filas) segun el deltaTime real de Steam.
#[test]
fn super_shake_matches_steam_130144() {
    use crate::plane::super_bomb::{EV_COUNTDOWN, SLOW_SHAKE, SuperBomb};
    let path =
        std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces/trace_blimp_20261129_130144.csv");
    let Ok(csv) = std::fs::read_to_string(path) else { return };
    let (_, rows) = super::parse_trace(&csv).unwrap();
    let press = rows.iter().position(|r| r.frame == 2296).unwrap();
    assert!(rows[press].input.ex_pressed && super_pressed(rows[press].super_meter, &rows[press + 1]));
    // Steam: (fila relativa a la cuenta, escala) de cada cambio hasta el golpe que la corta.
    let mut steam = Vec::new();
    for (k, r) in rows[press + 1..].iter().enumerate() {
        let b = r.p_box.unwrap();
        if !b.enabled {
            break;
        }
        let s = steam_shake_scale(b.hw, false).expect("escala de bomb_cr");
        if steam.last().is_none_or(|&(_, p)| p != s) {
            steam.push((k as u32, s));
        }
    }
    // Rust: la escala que ve la fisica en la fila k es la que dejo el Update de la fila k-1.
    let dt = rows[press].dt;
    let mut sb = SuperBomb::new();
    sb.start(0.0, 0.0);
    while sb.intro_step(dt) & EV_COUNTDOWN == 0 {}
    let mut rust = vec![(0u32, 1.0f32)];
    for k in 1..steam.last().unwrap().0 + 40 {
        sb.update(0.0, 0.0, dt);
        if rust.last().unwrap().1 != sb.player_scale {
            rust.push((k, sb.player_scale));
        }
    }
    let start = |v: &[(u32, f32)]| v[1].0 as i32;
    assert!((start(&steam) - start(&rust)).abs() <= 1, "arranque Steam {} Rust {}", start(&steam), start(&rust));
    for (i, (st, ru)) in steam.iter().zip(&rust).enumerate() {
        assert_eq!(st.1, ru.1, "escala {i}: Steam {st:?} Rust {ru:?}");
    }
    // Vueltas lentas mientras t < 0.7 x 3 s: t empieza en 1.2 y cada vuelta suma 3/12 -> 4 vueltas. La
    // primera escala de cada vuelta es 1 (la de la vuelta 1 no se ve): la entrada 12 abre la rapida.
    let slow_end = SLOW_SHAKE.len() * 4;
    for (i, w) in steam.windows(2).enumerate().skip(1) {
        let hold = w[1].0 - w[0].0;
        let ok = if i < slow_end { (5..=6).contains(&hold) } else { (2..=3).contains(&hold) };
        assert!(ok, "escala {i} dura {hold} filas en Steam");
    }
    assert!(steam.len() > slow_end + 2, "la traza llega al temblor rapido");
}
