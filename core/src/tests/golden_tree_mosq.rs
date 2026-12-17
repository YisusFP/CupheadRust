//! Golden Master de los mosquitos ("Mosquito #<k>"): la LevelPlatform de cada uno contra las filas L "Platform" de
//! `*_boss.csv` (se reconoce por su x, que no cambia). Sin fila = plataforma apagada (KillPlatform o aun sin volver).
//! El arnes solo pone lo que Rust no puede saber: el cuadro en que arranca la primera activacion (azar de Start:
//! delay_start_cr con Random.Range(0, 3) contado desde la carga) y los KillPlatform (la bala de la libelula aun no
//! esta portada). Las caidas, esperas y reactivaciones siguientes las hace Rust.
use super::*;
use crate::levels::tree::MOSQS;
use crate::levels::tree::enemies::mosquito::{self, EV_ACTIVATE, EV_ACTIVE, EV_KILL, F_PLATFORM, P_SYNC};

#[derive(Default)]
pub(super) struct MqAudit {
    /// tick -> (mosquito, EV_*) que Steam muestra al final de ese cuadro.
    pub events: std::collections::BTreeMap<u32, Vec<(u8, u8)>>,
}

pub(super) fn key(k: usize) -> String {
    format!("Mosquito #{k}")
}

impl Audit {
    /// Filas "Platform" de BossCapture: posiciones (A sinteticas con clip "on"/"off") y eventos del arnes.
    pub(super) fn load_mosq(&mut self, text: &str) {
        let mut y: Vec<std::collections::BTreeMap<u32, f32>> = vec![Default::default(); MOSQS.len()];
        let mut frames: std::collections::BTreeSet<u32> = Default::default();
        for line in text.lines() {
            let c: Vec<&str> = line.split(',').collect();
            if c.len() < 5 || c[1] != "L" {
                continue;
            }
            let Ok(f) = c[0].parse::<u32>() else { continue };
            frames.insert(f);
            if c[2] != "Platform" {
                continue;
            }
            let (Ok(x), Ok(py)) = (c[3].parse::<f32>(), c[4].parse::<f32>()) else { continue };
            if let Some(k) = MOSQS.iter().position(|q| (q.x + q.plat.0 - x).abs() < 0.5) {
                y[k].insert(f, py);
            }
        }
        for (k, q) in MOSQS.iter().enumerate() {
            let (sx, rise, home) = (q.x + q.plat.0, 1200.0 + q.plat.1, q.y + q.plat.1);
            // BossCapture rehace su lista de objetos cada 30 cuadros: la plataforma que vuelve a encenderse no sale
            // hasta la fila multiplo de 30 siguiente; esas filas "apagadas" no se comparan
            let unseen: std::collections::HashSet<u32> = frames
                .iter()
                .filter(|&&f| f > 0 && f % 30 == 0 && y[k].contains_key(&f) && !y[k].contains_key(&(f - 1)))
                .flat_map(|&f| (f.saturating_sub(29)..f).filter(|g| !y[k].contains_key(g)))
                .collect();
            let mut prev: Option<f32> = None;
            for &f in &frames {
                let cur = y[k].get(&f).copied();
                if !unseen.contains(&f) {
                    let r = self.rows.entry((f, key(k))).or_default();
                    r.a = Some(match cur {
                        Some(py) => (sx, py, "on".to_string(), 0.0),
                        None => (sx, f32::NAN, "off".to_string(), 0.0),
                    });
                }
                let tick = f.saturating_sub(1);
                match (prev, cur) {
                    (p, Some(c)) if (c - rise).abs() < 0.01 && p.is_none_or(|p| (p - rise).abs() >= 0.01) => {
                        self.mq.events.entry(tick).or_default().push((k as u8, EV_ACTIVATE));
                    }
                    (Some(p), Some(c)) if (c - home).abs() < 1e-3 && p < home - 0.5 => {
                        self.mq.events.entry(tick).or_default().push((k as u8, EV_ACTIVE));
                    }
                    (Some(_), None) => self.mq.events.entry(tick).or_default().push((k as u8, EV_KILL)),
                    _ => {}
                }
                prev = cur;
            }
        }
    }

    /// Antes del tick: fase del vaiven con la y de Steam de esta fila y los eventos que Rust aun necesita
    /// (activacion solo si sigue en P_SYNC).
    pub(super) fn mosq_tick(&self, frame: u32, state: &mut GameState) {
        for (k, q) in MOSQS.iter().enumerate() {
            if let Some((_, y, c, _)) = self.rows.get(&(frame, key(k))).and_then(|r| r.a.as_ref())
                && c == "on"
            {
                crate::levels::tree::enemies::harness_mosq_y(state, k, y - q.plat.1);
            }
        }
        let en = crate::levels::tree::enemies_ref(state);
        let Some(evs) = self.mq.events.get(&frame) else { return };
        let keep: Vec<(u8, u8)> = evs
            .iter()
            .copied()
            .filter(|&(k, ev)| {
                let s = en.mosq[k as usize];
                // los KillPlatform ya salen de las balas de Rust
                ev != EV_KILL && s.phase == P_SYNC
            })
            .collect();
        crate::levels::tree::enemies::MOSQ_EVENTS.with(|c| c.borrow_mut().extend(keep));
    }

    /// Tras el tick: plataforma de cada mosquito que ya lleva Rust.
    pub(super) fn record_mosq(&mut self, frame: u32, state: &GameState) {
        let en = *crate::levels::tree::enemies_ref(state);
        for (k, q) in MOSQS.iter().enumerate() {
            let s = en.mosq[k];
            // reinicio del nivel: aun sin alinear
            if s.phase == P_SYNC || self.pending_init {
                self.last_rust.remove(&key(k));
                self.last_steam.remove(&key(k));
                continue;
            }
            let on = s.flags & F_PLATFORM != 0;
            let pos = (q.x + q.plat.0, if on { s.y + q.plat.1 } else { f32::NAN });
            self.compare(&key(k), frame, pos, if on { "on" } else { "off" }, None);
        }
        let _ = mosquito::P_START;
    }
}
