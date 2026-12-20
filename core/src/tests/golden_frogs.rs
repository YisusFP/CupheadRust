//! Arnes Golden Master de Ribby & Croaks.
//! - Vida del jefe: sale de la traza (boss_hp al empezar el cuadro: el grabador la escribe en el postfix de
//!   LevelPlayerMotor.FixedUpdate, antes de las colisiones). Los estados Roll/Morph arrancan por umbral de vida.
//! - Abanico: sus sonidos grabados en <traza>_av.jsonl alinean el reloj del viento (ver levels/frogs/assist.rs).
use super::super::*;
use super::parse::{TraceMeta, TraceRow};
use crate::levels::frogs::{MODE_BISON, MODE_SNAKE, MODE_TIGER};
use std::path::Path;

pub(super) fn sync_boss_hp(meta: &TraceMeta, state: &mut GameState, row: &TraceRow) {
    if meta.level_id != LEVEL_FROGS || meta.check_boss {
        return;
    }
    if let Some(b) = row.boss_hp {
        crate::levels::frogs::TRACE_ASSIST.with(|c| c.set(true));
        crate::levels::frogs::set_boss_hp(state, b);
    }
}

/// fanPowerTween_cr suma el deltaTime real de Update (0.0155-0.0175 s en Steam 232809), asi que el viento de
/// cada FixedUpdate trae un ruido de ~0.003 px por cuadro que se acumula. Con el abanico soplando, una
/// diferencia en x de hasta FAN_JITTER px se toma de la traza; una mayor (viento a destiempo o al reves) falla.
/// StartMorph corta el abanico en mid-freno tras WaitForSeconds(0.2)+WaitForSeconds(0.5)+waitForFrogs_cr;
/// el deltaTime real de Unity hace que ese corte caiga a los 44 (232809, 002504) o 45 (185833) cuadros,
/// dejando un ultimo empujon de ~power/3 * dt (<= 2.3 px) en el cuadro exacto del cambio a Morph.
pub(super) const FAN_JITTER: f32 = 0.5;
pub(super) const FAN_MORPH_CUT_JITTER: f32 = 2.5;

pub(super) fn absorb_fan_jitter(meta: &TraceMeta, state: &mut GameState, row: &TraceRow, wind: bool, prev_wind: bool) {
    if meta.level_id != LEVEL_FROGS {
        return;
    }
    let lim = if wind {
        FAN_JITTER
    } else if prev_wind && crate::levels::frogs::game_ref(state).sim.morph_stage == 2 {
        FAN_MORPH_CUT_JITTER
    } else if prev_wind {
        FAN_JITTER
    } else {
        return;
    };
    if (state.x - row.x).abs() <= lim {
        state.x = row.x;
    }
}

/// Hubo viento en este cuadro o en el anterior (el freno dura 0.75 s y el ultimo empujon ya movio al jugador).
pub(super) fn wind_now(state: &GameState) -> bool {
    state.level_id == LEVEL_FROGS && crate::levels::frogs::game_ref(state).sim.fan_force != 0.0
}

/// Filas con "+level_frogs_tall_fan_start" / "+level_frogs_tall_fan_end" en el `_av.jsonl` de la traza.
#[derive(Default)]
pub(super) struct FanEvents {
    pub start: Vec<u32>,
    pub end: Vec<u32>,
    /// Figura de cada ataque de la tragamonedas (MODE_*), en orden.
    pub slots: Vec<u8>,
    /// Filas de "+level_frogs_morphed_attack" (OnAttack de pattern_cr).
    pub attacks: Vec<u32>,
    /// Velocidad medida de cada plataforma, en orden de salida (None = vista una sola vez).
    pub speeds: Vec<Option<f32>>,
    /// Cuadro de salida extrapolado de cada plataforma en Steam, en orden de salida.
    pub spawns: Vec<Option<f32>>,
    /// Primer patron de los estados Main y Roll (Some(true) = ShortRage), visto en los sprites.
    pub patterns: [Option<bool>; 2],
    /// Filas con "+level_frogs_tall_morph_end" (ContinueMorph).
    pub morph_end: Vec<u32>,
}

/// Recorrido de una plataforma en las muestras `bx` del _av.jsonl: figura, primera muestra, ultima muestra
/// usada para medir (hasta MEASURE_SPAN filas: el K.O. congela las plataformas sin congelar el capturador)
/// y ultima vista (para seguir uniendo).
struct Track {
    kind: &'static str,
    first: (u32, f32),
    last: (u32, f32),
    tail: (u32, f32),
}

const MEASURE_SPAN: u32 = 90;

const PLATFORM_NAMES: [&str; 3] = ["Frog_Snake", "Frogs_Tiger", "Frogs_Bison"];

/// Collider principal de cada plataforma en una linea: `{"o":"Frog_Snake","t":"B",...,"b":[x,...`.
fn platform_boxes(line: &str) -> Vec<(&'static str, f32)> {
    let mut out = Vec::new();
    let Some(bx) = line.split("\"bx\":[").nth(1) else { return out };
    for obj in bx.split("{\"o\":\"").skip(1) {
        let name = obj.split('"').next().unwrap_or("");
        let Some(&kind) = PLATFORM_NAMES.iter().find(|&&n| n == name) else { continue };
        let x = obj.split("\"b\":[").nth(1).and_then(|r| r.split(',').next()).and_then(|v| v.parse::<f32>().ok());
        if let Some(x) = x {
            out.push((kind, x));
        }
    }
    out
}

