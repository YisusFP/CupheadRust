//! Ayudas del arnes Golden Master para Hilda Berg (avion) en trazas `check_boss=0`.
//!
//! - `damageStun` real: PlanePlayerMotor.onDamageTaken_cr cuenta 0.15 s con CupheadTime.WaitForSeconds,
//!   que suma `Time.deltaTime` (variable con vsync), no el paso fijo. En Steam dura 9 o 10 FixedUpdate
//!   segun el frame (093928 y 095737: 10; 094109: 9). La traza solo graba `Time.fixedDeltaTime`, asi que
//!   se deduce del movimiento del punto objetivo `pos`, reconstruido desde el transform (Lerp 15*dt).
//!   El juego en Rust (paso fijo) usa siempre 9, que es lo que da la suma exacta en f32.
//! - Vida del jefe sincronizada con la traza: asi la linea de tiempo (0.95/0.77/0.64/0.46/0.34), la luna,
//!   el recorte `SetBounds` y el K.O. (zHack_OnWin) pasan en el mismo frame que en Steam.
//! - Golpe despues del K.O.: PlayerDamageReceiver da 2 s de invulnerabilidad y damageStun, pero
//!   PlayerStatsManager.TakeDamage no resta vida (`Level.Current.Ending`). En la traza se ve como
//!   `p_box.enabled` 1 -> 0 sin que baje `hp`.
use super::{PlayerBox, TraceRow};
use crate::levels::blimp;
use crate::types::GameState;

/// Duracion (en FixedUpdate) del damageStun que tuvo Steam para un golpe aplicado antes del frame `i`.
/// Mira el decimo FixedUpdate desde el golpe: el punto `pos` reconstruido (sin recortar, porque
/// ClampPosition corre despues de Move) debe ser `clamp(pos anterior) + movimiento`. Si encaja con el
/// empujon (-1, 0) y no con el input, el damageStun duro 10.
pub(super) fn stun_frames(rows: &[TraceRow], i: usize) -> u32 {
    let k = i + 9;
    if k >= rows.len() || k < 2 {
        return 9;
    }
    let r = &rows[k];
    let pos = |a: &TraceRow, b: &TraceRow| {
        let f = 15.0 * b.dt; // transform = Lerp(transform, pos, 15 * dt)
        (a.x + (b.x - a.x) / f, a.y + (b.y - a.y) / f)
    };
    let (x0, y0) = pos(&rows[k - 2], &rows[k - 1]);
    let (x1, y1) = pos(&rows[k - 1], r);
    let (l, rt, g, c) = blimp::PLANE_BOUNDS;
    use crate::plane::{PADDING_BOTTOM, PADDING_LEFT, PADDING_RIGHT, PADDING_TOP};
    let (x0, y0) = (x0.clamp(l + PADDING_LEFT, rt - PADDING_RIGHT), y0.clamp(g + PADDING_BOTTOM, c - PADDING_TOP));
    let speed = if r.shrunk == Some(true) { 720.0 } else { 520.0 };
    let (mx, my) = (r.input.move_x as f32, r.input.move_y as f32);
    let free = if mx != 0.0 && my != 0.0 { speed * 0.75 } else { speed };
    let d_stun = (x1 - (x0 - speed * r.dt)).abs() + (y1 - y0).abs();
    let d_input = (x1 - (x0 + mx * free * r.dt)).abs() + (y1 - (y0 + my * free * r.dt)).abs();
    if d_stun < 0.05 && d_input > 0.05 { 10 } else { 9 }
}

/// Deja el damageStun del motor para que dure `n` FixedUpdate (motor::step resta `dt` antes de mover).
pub(super) fn set_stun_frames(state: &mut GameState, n: u32, dt: f32) {
    let m = &mut blimp::game(state).plane.motor;
    m.stun = if n >= 10 { crate::plane::HIT_STUN_TIME + 0.5 * dt } else { crate::plane::HIT_STUN_TIME };
}

/// Vida del jefe al empezar el frame (la fila se graba antes de las colisiones fisicas de ese frame).
pub(super) fn sync_boss_hp(state: &mut GameState, boss_hp: Option<f32>) {
    let Some(hp) = boss_hp else { return };
    let g = blimp::game(state);
    g.hp_from_trace = true;
    if g.hp > 0.0 {
        g.hp = hp.max(0.0);
        state.enemy.hp = hp.max(0.0);
    }
}

/// Golpe recibido durante el K.O. (`p_box` se apaga sin perder vida). Devuelve true si lo aplico.
pub(super) fn ending_hit(state: &mut GameState, prev: Option<&PlayerBox>, row: &TraceRow) -> bool {
    let (Some(prev), Some(cur)) = (prev, row.p_box.as_ref()) else { return false };
    if !(prev.enabled && !cur.enabled) || row.hp != Some(state.hp) || !state.level_won {
        return false;
    }
    let g = blimp::game(state);
    g.plane.status.clear_invulnerable();
    g.plane.hit_ending()
}

