//! Linea de tiempo de eventos: reemplaza las corrutinas de Unity por una lista ordenada
//! (tiempo, tipo, a, b) que se consume con el reloj de cada objeto. Sin Vec: el core debe correr en PSP.
//! Nacio en las ranas (`frogs::sched` la reexporta); los jefes nuevos la usan desde aqui.
#![allow(dead_code)] // biblioteca: no todos los jefes usan todas las piezas todavia

pub const MAX_EV: usize = 48;

/// Delta fijo de Unity a 60 Hz (Time.fixedDeltaTime en f32).
pub const UNITY_DT: f32 = 0.016_666_669;

/// Duracion real de CupheadTime.WaitForSeconds(time): suma Delta en f32 hasta llegar a `time`
/// (1 s son 61 cuadros, 0.65 s son 39).
pub fn uwait(time: f32) -> f32 {
    let (mut t, mut n) = (0.0f32, 0u32);
    while t < time {
        t += UNITY_DT;
        n += 1;
    }
    n as f32 * UNITY_DT
}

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

    /// Tiempo del primer evento `kind` con argumento `a` (solo tests: duracion de un ataque programado).
    #[cfg(test)]
    pub fn anim_at(&self, kind: u8, a: f32) -> Option<f32> {
        self.ev[..self.n as usize].iter().find(|e| e.kind == kind && e.a == a).map(|e| e.t)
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

    /// Tipo y primer argumento del evento que sigue.
    pub fn next(&self) -> Option<(u8, f32)> {
        self.running().then(|| (self.ev[self.i as usize].kind, self.ev[self.i as usize].a))
    }

    pub fn pop_due(&mut self) -> Option<Ev> {
        if self.i < self.n && self.ev[self.i as usize].t <= self.t {
            self.i += 1;
            return Some(self.ev[self.i as usize - 1]);
        }
        None
    }

    /// Cambia el tiempo de los eventos pendientes de tipo `kind` (sin reordenar la lista).
    pub fn retime(&mut self, kind: u8, t: f32) {
        for e in self.ev[self.i as usize..self.n as usize].iter_mut().filter(|e| e.kind == kind) {
            e.t = t;
        }
    }
}
