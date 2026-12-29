//! Super Arts II (invencible) y III (fantasma) contra Steam. El arnes ya compara al jugador fila a fila (pausa y salto al
//! soltarlo); aqui se audita lo que las filas no traen: vuelo, golpes, final y corazon del fantasma (cajas `bx` de
//! `_av.jsonl`, una de cada 6 filas) y la barra y la proteccion del invencible.
//!
//! `_av.jsonl` se escribe en el postfix del motor: en la fila f, el fantasma sigue donde lo dejo el cuadro f - 1. Un sonido
//! del cuadro f - 1 tambien lleva f.
use super::super::*;
use super::{TraceRow, ev_gm, parse_trace, replay_trace_ev};
use crate::weapons::loadout::ws_ref;
use std::cell::RefCell;
use std::path::{Path, PathBuf};

/// Estado de los supers al terminar una fila.
#[derive(Clone, Copy)]
struct Sample {
    frame: u32,
    paused: bool,
    meter: f32,
    invincible: bool,
    /// Centro de la caja del fantasma y si ya exploto.
    ghost: Option<((f32, f32), bool)>,
    hit: bool,
    heart: Option<(f32, f32)>,
}

std::thread_local! {
    static SAMPLES: RefCell<Option<Vec<Sample>>> = const { RefCell::new(None) };
}

/// La llama el arnes en cada fila; solo guarda algo mientras una prueba de este archivo reproduce la traza.
pub(super) fn record(row: &TraceRow, state: &GameState) {
    SAMPLES.with(|s| {
        let mut s = s.borrow_mut();
        let Some(list) = s.as_mut() else { return };
        let a = &ws_ref(state).arts;
        list.push(Sample {
            frame: row.frame,
            paused: row.paused,
            meter: state.super_meter,
            invincible: a.inv.on,
            ghost: a.ghost.active().then(|| (a.ghost.center(), a.ghost.anim == crate::player::GHOST_DIE)),
            hit: a.ghost.just_hit(),
            heart: a.heart.active.then_some((a.heart.x, a.heart.y)),
        });
    });
}

fn av_path(csv: &Path) -> PathBuf {
    csv.with_file_name(csv.file_name().unwrap().to_string_lossy().replace(".csv", "_av.jsonl"))
}

fn av_frame(line: &str) -> Option<u32> {
    line.strip_prefix("{\"f\":")?.split([',', '}']).next()?.parse().ok()
}

/// Filas donde Steam toca `player_super_beam`: super_cr vio acabar el clip Start en el cuadro anterior.
pub(super) fn load_spins(csv: &Path) -> Vec<u32> {
    let text = std::fs::read_to_string(av_path(csv)).unwrap_or_default();
    text.lines().filter(|l| l.contains("\"+player_super_beam\"")).filter_map(av_frame).collect()
}

/// Pone a volar al fantasma en el mismo cuadro que Steam (el Animator corre con el deltaTime real).
pub(super) fn set_frame(spins: &[u32], frame: u32) {
    let v = (!spins.is_empty()).then(|| spins.contains(&(frame + 1)));
    crate::player::SPIN_ASSIST.with(|c| c.set(v));
}

/// Caja de colision `name` por fila.
fn av_boxes(csv: &Path, name: &str) -> Vec<(u32, (f32, f32))> {
    let key = format!("{name}\",\"t\":");
    let text = std::fs::read_to_string(av_path(csv)).unwrap();
    let read = |l: &str| {
        let rest = &l[l.find(&key)?..];
        let mut n = rest[rest.find("\"b\":[")? + 5..].split([',', ']']).map(|v| v.parse::<f32>());
        Some((av_frame(l)?, (n.next()?.ok()?, n.next()?.ok()?)))
    };
    text.lines().filter_map(read).collect()
}

struct Run {
    path: PathBuf,
    rows: Vec<TraceRow>,
    samples: Vec<Sample>,
}

