//! Dibujos sueltos de un cuadro: sierras, fantasmas, resortes, proyectiles, tablas y efectos.
use super::ghosts::{ATTACK_LOOP, ATTACK_START, GhostStage, IDLE, IDLE_A};
use super::saws::{PER_SIDE, SawStage};
use super::view::{GhostClip, MAX_SPRITES, MouseSprite, SpriteKind};
use super::*;

const NONE: MouseSprite = MouseSprite {
    x: 0.0,
    y: 0.0,
    angle: 0.0,
    t: 0,
    kind: SpriteKind::None,
    state: 0,
    variant: 0,
    pink: false,
    flash: false,
    _pad: 0,
};

/// Los dibujos sueltos de un cuadro.
pub(super) struct Sheet {
    pub sprites: [MouseSprite; MAX_SPRITES],
    pub n: usize,
}

impl Sheet {
    pub(super) fn of(g: &MouseState) -> Sheet {
        let mut sheet = Sheet { sprites: [NONE; MAX_SPRITES], n: 0 };
        sheet.saws(g);
        sheet.ghosts(g);
        sheet.springs(g);
        sheet.shots(g);
        sheet.debris(g);
        sheet
    }

    fn put(&mut self, s: MouseSprite) {
        if self.n < MAX_SPRITES {
            self.sprites[self.n] = s;
            self.n += 1;
        }
    }

    fn saws(&mut self, g: &MouseState) {
        for (side, i) in (0..2).flat_map(|side| (0..PER_SIDE).map(move |i| (side, i))) {
            if let Some((x, y)) = g.saws.place(g.props(), side, i) {
                let (angle, hot) = g.saws.look(g.props(), side, i);
                let state = match g.saws.stage {
                    SawStage::Intro => 0,
                    _ if hot => 1,
                    _ => 2 * g.saws.warning(side, i) as u8,
                };
                let variant = (side * PER_SIDE + i) as u8;
                self.put(MouseSprite { x, y, angle, t: g.clock, kind: SpriteKind::Saw, state, variant, ..NONE });
            }
        }
    }

    fn ghosts(&mut self, g: &MouseState) {
        for gh in g.ghosts.list.iter().filter(|gh| gh.visible()) {
            let (clip, t) = match gh.stage {
                GhostStage::Intro | GhostStage::Unspawned => (GhostClip::Intro, gh.t),
                GhostStage::Idle if gh.t % IDLE < IDLE_A => (GhostClip::IdleA, gh.t % IDLE),
                GhostStage::Idle => (GhostClip::IdleB, gh.t % IDLE - IDLE_A),
                GhostStage::Attack if gh.t < ATTACK_START => (GhostClip::AttackStart, gh.t),
                GhostStage::Attack if gh.t < ATTACK_START + ATTACK_LOOP => (GhostClip::AttackLoop, gh.t - ATTACK_START),
                GhostStage::Attack => (GhostClip::Fire, gh.t - ATTACK_START - ATTACK_LOOP),
                GhostStage::Dying => (GhostClip::Death, gh.t),
            };
            let (x, y, angle, pink) = (gh.x, gh.y, gh.angle, gh.pink);
            let (state, variant, flash) = (clip as u8, (x < 0.0) as u8, gh.flash > 0);
            self.put(MouseSprite { x, y, angle, t, kind: SpriteKind::Ghost, state, variant, pink, flash, ..NONE });
        }
    }

    fn springs(&mut self, g: &MouseState) {
        for s in g.springs.iter().filter(|s| s.on()) {
            self.put(MouseSprite { x: s.x, y: s.y, t: s.t, kind: SpriteKind::Spring, state: s.clip as u8, ..NONE });
        }
    }

    fn shots(&mut self, g: &MouseState) {
        for c in g.cherries.active().iter().filter(|c| c.kind != 0) {
            let variant = (c.kind == shots::CHILD && c.vx > 0.0) as u8;
            self.put(MouseSprite {
                x: c.x,
                y: c.y,
                t: c.clock,
                kind: SpriteKind::Cherry,
                state: c.kind,
                variant,
                ..NONE
            });
        }
        for s in g.shots.active().iter().filter(|s| s.kind != 0) {
            let angle = crate::math::atan2f(s.vy, s.vx) * (180.0 / core::f32::consts::PI);
            let pink = s.kind == 2;
            let (kind, state, variant) = match s.tag {
                shots::CATAPULT => (SpriteKind::CatapultBall, 0, s.bounces),
                shots::GHOST_BALL => (SpriteKind::GhostBall, 0, pink as u8),
                // las dos mitades de una bola rosa son rosas, aunque solo una se parree
                _ => (SpriteKind::GhostBall, 1, s.bounces),
            };
            let t = (s.t * 60.0 + 0.5) as u16;
            self.put(MouseSprite { x: s.x, y: s.y, angle, t, kind, state, variant, pink, ..NONE });
        }
    }

    fn debris(&mut self, g: &MouseState) {
        for d in g.debris.active().iter().filter(|d| d.alive) {
            self.put(MouseSprite { x: d.x, y: d.y, t: d.t, kind: SpriteKind::Debris, variant: d.variant, ..NONE });
        }
        for f in g.fx.pool.active().iter().filter(|f| f.kind != FxKind::None) {
            let (state, variant) = (f.kind as u8, f.variant);
            self.put(MouseSprite { x: f.x, y: f.y, t: f.t, kind: SpriteKind::Fx, state, variant, ..NONE });
        }
    }
}
