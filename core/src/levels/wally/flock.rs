//! `enemies_cr` + `FlyingBirdLevelEnemy`: tandas de pajaritos que cruzan de derecha a izquierda. No disparan; el
//! ultimo de cada tanda es rosa y se parrea.
use super::*;

/// `EnemyRoot`: entran por x = 742, alternando y = 200 y -200 (o a la altura del jugador con `aim`).
const ROOT_X: f32 = 742.0;
const ROOT_Y: f32 = 200.0;
const DESPAWN_X: f32 = -740.0;
pub const HP: f32 = 8.0;
pub const R: f32 = 30.0;
/// Centro del collider respecto al `transform`.
pub const OFF_X: f32 = -15.0;
/// `Minion::tag`.
pub const PLAIN: u8 = 0;
pub const PINK: u8 = 1;

const SPEC: MinionSpec = {
    let mut s = MinionSpec::circle(R);
    s.hp = HP;
    s
};

#[derive(Clone, Copy, Default)]
pub struct FlockCtl {
    /// Pajaritos que faltan de la tanda en curso.
    left: u8,
    wait: f32,
    y: f32,
    /// La siguiente tanda sin `aim` sale arriba.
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
                c.top = !c.top;
                if c.top { ROOT_Y } else { -ROOT_Y }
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