/// Reproduce la traza y devuelve los supers fila a fila (None si no esta en el disco: las trazas no van en git).
fn run(name: &str) -> Option<Run> {
    let file = format!("trace_{name}.csv");
    let path = Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces").join(&file);
    let csv = std::fs::read_to_string(&path).ok()?;
    SAMPLES.with(|s| *s.borrow_mut() = Some(Vec::new()));
    let result = replay_trace_ev(&file, &csv, &mut Vec::new(), ev_gm::load(&path).as_ref());
    let samples = SAMPLES.with(|s| s.borrow_mut().take()).unwrap();
    result.unwrap();
    Some(Run { rows: parse_trace(&csv).unwrap().1, path, samples })
}

impl Run {
    /// Tramos seguidos de filas que cumplen `on`.
    fn spans(&self, on: impl Fn(&Sample) -> bool) -> Vec<&[Sample]> {
        self.samples.chunk_by(|a, b| on(a) == on(b)).filter(|c| on(&c[0])).collect()
    }
}

fn dist(a: (f32, f32), b: (f32, f32)) -> f32 {
    (a.0 - b.0).abs().max((a.1 - b.1).abs())
}

/// (traza, fantasmas, cuantos explotan; el resto se sale de la pantalla).
const GHOSTS: [(&str, usize, usize); 7] = [
    ("flower_20261229_112236", 1, 0),
    ("flower_20261229_112335", 1, 1),
    ("flower_20261229_113249", 1, 1),
    ("veggies_20261229_111133", 2, 1),
    ("veggies_20261229_111316", 2, 1),
    ("veggies_20261229_111446", 2, 0),
    ("veggies_20261229_111607", 2, 2),
];

/// Vuelo exacto (0.05 px en cada caja grabada), final a un cuadro como mucho y, si se sale de la pantalla, ni explosion ni
/// corazon: ninguna grabacion los trae despues de irse.
#[test]
fn ghost_flies_and_ends_like_steam() {
    for (name, ghosts, booms) in GHOSTS {
        let Some(r) = run(name) else { continue };
        let mut boxes = av_boxes(&r.path, "Super_Cuphead");
        boxes.extend(av_boxes(&r.path, "Super_Mugman"));
        let hearts = av_boxes(&r.path, "Player_Super_Ghost_Heart");
        let spans = r.spans(|s| s.ghost.is_some());
        assert_eq!(spans.len(), ghosts, "{name}");
        assert_eq!(spans.iter().filter(|s| s.last().unwrap().ghost.unwrap().1).count(), booms, "{name}: explosiones");
        for span in spans {
            let (first, last) = (span[0].frame, span.last().unwrap().frame);
            let boom = span.iter().position(|s| s.ghost.unwrap().1);
            let seen: Vec<_> = boxes.iter().filter(|b| (first..=last + 7).contains(&b.0)).collect();
            assert!(seen.len() >= 28, "{name} f{first}: {} cajas", seen.len());
            for &&(f, at) in &seen {
                let Some(s) = span.iter().find(|s| s.frame + 1 == f) else { continue };
                let flying = boom.is_none_or(|b| s.frame < span[b].frame);
                // quieto: un cuadro de vuelo de mas o de menos (hasta 21 px a velocidad maxima)
                let eps = if flying { 0.05 } else { MAX_STEP };
                assert!(dist(at, s.ghost.unwrap().0) <= eps, "{name} f{f}: Steam {at:?} Rust {:?}", s.ghost.unwrap().0);
            }
            let end = seen.last().unwrap().0;
            assert!((last + 1).abs_diff(end) <= 7, "{name}: Steam lo ve hasta {end} y Rust hasta {last}");
            let late = hearts.iter().find(|h| (last..last + 60).contains(&h.0));
            match boom {
                None => assert!(late.is_none(), "{name}: corazon tras salirse de la pantalla"),
                Some(b) => {
                    let flight = span[..b].iter().filter(|s| !s.paused).count();
                    assert!((339..=341).contains(&flight), "{name}: explota en el cuadro {flight}");
                    let Some(&(f, at)) = late else { continue };
                    let h = r.samples.iter().find(|s| s.frame + 1 == f).unwrap().heart.expect("corazon");
                    assert!(dist(at, h) <= 1.7, "{name} f{f}: corazon Steam {at:?} Rust {h:?}"); // un cuadro son 1.67 px
                }
            }
        }
    }
}

