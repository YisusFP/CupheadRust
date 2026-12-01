//! PlanePlayerMotor.cs: el avion mueve un punto objetivo (`pos`) y el transform
//! lo persigue con Lerp(15 * dt) — por eso el avion tiene esa inercia suave.

pub const SPEED: f32 = 520.0; // Properties.speed
pub const SHRUNK_SPEED: f32 = 720.0; // Properties.shrunkSpeed
pub const DIAGONAL_FALLOFF: f32 = 0.75;
pub const EASING: f32 = 15.0; // EASING_TIME (factor del Lerp)
pub const HIT_STUN_TIME: f32 = 0.15;
pub const PADDING_TOP: f32 = 65.0;
pub const PADDING_BOTTOM: f32 = 35.0;
pub const PADDING_LEFT: f32 = 70.0;
pub const PADDING_RIGHT: f32 = 30.0;
pub const INPUT_BUFFER_TIME: f32 = 0.134;

/// Limites del nivel (Level.Current.Left/Right/Ground/Ceiling).
#[derive(Clone, Copy)]
pub struct PlaneBounds {
    pub left: f32,
    pub right: f32,
    pub ground: f32,
    pub ceiling: f32,
}

pub const SCREEN_BOUNDS: PlaneBounds = PlaneBounds { left: -640.0, right: 640.0, ground: -360.0, ceiling: 360.0 };

#[derive(Clone, Copy, Default)]
pub struct PlaneMotor {
    /// Posicion visible (transform.position).
    pub x: f32,
    pub y: f32,
    /// Punto objetivo que mueve el input (campo `pos` del original).
    pub target_x: f32,
    pub target_y: f32,
    pub vel_x: f32,
    pub vel_y: f32,
    pub stun: f32,
    /// MoveDirection.y de HandleInput (0 durante damageStun); lo lee el parametro Y del Animator.
    pub dir_y: i8,
    /// MoveDirection.x (-1 durante damageStun); lo lee HandleRotation.
    pub dir_x: i8,
}

#[derive(Clone, Copy, Default)]
pub struct PlaneMove {
    pub x: i8,
    pub y: i8,
}

pub fn spawn(m: &mut PlaneMotor, x: f32, y: f32) {
    // OnRevive / Start: transform y objetivo coinciden, sin velocidad ni stun.
    *m = PlaneMotor { x, y, target_x: x, target_y: y, ..Default::default() };
}

pub fn on_damage(m: &mut PlaneMotor) {
    m.stun = HIT_STUN_TIME; // onDamageTaken_cr: 0.15 s empujado hacia la izquierda
}

fn clamp_target(m: &mut PlaneMotor, b: &PlaneBounds) {
    m.target_x = m.target_x.clamp(b.left + PADDING_LEFT, b.right - PADDING_RIGHT);
    m.target_y = m.target_y.clamp(b.ground + PADDING_BOTTOM, b.ceiling - PADDING_TOP);
}

/// Un FixedUpdate: HandleInput + Move + ClampPosition.
pub fn step(m: &mut PlaneMotor, input: PlaneMove, shrunk: bool, b: &PlaneBounds, dt: f32) {
    let (mx, my) = if m.stun > 0.0 {
        m.stun = (m.stun - dt).max(0.0);
        (-1i8, 0i8) // damageStun: MoveDirection = (-1, 0)
    } else {
        (input.x.signum(), input.y.signum())
    };
    m.dir_y = my;
    m.dir_x = mx;
    let mut speed = if shrunk { SHRUNK_SPEED } else { SPEED };
    if mx != 0 && my != 0 {
        speed *= DIAGONAL_FALLOFF;
    }
    m.target_x += mx as f32 * speed * dt;
    m.target_y += my as f32 * speed * dt;
    let (px, py) = (m.x, m.y);
    let k = (EASING * dt).clamp(0.0, 1.0); // Vector2.Lerp clampa t a [0,1]
    m.x += (m.target_x - m.x) * k;
    m.y += (m.target_y - m.y) * k;
    m.vel_x = (m.x - px) / dt;
    m.vel_y = (m.y - py) / dt;
    clamp_target(m, b);
}

