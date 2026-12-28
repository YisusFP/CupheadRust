//! Todo lo que vuela: abanico, corazones, ratones, biberones, reglas, rayos, rosas, meteoros, ola, querubin con su
//! rueda de fuego y el paraguas de la fase 4. Cada tipo es un `Proj`; `tag` dice cual y `bounces` en que paso va.
use super::props::{Props, ROSE_PINK};
use super::*;
use crate::math::{atan2f, cosf, sinf};
use core::f32::consts::PI;

pub const N_SHOTS: usize = 40;
pub const FAN: u8 = 1;
pub const HEART: u8 = 2;
pub const MOUSE: u8 = 3;
pub const BOTTLE: u8 = 4;
pub const RULER: u8 = 5;
pub const BOLT: u8 = 6;
pub const ROSE: u8 = 7;
pub const METEOR: u8 = 8;
pub const STAR: u8 = 9;
pub const WAVE: u8 = 10;
pub const CHERUB: u8 = 11;
pub const WHEEL: u8 = 12;
pub const BROLLY: u8 = 13;
/// Lo que queda al romperse algo; `bounces`: 0 biberon, 1 regla, 2 regla rosa, 3 raton.
pub const BURST: u8 = 14;
/// Resorte, manivela y engrane del raton (`SpriteDeathParts`).
pub const DEBRIS: u8 = 15;

/// El corazon no se mueve mientras aparece (`Intro`): 21 cuadros en las trazas.
const HEART_WAIT: f32 = 21.0 / 60.0;
const PLAIN: u8 = 1;
const PINK: u8 = 2;
type Shots = Pool<Proj, N_SHOTS>;

fn shot(tag: u8, x: f32, y: f32, vx: f32, vy: f32) -> Proj {
    Proj { kind: PLAIN, tag, x, y, vx, vy, ttl: 30.0, ..Proj::default() }
}

fn toward(from: (f32, f32), to: (f32, f32), speed: f32) -> (f32, f32) {
    let (ux, uy) = super::super::proj::unit_to(from.0, from.1, to.0, to.1);
    (ux * speed, uy * speed)
}

/// Abanico de la rodada: recto al jugador y se clava en el suelo.
pub fn fan(shots: &mut Shots, at: (f32, f32), player: (f32, f32), p: &Props) {
    let (vx, vy) = toward(at, player, p.fan_speed);
    let mut o = shot(FAN, at.0, at.1, vx, vy);
    o.r = atan2f(vy, vx);
    shots.add(o);
}

/// Corazon del beso; `m` = +1 si sale hacia la izquierda.
pub fn heart(shots: &mut Shots, at: (f32, f32), m: f32, p: &Props) {
    let mut o = shot(HEART, at.0, at.1, -m * p.kiss_speed, 0.0);
    (o.kind, o.r) = (PINK, m);
    shots.add(o);
}

/// Raton del paraguas; `dir` es hacia donde camina al tocar el suelo.
pub fn mouse(shots: &mut Shots, at: (f32, f32), dir: f32, p: &Props) {
    let mut o = shot(MOUSE, at.0, at.1, 0.0, -p.umb_speed);
    o.r = dir;
    shots.add(o);
}

pub fn bottle(shots: &mut Shots, window: (f32, f32), p: &Props) {
    shots.add(shot(BOTTLE, window.0, window.1 - 30.0, 0.0, -p.bottle_speed));
}

pub fn ruler(shots: &mut Shots, window: (f32, f32), player: (f32, f32), pink: bool, p: &Props) {
    let (vx, vy) = toward(window, player, p.ruler_speed);
    let mut o = shot(RULER, window.0, window.1, vx, vy);
    o.kind = if pink { PINK } else { PLAIN };
    shots.add(o);
}

/// Rayo: el C# nunca llega a usar la lista de angulos (su contador arranca en el maximo): siempre apunta.
pub fn bolt(shots: &mut Shots, x: f32, player: (f32, f32), p: &Props) {
    let at = (x, 460.0);
    let (vx, vy) = toward(at, player, p.bolt_speed);
    let mut o = shot(BOLT, at.0, at.1, vx, vy);
    o.r = atan2f(vy, vx);
    shots.add(o);
}