/// Une las muestras en recorridos (misma figura, a menos de 12 filas y avanzando a la izquierda) y devuelve la
/// velocidad de cada uno ordenada por su salida (x = BULLET_ROOT.0 extrapolada hacia atras).
/// `ko`: fila del K.O. (la pausa de la tarjeta se come un paso de las plataformas: no se mide despues).
fn platform_speeds(samples: &[(u32, Vec<(&'static str, f32)>)], ko: u32) -> (Vec<Option<f32>>, Vec<Option<f32>>) {
    let mut tracks: Vec<Track> = Vec::new();
    for (f, boxes) in samples {
        let mut used: Vec<usize> = Vec::new();
        for &(kind, x) in boxes {
            let best = tracks
                .iter()
                .enumerate()
                .filter(|(i, t)| t.kind == kind && !used.contains(i) && f - t.tail.0 <= 12)
                .filter(|(_, t)| t.tail.1 - x > 0.0 && t.tail.1 - x < 40.0 * (f - t.tail.0) as f32)
                .min_by(|a, b| (a.1.tail.1 - x).total_cmp(&(b.1.tail.1 - x)))
                .map(|(i, _)| i);
            match best {
                Some(i) => {
                    tracks[i].tail = (*f, x);
                    if f - tracks[i].first.0 <= MEASURE_SPAN && *f < ko {
                        tracks[i].last = (*f, x);
                    }
                    used.push(i);
                }
                None => {
                    tracks.push(Track { kind, first: (*f, x), last: (*f, x), tail: (*f, x) });
                    used.push(tracks.len() - 1);
                }
            }
        }
    }
    let root = crate::levels::frogs::BULLET_ROOT.0;
    let mut out: Vec<(f32, Option<f32>, Option<f32>)> = tracks
        .iter()
        .map(|t| {
            let frames = (t.last.0 - t.first.0) as f32;
            let v = if frames > 0.0 { Some((t.first.1 - t.last.1) / frames) } else { None };
            let spawn = t.first.0 as f32 - (root - t.first.1) / v.unwrap_or(10.0);
            let spawn_opt = v.map(|_| spawn);
            (spawn, v.map(|v| v * 60.0), spawn_opt)
        })
        .collect();
    out.sort_by(|a, b| a.0.total_cmp(&b.0));
    (out.iter().map(|e| e.1).collect(), out.iter().map(|e| e.2).collect())
}

pub(super) fn load(csv_path: &Path) -> Option<FanEvents> {
    let stem = csv_path.file_stem()?.to_str()?;
    if !stem.starts_with("trace_frogs_") {
        return None;
    }
    let txt = std::fs::read_to_string(csv_path.with_file_name(format!("{stem}_av.jsonl"))).ok()?;
    let mut ev = FanEvents::default();
    let mut attack_open = false;
    let mut samples = Vec::new();
    let mut ko = u32::MAX;
    let mut rolled = false;
    for line in txt.lines() {
        let Some(f) = line.strip_prefix("{\"f\":").and_then(|r| r.split(|c| c == ',' || c == '}').next()) else {
            continue;
        };
        let Ok(f) = f.parse::<u32>() else { continue };
        let death = ["\"+L:level_frogs_morphed_death_loop\"", "\"+L:level_frogs_short_death_loop\""];
        if ko == u32::MAX && death.iter().any(|d| line.contains(d)) {
            ko = f;
        }
        first_patterns(line, &mut ev.patterns, &mut rolled);
        let boxes = platform_boxes(line);
        if !boxes.is_empty() {
            samples.push((f, boxes));
        }
        if line.contains("\"+level_frogs_tall_fan_start\"") {
            ev.start.push(f);
        }
        if line.contains("\"+level_frogs_tall_fan_end\"") {
            ev.end.push(f);
        }
        if line.contains("\"+level_frogs_tall_morph_end\"") {
            ev.morph_end.push(f);
        }
        if line.contains("\"+level_frogs_morphed_attack\"") {
            attack_open = true;
            ev.attacks.push(f);
        }
        if attack_open {
            let fig = [("\"Frogs_Tiger", MODE_TIGER), ("\"Frog_Snake", MODE_SNAKE), ("\"Frogs_Bison", MODE_BISON)];
            if let Some(&(_, m)) = fig.iter().find(|(k, _)| line.contains(&format!("{{\"o\":{}", &k[..]))) {
                ev.slots.push(m);
                attack_open = false;
            }
        }
    }
    let (speeds, spawns) = platform_speeds(&samples, ko);
    ev.speeds = speeds;
    ev.spawns = spawns;
    Some(ev)
}

/// Main: el primer ataque visible (Rage de la baja o Spit de la alta). Roll: el primero de la baja (Rage o
/// Clap) despues de que se la vio rodar.
fn first_patterns(line: &str, out: &mut [Option<bool>; 2], rolled: &mut bool) {
    let short = |clip: &str| line.contains(&format!("{{\"o\":\"Frog_Short\",\"s\":\"shortFrog_{clip}_"));
    let tall_spit = line.contains("{\"o\":\"Frog_Tall\",\"s\":\"tallfrog_spit_");
    if out[0].is_none() && (short("rage") || tall_spit) {
        out[0] = Some(short("rage"));
    }
    if short("roll") {
        *rolled = true;
    } else if *rolled && out[1].is_none() && (short("rage") || short("clap")) {
        out[1] = Some(short("rage"));
    }
}

/// Carga las figuras grabadas de la tragamonedas antes de reproducir la traza.
pub(super) fn set_slots(ev: Option<&FanEvents>) {
    let v = ev.map(|e| e.slots.clone()).unwrap_or_default();
    crate::levels::frogs::SLOT_ASSIST.with(|s| *s.borrow_mut() = v);
    let sp = ev.map(|e| e.speeds.clone()).unwrap_or_default();
    crate::levels::frogs::SPEED_ASSIST.with(|s| *s.borrow_mut() = sp);
    let sn = ev.map(|e| e.spawns.clone()).unwrap_or_default();
    crate::levels::frogs::SPAWN_ASSIST.with(|s| *s.borrow_mut() = sn);
    crate::levels::frogs::SPAWN_EXHAUSTED.with(|c| c.set(false));
    let pt = ev.map(|e| e.patterns).unwrap_or([None, None]);
    crate::levels::frogs::PATTERN_ASSIST.with(|c| c.set(pt));
}

/// Marca el evento del abanico de la fila que se va a simular (None = sin asistencia).
pub(super) fn set_fan(ev: Option<&FanEvents>, frame: u32) {
    use crate::levels::frogs::{FAN_END, FAN_NONE, FAN_START};
    let v = ev.map(|e| {
        if e.start.contains(&frame) {
            FAN_START
        } else if e.end.contains(&frame) {
            FAN_END
        } else {
            FAN_NONE
        }
    });
    crate::levels::frogs::FAN_ASSIST.with(|c| c.set(v));
    let a = ev.map(|e| e.attacks.contains(&frame));
    crate::levels::frogs::ATTACK_ASSIST.with(|c| c.set(a));
    let m = ev.map(|e| e.morph_end.contains(&frame));
    crate::levels::frogs::MORPH_END_ASSIST.with(|c| c.set(m));
}

/// Deja el port sin asistencia al terminar (tambien si la traza diverge).
pub(super) struct Reset;
impl Drop for Reset {
    fn drop(&mut self) {
        crate::levels::frogs::FAN_ASSIST.with(|c| c.set(None));
        crate::levels::frogs::ATTACK_ASSIST.with(|c| c.set(None));
        crate::levels::frogs::MORPH_END_ASSIST.with(|c| c.set(None));
        crate::levels::frogs::TRACE_ASSIST.with(|c| c.set(false));
        crate::levels::frogs::SLOT_ASSIST.with(|v| v.borrow_mut().clear());
        crate::levels::frogs::SPEED_ASSIST.with(|v| v.borrow_mut().clear());
        crate::levels::frogs::SPAWN_ASSIST.with(|v| v.borrow_mut().clear());
        crate::levels::frogs::SPAWN_EXHAUSTED.with(|c| c.set(false));
        crate::levels::frogs::PATTERN_ASSIST.with(|c| c.set([None, None]));
    }
}

#[test]
fn fan_events_are_read_from_the_av_capture() {
    let dir = Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let ev = load(&dir.join("trace_frogs_20261130_232809.csv")).expect("av de 232809");
    assert_eq!(ev.start.first(), Some(&1902));
    assert!(ev.end.iter().all(|&e| ev.start.iter().any(|&s| s < e)));
    assert_eq!(ev.slots, vec![MODE_TIGER, MODE_SNAKE]);
    assert_eq!(ev.attacks, vec![4091, 5210]);
    // tigres a 478 px/s y luego serpientes que aceleran (600 -> 900 en snakeDuration); las del final se miden
    // antes del K.O. (5658), cuya pausa congela las plataformas
    let sp: Vec<f32> = ev.speeds.iter().flatten().copied().collect();
    assert!(sp.iter().take(5).all(|&v| (v - 478.0).abs() < 0.05), "{sp:?}");
    assert!(sp.iter().any(|&v| (v - 769.0).abs() < 0.1), "{sp:?}");
    assert!(load(&dir.join("trace_slime_20261130_155128.csv")).is_none());
}

#[test]
fn first_patterns_are_read_from_the_sprites() {
    let dir = Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces");
    let p = |n: &str| load(&dir.join(format!("trace_frogs_{n}.csv"))).expect("av").patterns;
    assert_eq!(p("20261130_232649"), [Some(true), Some(false)]); // Easy: Rage primero; Roll abre con Clap
    assert_eq!(p("20261201_002504")[1], Some(true)); // Hard: el Roll abre con Rage
}
