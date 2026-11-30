//! Sincroniza con Steam las decisiones al azar del port (ver `steam_events.rs`). Tras cada `game_update`:
//! - SagOrGem: si eligio otra constelacion, se corrige `pending` (rand_bool ya se consumio igual);
//! - patron generico (HA / tornado) y cada canonero / estrella / OVNI nuevo: si no coincide con lo que
//!   aparece en Steam en ese momento, se vuelve al estado anterior y se repite el cuadro probando los
//!   indices de las cadenas (pat_idx, pattern_idx/type_idx, star_pos/star_type, ufo_idx) hasta que coincida.
//! Solo cambia indices que en Unity salen de UnityEngine.Random; si ninguno sirve se deja el resultado del
//! port y queda anotado (eso si es una divergencia).
use super::super::steam_events::{Ev, SteamEvents};
use super::*;
use crate::levels::blimp::{ENEMY_OFF, P_GEMINI, P_SAG, S_SHOOT, S_TORNADO};

const EARLY: i64 = 12; // Steam lo ve a lo sumo un snapshot (6 cuadros) despues; margen por deltaTime real
const LATE: i64 = 24;
const DY: f32 = 25.0; // las cadenas de altura van de 50 en 50 px

fn copy(s: &GameState) -> GameState {
    unsafe { core::ptr::read(s) }
}

fn in_window(e: &Ev, f: u32) -> bool {
    let d = e.f as i64 - f as i64;
    !e.used && (-EARLY..=LATE).contains(&d)
}

/// Indices de eventos de Steam que explican todas las apariciones del port (tipo opcional).
fn matches(evs: &[Ev], f: u32, got: &[(u8, f32)], kind: bool) -> Option<Vec<usize>> {
    let mut used = Vec::new();
    for &(k, y) in got {
        let i = (0..evs.len()).find(|&i| {
            !used.contains(&i) && in_window(&evs[i], f) && (!kind || evs[i].kind == k) && (evs[i].y - y).abs() < DY
        })?;
        used.push(i);
    }
    Some(used)
}

fn new_enemies(b: &GameState, a: &GameState) -> Vec<(u8, f32)> {
    let (gb, ga) = (blimp::game_ref(b), blimp::game_ref(a));
    (0..ga.enemies.len())
        .filter(|&i| ga.enemies[i].active && !gb.enemies[i].active)
        .map(|i| (ga.enemies[i].variant, ga.enemies[i].y + ENEMY_OFF.1))
        .collect()
}

fn new_stars(b: &GameState, a: &GameState) -> Vec<(u8, f32)> {
    let (gb, ga) = (blimp::game_ref(b), blimp::game_ref(a));
    (0..ga.stars.len())
        .filter(|&i| ga.stars[i].active && !gb.stars[i].active)
        .map(|i| (ga.stars[i].kind, ga.stars[i].y))
        .collect()
}

fn new_ufos(b: &GameState, a: &GameState) -> Vec<(u8, f32)> {
    let (gb, ga) = (blimp::game_ref(b), blimp::game_ref(a));
    // La altura del OVNI es fija (UFO_POS): solo cuenta el tipo.
    (0..ga.ufos.len()).filter(|&i| ga.ufos[i].active && !gb.ufos[i].active).map(|i| (ga.ufos[i].kind, 0.0)).collect()
}

type Spawned = fn(&GameState, &GameState) -> Vec<(u8, f32)>;

impl Replay {
    fn rerun(&mut self, before: &GameState, input: &InputState, dt: f32, apply: &dyn Fn(&mut GameState)) {
        self.state = copy(before);
        apply(&mut self.state);
        game_update(&mut self.state, input, dt);
    }

    /// Repite el cuadro con otra semilla de `BlimpGame.rng` hasta que `ok` (hasta 2048 intentos).
    fn reseed(&mut self, before: &GameState, input: &InputState, dt: f32, ok: &dyn Fn(&GameState) -> bool) -> bool {
        let rng0 = blimp::game_ref(before).rng;
        for k in 1..=2048u32 {
            let seed = (rng0 ^ k.wrapping_mul(0x9E37_79B9)).rotate_left(k % 31) | 1;
            self.rerun(before, input, dt, &|s| blimp::game(s).rng = seed);
            if ok(&self.state) {
                return true;
            }
        }
        false
    }