/// LateUpdate: el original vuelve a recortar `pos` (no el transform).
pub fn late_update(m: &mut PlaneMotor, b: &PlaneBounds) {
    clamp_target(m, b);
}

#[cfg(test)]
mod tests {
    use super::*;
    const DT: f32 = 1.0 / 60.0;

    fn run(m: &mut PlaneMotor, mv: PlaneMove, shrunk: bool, frames: u32) {
        for _ in 0..frames {
            step(m, mv, shrunk, &SCREEN_BOUNDS, DT);
        }
    }

    #[test]
    fn target_moves_at_speed() {
        let mut m = PlaneMotor::default();
        spawn(&mut m, -300.0, 0.0);
        run(&mut m, PlaneMove { x: 1, y: 0 }, false, 60);
        assert!((m.target_x - (-300.0 + SPEED)).abs() < 0.5, "{}", m.target_x);
        assert_eq!(m.target_y, 0.0);
    }

    #[test]
    fn diagonal_is_slower_per_axis() {
        let mut m = PlaneMotor::default();
        spawn(&mut m, 0.0, 0.0);
        run(&mut m, PlaneMove { x: 1, y: 1 }, false, 30);
        assert!((m.target_x - SPEED * DIAGONAL_FALLOFF * 0.5).abs() < 0.5);
        assert!((m.target_y - SPEED * DIAGONAL_FALLOFF * 0.5).abs() < 0.5);
    }

    #[test]
    fn shrunk_plane_is_faster() {
        let mut a = PlaneMotor::default();
        let mut b = PlaneMotor::default();
        spawn(&mut a, 0.0, 0.0);
        spawn(&mut b, 0.0, 0.0);
        run(&mut a, PlaneMove { x: 1, y: 0 }, false, 10);
        run(&mut b, PlaneMove { x: 1, y: 0 }, true, 10);
        assert!(b.target_x > a.target_x);
        assert!((b.target_x / a.target_x - SHRUNK_SPEED / SPEED).abs() < 0.01);
    }

    #[test]
    fn visible_position_trails_target_with_lerp() {
        let mut m = PlaneMotor::default();
        spawn(&mut m, 0.0, 0.0);
        step(&mut m, PlaneMove { x: 1, y: 0 }, false, &SCREEN_BOUNDS, DT);
        let target = SPEED * DT;
        // primer cuadro: x = target * (15 * dt)
        assert!((m.x - target * EASING * DT).abs() < 1e-3);
        assert!(m.x < m.target_x);
        // al soltar converge al objetivo
        run(&mut m, PlaneMove::default(), false, 120);
        assert!((m.x - m.target_x).abs() < 0.01);
    }

    #[test]
    fn target_is_clamped_with_paddings() {
        let mut m = PlaneMotor::default();
        spawn(&mut m, 0.0, 0.0);
        run(&mut m, PlaneMove { x: 1, y: 1 }, false, 600);
        assert_eq!(m.target_x, 640.0 - PADDING_RIGHT);
        assert_eq!(m.target_y, 360.0 - PADDING_TOP);
        run(&mut m, PlaneMove { x: -1, y: -1 }, false, 1200);
        assert_eq!(m.target_x, -640.0 + PADDING_LEFT);
        assert_eq!(m.target_y, -360.0 + PADDING_BOTTOM);
    }

    #[test]
    fn damage_stun_pushes_left_ignoring_input() {
        let mut m = PlaneMotor::default();
        spawn(&mut m, 0.0, 0.0);
        on_damage(&mut m);
        run(&mut m, PlaneMove { x: 1, y: 1 }, false, 8); // dentro de los 0.15 s
        assert!(m.target_x < 0.0);
        assert_eq!(m.target_y, 0.0);
        run(&mut m, PlaneMove::default(), false, 2);
        assert_eq!(m.stun, 0.0);
        let x0 = m.target_x;
        run(&mut m, PlaneMove { x: 1, y: 0 }, false, 10);
        assert!(m.target_x > x0); // ya responde al input
    }
}
