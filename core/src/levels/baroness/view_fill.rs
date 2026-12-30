//! Las piezas de `BaronessView`: lo que se mueve suelto por la arena.
use super::super::boss::flash_lit;
use super::candy_corn::mini_box;
use super::jawbreaker::MINI_RADIUS;
use super::shots::{self, GUMBALL, SPLASH};
use super::view::{BaronessPiece, BaronessView, MAX_PIECES, PieceKind as K};
use super::*;

/// Lo que se sabe de una pieza ademas de su caja.
#[derive(Clone, Copy, Default)]
struct Extra {
    variant: u8,
    t: f32,
    vel: (f32, f32),
    pink: bool,
    lit: bool,
}

fn extra(variant: u8, t: f32) -> Extra {
    Extra { variant, t, ..Extra::default() }
}

impl BaronessView {
    fn push(&mut self, kind: K, b: PlacedBox, e: Extra) {
        let n = self.n_pieces as usize;
        if n >= MAX_PIECES {
            return;
        }
        let (half_w, half_h) = match b.shape {
            Shape::Box { hw, hh } => (hw, hh),
            Shape::Circle { r } => (r, r),
        };
        let (x, y, vx, vy) = (b.x, b.y, e.vel.0, e.vel.1);
        let (t, variant, pink, lit) = (e.t, e.variant, e.pink, e.lit);
        self.pieces[n] = BaronessPiece { x, y, half_w, half_h, t, vx, vy, kind, variant, lit, pink };
        self.n_pieces += 1;
    }

    fn point(&mut self, kind: K, x: f32, y: f32, e: Extra) {
        self.push(kind, boxes::ball(x, y, 0.0, HitRole::Hurt), e);
    }

    pub(super) fn fill(&mut self, g: &BaronessState) {
        let top = g.platform.top_y();
        let deck = boxes::rect(g.platform.x, top - 22.0, 184.67, 44.0, HitRole::Hurt);
        let speed = g.platform.delta().0 * 60.0;
        self.push(K::Platform, deck, Extra { vel: (speed, 0.0), ..Extra::default() });
        if g.baroness.popped() {
            let lit = flash_lit(g.baroness.flash);
            self.push(K::Baroness, boxes::head_box(), Extra { lit, ..extra(0, g.baroness.t) });
        }
        if matches!(g.stage, Stage::ChaseIntro | Stage::Chase) {
            self.push(K::ChaseBaroness, boxes::chase_hurt_box(), extra(0, g.chase.t));
            self.push(K::CastleWall, boxes::castle_wall_box(), extra(0, g.chase.t));
        }
        if g.husk.id != 0 {
            let lit = flash_lit(g.husk.flash);
            self.point(K::Husk, g.husk.x, g.husk.y, Extra { lit, ..extra(g.husk.id, g.husk.t) });
        }
        for b in g.boss_boxes().as_slice() {
            self.push(K::Mini, *b, extra(g.boss.id(), 0.0));
        }
        self.fill_minis(g);
        for m in g.corn.active().iter().filter(|m| m.alive) {
            let up = (0.0, g.props().candy.mini_speed);
            let e = Extra { vel: up, t: m.t, variant: m.tag, lit: flash_lit(m.flash), ..Extra::default() };
            self.push(K::MiniCandyCorn, mini_box(m), e);
        }
        for b in g.beans.active().iter().filter(|b| b.alive) {
            let run = (-g.props().beans.speed, 0.0);
            let e = Extra { vel: run, t: b.t, pink: b.pink, lit: flash_lit(b.flash), ..Extra::default() };
            self.push(K::Jellybean, b.shape(), e);
        }
        for p in g.shots.active() {
            self.fill_shot(p);
        }
        for h in g.heads.active().iter().filter(|h| h.alive) {
            self.push(K::TossedHead, h.shape(), extra(0, g.clock));
        }
        if let Some(b) = g.chase.mint() {
            let speed = g.props().peppermint_speed;
            let t = (EMERGE.0 - g.chase.mint_x) / speed;
            self.push(K::Peppermint, b, Extra { vel: (-speed, 0.0), t, pink: true, ..Extra::default() });
        }
        for f in g.fx.active().iter().filter(|f| f.kind != fx::FxKind::None) {
            self.point(K::Fx, f.x, f.y, Extra { vel: (f.vx, 0.0), ..extra(f.kind as u8, f.t) });
            if let Some(p) = self.pieces.get_mut(self.n_pieces as usize - 1) {
                p.half_w = f.variant as f32;
                // `Effect.randomRotation`, sin gastar azar de la pelea
                p.half_h = ((f.x.to_bits() ^ f.y.to_bits()) >> 6) as u16 as f32 * (360.0 / 65536.0);
            }
        }
    }

    fn fill_minis(&mut self, g: &BaronessState) {
        if let Mini::Jaw(j) = &g.boss {
            for (i, (x, y)) in j.minis().enumerate() {
                let f = j.facing[i];
                let variant = (i as u8 % 2) | ((f.turning as u8) << 1) | (((f.face < 0.0) as u8) << 2);
                let at = boxes::ball(x, y, MINI_RADIUS, HitRole::Hazard);
                self.push(K::MiniJawbreaker, at, extra(variant, f.t));
            }
        }
        for (i, s) in g.stopped.iter().enumerate() {
            let variant = (i as u8 % 2) | (((s.face < 0.0) as u8) << 2);
            let at = boxes::ball(s.x, s.y, MINI_RADIUS, HitRole::Hazard);
            if s.left > 0.0 {
                self.push(K::MiniJawbreaker, at, extra(variant, 0.0));
            } else if let Some(t) = s.dying() {
                self.push(K::DyingMini, at, extra(variant, t));
            }
        }
    }

    fn fill_shot(&mut self, p: &Proj) {
        // la salpicadura se ve antes y despues de lastimar
        if p.tag == SPLASH && p.kind != 0 && p.t >= 0.0 {
            let variant = p.bounces | (((p.vx < 0.0) as u8) << 2);
            self.point(K::Splash, p.x, p.y, extra(variant, p.t));
            return;
        }
        let Some(mut b) = shots::shape(p) else { return };
        let (kind, variant) = match p.tag {
            GUMBALL => (K::Gumball, p.bounces),
            SPLASH => return,
            tag => {
                // `x`/`y` es el origen del racimo: los sprites traen la orbita en su pivote
                (b.x, b.y) = (p.x, p.y);
                (K::Bunch, tag)
            }
        };
        let lit = shots::destructible(p) && p.bounces > 0;
        self.push(kind, b, Extra { variant, t: p.t, vel: (p.vx, p.vy), pink: p.kind == 2, lit });
    }
}
