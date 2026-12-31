//! Cala Maria, fase 1 (`FlyingMermaidLevelMermaid.cs`): paseo, entrada, grito, invocacion, peces y transformacion.
//!
//! Los tiempos salen de los clips `anim_level_flying_mermaid_mermaid_*` y de la traza `223940`: cada ataque empieza
//! al terminar la vuelta del bucle de reposo (1.333 s), por eso Steam deja 80 cuadros entre patrones.
use super::util::{count, num, snap, token};
use super::*;
use crate::math::floorf;

pub const INTRO: u8 = 0;
pub const IDLE: u8 = 1;
pub const YELL: u8 = 2;
pub const SUMMON: u8 = 3;
pub const FISH: u8 = 4;
/// Animacion `Transform` (5.708 s) y hundimiento.
pub const TRANSFORM: u8 = 5;
pub const GONE: u8 = 6;

const IDLE_LOOP: f32 = 4.0 / 3.0;
pub(super) const Y: f32 = 120.0;
/// `walkingPositions` (adelante y atras).
pub const X_FRONT: f32 = 375.0;
const X_BACK: f32 = 459.0;
const UNDER_INTRO: f32 = -417.0;
/// Raices respecto del `transform` (la escena guarda la sirena en y = 77; en juego esta en 120).
const YELL_ROOT: (f32, f32) = (-156.0, 19.0);
/// `eelSinkTime` y `eelUnderwaterY`.
const SINK: f32 = 0.5;
const SINK_Y: f32 = -100.0;
pub const ANIM_TRANSFORM: f32 = 5.708;
/// `transformMoveTime`.
const SHIFT: f32 = 1.7;
/// Eventos `DisableColliders` y `SpawnMerdusa` de `mermaid_transform`.
const NO_COLLIDER: f32 = 1.708;
const SPAWN_MERDUSA: f32 = 5.5;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Queen {
    pub x: f32,
    pub y: f32,
    pub act: u8,
    pub phase: u8,
    /// Ataque pedido que espera el fin de la vuelta de reposo (0 = ninguno).
    pub want: u8,
    /// Posicion en la cadena del patron y repeticiones que faltan.
    pub i: u8,
    pub left: u8,
    pub list: u8,
    pub summon_i: u8,
    pub fish_i: u8,
    /// Bit 0: orden de invocacion barajado; bits siguientes: pez.
    pub summon_order: u8,
    pub fish_order: u8,
    pub spread_i: u8,
    pub pink_i: u8,
    /// Pez del ataque en curso: 0 abanico, 1 teledirigido.
    pub fish: u8,
    pub walk: f32,
    /// Cuenta atras del paso actual.
    pub t: f32,
    pub wait: f32,
    /// Reloj de la animacion en curso.
    pub clock: f32,
    /// Reloj del paso (`act`, `phase`) en curso.
    pub pt: f32,
    /// Lerp x de la transformacion (< 0 = aun caminando al frente).
    pub shift: f32,
}

/// Las 6 permutaciones de 3 (`summonPattern.Shuffle()`): 0 caballito, 1 peces globo, 2 tortuga.
const ORDERS: [[u8; 3]; 6] = [[0, 1, 2], [0, 2, 1], [1, 0, 2], [1, 2, 0], [2, 0, 1], [2, 1, 0]];

impl MermaidState {
    pub(super) fn init_queen(&mut self, rng: &mut u32) {
        let p = self.props();
        let q = &mut self.queen;
        (q.x, q.y, q.act, q.shift) = (X_FRONT, UNDER_INTRO, INTRO, -1.0);
        q.summon_order = rand_int(rng, 0, 6) as u8;
        q.fish_order = rand_int(rng, 0, 2) as u8;
        q.spread_i = rand_int(rng, 0, p.spread_strings.len() as i32) as u8;
        q.pink_i = rand_int(rng, 0, count(p.spread_pink) as i32) as u8;
    }

    /// La sirena sigue en escena y sus colliders activos.
    pub(super) fn queen_solid(&self) -> bool {
        let q = &self.queen;
        q.act != GONE && !(q.act == TRANSFORM && q.clock >= NO_COLLIDER)
    }

