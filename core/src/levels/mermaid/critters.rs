//! Invocaciones de la fase 1: caballito de mar (`FlyingMermaidLevelSeahorse.cs` + `GroundHomingMovement`), tortuga
//! (`FlyingMermaidLevelTurtle.cs`) y peces globo (`FlyingMermaidLevelPufferfish.cs`). Los fantasmas son el grito
//! (`shots.rs`).
use super::util::{count, num, snap, token};
use super::*;
use crate::math::{cosf, floorf};

pub const OFF: u8 = 0;
pub const RISE: u8 = 1;
pub const WAKE: u8 = 2;
pub const ACT: u8 = 3;
pub const COAST: u8 = 4;
pub const DYING: u8 = 5;

/// `spawnY` y `riseDistance` del caballito y de la tortuga; los dos suben en 1 s (`riseTime`).
const SEA_Y0: f32 = -277.0;
const SEA_RISE: f32 = 50.0;
/// Desde que acaba de subir: `spit_start` en f2082 (chorro) y collider en f2103, 205 y 226 cuadros tras salir.
const SEA_INTRO: f32 = 2.765;
const SEA_SPRAY_AT: f32 = 2.415;
const TURTLE_Y0: f32 = -381.85;
const TURTLE_RISE: f32 = 110.0;
const TURTLE_INTRO: f32 = 0.483;
/// Evento `OnShootFX` de `Shoot_A`, y lo que falta desde ahi hasta que `Shoot_B` pasa del todo a `Idle`: sale a los 0.9 de
/// su duracion con una mezcla de 0.1 s en la que `Idle` ya corre (`animator_level_flying_mermaid_turtle`).
const TURTLE_FIRE: f32 = 0.292;
const TURTLE_AFTER: f32 = 0.0833 + 0.9 * 0.7083 + TURTLE_BLEND;
const TURTLE_BLEND: f32 = 0.1;
const TURTLE_IDLE: f32 = 1.0 / 3.0;
/// Raiz de la bala de cañon respecto del `transform`.
const CANNON_ROOT: (f32, f32) = (43.0, 162.0);
/// Un caballito o una tortuga muertos flotan 1.5 s y se hunden durante 1.75 s mas.
const DEAD_FLOAT: f32 = 1.5;
const DEAD_SINK_T: f32 = 1.75;
const DEAD_SINK: f32 = 350.0;
const PUFF_Y0: f32 = -430.0;
/// Fuera de la pantalla por arriba (collider de radio 40).
const PUFF_TOP: f32 = 520.0;
pub const PUFF_R: f32 = 40.0;
/// Variante rosa en `Minion::tag`.
pub const PINK: u8 = 4;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Seahorse {
    pub x: f32,
    pub y: f32,
    pub st: u8,
    /// 0 sin chorro, 1 chorro encendido.
    pub spray: u8,
    pub vx: f32,
    pub t: f32,
    pub hp: f32,
    pub flash: f32,
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Turtle {
    pub x: f32,
    pub y: f32,
    pub st: u8,
    /// 0 andando, 1 disparando (quieta).
    pub shooting: u8,
    pub list: u8,
    pub i: u8,
    pub t: f32,
    /// `t` en el que empezo la vuelta de `Idle` en curso.
    pub idle: f32,
    pub wait: f32,
    pub hp: f32,
    pub flash: f32,
}

/// Corrutina `summonPufferFish_cr`.
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct School {
    pub on: bool,
    pub list: u8,
    pub i: u8,
    pub until_pink: u8,
    pub t: f32,
    pub wait: f32,
}

/// `FlyingMermaidLevelFloater` (`bobAmount` 5, `bobSpeed` 1.5) a los `t` segundos de salir: a 24 cuadros por segundo.
fn float_y(t: f32) -> f32 {
    5.0 * (1.0 - cosf(core::f32::consts::TAU * 1.5 * floorf(t * 24.0) / 24.0))
}

/// Hunde a una invocacion muerta hace `t` segundos; `true` cuando ya desaparecio.
fn sink_dead(y: &mut f32, t: f32, dt: f32) -> bool {
    *y += float_y(t) - float_y(t - dt);
    if t <= DEAD_FLOAT {
        return false;
    }
    *y -= DEAD_SINK * dt / DEAD_SINK_T;
    t > DEAD_FLOAT + DEAD_SINK_T
}

impl MermaidState {
    pub(super) fn summon_seahorse(&mut self, player: (f32, f32)) {
        let hp = self.props().sea_hp;
        self.sea = Seahorse { x: player.0, y: SEA_Y0, st: RISE, hp, ..Seahorse::default() };
    }

    pub(super) fn summon_turtle(&mut self, state: &mut GameState) {
        let p = self.props();
        let x = -640.0 + rand_range(&mut state.rng, p.turtle_appear.0, p.turtle_appear.1);
        self.turtle = Turtle {
            x,
            y: TURTLE_Y0,
            st: RISE,
            list: rand_int(&mut state.rng, 0, p.turtle_strings.len() as i32) as u8,
            hp: p.turtle_hp,
            ..Turtle::default()
        };
    }

    pub(super) fn summon_school(&mut self, state: &mut GameState) {
        let p = self.props();
        let list = rand_int(&mut state.rng, 0, p.puff_strings.len() as i32) as u8;
        self.school = School {
            on: true,
            list,
            i: rand_int(&mut state.rng, 0, count(p.puff_strings[list as usize]) as i32) as u8,
            until_pink: rand_int(&mut state.rng, p.puff_pink.0, p.puff_pink.1) as u8,
            t: 0.0,
            wait: 0.0,
        };
        // la primera tanda sale en el mismo cuadro
        self.step_school(state, 0.0);
    }

    fn step_school(&mut self, state: &mut GameState, dt: f32) {
        if !self.school.on {
            return;
        }
        self.school.wait -= dt;
        if self.school.wait > 1e-4 {
            return;
        }
        let p = self.props();
        let pattern = p.puff_strings[self.school.list as usize % p.puff_strings.len()];
        let item = token(pattern, self.school.i as usize);
        self.school.i = ((self.school.i as usize + 1) % count(pattern)) as u8;
        for x in item.split('-') {
            self.school.until_pink = self.school.until_pink.saturating_sub(1);
            let tag = if self.school.until_pink == 0 {
                self.school.until_pink = rand_int(&mut state.rng, p.puff_pink.0, p.puff_pink.1) as u8;
                PINK
            } else {
                rand_int(&mut state.rng, 0, 4) as u8
            };
            let at = num(x) - 640.0;
            let delay = rand_range(&mut state.rng, 0.0, 0.15);
            let speed = p.puff_speed * rand_range(&mut state.rng, 0.9, 1.1);
            self.puffs.add(Minion {
                alive: true,
                tag,
                x: at,
                y: PUFF_Y0,
                x0: 0.0,
                y0: 0.0,
                vy: speed,
                hp: p.puff_hp,
                t: -delay,
                flash: 0.0,
            });
        }
        self.school.wait = p.puff_delay;
        // `summonPufferFish_cr` comprueba `t < spawnDuration` antes de esperar `delay` para la siguiente tanda.
        if self.school.t >= p.puff_duration - 1e-4 {
            self.school.on = false;
        } else {
            self.school.t += p.puff_delay;
        }
    }

    pub(super) fn step_critters(&mut self, state: &mut GameState, dt: f32) {
        if self.merdusa_started() {
            self.school.on = false;
        }
        self.step_school(state, dt);
        self.step_seahorse(self.rig.plane.motor.x, dt);
        self.step_turtle(state, dt);
        for m in self.puffs.active_mut().iter_mut().filter(|m| m.alive) {
            m.t += dt;
            m.flash = (m.flash - dt).max(0.0);
            if m.t <= 0.0 {
                continue;
            }
            if m.hp < 0.0 {
                // `dying_cr`: velocidad 100 + 300 t y gravedad acumulada de -100 por cuadro
                m.y0 += 300.0 * dt;
                m.y += (-(100.0 + m.y0) + m.x0) * dt;
                m.x0 -= 100.0;
                m.alive = m.y > -520.0;
            } else {
                m.y += m.vy * dt;
                m.alive = m.y < PUFF_TOP;
            }
        }
        self.puffs.trim();
    }

    fn step_seahorse(&mut self, player_x: f32, dt: f32) {
        let p = self.props();
        let transform = self.merdusa_started();
        let s = &mut self.sea;
        if s.st == OFF {
            return;
        }
        s.t += dt;
        s.flash = (s.flash - dt).max(0.0);
        match s.st {
            RISE => {
                s.y = SEA_Y0 + SEA_RISE * s.t.min(1.0) + float_y(s.t);
                if s.t >= 1.0 - 1e-3 {
                    (s.st, s.t) = (WAKE, 0.0);
                }
            }
            WAKE => {
                (s.y, s.spray) = (SEA_Y0 + SEA_RISE + float_y(1.0 + s.t), (s.t >= SEA_SPRAY_AT) as u8);
                if s.t >= SEA_INTRO {
                    (s.st, s.t) = (ACT, 0.0);
                }
            }
            ACT | COAST => {
                s.y = SEA_Y0 + SEA_RISE + float_y(1.0 + SEA_INTRO + s.t);
                if s.st == ACT && (s.t > p.sea_homing || transform) {
                    (s.st, s.spray) = (COAST, 0);
                }
                // `GroundHomingMovement`: acelera hacia el jugador (o sigue su direccion sin homing)
                let right = if s.st == ACT { player_x > s.x } else { s.vx > 0.0 };
                s.vx += if right { p.sea_accel } else { -p.sea_accel } * dt;
                s.vx = s.vx.clamp(-p.sea_speed, p.sea_speed);
                s.x += s.vx * dt;
                if s.st == ACT {
                    let (lo, hi) = (-640.0 + 23.0, 640.0 - 17.0);
                    if s.x < lo || s.x > hi {
                        s.x = s.x.clamp(lo, hi);
                        s.vx *= -p.sea_bounce;
                    }
                } else if s.x.abs() > 750.0 {
                    s.st = OFF;
                }
            }
            _ => {
                s.spray = 0;
                if sink_dead(&mut s.y, s.t, dt) {
                    s.st = OFF;
                }
            }
        }
    }

    fn step_turtle(&mut self, state: &mut GameState, dt: f32) {
        let p = self.props();
        let transform = self.merdusa_started();
        let t = &mut self.turtle;
        if t.st == OFF {
            return;
        }
        t.t += dt;
        t.flash = (t.flash - dt).max(0.0);
        match t.st {
            RISE => {
                t.y = TURTLE_Y0 + TURTLE_RISE * t.t.min(1.0) + float_y(t.t);
                if t.t >= 1.0 - 1e-3 {
                    (t.st, t.t) = (WAKE, 0.0);
                }
            }
            WAKE => {
                t.y = TURTLE_Y0 + TURTLE_RISE + float_y(1.0 + t.t);
                // collider 89 cuadros despues de salir (`223940`: f270 -> f359 y f2551 -> f2640)
                if t.t >= TURTLE_INTRO {
                    (t.st, t.t) = (ACT, 0.0);
                    t.wait = rand_range(&mut state.rng, p.turtle_wait.0, p.turtle_wait.1);
                }
            }
            ACT => {
                t.y = TURTLE_Y0 + TURTLE_RISE + float_y(1.0 + TURTLE_INTRO + t.t);
                self.turtle_pattern(state, transform, dt);
            }
            _ if sink_dead(&mut t.y, t.t, dt) => t.st = OFF,
            _ => {}
        }
    }

    fn turtle_pattern(&mut self, state: &mut GameState, transform: bool, dt: f32) {
        let p = self.props();
        let list = p.turtle_strings[self.turtle.list as usize % p.turtle_strings.len()];
        let t = &mut self.turtle;
        if t.shooting == 0 {
            t.x -= p.turtle_speed * dt;
            // media anchura del sprite
            if t.x < -640.0 - 190.0 {
                t.st = OFF;
                return;
            }
        }
        t.wait -= dt;
        match t.shooting {
            0 => {
                if t.wait > 0.0 || (t.i as usize) >= count(list) {
                    return;
                }
                let item = token(list, t.i as usize);
                if let Some(d) = item.strip_prefix('D') {
                    t.i += 1;
                    t.wait = num(d);
                } else if !transform {
                    t.i += 1;
                    // `Shoot` espera el fin de la vuelta de reposo
                    let clock = t.t - t.idle;
                    let left = snap(clock, TURTLE_IDLE) - clock;
                    (t.shooting, t.wait) = (1, left);
                }
            }
            1 if t.wait <= 0.0 => {
                (t.shooting, t.wait) = (2, t.wait + TURTLE_FIRE);
            }
            2 if t.wait <= 0.0 => {
                let at = (t.x + CANNON_ROOT.0, t.y + CANNON_ROOT.1);
                (t.shooting, t.wait) = (3, t.wait + TURTLE_AFTER);
                let time = rand_range(&mut state.rng, p.turtle_boom.0, p.turtle_boom.1);
                let target = p.turtle_bullet * time;
                let speed = crate::math::sqrtf(4000.0 * (target + 50.0));
                self.shoot(Kind::Cannon, false, at, (at.1 + target, speed), 0.0);
            }
            3 if t.wait <= 0.0 => {
                // vuelve a andar; un disparo cada 120-121 cuadros en las cuatro trazas
                t.idle = t.t + t.wait - TURTLE_BLEND;
                (t.shooting, t.wait) = (0, 0.0);
            }
            _ => {}
        }
    }

    /// Daño a una invocacion (`OnDamageTaken` de cada una: mueren al bajar de 0).
    pub(super) fn hurt_seahorse(&mut self, dmg: f32) {
        let s = &mut self.sea;
        s.hp -= dmg;
        s.flash = flash_again(s.flash);
        if s.hp < 0.0 && s.st != DYING {
            (s.st, s.t, s.spray) = (DYING, 0.0, 0);
        }
    }

    pub(super) fn hurt_turtle(&mut self, dmg: f32) {
        let t = &mut self.turtle;
        t.hp -= dmg;
        t.flash = flash_again(t.flash);
        if t.hp < 0.0 && t.st != DYING {
            (t.st, t.t) = (DYING, 0.0);
        }
    }
}