    pub(super) fn steer(&mut self, before: &GameState, input: &InputState, dt: f32) {
        let Some(mut ev) = self.steam.take() else { return };
        let f = self.rows[self.i.saturating_sub(1)].frame;
        // SagOrGem (Level.OnStateChanged: rand_bool)
        let (pb, pa) = (blimp::game_ref(before).pending, blimp::game_ref(&self.state).pending);
        if pb != pa && (pa == P_SAG || pa == P_GEMINI) && ev.sag_or_gem != 0 && pa != ev.sag_or_gem {
            blimp::game(&mut self.state).pending = ev.sag_or_gem;
            self.steer_log.push((
                f,
                format!("SagOrGem: {} como en Steam", if ev.sag_or_gem == P_SAG { "Sagitario" } else { "Geminis" }),
            ));
        }
        self.steer_lady(&mut ev, before, input, dt, f);
        self.steer_lady_time(&mut ev, before, f);
        self.steer_stream(
            &mut ev.enemies,
            before,
            input,
            dt,
            f,
            new_enemies,
            "canonero",
            &|s, a| blimp::game(s).spawner.pattern_idx = a as u8,
            &|s, b| blimp::game(s).spawner.type_idx = b as u8,
            16,
            32,
        );
        self.steer_stream(
            &mut ev.stars,
            before,
            input,
            dt,
            f,
            new_stars,
            "estrella",
            &|s, a| {
                let m = &mut blimp::game(s).moon;
                m.star_row = (a / 16) as u8;
                m.star_pos = (a % 16) as u8;
            },
            &|s, b| {
                let m = &mut blimp::game(s).moon;
                m.type_row = (b / 20) as u8;
                m.star_type = (b % 20) as u8;
            },
            32,
            40,
        );
        self.steer_stream(
            &mut ev.ufos,
            before,
            input,
            dt,
            f,
            new_ufos,
            "OVNI",
            &|_, _| {},
            &|s, b| {
                let m = &mut blimp::game(s).moon;
                m.ufo_row = (b / 16) as u8;
                m.ufo_idx = (b % 16) as u8;
            },
            1,
            32,
        );
        self.steam = Some(ev);
    }

    /// flyingblimpPattern_cr: el indice inicial de cada estado sale de Random.Range.
    fn steer_lady(&mut self, ev: &mut SteamEvents, before: &GameState, input: &InputState, dt: f32, f: u32) {
        let lb = blimp::game_ref(before).lady.state;
        let la = blimp::game_ref(&self.state).lady.state;
        if lb == la || (la != S_SHOOT && la != S_TORNADO) {
            return;
        }
        let Some(&(_, want)) = ev.lady.get(ev.lady_next) else { return };
        ev.lady_next += 1;
        let want_state = if want == b'S' { S_SHOOT } else { S_TORNADO };
        if la == want_state {
            return;
        }
        let si = blimp::game_ref(before).state_index as usize;
        for idx in 0..16u8 {
            self.rerun(before, input, dt, &|s| blimp::game(s).pat_idx[si] = idx);
            if blimp::game_ref(&self.state).lady.state == want_state {
                let name = if want == b'S' { "HA" } else { "tornado" };
                self.steer_log.push((f, format!("patron de la jefa: {name} como en Steam (pat_idx {idx})")));
                return;
            }
        }
        if self.reseed(before, input, dt, &|st| blimp::game_ref(st).lady.state == want_state) {
            self.steer_log.push((f, "patron de la jefa: como en Steam (sorteo en el mismo cuadro)".into()));
            return;
        }
        self.rerun(before, input, dt, &|_| {});
        self.steer_log.push((f, "patron de la jefa: ningun indice da el de Steam".into()));
    }

    /// Apariciones de un tipo de entidad: primero el indice de altura (`a`), luego el de tipo (`b`).
    #[allow(clippy::too_many_arguments)]
    fn steer_stream(
        &mut self,
        evs: &mut [Ev],
        before: &GameState,
        input: &InputState,
        dt: f32,
        f: u32,
        spawned: Spawned,
        what: &str,
        set_a: &dyn Fn(&mut GameState, u32),
        set_b: &dyn Fn(&mut GameState, u32),
        na: u32,
        nb: u32,
    ) {
        let got = spawned(before, &self.state);
        if got.is_empty() {
            return;
        }
        if let Some(ix) = matches(evs, f, &got, true) {
            ix.into_iter().for_each(|i| evs[i].used = true);
            return;
        }
        if !evs.iter().any(|e| in_window(e, f)) {
            return; // Steam no saca nada parecido aqui: queda como sobrante en el reporte
        }
        let snap = copy(&self.state);
        let orig_a = (0..na).find(|&a| {
            self.rerun(before, input, dt, &|s| set_a(s, a));
            na == 1 || matches(evs, f, &spawned(before, &self.state), false).is_some()
        });
        if let Some(a) = orig_a {
            for b in 0..nb {
                self.rerun(before, input, dt, &|s| {
                    if na > 1 {
                        set_a(s, a);
                    }
                    set_b(s, b);
                });
                if let Some(ix) = matches(evs, f, &spawned(before, &self.state), true) {
                    ix.into_iter().for_each(|i| evs[i].used = true);
                    self.steer_log.push((f, format!("{what}: altura/tipo como en Steam")));
                    return;
                }
            }
        }
        // El indice se sorteo en este mismo cuadro (restart_spawner / init_stars / primer OVNI): otra semilla.
        if self.reseed(before, input, dt, &|st| matches(evs, f, &spawned(before, st), true).is_some()) {
            if let Some(ix) = matches(evs, f, &spawned(before, &self.state), true) {
                ix.into_iter().for_each(|i| evs[i].used = true);
            }
            self.steer_log.push((f, format!("{what}: altura/tipo como en Steam (sorteo en el mismo cuadro)")));
            return;
        }
        self.state = snap;
        self.steer_log.push((f, format!("{what}: ninguna combinacion da el de Steam (port {got:?})")));
    }
}