    /// `StartTransform`: camina al frente, retrocede 70 px y transforma al quedar en reposo.
    pub(super) fn start_transform(&mut self) {
        self.transforming = true;
        self.queen.want = 0;
    }

    pub(super) fn step_queen(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        if self.queen.act == GONE {
            return;
        }
        self.walk_queen(player.0, dt);
        self.queen.clock += dt;
        self.queen.pt += dt;
        let before = (self.queen.act, self.queen.phase);
        match self.queen.act {
            INTRO => self.queen_intro(),
            IDLE => self.queen_idle(state, dt),
            YELL => self.queen_yell(dt),
            SUMMON => self.queen_summon(state, dt),
            FISH => self.queen_fish(state, player, dt),
            _ => self.queen_transform(dt),
        }
        if (self.queen.act, self.queen.phase) != before {
            self.queen.pt = 0.0;
        }
    }

    fn walk_queen(&mut self, player_x: f32, dt: f32) {
        let transforming = self.transforming;
        let q = &mut self.queen;
        // `introEnded` llega a 1.667 s de la animacion de entrada
        if (q.act == INTRO && q.clock < 1.667) || q.shift >= 0.0 {
            return;
        }
        let dur = if transforming { 2.0 } else { 4.0 };
        if !transforming && player_x > q.x {
            q.walk = (q.walk + dt).min(dur);
        } else {
            q.walk = (q.walk - dt).max(0.0);
        }
        q.x = X_FRONT + (X_BACK - X_FRONT) * (q.walk / dur).min(1.0);
    }

    fn queen_intro(&mut self) {
        let q = &mut self.queen;
        // `introRiseTime` (1.75 s): la primera mitad espera bajo el agua y la segunda sube
        let k = ((q.clock - 0.875) / 0.875).clamp(0.0, 1.0);
        q.y = UNDER_INTRO + (Y - UNDER_INTRO) * k;
        // `OnIntroAnimComplete` (1.667) + 1 s: justo cuando acaba el clip de 2.667 s
        if q.clock >= 8.0 / 3.0 - 1e-3 {
            (q.act, q.clock) = (IDLE, 0.0);
        }
    }

    fn queen_idle(&mut self, state: &mut GameState, dt: f32) {
        let p = self.props();
        let q = &mut self.queen;
        let turn = floorf(q.clock / IDLE_LOOP + 0.01) != floorf((q.clock - dt) / IDLE_LOOP + 0.01);
        if self.transforming {
            if q.shift >= SHIFT && turn {
                (q.act, q.clock) = (TRANSFORM, 0.0);
            } else {
                self.shift_queen(dt);
            }
            return;
        }
        if q.want == 0 || !turn {
            return;
        }
        (q.act, q.want) = (q.want, 0);
        (q.phase, q.clock, q.i, q.left) = (0, 0.0, 0, 0);
        match q.act {
            YELL => {
                q.list = rand_int(&mut state.rng, 0, p.yell.len() as i32) as u8;
                q.wait = p.yell_hold0;
                q.t = 0.708; // Yell_Start
            }
            SUMMON => q.t = 0.2917,
            _ => q.t = 0.833, // Tuckdown_Start
        }
    }

    /// El lerp de `transform_cr` pisa el paseo una vez que la sirena llego al frente.
    pub(super) fn shift_queen(&mut self, dt: f32) {
        let q = &mut self.queen;
        if q.shift < 0.0 {
            if q.walk > 0.0 {
                return;
            }
            q.shift = 0.0;
        }
        q.shift += dt;
        q.x = X_FRONT - 70.0 * (q.shift / SHIFT).min(1.0);
    }

    pub(super) fn end_attack(&mut self) {
        (self.queen.act, self.queen.clock) = (IDLE, 0.0);
    }

    /// `Yell_End` y `Fish_Launch` tienen salida directa a `Transform`: si ya la pidio, no pasa por el reposo (`224337`
    /// f2980). `Summon_End` no la tiene y espera una vuelta entera (`223940` f2636..2716).
    pub(super) fn end_or_transform(&mut self) {
        self.end_attack();
        if self.transforming && self.queen.shift >= SHIFT {
            self.queen.act = TRANSFORM;
        }
    }

