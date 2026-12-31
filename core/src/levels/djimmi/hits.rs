//! Colisiones: objetivo del jefe segun la etapa, peligros contra la caja del avion, parry y muerte por contacto.
use super::consts::*;
use super::shots::{T_GEM, T_GEM_BIG, T_SKULL, T_SPREAD};
use super::state::*;
use super::{coffin, giant, pillars};
use crate::levels::common::{box_box, circle_box, obb_box};
use crate::plane::PARRY_RADIUS;

/// Caja (centro, semiejes).
pub type Rect = (f32, f32, f32, f32);

fn at(x: f32, y: f32, b: (f32, f32, f32, f32)) -> Rect {
    (x + b.0, y + b.1, b.2, b.3)
}

/// Collider del jefe que recibe balas en esta etapa (`None` = no hay a quien darle).
pub fn boss_box(g: &DjimmiState) -> Option<Rect> {
    if g.life.dead {
        return None;
    }
    match g.stage {
        Stage::Intro | Stage::Treasure | Stage::TreasureExit => Some(at(g.bx, g.by, BOX_CHEST)),
        Stage::Coffin if g.coffin.open => {
            let intro_t = g.st - 1.0 - COFFIN_OPEN;
            // Primeros 2 cuadros de Goop::In aun estan ocultos detras de la tapa del sarcofago.
            if intro_t < 2.0 / 24.0 {
                return None;
            }
            let (x, y) = coffin::goop_at(&g.coffin);
            if intro_t < GOOP_INTRO {
                // Embestida al salir del sarcofago (cuadros 2..20): sigue la cabeza visible hacia la izquierda.
                let k = ((intro_t - 2.0 / 24.0) / (GOOP_INTRO - 2.0 / 24.0)).clamp(0.0, 1.0);
                let lunge = crate::math::sinf(k * core::f32::consts::PI);
                Some(at(x, y, (145.0 - 155.0 * lunge, 36.9, 145.0, 110.0)))
            } else {
                let atk_lunge = if g.coffin.attack_t >= 0.25 && g.coffin.attack_t <= 0.85 {
                    let k = (g.coffin.attack_t - 0.25) / 0.60;
                    crate::math::sinf(k * core::f32::consts::PI) * 95.0
                } else {
                    0.0
                };
                Some(at(x, y, (155.0 - atk_lunge, 36.9, 155.0, 105.0)))
            }
        }
        Stage::Morph if !g.skipped => Some(at(g.bx, g.by, morph_box(g.st))),
        Stage::Marionette => Some(at(g.bx, g.by, BOX_MARIONETTE)),
        // Steam 213639/214623: sigue recibiendo daño mientras sube la marioneta y al entrar el gigante.
        Stage::GiantIntro if g.st < 100.0 && !g.skipped => Some(at(g.bx, g.by, BOX_MARIONETTE)),
        Stage::GiantIntro if g.st >= 100.7 => Some(at(g.bx, g.by, BOX_GIANT)),
        Stage::Giant => Some(at(g.bx, g.by, BOX_GIANT)),
        _ => None,
    }
}

/// La caja que mueven los clips de la hipnosis, la transformacion y la entrada de la marioneta.
fn morph_box(st: f32) -> Rect {
    match (st - SCAN_TIME) / super::anim::F {
        f if f < 0.0 => BOX_HEADROLL,
        f if f < 19.0 => (BOX_HEADROLL.0, BOX_HEADROLL.1, BOX_HEADROLL.2, 170.0),
        f if f < 24.0 => (0.0, 100.0, 75.0, 200.0),
        f if f < 74.0 => BOX_MORPH,
        f if f < 92.0 => {
            // se encoge hasta convertirse en el bulto del que sale la marioneta
            let k = ((f - 74.0) / 13.0).min(1.0);
            (0.0, 140.0 - 40.0 * (2.0 * k).min(1.0), if k < 0.7 { 75.0 } else { 100.0 }, 225.0 - 125.0 * k)
        }
        _ => BOX_MARIONETTE,
    }
}

pub fn mummy_box(m: &Mummy) -> Rect {
    at(m.m.x, m.m.y, MUMMY_BOX)
}

/// El titere pequeño recibe balas cuando termina su entrada.
pub fn tiny_box(g: &DjimmiState) -> Option<Rect> {
    let m = g.tiny;
    (m.on && (1..4).contains(&m.stage)).then_some(at(m.x, m.y, TINY_BOX))
}

fn overlaps(a: Rect, b: Rect) -> bool {
    box_box(a.0, a.1, a.2, a.3, b.0, b.1, b.2, b.3)
}

fn circle(x: f32, y: f32, r: f32, b: Rect) -> bool {
    circle_box(x, y, r, b.0, b.1, b.2, b.3)
}

fn rotated(x: f32, y: f32, hw: f32, hh: f32, ang: f32, b: Rect) -> bool {
    obb_box(x, y, hw, hh, ang, b.0, b.1, b.2, b.3)
}

fn shot_touches(s: &crate::levels::common::Proj, b: Rect) -> bool {
    if s.kind == 0 {
        return false;
    }
    match s.tag {
        T_SKULL => overlaps(at(s.x, s.y, SKULL_BOX), b),
        T_SPREAD => overlaps((s.x, s.y, SPREAD_HALF.0, SPREAD_HALF.1), b),
        T_GEM | T_GEM_BIG => {
            let (x, y) = gem_center(s);
            circle(x, y, s.r, b)
        }
        _ => circle(s.x, s.y, s.r, b),
    }
}

