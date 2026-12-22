//! La casa del acto 2 (`SallyStagePlayLevelHouse.cs` y `...Window.cs`): nueve ventanas que abren bebes con biberon o,
//! en la ruta secreta, monjas con regla.
use super::props::{BABY_SPOTS, NUN_PINK, NUN_SPOTS, NUN_SPOTS_EASY, Props};
use super::shots;
use super::*;

/// `roots` de la escena, en orden (ventana 1..=9).
pub const WINDOWS: [(f32, f32); 9] = [
    (-369.83, 242.6),
    (-185.63, 244.6),
    (6.57, 243.9),
    (201.47, 243.5),
    (384.77, 245.2),
    (-373.63, 121.9),
    (-185.63, 120.2),
    (200.17, 123.0),
    (385.87, 121.1),
];
pub const WINDOW_HP: f32 = 15.0;

pub const CLOSED: u8 = 0;
pub const BOY: u8 = 1;
pub const GIRL: u8 = 2;
pub const NUN: u8 = 3;
pub const NUN_PINK_RULER: u8 = 4;

/// Caja de una ventana abierta.
pub fn window_part(i: usize) -> Part {
    let (x, y) = WINDOWS[i];
    Part::boxed(HitRole::Hurt, x, y + 20.4, 42.95, 37.65)
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Window {
    pub kind: u8,
    pub dead: bool,
    pub shot: bool,
    pub frame: u16,
    pub t: f32,
    pub hp: f32,
}

impl Window {
    /// Se le puede disparar: abierta, viva y sin haberse ido.
    pub fn open(&self) -> bool {
        self.kind != CLOSED && !self.dead && self.frame < self.leaves()
    }

    /// Cuadro en que se apaga el collider (`LeftWindow`).
    fn leaves(&self) -> u16 {
        match self.kind {
            BOY => 70,
            GIRL => 37,
            _ => 95,
        }
    }

    /// Cuadro en que suelta el biberon o la regla.
    fn fires(&self) -> u16 {
        match self.kind {
            BOY => 40,
            GIRL => 20,
            _ => 45,
        }
    }

    pub fn damage(&mut self, dmg: f32) {
        self.hp -= dmg;
        if self.hp <= 0.0 {
            (self.dead, self.t, self.frame) = (true, 0.0, 0);
        }
    }
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct House {
    pub windows: [Window; 9],
    wait: f32,
    pub on: bool,
    nuns: bool,
    list: u8,
    at: u8,
    pink: u8,
}

impl House {
    pub fn start(&mut self, state: &mut GameState, secret: bool) {
        let n = if secret { NUN_SPOTS.len() } else { BABY_SPOTS.len() };
        self.on = true;
        self.nuns = secret;
        self.list = rand_int(&mut state.rng, 0, n as i32) as u8;
        self.pink = rand_int(&mut state.rng, 0, NUN_PINK[0].len() as i32) as u8;
        self.at = 0;
        // la primera ventana abre 62 cuadros despues de que Sally queda en reposo
        self.wait = 62.0 / 60.0;
    }

    pub fn close(&mut self) {
        *self = House::default();
    }

    fn open_next(&mut self, state: &mut GameState, p: &Props, easy: bool) {
        let lists = if !self.nuns {
            &BABY_SPOTS
        } else if easy {
            &NUN_SPOTS_EASY
        } else {
            &NUN_SPOTS
        };
        let list = lists[self.list as usize % lists.len()];
        let i = (list[self.at as usize % list.len()] - b'1') as usize;
        self.at = (self.at + 1) % list.len() as u8;
        let kind = if self.nuns {
            self.pink += 1;
            let string = NUN_PINK[usize::from(!easy)];
            if string[self.pink as usize % string.len()] == b'P' { NUN_PINK_RULER } else { NUN }
        } else if rand_int(&mut state.rng, 0, 2) == 0 {
            BOY
        } else {
            GIRL
        };
        self.windows[i] = Window { kind, hp: WINDOW_HP, ..Window::default() };
        let (min, max) = if self.nuns { p.nun_reappear } else { p.baby_reappear };
        let pause = rand_range(&mut state.rng, min, max);
        self.wait = if self.nuns { pause } else { pause + 0.1 };
    }
}

impl SallyState {
    pub(super) fn step_house(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        if !self.house.on {
            return;
        }
        let p = self.props();
        self.house.wait -= dt;
        if self.house.wait <= 0.0 {
            self.house.open_next(state, p, self.difficulty == DIFF_EASY);
        }
        for (i, w) in self.house.windows.iter_mut().enumerate().filter(|(_, w)| w.kind != CLOSED) {
            w.t += dt;
            w.frame = (w.t * 60.0 + 0.5) as u16;
            if !w.dead && !w.shot && w.frame >= w.fires() {
                w.shot = true;
                match w.kind {
                    BOY | GIRL => shots::bottle(&mut self.shots, WINDOWS[i], p),
                    k => shots::ruler(&mut self.shots, WINDOWS[i], player, k == NUN_PINK_RULER, p),
                }
            }
            // la muerte dura 1.5 s y 0.1 de salida
            if w.frame >= if w.dead { 96 } else { w.leaves() + 24 } {
                w.kind = CLOSED;
            }
        }
    }
}