    /// `yell_cr`. Fases: 0 Yell_Start, 1 espera, 2 Anticipation_End, 3 boca abierta, 4 Yell_Back, 5 Yell_End.
    fn queen_yell(&mut self, dt: f32) {
        if self.transforming {
            self.shift_queen(dt);
        }
        if !expired(&mut self.queen.t, dt) {
            return;
        }
        let p = self.props();
        let pattern = p.yell[self.queen.list as usize % p.yell.len()];
        let q = &mut self.queen;
        match q.phase {
            0 | 4 => {
                // entradas "D" fijan la siguiente espera; "Y<n>" dispara n veces
                while q.left == 0 && (q.i as usize) < count(pattern) {
                    let item = token(pattern, q.i as usize);
                    if let Some(d) = item.strip_prefix('D') {
                        q.wait = num(d);
                    } else {
                        q.left = num(&item[1..]) as u8;
                    }
                    q.i += 1;
                }
                (q.phase, q.t) = (1, snap(q.wait, 1.0 / 12.0));
            }
            1 => (q.phase, q.t) = (2, 0.125),
            2 => {
                (q.phase, q.t) = (3, snap(p.yell_mouth, 1.0 / 6.0));
                q.wait = 0.25; // anticipateHold
                self.fire_yell();
            }
            3 => {
                q.left = q.left.saturating_sub(1);
                if q.left > 0 || (q.i as usize) < count(pattern) {
                    (q.phase, q.t) = (4, 0.125);
                } else {
                    (q.phase, q.t) = (5, 1.4);
                }
            }
            _ => self.end_or_transform(),
        }
    }

    fn fire_yell(&mut self) {
        let (x, y) = (self.queen.x + YELL_ROOT.0, self.queen.y + YELL_ROOT.1);
        // `spreadAngle` 140..240 repartido en `numBullets` = 3
        for (voice, deg) in [140.0, 190.0, 240.0].into_iter().enumerate() {
            let (vx, vy) = rotate(1.0, 0.0, deg);
            self.shoot(Kind::Yell, false, (x, y), (vx, vy), voice as f32);
        }
    }

    /// `summon_cr`. Fases: 0 Summon_Start, 1 antes de invocar, 2 despues, 3 Summon_End.
    fn queen_summon(&mut self, state: &mut GameState, dt: f32) {
        if self.transforming {
            self.shift_queen(dt);
        }
        if !expired(&mut self.queen.t, dt) {
            return;
        }
        let q = &mut self.queen;
        match q.phase {
            // el bucle de invocacion dura holdBefore .25 + holdAfter 1 redondeado a vueltas de 1/6
            // la traza pone la salida 30 cuadros despues de `summon_start` (y = -324 en f300)
            0 => (q.phase, q.t) = (1, 0.2083),
            1 => {
                (q.phase, q.t) = (2, snap(1.25, 1.0 / 6.0) - 0.2083);
                q.summon_i = (q.summon_i + 1) % 3;
                let what = ORDERS[q.summon_order as usize % 6][q.summon_i as usize];
                match what {
                    0 => self.summon_seahorse((self.rig.plane.motor.x, 0.0)),
                    1 => self.summon_school(state),
                    _ => self.summon_turtle(state),
                }
            }
            2 => (q.phase, q.t) = (3, 0.2917),
            _ => self.end_attack(),
        }
    }

    fn queen_transform(&mut self, dt: f32) {
        let q = &mut self.queen;
        let before = q.clock - dt;
        if before < SPAWN_MERDUSA && q.clock >= SPAWN_MERDUSA {
            let (x, y) = (q.x, q.y);
            self.start_merdusa(x, y);
        }
        let q = &mut self.queen;
        if q.clock > ANIM_TRANSFORM {
            let k = ((q.clock - ANIM_TRANSFORM) / SINK).min(1.0);
            q.y = Y + (SINK_Y - Y) * k;
            if k >= 1.0 {
                q.act = GONE;
            }
        }
    }
}