pub fn meteor(shots: &mut Shots, spawn: f32, p: &Props) {
    let mut o = shot(METEOR, -640.0 + spawn, 360.0, 0.0, -p.meteor_speed);
    (o.r, o.ttl) = (spawn, p.meteor_hp);
    shots.add(o);
}

/// El meteoro se va hacia arriba (lo barre la ola o empieza la fase 4).
pub fn meteor_leave(o: &mut Proj) {
    o.bounces = 2;
    o.vy = o.vy.abs().max(405.0);
}

pub fn wave(shots: &mut Shots, p: &Props) {
    shots.add(shot(WAVE, -980.0, -283.0, p.tidal_speed, 0.0));
}

/// Querubin que empuja la rueda de fuego, y la rueda.
pub fn cherub(shots: &mut Shots, p: &Props) {
    let at = (-815.1, -184.5);
    shots.add(shot(CHERUB, at.0, at.1, p.cherub_speed, 0.0));
    shots.add(shot(WHEEL, at.0, at.1, p.cherub_speed, 0.0));
}

/// Rosa del publico: aparece 1.4 s despues del lanzamiento.
pub fn rose(shots: &mut Shots, x: f32, side: f32, pink: usize) {
    let mut o = shot(ROSE, -640.0 + x, 460.0, side, -300.0);
    o.kind = if ROSE_PINK[pink % ROSE_PINK.len()] == b'P' { PINK } else { PLAIN };
    shots.add(o);
}

pub fn brolly(shots: &mut Shots, x: f32) {
    shots.add(shot(BROLLY, x, 460.0, 0.0, -200.0));
}

fn burst(shots: &mut Shots, x: f32, y: f32, what: u8) {
    let mut o = shot(BURST, x, y, 0.0, 0.0);
    (o.bounces, o.ttl) = (what, [1.3333, 0.4583, 0.4583, 0.375][what as usize]);
    shots.add(o);
}

/// El raton revienta y suelta tres piezas. Solo se ven: su azar sale de donde murio y no gasta el de la pelea.
pub fn mouse_burst(shots: &mut Shots, dead: &Proj) {
    burst(shots, dead.x, dead.y, 3);
    let mut luck = dead.x.to_bits() ^ dead.t.to_bits().rotate_left(13) | 1;
    for piece in 0..3 {
        let vx = crate::levels::rand::rand_range(&mut luck, -500.0, 500.0);
        let mut o = shot(DEBRIS, dead.x, dead.y, vx, crate::levels::rand::rand_range(&mut luck, 500.0, 1000.0));
        o.bounces = piece;
        shots.add(o);
    }
}

/// Lo que se ve y lastima: `None` mientras no esta (rosa sin caer, rayo apagado, meteoro que se va).
pub fn part(o: &Proj) -> Option<Part> {
    let boxed = |x, y, hw, hh| Part::boxed(HitRole::Hazard, x, y, hw, hh);
    let round = |x, y, r| Part { role: HitRole::Hazard, ..Part::circle(x, y, r) };
    let tilted = |x, y, rad: f32, hw, hh| Part { ang: rad, ..boxed(x, y, hw, hh) };
    Some(match o.tag {
        _ if o.kind == 0 => return None,
        FAN => tilted(o.x, o.y - 1.4, o.r, 32.0, 33.3),
        HEART if o.t < 20.0 / 60.0 => boxed(o.x - 11.0 * o.r, o.y - 20.0, 22.3, 24.55),
        HEART => boxed(o.x - 8.5 * o.r, o.y - 6.0, 33.5, 31.0),
        MOUSE => boxed(o.x - 1.2 * o.r, o.y + 10.0, 33.25, 31.75),
        BOTTLE => boxed(o.x - 5.0, o.y - 1.7, 25.0, 12.0),
        RULER => boxed(o.x, o.y - 20.0, 10.0, 10.0),
        BOLT => tilted(o.x - 10.0 * cosf(o.r), o.y - 10.0 * sinf(o.r), o.r, 40.0, 15.0),
        ROSE if o.t >= 1.4 && o.bounces == 0 => boxed(o.x + 27.6 * o.vx, o.y + 58.0, 13.5, 57.5),
        METEOR if o.bounces < 2 => round(o.x + 2.0, o.y + 22.6, 95.0),
        STAR => round(o.x, o.y, 50.4),
        WAVE => boxed(o.x + 26.7, o.y + 237.3, 86.8, 169.6),
        CHERUB if o.bounces == 1 => boxed(o.x - 50.6, o.y - 30.3, 30.25, 50.1),
        CHERUB => boxed(o.x - 61.1, o.y - 44.2, 59.0, 29.55),
        WHEEL => round(o.x + 43.4, o.y + 13.1, 68.3),
        BROLLY => {
            let sway = if o.bounces == 0 { 12.0 * sinf(o.t / 0.2) * (PI / 180.0) } else { 0.0 };
            tilted(o.x - 5.4, o.y - 60.0, sway, 132.5, 25.0)
        }
        _ => return None,
    })
}

