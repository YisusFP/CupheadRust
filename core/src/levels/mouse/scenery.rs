//! Lo que vive en el fondo y solo se ve: los adornos que brincan, el gato que se asoma, su cola y la pared.
//! Sus tiempos al azar salen de `vfx_rng`: no cambian la pelea.
use super::*;

/// Sin reloj: todavia no pasa.
pub const NEVER: u16 = u16::MAX;
/// `MouseLevelCatPeeking`: fracciones de vida entre las que se asoma, cuanto dura y cada cuanto (s).
const PEEK_FROM: f32 = 0.865;
const PEEK_UNTIL: f32 = 0.442;
const PEEK: u16 = 188;
const PEEK_DELAY: (f32, f32) = (7.0, 9.0);
const PEEK_TILT: f32 = 20.0;
/// `Switch_To_*` de la cola, y la vuelta de su reposo.
const TAIL_SWITCH: u16 = 38;
const TAIL_LOOP: u16 = 15;
const TAIL_WAIT: f32 = 0.75;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Scenery {
    /// Cuadros desde la ultima sacudida (`MouseLevelBackgroundHopper.OnShake`).
    pub hop: u16,
    shake_seen: f32,
    /// Cuadros desde que cae la repisa.
    pub shelf: u16,
    /// El gato que se asoma: cuadros del clip, por donde (bit 0 derecha, bit 1 fase 2) y su giro.
    pub peek: u16,
    pub peek_side: u8,
    pub peek_angle: f32,
    peek_wait: u16,
    /// Cola: 0 derecha, 1 pasa a la izquierda, 2 izquierda, 3 pasa a la derecha.
    pub tail: u8,
    pub tail_t: u16,
    tail_wait: u16,
}

impl Scenery {
    pub fn new() -> Self {
        Scenery {
            hop: NEVER,
            shake_seen: -1.0,
            shelf: NEVER,
            peek: NEVER,
            peek_side: 0,
            peek_angle: 0.0,
            peek_wait: 0,
            tail: 0,
            tail_t: 0,
            tail_wait: 0,
        }
    }

    fn watch_shakes(&mut self, state: &GameState) {
        let now = if state.shake_duration > 0.0 { state.shake_timer } else { -1.0 };
        let fresh = now >= 0.0 && (self.shake_seen < 0.0 || now < self.shake_seen);
        self.hop = if fresh { 0 } else { self.hop.saturating_add(1) };
        self.shake_seen = now;
    }

    fn step_peek(&mut self, life: &BossLife, rng: &mut u32) {
        if self.peek != NEVER {
            self.peek += 1;
            if self.peek < PEEK {
                return;
            }
            self.peek = NEVER;
            self.peek_wait = frames(rand_range(rng, PEEK_DELAY.0, PEEK_DELAY.1));
        }
        let frac = life.fraction();
        if !(PEEK_UNTIL..PEEK_FROM).contains(&frac) {
            return;
        }
        if self.peek_wait > 0 {
            self.peek_wait -= 1;
            return;
        }
        self.peek = 0;
        self.peek_side = rand_int(rng, 0, 2) as u8 | if self.shelf != NEVER { 2 } else { 0 };
        self.peek_angle = rand_range(rng, -PEEK_TILT, PEEK_TILT);
    }

    fn step_tail(&mut self, rng: &mut u32) {
        self.tail_t += 1;
        let switching = self.tail % 2 == 1;
        let done = if switching {
            self.tail_t >= TAIL_SWITCH
        } else {
            // el cambio pedido sale al acabar la vuelta
            self.tail_t >= self.tail_wait && self.tail_t.is_multiple_of(TAIL_LOOP)
        };
        if done {
            (self.tail, self.tail_t) = ((self.tail + 1) % 4, 0);
            self.tail_wait = frames(rand_range(rng, 0.0, TAIL_WAIT));
        }
    }

    pub fn step(&mut self, state: &mut GameState, life: &BossLife, shelf: bool, cat: bool) {
        self.watch_shakes(state);
        if self.shelf != NEVER {
            self.shelf = self.shelf.saturating_add(1).min(NEVER - 1);
        } else if shelf {
            self.shelf = 0;
        }
        let rng = &mut state.vfx_rng;
        self.step_peek(life, rng);
        if cat {
            self.step_tail(rng);
        }
    }
}
