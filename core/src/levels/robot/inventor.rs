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
/// Gema nacida en `transform + (33, -113)`.
const GEM_ROOT: (f32, f32) = (33.0, -113.0);
pub const GEM_R: f32 = 22.7;
/// `RobotLevelBlockade`: aparece 300 fuera del borde; caja medida.
const BLOCK_X: f32 = 629.5;
const BLOCK_TOP: f32 = 673.0;
const BLOCK_BOTTOM: f32 = -629.0;
pub const BLOCK_HALF: (f32, f32) = (20.6, 395.0);
const N_WAVES: usize = 26;
const N_BLOCKS: usize = 6;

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
        let hash = (self.deg as u32).wrapping_mul(31).wrapping_add(i as u32 * 97 + self.pink as u32 * 13);
        let dist = travel(&g, 0.92 + 0.16 * (hash % 17) as f32 / 16.0, self.age as f32);
        let rad = deg * (core::f32::consts::PI / 180.0);
        (self.x + cosf(rad) * dist, self.y + sinf(rad) * dist, deg)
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

    /// Cajas que reciben dano: la maquina y el doctor con su corazon (`InventorCollider`).
    pub fn boxes(&self) -> Option<[(f32, f32, f32, f32); 2]> {
        if self.step < ENTRANCE {
            return None;
        }
        let (body, core) = match self.step {
            ATTACK => ((212.0, -69.6, 68.6, 101.8), (166.0, 94.0, 109.9, 109.9)),
            CHARGE => ((207.5, -53.4, 79.2, 77.9), (170.0, 81.0, 95.1, 98.6)),
            _ => ((207.7, -48.8, 72.8, 91.2), (205.0, 71.3, 52.0, 80.4)),
        };
        let at = |b: (f32, f32, f32, f32)| (self.x + b.0, self.y + b.1, b.2, b.3);
        Some([at(body), at(core)])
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
                        v.color = rand_int(&mut state.rng, 0, 2) as u8;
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
                v.color ^= 1;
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
        let wave =
            Wave { age: 1, gone: 0, color: v.color, pink: v.pink, deg, x: v.x + GEM_ROOT.0, y: v.y + GEM_ROOT.1 };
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
