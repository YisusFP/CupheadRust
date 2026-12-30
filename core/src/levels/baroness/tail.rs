//! `BaronessLevelJawbreakerMini`: cada bola chica guarda por donde pasa la que lleva delante y va hacia el punto mas viejo.
use super::*;

/// Un punto por cuadro. Regular y Expert llegan a 56; un super que detiene al grande suma otros 9.
const POINTS: usize = 66;

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct Tail {
    pub x: f32,
    pub y: f32,
    /// Hacia donde avanza.
    aim: (f32, f32),
    /// `bigPath` en anillo: el mas viejo y cuantos hay.
    path: [(f32, f32); POINTS],
    first: u8,
    n: u8,
    /// `pathLength`.
    len: f32,
}

fn dist(a: (f32, f32), b: (f32, f32)) -> f32 {
    sqrtf((a.0 - b.0) * (a.0 - b.0) + (a.1 - b.1) * (a.1 - b.1))
}

impl Tail {
    pub fn new(at: (f32, f32)) -> Self {
        Tail { x: at.0, y: at.1, aim: (-1.0, 0.0), path: [at; POINTS], first: 0, n: 0, len: 0.0 }
    }

    /// Ya salio del castillo.
    pub fn out(&self) -> bool {
        self.n > 0
    }

    fn point(&self, k: usize) -> (f32, f32) {
        self.path[(self.first as usize + k) % POINTS]
    }

    fn drop_oldest(&mut self) {
        if self.n > 1 {
            self.len = (self.len - dist(self.point(0), self.point(1))).max(0.0);
            self.first = (self.first + 1) % POINTS as u8;
            self.n -= 1;
        }
    }

    /// `FixedUpdate`: va mas rapido cuanto mas larga es la estela. Su `aim` es su propio transform, asi que apunta sin
    /// girar poco a poco.
    pub fn step(&mut self, speed: f32, space: f32, dt: f32) {
        if !self.out() {
            return;
        }
        let step = self.len / space * speed * dt;
        self.x += self.aim.0 * step;
        self.y += self.aim.1 * step;
        let goal = self.point(0);
        self.aim = unit_to(self.x, self.y, goal.0, goal.1);
        if dist((self.x, self.y), goal) < speed / 4.0 {
            self.drop_oldest();
        }
    }

    /// `calculate_path_cr`: apunta donde esta la de delante.
    pub fn follow(&mut self, at: (f32, f32)) {
        if self.n as usize == POINTS {
            self.drop_oldest();
        }
        if self.n > 0 {
            self.len += dist(self.point(self.n as usize - 1), at);
        }
        self.path[(self.first as usize + self.n as usize) % POINTS] = at;
        self.n += 1;
    }
}
