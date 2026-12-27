//! Quien juega la simulacion. No busca ganar bien: da una partida pareja y repetible para comparar niveles.
use crate::levels::custom::{CustomView, SwitchAction, flying, game_ref, view::BODY_BOX};
use crate::types::*;

#[derive(Clone, Copy, Debug, PartialEq)]
pub enum Bot {
    /// Guarda distancia, apunta, salta lo que le va a pegar, hace parry a lo rosa y busca los interruptores cuando el
    /// jefe no recibe balas.
    Basico,
    /// Dispara al jefe sin moverse de donde empieza.
    Dispara,
    /// No toca nada.
    Quieto,
}

const NAMES: [(&str, Bot); 3] = [("basico", Bot::Basico), ("dispara", Bot::Dispara), ("quieto", Bot::Quieto)];
/// Distancia al jefe que busca, y cuanto se adelanta a un proyectil (s).
const KEEP_AWAY: f32 = 380.0;
const LOOK_AHEAD: f32 = 0.35;
/// Cuerpo del jugador de pie, con un poco de margen.
const BODY: (f32, f32) = (35.0, 60.0);

const IDLE: InputState = InputState {
    move_x: 0,
    jump_pressed: false,
    jump_held: false,
    dash_pressed: false,
    move_y: 0,
    lock_held: false,
    shoot_held: false,
    ex_pressed: false,
    dash_held: false,
};

/// Signo de `v`, o 0 si es menor que `dead`.
fn side(v: f32, dead: f32) -> i8 {
    if v.abs() < dead { 0 } else { v.signum() as i8 }
}

impl Bot {
    pub fn from_name(name: &str) -> Option<Bot> {
        NAMES.iter().find(|n| n.0 == name).map(|n| n.1)
    }

    pub fn name(self) -> &'static str {
        NAMES.iter().find(|n| n.1 == self).map_or("", |n| n.0)
    }

    /// Los botones de este cuadro.
    pub fn input(self, s: &GameState, v: &CustomView) -> InputState {
        if self == Bot::Quieto || v.boss.dead {
            return IDLE;
        }
        if flying(s) {
            return if self == Bot::Dispara { InputState { shoot_held: true, ..IDLE } } else { fly(s, v) };
        }
        let cy = s.y + if s.grounded { 62.0 } else { 57.0 };
        let (tx, ty) = target(s, v, cy);
        // de las ocho direcciones, la mas cercana (22.5 grados a cada lado)
        let (dx, dy) = (tx - s.x, ty - cy);
        let far = dx.abs().max(dy.abs()) * 0.414;
        let aim =
            InputState { move_x: side(dx, far), move_y: side(dy, far), shoot_held: true, lock_held: true, ..IDLE };
        if self == Bot::Dispara {
            return aim;
        }
        let pink = pinks(v).any(|(x, y, r)| (x - s.x).abs() < r + 45.0 && y > cy - 60.0 && y < cy + 190.0);
        if !s.grounded {
            // en el aire: parry si ya lo alcanza, y sigue subiendo mientras no caiga
            let reach = PARRY_RADIUS + 15.0;
            let now = pinks(v).any(|(x, y, r)| (x - s.x).hypot(y - cy) < r + reach);
            return InputState { jump_pressed: now && s.parry_ready, jump_held: true, move_x: walk(s, v), ..aim };
        }
        if pink || danger(s, v, cy) {
            return InputState { jump_pressed: true, jump_held: true, lock_held: false, move_x: walk(s, v), ..aim };
        }
        match walk(s, v) {
            0 => aim,
            dir => InputState { move_x: dir, move_y: 0, lock_held: false, ..aim },
        }
    }
}

/// En avion: de las nueve direcciones, la que menos roza lo que viene; entre las seguras, la que lo pone a la altura de su
/// objetivo y lejos del jefe.
fn fly(s: &GameState, v: &CustomView) -> InputState {
    const REACH: f32 = 34.0; // medio avion y un margen
    let a = &game_ref(s).spec().arena;
    let (tx, ty) = target(s, v, s.y);
    let home = (tx - 620.0).clamp(a.min_x + 90.0, a.max_x - 300.0);
    let shots = v.projs.as_slice().iter().map(|p| (p.x, p.y, p.vx, p.vy, p.r));
    let flyers = &game_ref(s).flyers;
    let minions =
        game_ref(s).live_minions().map(|(i, m, k)| (m.x, m.y, flyers[i].vx, flyers[i].vy, k.half_w.max(k.half_h)));
    let threats: Vec<_> = shots.chain(minions).filter(|t| (t.0 - s.x).hypot(t.1 - s.y) < 420.0).collect();
    let beam = |x: f32, y: f32| {
        v.beams.as_slice().iter().any(|b| {
            let (sin, cos) = b.angle.to_radians().sin_cos();
            let (dx, dy) = (x - b.x, y - b.y);
            let along = dx * cos + dy * sin;
            along > -REACH && along < b.length + REACH && (dy * cos - dx * sin).abs() < b.width * 0.5 + REACH
        })
    };
    let cost = |mx: i8, my: i8| {
        let k = if mx != 0 && my != 0 { 0.75 } else { 1.0 };
        let mut sum = 0.0;
        for step in 1..=6 {
            let t = step as f32 * 0.09;
            let x = (s.x + mx as f32 * k * 520.0 * t).clamp(a.min_x + 70.0, a.max_x - 30.0);
            let y = (s.y + my as f32 * k * 520.0 * t).clamp(a.ground_y + 35.0, a.ceiling_y - 65.0);
            for (px, py, vx, vy, r) in &threats {
                let gap = (px + vx * t - x).hypot(py + vy * t - y) - r - REACH;
                sum += if gap < 0.0 { 40.0 / step as f32 } else { (20.0 - gap).max(0.0) * 0.1 };
            }
            sum += beam(x, y) as u8 as f32 * 30.0;
            if step == 3 {
                sum += (y - ty).abs() * 0.01 + (x - home).abs() * 0.006;
            }
        }
        sum
    };
    let moves = (-1..=1).flat_map(|x| (-1..=1).map(move |y| (x, y)));
    let (mx, my) = moves.min_by(|p, q| cost(p.0, p.1).total_cmp(&cost(q.0, q.1))).unwrap_or((0, 0));
    let pink = pinks(v).any(|(x, y, r)| (x - s.x).hypot(y - s.y) < r + 85.0);
    let ex = s.super_meter >= EX_COST && s.super_meter < SUPER_METER_MAX;
    InputState { move_x: mx, move_y: my, shoot_held: true, jump_pressed: pink, ex_pressed: ex, ..IDLE }
}

