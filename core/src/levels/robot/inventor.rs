//! Fase 3: el Dr. Kahl baja con su maquina, flota en onda, dispara espirales de gemas azules o rojas y
//! las paredes electricas cruzan la pantalla (`RobotLevelHelihead.cs`, `RobotLevelGem{,Projectile}.cs`,
//! `RobotLevelBlockade.cs`). Gemas y paredes se calculan a partir de su edad: no se guarda cada bala.
use super::heli::Heli;
use super::props::{Gem, PINK_EVERY};
use super::*;
use crate::math::{cosf, sinf};

pub const BLUE: u8 = 0;
#[allow(dead_code)] // par de `BLUE`, para las pruebas y el dibujo
pub const RED: u8 = 1;

/// `Inventor::step`.
pub const DIVE: u8 = 0;
pub const RISE: u8 = 1;
pub const ENTRANCE: u8 = 2;
pub const CHARGE: u8 = 3;
pub const ATTACK: u8 = 4;
pub const REST: u8 = 5;

/// `pivotPoint` menos 200 en x, y el punto de la zambullida.
const HOME: (f32, f32) = (120.0, 30.0);
const DIVE_AT: (f32, f32) = (320.0, -760.0);
const LERP: u32 = 60;
/// La zambullida gasta un cuadro mas: `pct` suma 60 veces 1/60 y se queda en 0.9999993 (232817: 3741 a 3802, y arriba en 3862).
const DIVE_FRAMES: u32 = LERP + 1;
/// `Inventor Intro` + `Eye Spin` + `Pause` + `End`, y la espera hasta el primer ataque (traza: 167).
const ENTRANCE_FRAMES: u32 = 167;
/// Lo que duran sus cuatro clips.
const ENTRANCE_CLIPS: u32 = 91;
/// `* Gem Attack` antes de la primera oleada.
const CHARGE_FRAMES: u32 = 23;
/// Del fin del ataque a `Inventor Idle`, y vuelta de ese clip.
const END_FRAMES: f32 = 18.0;
const IDLE_LOOP: f32 = 40.0;
/// `easeStrength_cr`: las dos amplitudes de la onda van a su meta en linea recta durante 4 s.
const EASE_RATE: f32 = 0.25;
/// Gema nacida en `transform + (33, -113)`. `Robot_Gem_Projectile.prefab`: `m_Offset` `(-1.37, 0)` con viaje en `-right`.
const GEM_ROOT: (f32, f32) = (33.0, -113.0);
const GEM_AHEAD: f32 = 1.37;
pub const GEM_R: f32 = 22.7;
/// `RobotLevelBlockade`: aparece 300 fuera del borde; caja medida.
const BLOCK_X: f32 = 629.5;
const BLOCK_TOP: f32 = 673.0;
const BLOCK_BOTTOM: f32 = -629.0;
pub const BLOCK_HALF: (f32, f32) = (20.6, 395.0);
const N_WAVES: usize = 26;
const N_BLOCKS: usize = 6;
/// Duracion de los 4 clips de `ENTRANCE` (`intro_start`, `eye_spin`, `pause`, `end`) a 60 Hz.
const INTRO_START: u32 = 15;
const INTRO_SPIN: u32 = 50;
const INTRO_PAUSE: u32 = 65;
const INTRO_END: u32 = 75;

/// Centro del circulo de colision de una gema (1.37 px por delante del `transform`, verificado en `232817 f4068`).
pub(super) fn gem_hit(x: f32, y: f32, deg: f32) -> (f32, f32) {
    let rad = deg * (core::f32::consts::PI / 180.0);
    (x + cosf(rad) * GEM_AHEAD, y + sinf(rad) * GEM_AHEAD)
}

fn lerp(a: f32, b: f32, k: f32) -> f32 {
    a + (b - a) * k
}

/// Curva cubica de Unity (`m_Size.y` de `gem_attack_blue_start.anim`).
fn hermite(p0: f32, m0: f32, p1: f32, m1: f32, dt: f32, u: f32) -> f32 {
    let (u2, u3) = (u * u, u * u * u);
    (2.0 * u3 - 3.0 * u2 + 1.0) * p0
        + (u3 - 2.0 * u2 + u) * dt * m0
        + (-2.0 * u3 + 3.0 * u2) * p1
        + (u3 - u2) * dt * m1
}