fn step_one(o: &mut Proj, p: &Props, player: (f32, f32), dt: f32) {
    o.t += dt;
    match o.tag {
        FAN if o.bounces == 0 => {
            o.x += o.vx * dt;
            o.y += o.vy * dt;
            if o.y <= FLOOR {
                (o.bounces, o.t, o.ttl) = (1, 0.0, p.fan_stick.0 + 0.25);
            }
        }
        FAN => o.ttl -= dt,
        HEART if o.t - HEART_WAIT > 0.5 * dt => {
            o.x += o.vx * dt;
            o.y = sinf((o.t - HEART_WAIT) * p.kiss_freq) * p.kiss_amp;
            if o.x.abs() > 830.0 {
                o.kind = 0;
            }
        }
        MOUSE => mouse_step(o, p, player.0, dt),
        BOTTLE | RULER => {
            o.x += o.vx * dt;
            o.y += o.vy * dt;
            if o.y <= FLOOR {
                let ttl = if o.tag == BOTTLE { 1.3333 } else { 0.4583 };
                let what = if o.tag == BOTTLE { 0 } else { o.kind };
                *o = Proj { bounces: what, ttl, ..shot(BURST, o.x, o.y, 0.0, 0.0) };
            } else if o.x.abs() > 800.0 || o.y > 600.0 {
                o.kind = 0;
            }
        }
        BOLT => {
            o.x += o.vx * dt;
            o.y += o.vy * dt;
            if o.bounces == 0 && o.y - 15.0 <= FLOOR {
                (o.bounces, o.vy, o.r) = (1, -o.vy, -o.r);
            }
            if o.y >= 460.0 && o.vy > 0.0 {
                o.kind = 0;
            }
        }
        ROSE if o.t >= 1.4 => match o.bounces {
            0 => {
                o.vy = (o.vy - p.rose_accel).max(-550.0);
                o.y += o.vy * dt;
                if o.y <= FLOOR + 10.0 {
                    (o.y, o.bounces, o.t, o.ttl) = (FLOOR + 10.0, 1, 1.4, p.rose_ground + 2.0);
                }
            }
            _ => o.ttl -= dt,
        },
        METEOR => {
            if o.bounces != 1 {
                o.y += o.vy * dt;
            }
            if o.bounces == 0 && o.y <= -147.0 {
                o.bounces = 1;
            }
            if o.bounces == 2 && o.y >= 460.0 {
                o.kind = 0;
            }
        }
        STAR if o.bounces == 0 => {
            o.y += o.vy * dt;
            if o.y >= 160.0 {
                o.bounces = 1;
            }
        }
        STAR if o.bounces == 2 => {
            o.y += o.vy * dt;
            if o.y >= 460.0 {
                o.kind = 0;
            }
        }
        WAVE => {
            o.x += o.vx * dt;
            if o.x >= 1105.0 {
                o.kind = 0;
            }
        }
        CHERUB => match o.bounces {
            0 => {
                o.x += o.vx * dt;
                if o.x >= -365.6 {
                    (o.x, o.bounces, o.t) = (-365.6, 1, 0.0);
                }
            }
            1 if o.t >= 95.0 / 60.0 => (o.bounces, o.t) = (2, 0.0),
            2 => {
                // vuelve en 1 s con `easeInSine`
                o.x = -365.6 - 374.4 * (1.0 - cosf(o.t.min(1.0) * PI * 0.5));
                if o.t >= 1.0 {
                    o.kind = 0;
                }
            }
            _ => {}
        },
        WHEEL => {
            o.x += o.vx * dt;
            if o.x >= 740.0 {
                o.kind = 0;
            }
        }
        BROLLY if o.bounces == 0 => {
            o.y += o.vy * dt;
            if o.y <= -147.0 {
                (o.bounces, o.vx, o.vy) = (1, 0.0, 0.0);
            }
        }
        BROLLY => {
            let dir = if player.0 > o.x { 1.0 } else { -1.0 };
            o.vx = (o.vx + dir * p.umb_home_accel * dt).clamp(-p.umb_home_max, p.umb_home_max);
            o.x += o.vx * dt;
            if o.x.abs() >= 640.0 {
                o.x = o.x.clamp(-640.0, 640.0);
                o.vx = -o.vx * p.umb_bounce;
            }
        }
        BURST => o.ttl -= dt,
        DEBRIS => {
            o.x += o.vx * dt;
            o.y += o.vy * dt;
            o.vy -= 6000.0 * dt; // `GRAVITY` -100 por cuadro
            if o.y < -460.0 {
                o.kind = 0;
            }
        }
        _ => {}
    }
    if o.ttl <= 0.0 && matches!(o.tag, FAN | ROSE | BURST) {
        o.kind = 0;
    }
}

