//! Djimmi gigante (genie_intro_cr, attack_cr, gem_stone_cr, ring_cr), FlyingGenieLevelPyramid y el titere
//! pequeño de la ruta secreta (FlyingGenieLevelTinyMarionette).
use super::anim::{GIANT_IDLE_AT, giant_age};
use super::anim_props::TINY_DEATH;
use super::consts::*;
use super::shots::{self, T_TINY};
use super::state::*;
use crate::levels::beam::{Beam, BeamAnchor, BeamSpec};
use crate::levels::common::{Cue, Orbit, Path, rand_bool};
use crate::levels::platform::Ease;
use crate::levels::proj::rotate;
use crate::levels::script::nums;
use crate::math::floorf;

/// EndMarionette: la marioneta muere y sube; el sombrero huye.
pub fn start_intro(g: &mut DjimmiState) {
    g.hat.leaving = true;
    g.enter(Stage::GiantIntro);
}

/// Ruta secreta: DealDamageToNextNamedState + DealDamage(transitionDamage, negativo = cura).
pub fn skip_marionette(g: &mut DjimmiState) {
    let p = g.props;
    let giant = p.thresholds.last().copied().unwrap_or(0.0);
    g.life.hp = giant * g.life.max_hp - p.transition_damage;
    g.life.phase = 3;
    g.enter(Stage::PuppetLeave);
}

/// `EaseUtils.easeInSine` (`platform::Ease::InSine`).
fn in_sine(k: f32) -> f32 {
    Ease::InSine.apply(k.clamp(0.0, 1.0))
}

/// move_up_puppet_cr: sube (0.8 s), baja (0.5 s), sube del todo (0.4 s) y suelta al pequeño.
pub fn puppet_leave(g: &mut DjimmiState) {
    let t = g.st;
    let mix = |a: f32, b: f32, k: f32| a + (b - a) * k.clamp(0.0, 1.0);
    g.by = if t < 0.8 {
        mix(MORPH_POS.1, 410.0, Ease::OutSine.apply(t / 0.8))
    } else if t < 1.3 {
        mix(410.0, 300.0, in_sine((t - 0.8) / 0.5))
    } else {
        mix(300.0, PUPPET_TOP, Ease::InOutSine.apply(((t - 1.3) / 0.4).min(1.0)))
    };
    if t >= PUPPET_RISE {
        let (x, y) = (g.bx + TINY_OFFSET.0, PUPPET_TOP + TINY_OFFSET.1);
        let cue = super::marionette::tiny_cue(g);
        // empieza apuntando abajo (270 grados) o arriba (90)
        let aim = if rand_bool(&mut g.rng) { 6 } else { 2 };
        g.tiny = Tiny { on: true, x, y, sx: x, sy: y, hp: g.props.mini_hp, aim, cue, ..Default::default() };
        g.enter(Stage::GiantIntro);
    }
}

/// Espera 1 s, sale por arriba, espera 0.7 s, entra por la derecha (1 s) y crea las piramides.
pub fn intro(g: &mut DjimmiState, dt: f32) {
    let prev = g.st - dt;
    if g.st < 1.0 {
        return;
    }
    if g.by < PULL_TOP && g.bx < GIANT_ROOT.0 + 500.0 && g.st < 100.0 {
        g.by += PULL_SPEED * dt;
        return;
    }
    if g.st < 100.0 {
        g.st = 100.0;
        (g.bx, g.by) = (GIANT_OFF_X, GIANT_ROOT.1);
        return;
    }
    if g.st < 100.7 {
        return;
    }
    let k = (g.st - 100.7).min(1.0);
    g.bx = GIANT_OFF_X + (GIANT_ROOT.0 - GIANT_OFF_X) * k;
    if prev < 101.7 && g.st >= 101.7 {
        start(g);
    }
}

fn start(g: &mut DjimmiState) {
    let p = g.props;
    (g.bx, g.by) = GIANT_ROOT;
    g.enter(Stage::Giant);
    g.orbit_t = 0.0;
    g.pyramids = [Pyramid { off_t: PYRAMID_CLOSE, ..Default::default() }; N_PYRAMIDS];
    g.cue_pyr_delay = Cue::start(p.pyramid_delays, &mut g.rng);
    g.cue_pyr_attack = Cue::start(p.pyramid_attacks, &mut g.rng);
    g.pyr_wait = first_delay(g);
    g.cue_ring = Cue::start(p.ring_delays, &mut g.rng);
    g.ring_wait = p.ring_warning;
    g.ring_t = -1.0;
}

