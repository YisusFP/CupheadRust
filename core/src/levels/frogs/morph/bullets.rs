// Monedas y balas de la tragamonedas (FrogsLevelMorphedCoin / FrogsLevelMorphedSlotBullet)
// Moviemiento de AbstractFrogsLevelSlotBullet (x_cr / y_cr en WaitForFixedUpdate) y de cada figura.
use super::*;

#[derive(Clone, Copy, Default, Debug)]
pub struct Coin {
    pub alive: bool,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
}

#[derive(Clone, Copy, Default, Debug)]
pub struct SlotBullet {
    pub alive: bool,
    pub kind: u8,
    pub x: f32,
    pub y: f32,
    pub(super) y0: f32,
    pub(super) t: f32,
    pub speed: f32,
    pub up: bool,       // bison: llama hacia arriba
    pub big: bool,      // bison: llama grande activa
    pub big_t: f32,     // bison: segundos desde el trigger Big (-1 = aun chica)
    pub flame_on: bool, // bison: la llama ya hace dano
    pub ball_off: f32,  // tigre: altura de la bola sobre la base
    pub oni_parry_h: f32,
    pub oni_flame_h: f32,
}

impl SlotBullet {
    /// Segundos de vida de la plataforma.
    pub fn age(&self) -> f32 {
        self.t
    }

    pub(super) fn spawn(kind: u8, speed: f32, up: bool) -> SlotBullet {
        SlotBullet {
            alive: true,
            kind,
            x: BULLET_ROOT.0 - speed * super::super::sched::UNITY_DT,
            y: BULLET_ROOT.1,
            y0: BULLET_ROOT.1,
            t: super::super::sched::UNITY_DT,
            speed,
            up,
            oni_parry_h: DEMON.parry_height,
            oni_flame_h: DEMON.flame_height,
            big_t: -1.0,
            ..Default::default()
        }
    }

    pub(super) fn step(&mut self, dt: f32, px: f32) {
        self.x -= self.speed * dt;
        let (ty, tt) = if self.kind == MODE_BISON { (-60.0, 2.0) } else { (GROUND_Y + 50.0, 0.45) };
        if self.t >= 0.0 && self.t < tt {
            let v = (self.t / tt).min(1.0);
            self.y = if self.kind == MODE_BISON {
                ease_out_elastic(self.y0, ty, v)
            } else {
                ease_out_bounce(self.y0, ty, v)
            };
        }
        match self.kind {
            MODE_TIGER => {
                let c = self.t % 1.0;
                self.ball_off = if c < 0.5 {
                    ease_out_sine(0.0, 500.0, c / 0.5)
                } else {
                    ease_in_sine(500.0, 0.0, (c - 0.5) / 0.5)
                };
            }
            MODE_BISON => {
                if self.t >= 0.1 {
                    self.flame_on = true;
                }
                if !self.big && self.t >= 0.05 && self.x - px <= MORPH.bison_big_x {
                    self.big = true;
                    self.flame_on = true;
                    self.big_t = 0.0;
                } else if self.big {
                    self.big_t += dt;
                }
            }
            _ => {}
        }
        self.t += dt;
        if self.x < -1280.0 {
            self.alive = false;
        }
    }
}
