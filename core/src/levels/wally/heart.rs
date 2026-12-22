//! `FlyingBirdLevelHeart`: sale de la boca, sube disparando abanicos y vuelve. Mientras esta fuera es lo unico
//! que recibe dano (comparte la vida del jefe).
use super::shots::Kind;
use super::stretcher::{REST, SPITTING_HEART};
use super::*;
use crate::levels::script::num;
use crate::math::{atan2f, cosf, sinf};
use core::f32::consts::PI;

/// `stretcher_regurgitate_start` (evento `OpenHeart` al final) y `regurgitate_end`.
const OPEN: f32 = 0.75;
const CLOSE: f32 = 0.375;
/// `Bird/Heart`, su circulo (a escala 1) y la escala con la que sale.
const ROOT: (f32, f32) = (180.0, -51.0);
pub const OFF: (f32, f32) = (15.0, 5.0);
pub const R: f32 = 85.0;
const SMALL: f32 = 0.5;
const GROW: f32 = 1.75;
const MUZZLE_X: f32 = 72.0;
const SHOT_PAUSE: f32 = 0.125;

#[derive(Clone, Copy, Default)]
pub struct HeartPart {
    pub on: bool,
    pub x: f32,
    pub y: f32,
    start_y: f32,
    pub scale: f32,
    falling: bool,
    pub face_right: bool,
    /// Disparo: paso, abanico dentro de la tanda y espera.
    step: u8,
    shot: u8,
    wait: f32,
    /// Fila y lugar de `shootString` y de `numOfProjectiles`.
    row: u8,
    col: u8,
    fans: u8,
}

impl WallyState {
    pub(super) fn start_heart_attack(&mut self) {
        (self.bed.act, self.bed.step, self.bed.wait) = (SPITTING_HEART, 0, uwait(OPEN));
    }

    pub(super) fn step_regurgitate(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        let p = self.props().heart;
        match self.bed.step {
            0 => {
                if expired(&mut self.bed.wait, dt) {
                    self.open_heart(&mut state.rng, player);
                    self.bed.step = 1;
                }
            }
            1 => {
                if !self.heart.on {
                    self.bed.step = 2;
                    self.bed.wait = uwait(CLOSE) + rand_range(&mut state.rng, p.hesitate.0, p.hesitate.1);
                }
            }
            _ => {
                if expired(&mut self.bed.wait, dt) {
                    (self.bed.act, self.idle) = (REST, 0.0);
                }
            }
        }
    }

    fn open_heart(&mut self, rng: &mut u32, player: (f32, f32)) {
        let p = self.props().heart;
        let (x, y) = (self.x + ROOT.0, self.y + ROOT.1);
        let row = rand_int(rng, 0, p.delays.len() as i32) as usize;
        let col = rand_int(rng, 0, p.delays[row].split(',').count() as i32) as u8;
        self.heart = HeartPart {
            on: true,
            x,
            y,
            start_y: y,
            scale: SMALL,
            falling: false,
            face_right: player.0 > x,
            step: 0,
            shot: 0,
            wait: 0.0,
            row: row as u8,
            col,
            fans: 0,
        };
        // `FireSpreadshot` inmediato al salir
        self.fire_spread(player);
    }

    pub(super) fn step_heart(&mut self, player: (f32, f32), dt: f32) {
        if !self.heart.on {
            return;
        }
        let p = self.props().heart;
        let h = &mut self.heart;
        if !h.falling {
            h.y += p.speed * dt;
            h.scale = (h.scale + GROW * dt).min(1.0);
            h.falling = h.y >= h.start_y + p.height;
        } else {
            h.y -= p.speed * dt;
            if h.y < h.start_y + 100.0 {
                h.scale = (h.scale - GROW * dt).max(SMALL);
            }
            if h.y <= h.start_y {
                h.on = false;
                return;
            }
        }
        if !expired(&mut h.wait, dt) {
            return;
        }
        match h.step {
            0 => {
                let row = p.delays[h.row as usize % p.delays.len()];
                h.wait = uwait(num(row.split(',').nth(h.col as usize).unwrap_or("1")));
                h.step = 1;
            }
            1 => (h.step, h.wait) = (2, uwait(SHOT_PAUSE)),
            _ => {
                h.step = 0;
                h.shot += 1;
                if h.shot >= p.shots {
                    h.shot = 0;
                }
                self.fire_spread(player);
            }
        }
    }

    /// Un abanico hacia el jugador, sin disparar por la espalda del corazon.
    fn fire_spread(&mut self, player: (f32, f32)) {
        let p = self.props().heart;
        let h = self.heart;
        let n = p.counts[h.fans as usize % p.counts.len()];
        let aim = atan2f(player.1 - h.y, player.0 - h.x) * 180.0 / PI;
        let from_x = h.x + if h.face_right { MUZZLE_X } else { -MUZZLE_X };
        for i in 0..n {
            let t = if n > 1 { i as f32 / (n - 1) as f32 } else { 0.5 };
            let mut a = aim + p.spread.0 + (p.spread.1 - p.spread.0) * t - p.spread.1 * 0.5;
            a = crate::math::wrap_degrees(a);
            if h.face_right && a.abs() > 90.0 {
                a = 180.0 - a;
            }
            if !h.face_right && a > -90.0 && a < 90.0 {
                a = -180.0 - a;
            }
            let rad = a * PI / 180.0;
            self.spawn_shot(Kind::Heart, from_x, h.y, cosf(rad) * p.shot_speed, sinf(rad) * p.shot_speed);
        }
        let row = p.delays[h.row as usize % p.delays.len()];
        let h = &mut self.heart;
        h.fans = ((h.fans as usize + 1) % p.counts.len()) as u8;
        h.col += 1;
        if h.col as usize >= row.split(',').count() {
            h.col = 0;
            h.row = ((h.row as usize + 1) % p.delays.len()) as u8;
        }
    }
}