/// Cae, camina hasta la pared, trepa, cruza por arriba y se deja caer sobre el jugador.
fn mouse_step(o: &mut Proj, p: &Props, px: f32, dt: f32) {
    const WALK_Y: f32 = -226.5;
    let s = p.umb_speed * dt;
    match o.bounces {
        0 => {
            o.y -= s;
            if o.y <= WALK_Y {
                (o.y, o.bounces, o.t) = (WALK_Y, 1, 0.0);
            }
        }
        1 => {
            o.x += s * o.r;
            if o.x.abs() >= 630.0 {
                (o.bounces, o.t) = (2, 0.0);
            }
        }
        2 => {
            o.y += s;
            if o.y >= 310.0 {
                (o.bounces, o.r) = (3, -o.r);
            }
        }
        3 => {
            o.x += s * o.r;
            if (o.x - px).abs() <= 10.0 {
                o.bounces = 4;
            } else if o.x.abs() > 800.0 {
                o.kind = 0;
            }
        }
        _ => {
            o.y -= p.umb_drop * dt;
            if o.y <= WALK_Y {
                o.bounces = 5; // `step_shots` lo rompe
            }
        }
    }
}

impl SallyState {
    pub(super) fn step_shots(&mut self, player: (f32, f32), dt: f32) {
        let p = self.props();
        for o in self.shots.active_mut().iter_mut().filter(|o| o.kind != 0) {
            step_one(o, p, player, dt);
        }
        // al caer sobre el escenario el raton revienta
        if let Some(o) = self.shots.active_mut().iter_mut().find(|o| o.kind != 0 && o.tag == MOUSE && o.bounces > 4) {
            let was = *o;
            o.kind = 0;
            mouse_burst(&mut self.shots, &was);
        }
        // la ola barre meteoros y estrellas
        let wave = self.shots.active().iter().find(|o| o.kind != 0 && o.tag == WAVE).and_then(part);
        if let Some(w) = wave {
            for o in self.shots.active_mut().iter_mut().filter(|o| o.kind != 0) {
                if matches!(o.tag, METEOR | STAR) && o.bounces < 2 && w.touches_box(o.x, o.y, 40.0, 40.0) {
                    meteor_leave(o);
                }
            }
        }
        self.shots.trim();
    }

    pub(super) fn has(&self, tag: u8) -> bool {
        self.shots.active().iter().any(|o| o.kind != 0 && o.tag == tag)
    }
}
