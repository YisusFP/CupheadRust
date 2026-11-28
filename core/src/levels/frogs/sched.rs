// Linea de tiempo de eventos: reemplaza las corrutinas de Unity por una lista ordenada
// (tiempo, tipo, a, b) que se consume con el reloj de cada rana. Sin Vec: el core debe correr en PSP.

pub const MAX_EV: usize = 48;

#[derive(Clone, Copy, Default, Debug, PartialEq)]
pub struct Ev {
    pub t: f32,
    pub kind: u8,
    pub a: f32,
    pub b: f32,
}

#[derive(Clone, Copy, Debug)]
pub struct Sched {
    pub ev: [Ev; MAX_EV],
    pub n: u32,
    pub i: u32,
    pub t: f32,
}

impl Sched {
    pub const fn new() -> Self {
        Sched { ev: [Ev { t: 0.0, kind: 0, a: 0.0, b: 0.0 }; MAX_EV], n: 0, i: 0, t: 0.0 }
    }

    pub fn clear(&mut self) {
        self.n = 0;
        self.i = 0;
        self.t = 0.0;
    }

    pub fn push(&mut self, t: f32, kind: u8, a: f32, b: f32) {
        if (self.n as usize) < MAX_EV {
            self.ev[self.n as usize] = Ev { t, kind, a, b };
            self.n += 1;
        }
    }

    pub fn len(&self) -> usize {
        self.n as usize
    }

    pub fn running(&self) -> bool {
        self.i < self.n
    }

    /// Avanza el reloj; llamar a `pop_due` en bucle despues.
    pub fn advance(&mut self, dt: f32) {
        self.t += dt;
    }

    pub fn pop_due(&mut self) -> Option<Ev> {
        if self.i < self.n && self.ev[self.i as usize].t <= self.t {
            self.i += 1;
            return Some(self.ev[self.i as usize - 1]);
        }
        None
    }
}