fn first_delay(g: &mut DjimmiState) -> f32 {
    PYRAMID_FADE * 0.5 + g.cue_pyr_delay.next_num(g.props.pyramid_delays)
}

/// Rayo `arm` de una piramide: aviso (apertura + warning + arranque) y luego activo.
pub fn beam_spec(warning: f32, active: f32, arm: usize) -> BeamSpec {
    let (ox, oy, angle) = BEAM_ARMS[arm];
    BeamSpec {
        ox,
        oy,
        angle,
        length: BEAM_LENGTH,
        width: BEAM_WIDTH,
        // 0.15 s del arranque visual del rayo van al aviso para que no dañe antes de extenderse.
        telegraph_secs: PYRAMID_OPEN + warning + PYRAMID_SHOOT_START + 0.15,
        active_secs: 0.10 + active,
        anchor: BeamAnchor::Boss,
        ..BeamSpec::NONE
    }
}

pub fn step(g: &mut DjimmiState, player: (f32, f32), dt: f32) {
    // las manos entran y salen; recien entonces empieza el ojo
    if g.st >= HANDS_LEN {
        eye(g, player, dt);
    }
    let p = g.props;
    let busy = g.pyramids.iter().any(|y| y.beams.iter().any(|b| b.on));
    if busy {
        return;
    }
    g.pyr_wait -= dt;
    if g.pyr_wait > 0.0 {
        return;
    }
    for v in nums(g.cue_pyr_attack.next(p.pyramid_attacks)) {
        let i = (v as usize).clamp(1, N_PYRAMIDS) - 1;
        for (arm, b) in g.pyramids[i].beams.iter_mut().enumerate() {
            let spec = beam_spec(p.pyramid_warning, p.beam_time, arm);
            *b = Beam::start(&spec, (g.pyramids[i].x, g.pyramids[i].y), player);
        }
    }
    g.pyr_wait = g.cue_pyr_delay.next_num(p.pyramid_delays);
}

fn eye(g: &mut DjimmiState, player: (f32, f32), dt: f32) {
    let p = g.props;
    if g.ring_t < 0.0 {
        g.ring_wait -= dt;
        // el disparador espera a que cierre la vuelta de `genie_giant_idle`
        let loops = |t: f32| floorf((t - GIANT_IDLE_AT) / GIANT_LOOP + 1e-3);
        let age = giant_age(g);
        if g.ring_wait <= 0.0 && loops(age) > loops(age - dt) {
            g.ring_t = 0.0;
        }
        return;
    }
    let prev = g.ring_t;
    g.ring_t += dt;
    if prev < RING_EVENT && g.ring_t >= RING_EVENT {
        let (x, y) = EYE_WORLD;
        let (ux, uy) = crate::levels::proj::unit_to(x, y, player.0, player.1);
        let angle = crate::math::atan2f(uy, ux);
        let (vx, vy) = (ux * p.ring_speed, uy * p.ring_speed);
        g.rings.add(Ring { on: true, x, y, vx, vy, angle, ..Default::default() });
    }
    if g.ring_t >= RING_ANIM {
        g.ring_t = -1.0;
        g.ring_wait = g.cue_ring.next_num(p.ring_delays) + p.ring_warning;
    }
}

/// `gemStone.position` en la escena.
pub const EYE_WORLD: (f32, f32) = (EYE.0 + GIANT_ROOT.0, EYE.1);

pub fn update_objects(g: &mut DjimmiState, dt: f32) {
    let p = g.props;
    for r in g.rings.active_mut().iter_mut().filter(|r| r.on) {
        r.x += r.vx * dt;
        r.y += r.vy * dt;
        let drops = |t: f32| floorf(t / RING_DROP);
        let before = drops(r.t);
        r.t += dt;
        if drops(r.t) > before {
            (r.drop, r.dx, r.dy) = (true, r.x, r.y);
        }
        // hasta que la ultima piedra que se vio termina de borrarse
        r.on = !shots::offscreen(r.x - r.vx * RING_FADE, r.y - r.vy * RING_FADE);
    }
    g.rings.trim();
    if g.orbit_t >= 0.0 {
        g.orbit_t += dt;
        orbit(g);
        for y in g.pyramids.iter_mut() {
            y.off_t = if y.beams[0].on { 0.0 } else { y.off_t + dt };
            for (arm, b) in y.beams.iter_mut().enumerate() {
                b.step(&beam_spec(p.pyramid_warning, p.beam_time, arm), dt);
            }
        }
    }
    tiny(g, dt);
}