/// Un cuadro a WeaponProperties.LevelSuperGhost.maxSpeed.
const MAX_STEP: f32 = 1250.0 / 60.0 + 0.05;

/// En las verduras el jugador no dispara: cada bajada de `boss_hp` de 5.1 es un golpe del fantasma a la Papa.
#[test]
fn ghost_hits_the_potato_when_steam_does() {
    let traces = [
        ("veggies_20261229_111133", 27),
        ("veggies_20261229_111316", 22),
        ("veggies_20261229_111446", 9),
        ("veggies_20261229_111607", 16),
    ];
    for (name, count) in traces {
        let Some(r) = run(name) else { continue };
        let mut total = 0;
        for span in r.spans(|s| s.ghost.is_some()) {
            let (first, last) = (span[0].frame, span.last().unwrap().frame);
            let hp = |i: usize| r.rows[i].boss_hp.unwrap();
            // el golpe de un cuadro se ve en la fila siguiente
            let steam: Vec<u32> = (1..r.rows.len())
                .filter(|&i| (first..=last + 1).contains(&r.rows[i].frame) && (hp(i - 1) - hp(i) - 5.1).abs() < 0.01)
                .map(|i| r.rows[i].frame - 1)
                .collect();
            let rust: Vec<u32> = span.iter().filter(|s| s.hit && !s.paused).map(|s| s.frame).collect();
            assert_eq!(steam.len(), rust.len(), "{name} f{first}: Steam {steam:?} Rust {rust:?}");
            // cada 14 cuadros; Steam mete un 15 de vez en cuando (deltaTime real)
            for (a, b) in steam.iter().zip(&rust) {
                assert!(a.abs_diff(*b) <= 2, "{name}: golpe Steam {a} Rust {b}");
            }
            total += steam.len();
        }
        assert_eq!(total, count, "{name}");
    }
}

/// El corazon se parrea en el mismo cuadro que en Steam y da 10 de barra.
#[test]
fn heart_is_parried_when_steam_does() {
    let frames =
        [("flower_20261229_113249", 2649), ("veggies_20261229_111607", 2454), ("veggies_20261229_111607", 4112)];
    for (name, frame) in frames {
        let Some(r) = run(name) else { continue };
        let i = r.rows.iter().position(|t| t.frame == frame).unwrap();
        assert!(r.rows[i].parry_hit && r.rows[i].super_meter.unwrap() - r.rows[i - 1].super_meter.unwrap() == 10.0);
        let heart = |f: u32| r.samples.iter().find(|s| s.frame == f).unwrap().heart.is_some();
        assert!(heart(frame - 2) && !heart(frame - 1), "{name} f{frame}");
    }
}

/// Barra y proteccion: 4.85 s sin golpes ni ganancia, y la barra se vacia sola en 4.55 s.
#[test]
fn invincible_drains_and_protects_like_steam() {
    let traces = [
        ("flower_20261229_111818", 1),
        ("flower_20261229_111923", 1),
        ("flower_20261229_112517", 1),
        ("flower_20261229_113020", 2),
        ("veggies_20261229_111000", 2),
    ];
    for (name, count) in traces {
        let Some(r) = run(name) else { continue };
        let spans = r.spans(|s| s.invincible);
        // el cuadro de la pulsacion ya es invencible, con la barra llena
        let spans: Vec<_> = spans.into_iter().map(|s| &s[1..]).collect();
        assert_eq!(spans.len(), count, "{name}");
        for span in spans {
            let live = span.iter().filter(|s| !s.paused).count();
            assert_eq!(live, 290, "{name}: protege {live} cuadros y la fisica del siguiente");
            for s in span {
                let i = r.rows.iter().position(|t| t.frame == s.frame).unwrap();
                let (row, next) = (&r.rows[i], &r.rows[i + 1]);
                assert_eq!(row.hp, next.hp, "{name} f{}: golpe durante el super", s.frame);
                let steam = next.super_meter.unwrap();
                // un parry a media barra corre un Update (0.183)
                assert!((s.meter - steam).abs() < 0.19, "{name} f{}: barra Steam {steam} Rust {}", s.frame, s.meter);
            }
        }
    }
}
