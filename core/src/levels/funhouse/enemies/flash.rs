//! HitFlash.flash_cr: 0.0416 s encendido y 0.0832 s apagado mientras queden 0.1 s desde el ultimo golpe.

const ON: f32 = 0.0416;
const CYCLE: f32 = 0.0416 + 0.0832;
const HOLD: f32 = 0.1;
const N: usize = 6;

/// Blanco golpeado (`T_*`, indice).
#[derive(Clone, Copy, Default)]
struct Hit {
    kind: u8,
    idx: u8,
    hold: f32,
    t: f32,
}

#[derive(Clone, Copy, Default)]
pub struct Flashes {
    list: [Hit; N],
}

impl Flashes {
    pub fn hit(&mut self, kind: u8, idx: u8) {
        if let Some(h) = self.list.iter_mut().find(|h| h.kind == kind && h.idx == idx) {
            h.hold = HOLD;
        } else if let Some(h) = self.list.iter_mut().find(|h| h.kind == 0) {
            *h = Hit { kind, idx, hold: HOLD, t: 0.0 };
        }
    }

    pub fn lit(&self, kind: u8, idx: usize) -> bool {
        self.list.iter().any(|h| h.kind == kind && h.idx as usize == idx && h.t < ON)
    }

    pub fn update(&mut self, dt: f32) {
        for h in self.list.iter_mut().filter(|h| h.kind != 0) {
            h.hold -= dt;
            h.t += dt;
            if h.t >= CYCLE {
                h.t = 0.0;
                if h.hold <= 0.0 {
                    h.kind = 0;
                }
            }
        }
    }
}
