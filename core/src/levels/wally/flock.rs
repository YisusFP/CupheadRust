//! `enemies_cr` + `FlyingBirdLevelEnemy`: tandas de pajaritos que cruzan de derecha a izquierda. No disparan; el
//! ultimo de cada tanda es rosa y se parrea.
use super::*;

/// `EnemyRoot`: entran por x = 737, alternando y = -200 y 200 (primero abajo) (o a la altura del jugador con `aim`).
const ROOT_X: f32 = 737.0;
const ROOT_Y: f32 = 200.0;
const DESPAWN_X: f32 = -740.0;
pub const HP: f32 = 8.0;
pub const R: f32 = 30.0;
/// Centro del collider respecto al `transform`: fijo en x, sube y baja en y (40 cuadros).
const OFF_X: f32 = -15.0;
const BOB: [i8; 40] = [
    32, 35, 37, 40, 41, 43, 44, 45, 45, 45, 44, 43, 41, 40, 38, 35, 33, 30, 27, 24, 21, 18, 15, 12, 9, 6, 4, 1, 0, 0,
    0, 3, 6, 9, 12, 15, 19, 22, 25, 29,
];
/// Cuadro de la tabla en el que nace.
const BOB_START: u32 = 31;
/// `Minion::tag`.
pub const PLAIN: u8 = 0;
pub const PINK: u8 = 1;

const SPEC: MinionSpec = {
    let mut s = MinionSpec::circle(R);
    s.hp = HP;
    s
};

/// Centro del collider de un pajarito (`Minion::t` = edad).
/// El pajaro rosa (`flappy_bird_fly_pink`) casi no sube/baja en su sprite (centro visual ~+14 px).
pub fn center(b: &Minion) -> (f32, f32) {
    if b.tag == PINK {
        return (b.x + OFF_X, b.y + 14.0);
    }
    let i = ((b.t * 60.0 + 0.5) as u32 + BOB_START) as usize % BOB.len();
    (b.x + OFF_X, b.y + f32::from(BOB[i]))
}

#[derive(Clone, Copy, Default)]
pub struct FlockCtl {
    /// Pajaritos que faltan de la tanda en curso.
    left: u8,
    wait: f32,
    y: f32,
    /// La siguiente tanda sin `aim` sale arriba (la primera, abajo).
    top: bool,
    /// Ya paso la primera pausa entre tandas.
    rested: bool,
}

impl WallyState {
    pub(super) fn step_flock(&mut self, player: (f32, f32), dt: f32) {
        let p = self.props().flock[self.state_id()];
        for b in self.birds.active_mut().iter_mut().filter(|b| b.alive) {
            b.tick(dt);
            b.x -= (if b.vy > 0.0 { b.vy } else { p.speed }) * dt;
            b.alive = b.x > DESPAWN_X;
        }
        self.birds.trim();
        let c = &mut self.flock;
        if p.count == 0 {
            (c.left, c.wait, c.rested) = (0, 0.0, false);
            return;
        }
        if !expired(&mut c.wait, dt) {
            return;
        }
        if c.left == 0 {
            c.y = if p.aim {
                player.1
            } else {
                let y = if c.top { ROOT_Y } else { -ROOT_Y };
                c.top = !c.top;
                y
            };
            c.left = p.count;
            c.wait = uwait(p.delay);
            return;
        }
        c.left -= 1;
        let tag = if c.left == 0 { PINK } else { PLAIN };
        let y = c.y;
        c.wait = if c.left > 0 {
            uwait(p.delay)
        } else if core::mem::replace(&mut c.rested, true) {
            uwait(p.group_delay)
        } else {
            uwait(p.first_group_delay)
        };
        let mut bird = Minion::spawn(&SPEC, tag, (0.0, 0.0));
        (bird.x, bird.y, bird.vy) = (ROOT_X, y, p.speed);
        self.birds.add(bird);
    }
}
