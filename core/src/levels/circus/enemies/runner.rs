//! CircusPlatformingLevelBallRunner y su bola: al morir el corredor la bola sale rodando y rebota en las paredes.
use super::super::geom::{WALL, circle_hits_box};
use super::super::motor::{COL_CAM_LEFT, candidates, collider};
use super::super::scene_gen::{LEVEL_LEFT, LEVEL_RIGHT};
use super::*;

/// spriteRenderer.isVisible (CalculateCollider enciende el BoxCollider2D): |x - camara| en que el sprite asoma. Steam
/// lo enciende entre 912 y 926 y lo apaga entre 942 y 979 (el dibujo cambia de ancho con el clip); se usa el centro.
const VISIBLE: f32 = 935.0;

#[derive(Clone, Copy)]
pub struct Runner {
    pub m: MoverState,
    pub hp: f32,
    pub col_on: bool,
    /// Bola suelta: direccion (0 = va bajo el corredor o ya no existe) y posicion.
    pub ball_dir: i8,
    pub ball_x: f32,
    pub ball_y: f32,
    /// Pared que toca (OnCollisionWalls solo rebota en Enter; -1 = ninguna).
    wall: i16,
}

pub fn init(d: &PathDef) -> Runner {
    let m = bell::path_start(d, RUNNER_SPEED);
    Runner { m, hp: RUNNER_HP, col_on: false, ball_dir: 0, ball_x: 0.0, ball_y: 0.0, wall: -1 }
}

impl Runner {
    /// CircleCollider2D de la bola, si sigue en el nivel.
    pub fn ball(&self) -> Option<(f32, f32, f32)> {
        let (x, y) = if self.ball_dir != 0 {
            (self.ball_x, self.ball_y)
        } else if self.hp > 0.0 {
            (self.m.x, self.m.y)
        } else {
            return None;
        };
        Some((x + BALL.0, y + BALL.1, BALL.2))
    }
    pub fn body(&self) -> Option<(f32, f32, f32, f32)> {
        self.col_on.then_some((self.m.x + RUNNER_BOX.0, self.m.y + RUNNER_BOX.1, RUNNER_BOX.2, RUNNER_BOX.3))
    }
}

/// Die(): la bola se suelta con la direccion del corredor. Direction.Forward va de p0 a p1.
pub fn die(r: &mut Runner) {
    r.hp = 0.0;
    r.col_on = false;
    r.ball_dir = if r.m.going_up { 1 } else { -1 };
    r.ball_x = r.m.x;
    r.ball_y = r.m.y;
    r.wall = -1;
}

/// FixedUpdate de las bolas sueltas y su rebote contra los PlatformingLevelEditorPlatform solidos.
pub fn fixed(g: &mut ForestGame, dt: f32) {
    for i in 0..RUNNERS.len() {
        let mut r = g.en.runners[i];
        if r.ball_dir == 0 {
            continue;
        }
        r.ball_x += r.ball_dir as f32 * BALL_SPEED * dt;
        let (x, y, rad) = (r.ball_x + BALL.0, r.ball_y + BALL.1, BALL.2);
        let wall = candidates::solids(x, rad)
            .filter(|&k| k < COL_CAM_LEFT)
            .find(|&k| {
                let (c, dx, dy) = collider(&g.terrain, k);
                c.kind == WALL && circle_hits_box(&c, dx, dy, x, y, rad)
            })
            .unwrap_or(-1);
        if wall >= 0 && wall != r.wall {
            r.ball_dir = -r.ball_dir;
        }
        r.wall = wall;
        if r.ball_x < LEVEL_LEFT - 1000.0 || r.ball_x > LEVEL_RIGHT + 1000.0 {
            r.ball_dir = 0;
        }
        g.en.runners[i] = r;
    }
}

pub fn update(r: &mut Runner, d: &PathDef, started: bool, cam_x: f32, dt: f32) {
    if r.hp <= 0.0 {
        return;
    }
    if started {
        step_path(&bell::path_mover(d, RUNNER_SPEED), &mut r.m, dt);
    }
    r.col_on = (r.m.x - cam_x).abs() < VISIBLE;
}