/// A que dispara: el esbirro mas cercano si esta encima, si no una caja abierta del jefe, si no su cuerpo.
fn target(s: &GameState, v: &CustomView, cy: f32) -> (f32, f32) {
    let near = v.minions.as_slice().iter().map(|m| ((m.x - s.x).hypot(m.y - cy), m.x, m.y));
    if let Some((_, x, y)) = near.filter(|m| m.0 < 300.0).min_by(|a, b| a.0.total_cmp(&b.0)) {
        return (x, y);
    }
    let open = v.boxes.as_slice().iter().find(|b| b.hurt && b.open && b.index != BODY_BOX);
    open.map_or((v.boss.x, v.boss.y), |b| (b.x, b.y))
}

/// El interruptor que le conviene, si nada del jefe recibe balas: uno que abra una caja o, si no hay a mano, el mas
/// cercano al jefe. Solo cuentan los que alcanza sin salir de su plataforma.
fn switch(s: &GameState, v: &CustomView) -> Option<f32> {
    if v.boxes.as_slice().iter().any(|b| b.hurt && b.open) {
        return None;
    }
    let (left, right) = ground(s, v);
    let ready = v.switches.as_slice().iter().filter(|w| w.ready && w.x > left - 40.0 && w.x < right + 40.0);
    let opens = |i: u8| {
        let action = game_ref(s).spec().switches[i as usize].action;
        matches!(action, SwitchAction::OpenHurtbox { .. })
    };
    let far = |w: &crate::levels::custom::view::SwitchView| (!opens(w.index), (w.x - v.boss.x).abs());
    let best = ready.min_by(|a, b| far(a).partial_cmp(&far(b)).unwrap_or(std::cmp::Ordering::Equal));
    best.map(|w| w.x.clamp(left, right))
}

/// Hasta donde puede caminar sin caerse.
fn ground(s: &GameState, v: &CustomView) -> (f32, f32) {
    let ridden = v.plats.as_slice().iter().find(|p| p.ridden);
    ridden.map_or(crate::levels::custom::x_bounds(s), |p| (p.x - p.half_w + 10.0, p.x + p.half_w - 10.0))
}

/// Hacia donde caminar: a un interruptor, al centro de la plataforma que lo lleva o a su distancia del jefe.
fn walk(s: &GameState, v: &CustomView) -> i8 {
    if let Some(x) = switch(s, v) {
        return side(x - s.x, 9.0);
    }
    if let Some(p) = v.plats.as_slice().iter().find(|p| p.ridden) {
        return side(p.x - s.x, p.half_w * 0.5);
    }
    let away = if s.x <= v.boss.x { -KEEP_AWAY } else { KEEP_AWAY };
    side(v.boss.x + away - s.x, 60.0)
}

/// Lo que se puede parrear: centro y radio.
fn pinks(v: &CustomView) -> impl Iterator<Item = (f32, f32, f32)> + '_ {
    let shots = v.projs.as_slice().iter().filter(|p| p.kind == 2).map(|p| (p.x, p.y, p.r));
    let minions = v.minions.as_slice().iter().filter(|m| m.parryable).map(|m| (m.x, m.y, m.half_w.min(m.half_h)));
    shots.chain(minions).chain(v.switches.as_slice().iter().filter(|w| w.ready).map(|w| (w.x, w.y, w.r)))
}

/// Algo le va a pegar a la altura del cuerpo si se queda parado.
fn danger(s: &GameState, v: &CustomView, cy: f32) -> bool {
    let shots = v.projs.as_slice().iter().map(|p| (p.x, p.y, p.vx, p.vy, p.r));
    let minions = v.minions.as_slice().iter().map(|m| (m.x, m.y, side(s.x - m.x, 0.0) as f32 * 110.0, 0.0, m.half_w));
    shots.chain(minions).any(|(x, y, vx, vy, r)| {
        (0..=4).any(|k| {
            let t = LOOK_AHEAD * k as f32 / 4.0;
            (x + vx * t - s.x).abs() < BODY.0 + r && (y + vy * t - cy).abs() < BODY.1 + r
        })
    })
}