/// PathMovement: pivot + (+-sin a, cos a) * radio; `Orbit` mide desde la derecha, de ahi el 90.
pub fn orbit(g: &mut DjimmiState) {
    let p = g.props;
    let period = core::f32::consts::TAU / p.pyramid_speed;
    for (i, y) in g.pyramids.iter_mut().enumerate() {
        let start = 120.0 * i as f32;
        let (period, phase) = if g.clockwise { (-period, 90.0 - start) } else { (period, 90.0 + start) };
        let o = Orbit::circle(PYRAMID_PIVOT.0, PYRAMID_PIVOT.1, p.pyramid_radius, period).with_phase(phase);
        (y.x, y.y) = o.at(g.orbit_t);
    }
}

/// Las piramides solo tocan y disparan cuando terminan de aparecer.
pub fn pyramids_solid(g: &DjimmiState) -> bool {
    g.orbit_t >= PYRAMID_FADE
}

fn tiny(g: &mut DjimmiState, dt: f32) {
    let p = g.props;
    let mut m = g.tiny;
    if !m.on {
        return;
    }
    m.t += dt;
    m.flash = (m.flash - dt).max(0.0);
    let end = (PYRAMID_PIVOT.0 + TINY_STOP.0, PYRAMID_PIVOT.1 + TINY_STOP.1);
    match m.stage {
        // Puppet_Intro
        0 => {
            m.y = m.sy + TINY_BOUNCE.0 * Ease::OutBounce.apply((m.t / TINY_BOUNCE.1).min(1.0));
            if m.t >= TINY_INTRO + 0.5 {
                (m.stage, m.t, m.sy) = (1, 0.0, m.y);
            }
        }
        1 => {
            let k = in_sine((m.t / p.mini_move_time).min(1.0));
            m.x = m.sx + (end.0 - m.sx) * k;
            m.y = m.sy + (end.1 - m.sy) * k;
            if m.t >= p.mini_move_time + 1.0 {
                (m.stage, m.t) = (2, -TINY_WARNING);
            }
        }
        2 if m.t >= p.mini_shoot_delay + TINY_LAG => (m.stage, m.t) = (3, 0.0),
        3 => {
            if m.t - dt < TINY_EVENT && m.t >= TINY_EVENT {
                tiny_shot(g, &mut m);
            }
            // el siguiente disparo cuenta desde este disparador, no desde el final del clip
            if m.t >= p.mini_shoot_delay + TINY_LAG - 0.001 {
                m.t = 0.0;
            }
        }
        // muerto: `Death_Start`, se hunde y sale por arriba
        4 => {
            let legs = (m.t - TINY_DEATH).max(0.0) / TINY_EXIT_LEG;
            let low = m.sy - TINY_SINK;
            m.y = if legs < 1.0 {
                m.sy - TINY_SINK * in_sine(legs)
            } else {
                low + (TINY_EXIT_Y - low) * in_sine(legs - 1.0)
            };
            m.on = legs < 2.0;
        }
        _ => {}
    }
    g.tiny = m;
}

/// `Die`: por falta de vida o porque cayo el jefe.
pub fn tiny_dies(g: &mut DjimmiState) {
    let m = &mut g.tiny;
    if m.on && m.stage < 4 {
        (m.stage, m.t, m.sy) = (4, 0.0, m.y);
    }
}

/// Gira en circulo completo: 45 grados por tiro, antihorario si las piramides van en sentido horario.
fn tiny_shot(g: &mut DjimmiState, m: &mut Tiny) {
    let k = (m.aim % 8) as usize;
    let (ux, uy) = rotate(1.0, 0.0, 45.0 * k as f32);
    let pink = m.cue.next(super::marionette::TINY_STRING) == "P";
    let v = (ux * g.props.mini_bullet_speed, uy * g.props.mini_bullet_speed);
    let at = (m.x + TINY_MUZZLE[k].0, m.y + TINY_MUZZLE[k].1);
    m.aim = if g.clockwise { (m.aim + 1) % 8 } else { (m.aim + 7) % 8 };
    shots::add(g, T_TINY, pink, at, v, PUPPET_R);
}
