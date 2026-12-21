//! Quien juega la simulacion. No busca ganar bien: da una partida pareja y repetible para comparar niveles.
use crate::levels::custom::{CustomView, SwitchAction, game_ref, view::BODY_BOX};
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