/// Centro del collider de una joya (el desfase gira con su velocidad).
pub fn gem_center(s: &crate::levels::common::Proj) -> (f32, f32) {
    let (_, ox, oy) = GEM_SHAPES[s.bounces as usize % GEM_SHAPES.len()];
    let (dx, dy) = crate::levels::proj::rotate(ox, oy, crate::levels::proj::angle_of(s.vx, s.vy));
    (s.x + dx, s.y + dy)
}

fn sword_touches(s: &Sword, b: Rect) -> bool {
    let (dx, dy) = crate::levels::proj::rotate(SWORD_BOX.0, SWORD_BOX.1, s.angle.to_degrees());
    s.on && rotated(s.x + dx, s.y + dy, SWORD_BOX.2, SWORD_BOX.3, s.angle, b)
}

fn column_touches(c: &Column, b: Rect) -> bool {
    if !c.on {
        return false;
    }
    let block = (0..5).any(|l| {
        let (x, y) = pillars::block_at(c, l);
        pillars::block_alive(c, l) && overlaps((x, y, BLOCK_HALF.0, BLOCK_HALF.1), b)
    });
    block || (c.ball && circle(c.x + c.bx, c.by, BALL_R, b))
}

/// Interseccion exacta entre la caja `b` y el triangulo `PolygonCollider2D` de la piramide.
pub fn pyramid_blocks(g: &DjimmiState, b: Rect) -> bool {
    if !giant::pyramids_solid(g) {
        return false;
    }
    let (ox, y_bot, y_top, base_hw) = PYRAMID_TRI;
    let (b_bot, b_top) = (b.1 - b.3, b.1 + b.3);
    g.pyramids.iter().any(|py| {
        if b_top < py.y + y_bot || b_bot > py.y + y_top {
            return false;
        }
        let y_lo = b_bot.max(py.y + y_bot);
        let tri_hw = base_hw * (py.y + y_top - y_lo) / (y_top - y_bot);
        (b.0 - (py.x + ox)).abs() <= b.2 + tri_hw
    })
}

fn pyramid_touches(g: &DjimmiState, b: Rect) -> bool {
    if g.orbit_t < 0.0 {
        return false;
    }
    let p = g.props;
    g.pyramids.iter().any(|y| {
        let body = giant::pyramids_solid(g) && overlaps(at(y.x, y.y, PYRAMID_BOX), b);
        let beam = y.beams.iter().enumerate().any(|(arm, beam)| {
            let spec = giant::beam_spec(p.pyramid_warning, p.beam_time, arm);
            beam.pose(&spec, (y.x, y.y)).is_some_and(|q| q.hits_box(b.0, b.1, b.2, b.3))
        });
        body || beam
    })
}

/// El avion (caja `b`) toca algo que lo daña.
pub fn hits_player(g: &DjimmiState, b: Rect) -> bool {
    if g.stage == Stage::Dead {
        return g.shots.active().iter().any(|s| shot_touches(s, b));
    }
    let coffin_up = matches!(g.stage, Stage::Coffin | Stage::CoffinExit);
    boss_box(g).is_some_and(|r| overlaps(r, b))
        || (coffin_up && overlaps(at(g.coffin.x, g.coffin.y, TOMB_BOX), b))
        || g.shots.active().iter().any(|s| shot_touches(s, b))
        || g.swords.active().iter().any(|s| sword_touches(s, b))
        || g.sphinxes.active().iter().any(|s| s.on && overlaps((s.x, s.y + 8.4, SPHINX_HALF.0, SPHINX_HALF.1), b))
        || g.halves.active().iter().any(|h| h.on && overlaps((h.x, h.y + 7.0, HALF_HALF.0, HALF_HALF.1), b))
        || g.columns.active().iter().any(|c| column_touches(c, b))
        || g.mummies.active().iter().any(|m| m.m.alive && m.m.x < g.coffin.x + 115.0 && overlaps(mummy_box(m), b))
        || (g.hat.on && circle(g.hat.x, g.hat.y, HAT_R, b))
        || (g.tiny.on && g.tiny.stage < 4 && overlaps(at(g.tiny.x, g.tiny.y, TINY_BOX), b))
        || g.rings.active().iter().any(|r| {
            r.on && r.x > -720.0 && r.y.abs() < 440.0 && rotated(r.x, r.y, RING_HALF.0, RING_HALF.1, r.angle, b)
        })
        || pyramid_touches(g, b)
}

/// Los proyectiles que tocan al avion mueren (tambien con el avion invulnerable).
pub fn contact_deaths(g: &mut DjimmiState, b: Rect) {
    for s in g.shots.active_mut() {
        if shot_touches(s, b) && s.tag != T_SKULL {
            s.kind = 0;
        }
    }
    for s in g.swords.active_mut() {
        if sword_touches(s, b) {
            s.on = false;
        }
    }
}

/// Destruye el primer objeto rosa que toque el circulo del parry centrado en el avion.
pub fn try_parry(g: &mut DjimmiState) -> bool {
    let (x, y, r) = (g.rig.plane.motor.x, g.rig.plane.motor.y, PARRY_RADIUS);
    let near = |ox: f32, oy: f32, or: f32| (ox - x) * (ox - x) + (oy - y) * (oy - y) <= (r + or) * (r + or);
    if let Some(s) = g.shots.active_mut().iter_mut().find(|s| s.kind == 2 && near(s.x, s.y, s.r)) {
        s.kind = 0;
        return true;
    }
    if let Some(s) = g.swords.active_mut().iter_mut().find(|s| s.on && s.pink && near(s.x, s.y, SWORD_BOX.2)) {
        s.on = false;
        return true;
    }
    let mummy = g.mummies.active_mut().iter_mut().find(|m| m.m.alive && m.pink && near(m.m.x, m.m.y, MUMMY_BOX.3));
    if let Some(m) = mummy {
        m.m.alive = false;
        return true;
    }
    false
}