/// Collider de la luna en Rust (centro y radio) si la luna esta en pantalla con su collider encendido.
pub(super) fn moon_circle(state: &GameState) -> Option<(f32, f32, f32)> {
    let g = blimp::game_ref(state);
    if !g.moon_started {
        return None;
    }
    blimp::hits::boss_circle(g)
}

/// Barra deducida en trazas sin columna `super_meter`: (fila de la pulsacion EX, si Steam disparo el EX).
/// Con la barra desconocida Rust solo puede usar la suya, que depende tambien de los impactos a canoneros
/// y de los patrones elegidos al azar. Si una divergencia prueba que Steam no estaba (o si estaba) en EX,
/// se corrige la barra en esa pulsacion y se repite la traza. La duracion del EX esta validada frame a
/// frame en 095737 (16 EX con la barra grabada).
pub(super) type MeterFix = (usize, bool);

/// Ultimas pulsaciones de EX en Rust: la que disparo y la que no (por falta de barra).
#[derive(Default)]
pub(super) struct ExLog {
    last_fire: Option<usize>,
    last_miss: Option<usize>,
}

impl ExLog {
    pub(super) fn record(&mut self, row: &TraceRow, i: usize, meter_before: f32, meter_after: f32) {
        if !row.input.ex_pressed {
            return;
        }
        if meter_before - meter_after >= crate::types::EX_COST - 1e-3 {
            self.last_fire = Some(i);
        } else {
            self.last_miss = Some(i);
        }
    }
}

/// Aplica antes del frame `i` las correcciones de barra deducidas.
pub(super) fn apply_meter_fixes(state: &mut GameState, fixes: &[MeterFix], i: usize) {
    let ex = crate::types::EX_COST;
    for &(_, fired) in fixes.iter().filter(|f| f.0 == i) {
        state.super_meter = if fired { state.super_meter.max(ex) } else { state.super_meter.min(ex - 0.0625) };
    }
}

/// WeaponBusy bloquea encogerse: si Steam se encoge mientras Rust sigue en EX, Steam no disparo la ultima
/// pulsacion; si Steam no puede encogerse (con dash/lock sostenido) y Rust si, Steam si disparo.
pub(super) fn meter_fix_for(state: &GameState, row: &TraceRow, i: usize, log: &ExLog) -> Option<MeterFix> {
    const EX_WINDOW: usize = 60; // el EX del peashot deja WeaponBusy bastante menos de 1 s
    let pl = &blimp::game_ref(state).plane;
    let recent = |f: Option<usize>| f.filter(|&f| i - f <= EX_WINDOW);
    let wants_shrink = row.input.dash_held || row.input.lock_held;
    match (row.shrunk, pl.weapon_busy(), pl.shrunk_at_motor()) {
        (Some(true), true, false) => recent(log.last_fire).map(|f| (f, false)),
        (Some(false), false, true) if wants_shrink => recent(log.last_miss).map(|f| (f, true)),
        _ => None,
    }
}

