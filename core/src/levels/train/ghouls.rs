//! Fase 3, `TrainLevelLollipopGhoulsManager`: dos ghouls en los extremos que se turnan el rayo barredor.
use super::props;
use super::*;

pub const ROOT: (f32, f32) = (365.0, 149.0);
/// Rayo respecto de la cabeza sin barrer (mundo: -431 al empezar).
const BOLT_DX: f32 = -66.0;
const INTRO: f32 = 28.0;
const IDLE_LOOP: f32 = 107.5;
const START: f32 = 90.0;
/// `anim_level_train_lollipop_ghoul_attack_charge_end.anim` (0.0833 s = 5 cuadros).
const CHARGE_END: f32 = 5.0;
const END: f32 = 68.0;
const DIE_WAIT: f32 = 18.0;
const DIE: f32 = 130.0;

pub const COMING: u8 = 0;
pub const IDLE: u8 = 1;
pub const STARTING: u8 = 2;
pub const CHARGING: u8 = 3;
pub const RELEASING: u8 = 4;
pub const BEAM: u8 = 5;
pub const ENDING: u8 = 6;
pub const DYING: u8 = 7;
pub const GONE: u8 = 8;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Ghoul {
    pub hp: f32,
    pub clip: u8,
    /// Murio mientras soltaba el rayo (para apagarlo al empezar `DYING`, aunque `slide` fuera chico).
    pub cut: bool,
    pub t: f32,
    /// Segundos que lleva el barrido.
    pub sweep: f32,
    /// Segundos desde que cayo (< 0 = vivo): espera quieto antes de derretirse.
    pub fallen: f32,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Ghouls {
    pub list: [Ghoul; 2],
    next: u8,
    /// Segundos para pedir el siguiente ataque (< 0 = ya pedido).
    wait: f32,
}

impl Ghouls {
    pub fn new(hp: f32, rng: &mut u32) -> Self {
        let g = Ghoul { hp, clip: GONE, cut: false, t: 0.0, sweep: 0.0, fallen: -1.0 };
        Ghouls { list: [g; 2], next: rand_int(rng, 0, 2) as u8, wait: -1.0 }
    }

    pub fn start(&mut self, p: &props::Ghouls) {
        for g in &mut self.list {
            (g.clip, g.t) = (COMING, 0.0);
        }
        // el primer pedido sale `init_delay` despues de entrar
        self.wait = p.init_delay * 60.0;
    }

    pub fn all_dead(&self) -> bool {
        self.list.iter().all(|g| g.hp <= 0.0)
    }

    pub fn kill(&mut self, i: usize) {
        (self.list[i].hp, self.list[i].fallen) = (0.0, 0.0);
    }

    /// Cuanto se ha separado la cabeza del cuello durante el barrido; ahi mismo se derrite.
    pub fn slide(&self, i: usize, p: &props::Ghouls) -> f32 {
        let g = &self.list[i];
        if g.clip == BEAM || g.clip == DYING { pose::sweep(g.sweep, p.move_time, p.distance) } else { 0.0 }
    }

    /// El ghoul `i` (0 izquierda, 1 derecha) esta en escena y se le puede pegar.
    pub fn head(&self, i: usize, p: &props::Ghouls) -> Option<(f32, f32, f32)> {
        let g = &self.list[i];
        if g.hp <= 0.0 || g.clip >= DYING {
            return None;
        }
        let mut r = 125.0;
        let (ox, oy) = match g.clip {
            COMING => {
                let (off, grown) = pose::ghoul_intro(g.t);
                r = grown;
                off
            }
            IDLE => pose::ghoul_idle(g.t),
            STARTING => pose::ghoul_start(g.t),
            CHARGING | RELEASING => pose::GHOUL_CHARGE,
            BEAM => pose::GHOUL_LOOP,
            _ => pose::ghoul_end(g.t),
        };
        let side = if i == 0 { 1.0 } else { -1.0 };
        Some((side * (-ROOT.0 + self.slide(i, p) + ox), ROOT.1 + oy, r))
    }

    /// Caja del rayo del ghoul `i`: (x, y, semiancho, semialto).
    pub fn bolt(&self, i: usize, p: &props::Ghouls) -> Option<(f32, f32, f32, f32)> {
        let g = &self.list[i];
        if g.clip != BEAM {
            return None;
        }
        let side = if i == 0 { 1.0 } else { -1.0 };
        let x = side * (-ROOT.0 + pose::sweep(g.sweep, p.move_time, p.distance) + BOLT_DX);
        // los primeros cuadros solo ha caido la parte de arriba
        let (y, hh) = if reached(g.sweep, 7.0) { (-26.0, 265.0) } else { (91.3, 147.7) };
        Some((x, y, 115.0, hh))
    }

    fn busy(&self) -> bool {
        self.list.iter().any(|g| g.hp > 0.0 && (STARTING..=BEAM).contains(&g.clip))
    }

    /// En `idle`, el ataque arranca al terminar la vuelta de la animacion.
    fn try_attack(&mut self, i: usize) {
        let mine = self.next as usize == i || self.list[1 - i].hp <= 0.0;
        let t = self.list[i].t * 60.0;
        if self.wait != 0.0 || !mine || self.busy() || t < IDLE_LOOP - 1.0 || fmod(t + 0.5, IDLE_LOOP) >= 1.0 {
            return;
        }
        (self.list[i].clip, self.list[i].t) = (STARTING, 0.0);
        (self.wait, self.next) = (-1.0, 1 - i as u8);
    }

    pub fn step(&mut self, p: &props::Ghouls, dt: f32) {
        if self.wait > 0.0 {
            self.wait = (self.wait - dt * 60.0).max(0.0);
        }
        for i in 0..2 {
            let g = &mut self.list[i];
            g.t += dt;
            if g.fallen >= 0.0 && g.clip < DYING {
                // `die_cr`: 0.3 s con lo que estuviera haciendo, rayo incluido
                g.fallen += dt;
                if reached(g.fallen, DIE_WAIT) {
                    g.cut = g.clip == BEAM;
                    if !g.cut {
                        g.sweep = 0.0;
                    }
                    (g.clip, g.t) = (DYING, 0.0);
                }
                continue;
            }
            let next = match g.clip {
                COMING if reached(g.t, INTRO) => IDLE,
                STARTING if reached(g.t, START) => CHARGING,
                CHARGING if reached(g.t, p.warning * 60.0 + 1.0) => RELEASING,
                RELEASING if reached(g.t, CHARGE_END) => {
                    g.sweep = 0.0;
                    BEAM
                }
                BEAM => {
                    g.sweep += dt;
                    if !reached(g.sweep, p.move_time * 120.0 + 4.0) {
                        continue;
                    }
                    self.wait = p.main_delay * 60.0;
                    ENDING
                }
                ENDING if reached(g.t, END) => IDLE,
                DYING if reached(g.t, DIE) => GONE,
                IDLE => {
                    self.try_attack(i);
                    continue;
                }
                _ => continue,
            };
            (g.clip, g.t) = (next, 0.0);
        }
        // si el que atacaba murio antes de soltar el turno, se vuelve a pedir
        if self.wait < 0.0 && !self.busy() {
            self.wait = p.main_delay * 60.0;
        }
    }
}