/// Caja AABB equivalente a un `BoxCollider2D` de tamano `(sx, sy)` girado `deg` grados (curvas de `gem_attack_*_start`).
fn rot_box(ox: f32, oy: f32, sx: f32, sy: f32, deg: f32) -> (f32, f32, f32, f32) {
    let rad = deg * (core::f32::consts::PI / 180.0);
    let (s, c) = (sinf(rad).abs(), cosf(rad).abs());
    (ox, oy, 0.5 * (sx * c + sy * s), 0.5 * (sx * s + sy * c))
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Wave {
    /// Cuadros desde que salio (0: libre).
    pub age: u16,
    /// Bit por bala gastada (parry).
    pub gone: u16,
    pub color: u8,
    /// Indice en `pinkString` de su primera bala.
    pub(crate) pink: u8,
    /// Variacion `Random.Range(0.92, 1.08)` cuantizada a `i8` (`0` = `1.0`).
    pub(crate) var: [i8; 8],
    /// Direccion de la bala 0 en grados.
    pub deg: f32,
    pub x: f32,
    pub y: f32,
}

/// Lo que lleva recorrido una gema a los `n` cuadros. `speed_cr` suma mientras `Speed < maxSpeed`: el ultimo empujon se
/// pasa del tope, y con esa velocidad se queda.
pub(super) fn travel(g: &Gem, var: f32, n: f32) -> f32 {
    let min = g.speed.0 * var;
    let steps = (g.speed.1 * var - min) / g.accel;
    let full = steps as u32 as f32 + if steps > steps as u32 as f32 { 1.0 } else { 0.0 };
    let ramp = full.min(n);
    (n * min + g.accel * (ramp * (ramp + 1.0) * 0.5 + (n - ramp) * full)) / 60.0
}

impl Wave {
    fn gem(&self, p: &Props) -> Gem {
        if self.color == BLUE { p.blue } else { p.red }
    }

    pub fn count(&self, p: &Props) -> u8 {
        self.gem(p).points
    }

    pub fn pink(&self, i: u8) -> bool {
        (self.pink as u32 + i as u32) % PINK_EVERY == PINK_EVERY - 1
    }

    /// `(x, y, direccion)` de la bala `i`: acelera por cuadro desde `min` hasta `max`, con variacion propia.
    pub fn bullet(&self, p: &Props, i: u8) -> (f32, f32, f32) {
        let g = self.gem(p);
        let deg = self.deg + 360.0 * i as f32 / g.points as f32;
        let var = 1.0 + self.var[i as usize] as f32 * (0.08 / 127.0);
        let dist = travel(&g, var, self.age as f32);
        let rad = deg * (core::f32::consts::PI / 180.0);
        let (s, c) = (sinf(rad), cosf(rad));
        let wave = if g.wave_amp != 0.0 { sinf(self.age as f32 / 60.0 * g.wave_rate) * g.wave_amp } else { 0.0 };
        (self.x + c * dist - s * wave, self.y + s * dist + c * wave, deg)
    }
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Block {
    /// Cuadros desde que salio (0: libre).
    pub age: u16,
    /// +1 baja desde arriba, -1 sube desde abajo.
    pub dir: i8,
}

impl Block {
    pub fn pos(&self, p: &Props) -> (f32, f32) {
        let secs = self.age as f32 / 60.0;
        let y0 = if self.dir > 0 { BLOCK_TOP } else { BLOCK_BOTTOM };
        (BLOCK_X - p.block_h * secs, y0 - self.dir as f32 * p.block_v * secs)
    }
}

/// Una `easeStrength_cr` en marcha.
#[repr(C)]
#[derive(Clone, Copy, Default)]
struct Ease {
    on: bool,
    pct: f32,
    from: (f32, f32),
}

impl Ease {
    fn start(&mut self, from: (f32, f32)) {
        *self = Ease { on: true, pct: 0.0, from };
    }

    fn step(&mut self, amp: &mut (f32, f32), goal: (f32, f32), dt: f32) {
        if !self.on {
            return;
        }
        amp.0 = self.from.0 + (goal.0 - self.from.0) * self.pct;
        amp.1 = self.from.1 + (goal.1 - self.from.1) * self.pct;
        self.pct += EASE_RATE * dt;
        self.on = self.pct < 1.0;
    }
}

/// `easeValues_cr(false)`: tras `attackDelay` aun espera lo que le falta al clip de reposo. El C# mezcla vueltas y
/// segundos; se copia tal cual (trazas: descansos de 115 y 118 cuadros).
fn sync_wait(delay: u32) -> u32 {
    let turns = (delay as f32 - END_FRAMES).max(0.0) / IDLE_LOOP;
    let part = turns - turns as u32 as f32;
    if part <= IDLE_LOOP / 60.0 { frames(1.0 - part) } else { 0 }
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Inventor {
    pub step: u8,
    pub color: u8,
    color_idx: u8,
    pub t: u32,
    /// `transform` del Dr. Kahl.
    pub x: f32,
    pub y: f32,
    from: (f32, f32),
    /// Reloj y velocidad angular de `verticalMovement_cr`, y sus dos amplitudes (vertical, horizontal).
    time: f32,
    rate: f32,
    amp: (f32, f32),
    /// Al descansar y al atacar: las dos corrutinas pueden convivir y manda la ultima que arranco.
    calm: Ease,
    rush: Ease,
    /// Cuadro del descanso en que la onda empieza a calmarse (`attackDelay`).
    calm_at: u32,
    /// Cuadros que durara el paso actual.
    len: u32,
    /// Cuadros de este paso con el Animator apagado por un golpe del super (`hit_pause`).
    lost: u32,
    rot: f32,
    wave_t: u32,
    pub(crate) pink: u8,
    block_t: u32,
    block_n: u8,
    block_dir: i8,
    pub waves: [Wave; N_WAVES],
    pub blocks: [Block; N_BLOCKS],
}

impl Inventor {
    /// Avanzan las gemas y las paredes que ya estan fuera.
    fn fly_gems(&mut self, p: &Props) {
        for w in self.waves.iter_mut().filter(|w| w.age != 0) {
            w.age += 1;
            let life = if w.color == BLUE { p.blue.life } else { p.red.life };
            if w.age as u32 > frames(life) {
                *w = Wave::default();
            }
        }
    }

    fn move_blocks(&mut self, p: &Props) {
        for b in self.blocks.iter_mut().filter(|b| b.age != 0) {
            b.age += 1;
            if b.pos(p).0 < -BLOCK_X - 60.0 {
                *b = Block::default();
            }
        }
    }

    /// Tras el K.O. nada nuevo sale, pero lo que volaba termina su camino.
    pub fn linger(&mut self, p: &Props) {
        self.fly_gems(p);
        self.move_blocks(p);
    }

    /// Cajas que reciben dano: `(maquina, Some(doctor))` (`Robot_HeliHead` y `InventorCollider`).
    /// Curvas de `anim_level_robot_inventor_intro_*.anim` y `gem_attack_{blue,red}_start.anim`.
    pub fn boxes(&self) -> Option<((f32, f32, f32, f32), Option<(f32, f32, f32, f32)>)> {
        if self.step < ENTRANCE {
            return None;
        }
        let ct = self.clip_t() as f32;
        let (body, core) = match self.step {
            ENTRANCE if ct < INTRO_START as f32 => {
                let k = (ct / 12.5).min(1.0);
                ((211.9, lerp(-27.41, -0.7, k), 0.5 * lerp(158.3, 126.6, k), 0.5 * lerp(198.5, 288.3, k)), None)
            }
            ENTRANCE if ct < INTRO_SPIN as f32 => {
                ((208.5, -56.1, 69.7, 95.65), Some((213.05, 96.63, 46.57, 72.5)))
            }
            ENTRANCE if ct < INTRO_PAUSE as f32 => {
                ((208.1, -53.4, 72.85, 77.0), Some((209.53, 105.66, 51.8, 62.05)))
            }
            ENTRANCE if ct < INTRO_END as f32 => {
                ((211.4, -52.8, 74.05, 93.3), Some((210.47, 66.5, 46.48, 101.2)))
            }
            ATTACK => ((212.0, -69.6, 68.6, 101.8), Some((166.0, 94.0, 109.85, 109.85))),
            CHARGE => self.charge_boxes(ct),
            _ => ((207.7, -48.8, 72.75, 91.15), Some((205.0, 71.3, 52.0, 80.41))),
        };
        let at = |b: (f32, f32, f32, f32)| (self.x + b.0, self.y + b.1, b.2, b.3);
        Some((at(body), core.map(at)))
    }

    fn charge_boxes(&self, ct: f32) -> ((f32, f32, f32, f32), Option<(f32, f32, f32, f32)>) {
        let k1 = (ct / 17.5).min(1.0);
        let k2 = ((ct - 17.5) / 2.5).clamp(0.0, 1.0);
        let k3 = (ct / 20.0).min(1.0);
        let (body, core) = if self.color == BLUE {
            let b = (
                if ct < 17.5 { lerp(210.2, 206.73, k1) } else { lerp(206.73, 211.0, k2) },
                -64.0,
                0.5 * if ct < 17.5 { lerp(144.2, 148.0, k1) } else { lerp(148.0, 128.4, k2) },
                0.5 * if ct < 17.5 { lerp(158.6, 169.7, k1) } else { lerp(169.7, 171.7, k2) },
            );
            let sy = if ct < 17.5 {
                hermite(160.31, 78.48, 183.2, 233.63988, 17.5 / 60.0, k1)
            } else {
                lerp(183.2, 199.4, k2)
            };
            let c = rot_box(lerp(199.0, 164.0, k1), lerp(89.0, 83.0, k1), lerp(91.6, 98.1, k3), sy, lerp(0.288, 45.0, k1));
            (b, c)
        } else {
            let b = (
                if ct < 17.5 { lerp(207.5, 207.16, k1) } else { lerp(207.16, 213.2, k2) },
                lerp(-53.4, -56.8, k1),
                0.5 * if ct < 17.5 { lerp(158.5, 156.0, k1) } else { lerp(156.0, 157.8, k2) },
                0.5 * lerp(155.9, 161.6, k1),
            );
            let sy = if ct < 17.5 { lerp(159.35, 179.2, k1) } else { lerp(179.2, 181.8, k2) };
            let c = rot_box(lerp(202.0, 167.0, k1), 81.0, 96.8, sy, lerp(4.0, 45.0, k1));
            (b, c)
        };
        (body, Some(core))
    }

    /// Mientras se zambulle y vuelve a subir, sigue siendo la cabeza: con su rumbo al bajar y derecha al subir.
    pub fn head_box(&self, heli: &Heli) -> Option<(f32, f32, f32, f32)> {
        match self.step {
            DIVE => Some(heli.box_at(self.x, self.y)),
            RISE => Some(heli.upright_box(self.x, self.y)),
            _ => None,
        }
    }

    /// Cuadros que lleva su clip en marcha.
    pub fn clip_t(&self) -> u32 {
        self.t - self.lost
    }

    #[cfg(test)]
    pub fn stretch_for_test(&mut self, len: u32) {
        self.len = len;
    }

    /// Fuerza lo que dura el paso y cuando se calma la onda, para seguir una traza.
    #[cfg(test)]
    pub fn pace_for_test(&mut self, len: u32, calm_at: u32) {
        (self.len, self.calm_at) = (len, calm_at);
    }

    fn goto(&mut self, step: u8, len: u32) {
        (self.step, self.len) = (step, len);
        (self.t, self.lost) = (0, 0);
    }
}

impl RobotState {
    /// `ChangeState`: la cabeza se zambulle desde donde esta.
    pub(super) fn start_inventor(&mut self) {
        let from = (self.heli.x, self.heli.y);
        self.enter(INVENTOR);
        self.inv = Inventor { x: from.0, y: from.1, from, block_dir: 1, ..Inventor::default() };
    }

    pub(super) fn step_inventor(&mut self, state: &mut GameState, held: bool, dt: f32) {
        let p = self.props();
        let v = &mut self.inv;
        v.t += 1;
        if held {
            v.lost += 1;
            // estas esperas son `WaitForAnimationToEnd`: si el clip se para, se alargan (232817: carga de 33 cuadros)
            v.len += (v.step == CHARGE || (v.step == ENTRANCE && v.clip_t() < ENTRANCE_CLIPS)) as u32;
        }
        match v.step {
            DIVE | RISE => {
                let (from, to, len) =
                    if v.step == DIVE { (v.from, DIVE_AT, DIVE_FRAMES) } else { (DIVE_AT, HOME, LERP) };
                let k = (v.t as f32 / LERP as f32).min(1.0);
                (v.x, v.y) = (from.0 + (to.0 - from.0) * k, from.1 + (to.1 - from.1) * k);
                if v.t >= len {
                    if v.step == DIVE {
                        v.goto(RISE, LERP);
                    } else {
                        v.color_idx = rand_int(&mut state.rng, 0, p.gem_colors.len() as i32) as u8;
                        v.color = p.gem_colors[v.color_idx as usize];
                        (v.rate, v.amp, v.time) = (2.0, (50.0, 0.0), 2.0 * dt);
                        v.y += sinf(v.time) * v.amp.0; // el primer paso de la onda aun va a velocidad 1
                        v.goto(ENTRANCE, ENTRANCE_FRAMES + frames(p.initial_attack) - 61);
                    }
                }
                return;
            }
            ENTRANCE | REST if v.t >= v.len => {
                // `rotation` vuelve a 0 y `rotate_cr` suma un giro antes de la primera oleada
                v.rot = crate::math::wrap_degrees(if v.color == BLUE { p.blue.spin } else { p.red.spin });
                v.wave_t = CHARGE_FRAMES + 1;
                v.goto(CHARGE, CHARGE_FRAMES);
            }
            CHARGE if v.t >= v.len => {
                v.rush.start(v.amp);
                let len = frames_in(&mut state.rng, p.attack_time);
                v.goto(ATTACK, len);
            }
            ATTACK if v.t >= v.len => {
                v.color_idx = (v.color_idx + 1) % p.gem_colors.len() as u8;
                v.color = p.gem_colors[v.color_idx as usize];
                v.calm_at = frames_in(&mut state.rng, p.attack_delay);
                v.goto(REST, v.calm_at + sync_wait(v.calm_at) + 1);
            }
            _ => {}
        }
        if v.step == REST && v.t == v.calm_at {
            v.calm.start(v.amp);
        }
        v.calm.step(&mut v.amp, (20.0, 0.0), dt);
        v.rush.step(&mut v.amp, (160.0, 25.0), dt);
        v.time += 2.0 * dt;
        v.x = HOME.0 + sinf(crate::math::wrap_degrees(v.time * 2.0 * v.rate * 57.29578) * 0.017453292) * v.amp.1;
        v.y = HOME.1 + sinf(crate::math::wrap_degrees(v.time * v.rate * 57.29578) * 0.017453292) * v.amp.0;
        if v.step == ATTACK && v.t > 0 {
            v.rate = p.idle_mult; // `easeValues_cr`, con la primera oleada y ya movido: cuenta desde el cuadro siguiente
        }
        self.step_gems(state);
        if self.inv.step != ENTRANCE {
            self.step_blocks();
        }
    }

    fn step_gems(&mut self, state: &mut GameState) {
        let p = self.props();
        let v = &mut self.inv;
        v.fly_gems(p);
        if v.step != CHARGE && v.step != ATTACK {
            return;
        }
        let g = if v.color == BLUE { p.blue } else { p.red };
        // `rotate_cr` gira `spin` grados en cada cuadro, contando desde que empieza a disparar.
        if v.step == ATTACK {
            v.rot = crate::math::wrap_degrees(v.rot + g.spin);
        }
        v.wave_t = v.wave_t.saturating_sub(1);
        if v.wave_t != 0 || v.step != ATTACK {
            return;
        }
        // `WaitForSeconds` suma `deltaTime` y a veces tarda un cuadro mas; con el giro por cuadro, eso varia la espiral
        v.wave_t = frames(g.delay) + rand_int(&mut state.rng, 0, 2) as u32;
        let deg = crate::math::wrap_degrees(v.rot - g.spin);
        let mut var = [0i8; 8];
        for slot in var.iter_mut().take(g.points as usize) {
            *slot = rand_int(&mut state.rng, -127, 128) as i8;
        }
        let wave = Wave { age: 1, gone: 0, color: v.color, pink: v.pink, var, deg, x: v.x + GEM_ROOT.0, y: v.y + GEM_ROOT.1 };
        if let Some(slot) = v.waves.iter_mut().find(|w| w.age == 0) {
            *slot = wave;
        }
        v.pink = ((v.pink as u32 + g.points as u32) % PINK_EVERY) as u8;
    }

    /// `blockade_cr`: grupos de paredes alternando techo y suelo; arranca con el primer ataque.
    fn step_blocks(&mut self) {
        let p = self.props();
        let v = &mut self.inv;
        v.move_blocks(p);
        // corre desde el primer `* Gem Attack` (antes solo esta `ENTRANCE`) y ya no se detiene
        if v.block_t > 0 {
            v.block_t -= 1;
            return;
        }
        if let Some(slot) = v.blocks.iter_mut().find(|b| b.age == 0) {
            *slot = Block { age: 1, dir: v.block_dir };
        }
        v.block_dir = -v.block_dir;
        v.block_n += 1;
        // cada `WaitForSeconds` va seguido de un `yield return null` (trazas: 242 cuadros entre paredes y 543 entre grupos)
        v.block_t = frames(p.block_delay) + 1;
        if v.block_n >= p.block_group {
            v.block_n = 0;
            v.block_t += frames(p.block_group_delay) + 1;
        }
    }
}