/// Auditoria del collider animado de la luna contra el b_box de Steam (traza 095737, vida sincronizada).
/// Lo determinista (geometria de cada estado, curvas de Morph_End/Moon_Attack/Attack_Loop, ciclo de ataque y
/// K.O.) se compara exacto o alineado al inicio de cada tramo. Lo que en Steam depende del deltaTime real
/// (las esperas de 0.1 s del morph duran 6 o 7 cuadros, la fase sub-cuadro con la que entra cada estado)
/// lleva tolerancia; en Rust, con paso fijo, la espera de 0.1 s son 6 cuadros exactos.
#[test]
fn moon_collider_matches_steam_b_box() {
    let path =
        std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces/trace_blimp_20261129_095737.csv");
    let Ok(csv) = std::fs::read_to_string(path) else { return };
    let mut samples = Vec::new();
    super::replay_trace_audit("095737", &csv, &mut samples).unwrap();
    // Collider de la luna en Rust y circulo del b_box de Steam (el b_box de un OVNI no es circulo).
    let rust: Vec<_> = samples.iter().map(|m| m.1).collect();
    let steam: Vec<_> =
        samples.iter().map(|m| m.2.flatten().filter(|b| (b.2 - b.3).abs() < 0.01).map(|b| (b.0, b.1, b.2))).collect();
    let near = |a: (f32, f32, f32), b: (f32, f32, f32), e: f32| {
        (a.0 - b.0).abs() <= e && (a.1 - b.1).abs() <= e && (a.2 - b.2).abs() <= e
    };
    let rs = rust.iter().position(|c| c.is_some()).expect("Rust no creo la luna");
    let ss = steam.iter().position(|c| c.is_some_and(|c| (c.2 - 84.7).abs() < 0.01)).expect("Steam sin luna");
    assert!((rust[rs].unwrap().2 - 84.7).abs() < 0.01, "Moon_Morph_Start r 84.7");

    // 1) Geometria de cada estado quieto en MorphEndPoint (227, -2): Crazy_A, Darken, Crazy_B e Idle.
    for want in [(231.9, -75.8, 92.8), (234.6, -78.7, 97.7), (235.67, -74.6, 96.6), (568.75, -16.1, 188.92)] {
        assert!(steam.iter().flatten().any(|c| near(*c, want, 0.05)), "Steam nunca mostro {want:?}");
        assert!(rust.iter().flatten().any(|c| near(*c, want, 0.05)), "Rust nunca mostro {want:?}");
    }
    let idle = |v: &Vec<Option<(f32, f32, f32)>>, from: usize| {
        (from..v.len()).find(|&i| v[i].is_some_and(|c| near(c, (568.75, -16.1, 188.92), 0.05))).unwrap()
    };
    let (ri, si) = (idle(&rust, rs), idle(&steam, ss));
    // 2) Morph: en Steam cada espera de 0.1 s dura 6 o 7 cuadros; en Rust 6.
    let (rm, sm) = ((ri - rs) as f32, (si - ss) as f32);
    assert!(sm >= rm - 15.0 && sm <= rm * 7.0 / 6.0 + 15.0, "morph Rust {rm} cuadros, Steam {sm}");
    // 3) Morph_End (offset/radio animados), alineado a su inicio (fin de Crazy_B, r 96.6): 87 cuadros hasta Idle.
    let morph_end = |v: &Vec<Option<(f32, f32, f32)>>, from: usize, to: usize| {
        (from + 1..to)
            .find(|&i| {
                v[i - 1].is_some_and(|c| (c.2 - 96.6).abs() < 0.01) && v[i].is_some_and(|c| (c.2 - 96.6).abs() > 0.01)
            })
            .unwrap()
    };
    let (re, se) = (morph_end(&rust, rs, ri), morph_end(&steam, ss, si));
    // Morph_End mide 1.4583 s = 87.5 cuadros: 87 u 88 segun la fase con la que entra.
    assert!(((ri - re) as i32 - (si - se) as i32).abs() <= 1, "Morph_End: Rust {} cuadros, Steam {}", ri - re, si - se);
    for k in 0..(ri - re).min(si - se) {
        let (r, s) = (rust[re + k].unwrap(), steam[se + k].unwrap());
        assert!(near(r, s, 6.0), "Morph_End k{k}: Rust {r:?} Steam {s:?}");
    }
    // 4) Ciclos de ataque: Moon_Attack (offset.x 300.7 -> 85.3), Attack_Loop (11.1 -> 20.1) y vuelta a Idle.
    let starts = |v: &Vec<Option<(f32, f32, f32)>>, from: usize| -> Vec<usize> {
        (from + 1..v.len())
            .filter(|&i| {
                v[i - 1].is_some_and(|c| (c.0 - 568.75).abs() < 0.01)
                    && v[i].is_some_and(|c| (c.0 - 568.75).abs() > 0.5)
            })
            .collect()
    };
    let (ra, sa) = (starts(&rust, ri), starts(&steam, si));
    assert_eq!(ra.len(), sa.len(), "ataques Rust {ra:?} Steam {sa:?}");
    assert!(ra.len() >= 2);
    let (rp, sp) = ((ra[1] - ra[0]) as i32, (sa[1] - sa[0]) as i32);
    assert!((rp - sp).abs() <= 3, "ciclo de ataque Rust {rp} cuadros, Steam {sp} (10 s de ataque, no 9)");
    for (&a, &b) in ra.iter().zip(&sa) {
        let loop_at =
            |v: &Vec<Option<(f32, f32, f32)>>, i: usize| (i..i + 30).find(|&j| v[j].unwrap().0 < 250.0).unwrap() - i;
        let (rl, sl) = (loop_at(&rust, a) as i32, loop_at(&steam, b) as i32);
        assert!((rl - sl).abs() <= 1, "Moon_Attack dura {rl} cuadros en Rust y {sl} en Steam");
        let range = |v: &Vec<Option<(f32, f32, f32)>>, i: usize| {
            (i..i + 60).map(|j| v[j].unwrap().0).fold((f32::MAX, f32::MIN), |m, x| (m.0.min(x), m.1.max(x)))
        };
        let ((r0, r1), (s0, s1)) = (range(&rust, a + rl as usize), range(&steam, b + sl as usize));
        assert!((r0 - s0).abs() < 1.0 && (r1 - s1).abs() < 0.05, "Attack_Loop Rust {r0}..{r1} Steam {s0}..{s1}");
    }
    // 5) K.O. (zHack_OnWin en el mismo cuadro): MoonLady.die_cr apaga el collider de la raiz.
    let ko_steam = (si..steam.len()).find(|&i| steam[i].is_none()).unwrap();
    let ko_rust = (ri..rust.len()).find(|&i| rust[i].is_none()).unwrap();
    assert_eq!(samples[ko_rust].0, samples[ko_steam].0, "el collider de la luna se apaga en el K.O.");
}
