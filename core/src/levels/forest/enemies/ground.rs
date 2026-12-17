//! PlatformingLevelGroundMovementEnemy (BlobRunner y FlowerGrunt): FixedUpdate = HandleRaycasts + HandleFalling +
//! Move; Turn/Jump/floatLand como corrutinas explicitas (ground_co.rs). Ver PlatformingLevelGroundMovementEnemy.cs.
use super::super::game::ForestGame;
use super::super::geom::{CEIL, Dir, GROUND};
use super::props::*;
use super::types::*;
use super::util::*;

/// Corrutina activa del enemigo (una a la vez, como en el C#: Turn, Jump, floatLand o el melt del BlobRunner).
pub const CO_NONE: u8 = 0;
pub const CO_TURN: u8 = 1;
pub const CO_JUMP: u8 = 2;
pub const CO_FLOAT_LAND: u8 = 3;
pub const CO_MELT: u8 = 4;

/// Estados de animacion (para el render y los WaitForAnimation*).
pub const GA_RUN: u8 = 0;
pub const GA_TURN: u8 = 1;
pub const GA_FLOAT: u8 = 2;
pub const GA_LAND: u8 = 3;
pub const GA_JUMP: u8 = 4;
pub const GA_AIR: u8 = 5;
pub const GA_JUMP_LAND: u8 = 6;
pub const GA_MELT: u8 = 7;
pub const GA_MELT_LOOP: u8 = 8;
pub const GA_UNMELT_LOOP: u8 = 9;
pub const GA_UNMELT: u8 = 10;
pub const GA_LAND_END: u8 = 11;
pub const GA_JUMP_LAND_END: u8 = 12;

#[derive(Clone, Copy, Default)]
pub struct Ground {
    pub active: bool,
    pub kind: u8,
    pub dir: i8,
    pub grounded: bool,
    pub able_to_land: bool,
    /// jumpManager.state == Ready.
    pub jump_ready: bool,
    pub turning: bool,
    pub landing: bool,
    pub jumping: bool,
    pub floating: bool,
    pub entered: bool,
    pub destroy_off: bool,
    pub down_able: bool,
    pub up_able: bool,
    /// Collider2D.enabled (el BlobRunner lo apaga al derretirse).
    pub col_on: bool,
    pub melted: bool,
    pub co: u8,
    pub co_phase: u8,
    pub anim: u8,
    /// Animator.Play pendiente para la siguiente actualizacion del Animator.
    pub anim_pending: u8,
    /// FrameDelayedCallback(Kill, 1) del FlowerGrunt.
    pub kill_in: u8,
    /// Mover (PlatformingLevelMovingPlatform) padre y su ultima posicion (LevelPlatform.AddChild).
    pub parent: i8,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub down_y: f32,
    pub time_since_turn: f32,
    pub hp: f32,
    pub anim_t: f32,
    pub wait: Wait,
    /// Bits de JUMP_TRIGGERS que el collider toca (OnCollisionEnemy: Enter).
    pub jt_in: u32,
}

impl Ground {
    pub fn new(kind: u8, x: f32, y: f32, dir: i8, destroy_off: bool) -> Ground {
        Ground {
            active: true,
            kind,
            dir,
            x,
            y,
            destroy_off,
            jump_ready: true,
            down_able: true,
            up_able: true,
            col_on: true,
            parent: -1,
            time_since_turn: 10000.0, // Awake
            hp: if kind == GK_BLOB { BLOB_HP } else { GRUNT_HP },
            anim_pending: 0xFF,
            ..Default::default()
        }
    }
    /// collider.bounds: (centro x, centro y, medio ancho, medio alto). El BoxCollider2D del FlowerGrunt tiene m_Offset
    /// y m_Size animados (anim_platforming_forest_flower_grunt_*; con Write Defaults vuelve a (0, 90) 50x140).
    pub fn bounds(&self) -> (f32, f32, f32, f32) {
        if self.kind == GK_BLOB {
            return (self.x, self.y + BLOB_OFF_Y, BLOB_R, BLOB_R);
        }
        let t = self.anim_t;
        let (mut ox, mut oy, mut hw, mut hh) = (0.0, GRUNT_OFF_Y, GRUNT_HW, GRUNT_HH);
        match self.anim {
            GA_FLOAT => {
                oy = 180.0;
                hw = 37.5;
                hh = 90.0;
            }
            GA_JUMP => oy = curve(&[(0.0, 90.0), (0.166_666_67, 95.0), (0.291_666_66, 160.0)], t),
            GA_AIR => oy = 160.0,
            GA_JUMP_LAND => oy = curve(&[(0.0, 160.0), (0.083_333_336, 70.0), (0.125, 60.0), (0.375, 90.0)], t),
            GA_LAND => oy = curve(&[(0.0, 120.0), (0.125, 90.0), (0.25, 60.0), (0.416_666_66, 90.0)], t),
            GA_TURN => ox = curve(&[(0.0, 0.0), (0.375, -120.0), (0.75, 0.0)], t),
            _ => {}
        }
        // escala x: Right = -1 (CalculateDirection)
        let sx = if self.dir > 0 { -1.0 } else { 1.0 };
        (self.x + ox * sx, self.y + oy, hw, hh)
    }
    pub fn turn_dist(&self) -> f32 {
        if self.kind == GK_BLOB { BLOB_TURN_DIST } else { GRUNT_TURN_DIST }
    }
    fn gravity(&self) -> f32 {
        if self.kind == GK_BLOB { BLOB_GRAVITY } else { GRUNT_GRAVITY }
    }
    pub fn speed(&self) -> f32 {
        if self.kind == GK_BLOB { BLOB_SPEED } else { GRUNT_SPEED }
    }
    pub fn play(&mut self, a: u8) {
        self.anim_pending = a;
    }
}

/// OnGrounded().
fn on_grounded(e: &mut Ground, down_col: i16, g: &ForestGame) {
    if !e.grounded && e.able_to_land {
        let m = mover_of(down_col);
        if m >= 0 {
            e.parent = m;
        }
        let _ = g;
        e.jump_ready = true;
        e.vy = 0.0;
        e.grounded = true;
        e.jumping = false;
    }
}

/// LeaveGround().
pub fn leave_ground(e: &mut Ground) {
    e.grounded = false;
    e.able_to_land = false;
    e.vy = 0.0;
    e.parent = -1;
    e.jump_ready = false;
}

/// HandleRaycasts(). Devuelve true si hay que llamar a Turn().
pub fn raycasts(e: &mut Ground, g: &ForestGame, px: f32) -> bool {
    let flag = e.up_able;
    let (cx, cy, hw, hh) = e.bounds();
    e.up_able = true;
    e.down_able = true;
    e.down_y = 0.0; // DirectionManager.Hit.Reset: pos = Vector2.zero
    if let Some(h) = cast(g, CEIL, Dir::Up, (cx, cy), hw, 2000.0)
        && (cy - h.point).abs() < hh
    {
        e.up_able = false;
    }
    let oy = e.y + 30.0;
    let mut down_col = -1;
    if let Some(h) = cast(g, GROUND, Dir::Down, (e.x, oy), hw, 2000.0) {
        e.down_y = h.point;
        down_col = h.col;
        if (oy - h.point).abs() < 30.0 {
            e.down_able = false;
        }
    }
    let td = e.turn_dist();
    let ahead = cast(g, GROUND, Dir::Down, (e.x + td * e.dir as f32, e.y + td * 0.5), 0.0, 30.0 + td);
    let mut start_float_land = false;
    if !e.grounded {
        if !e.down_able {
            on_grounded(e, down_col, g);
            if e.floating {
                start_float_land = true;
            }
        }
        if !e.up_able && e.up_able != flag && !e.able_to_land {
            e.vy = 0.0; // OnHitCeiling
        }
    }
    if start_float_land {
        super::ground_co::start_float_land(e, px);
    }
    e.grounded && ahead.is_none() && e.time_since_turn > 0.1 && !e.jumping
}

/// HandleFalling() + Move().
pub fn fall_and_move(e: &mut Ground, dt: f32) {
    if !e.grounded {
        if e.floating {
            e.vx = 0.0;
            e.vy = -GRUNT_FLOAT_SPEED;
        } else {
            e.vy -= e.gravity() * dt;
            e.able_to_land = e.vy < 0.0;
        }
    }
    if e.turning || e.landing || (e.jumping && e.grounded) {
        return;
    }
    e.time_since_turn += dt;
    if e.jump_ready && !e.floating {
        e.vx = e.speed() * e.dir as f32;
    }
    e.x += e.vx * dt;
    e.y += e.vy * dt;
    if e.grounded && e.y - e.down_y < 30.0 {
        e.y = e.down_y;
    }
}

/// PlatformingLevelGroundMovementEnemy.FixedUpdate (BlobRunner: no corre derretido).
/// `prev` = posicion de cada mover en el cuadro anterior (el hijo de una LevelPlatform se mueve con ella).
pub fn fixed(e: &mut Ground, g: &ForestGame, dt: f32, px: f32, prev: &[(f32, f32)]) {
    if e.parent >= 0 {
        let s = &g.movers[e.parent as usize];
        let p = prev[e.parent as usize];
        e.x += s.x - p.0;
        e.y += s.y - p.1;
    }
    if e.melted {
        return;
    }
    if raycasts(e, g, px) {
        super::ground_co::start_turn(e);
    }
    fall_and_move(e, dt);
}

/// CalculateRender(): entra en pantalla / se destruye fuera de ella o del nivel.
pub fn render_checks(e: &mut Ground, cam: &super::super::camera::Cam) {
    let p = (e.x, e.y);
    if cam_contains(cam, p, (0.0, 0.0)) {
        e.entered = true;
    }
    if e.entered && e.destroy_off && !cam_contains(cam, p, (100.0, 100.0)) {
        e.active = false;
    }
    use super::super::scene_gen::{LEVEL_BOTTOM, LEVEL_LEFT, LEVEL_RIGHT};
    if e.x < LEVEL_LEFT - 100.0 || e.x > LEVEL_RIGHT + 100.0 || e.y < LEVEL_BOTTOM - 100.0 {
        e.active = false;
    }
}

/// GoToGround(): baja al primer suelo bajo el collider (sin plataformas que se atraviesan) y se destruye si no lo
/// hay o si no hay suelo justo delante.
pub fn go_to_ground(e: &mut Ground, g: &ForestGame, px: f32) {
    e.play(GA_RUN);
    let (cx, cy, hw, hh) = e.bounds();
    let mut hits = [Hit { point: 0.0, dist: 0.0, col: -1 }; 8];
    let n = cast_all_down(g, GROUND, (cx, cy - hh * 2.0 / 4.0), hw, 2000.0, &mut hits);
    let Some(h) = hits[..n].iter().find(|h| !fall_through(h.col)) else {
        e.active = false;
        return;
    };
    e.y = h.point;
    let _ = raycasts(e, g, px);
    e.able_to_land = true;
    let col = cast(g, GROUND, Dir::Down, (e.x, e.y + 30.0), hw, 2000.0).map_or(-1, |h| h.col);
    on_grounded(e, col, g);
    let td = e.turn_dist();
    let (cx, cy, hw, hh) = e.bounds();
    let side = if e.dir != -1 { -hw } else { hw };
    let ahead = if e.dir != -1 { td } else { -td };
    let a = (cx + side, cy + td * 0.5 - hh);
    let b = (cx + ahead, cy + td * 0.5 - hh);
    for j in 0..=10 {
        let t = j as f32 / 10.0;
        let p = (a.0 + (b.0 - a.0) * t, a.1 + (b.1 - a.1) * t);
        if cast(g, GROUND, Dir::Down, p, 0.0, 30.0 + td).is_none() {
            e.active = false;
            break;
        }
    }
}

/// El collider (circulo del BlobRunner o caja del FlowerGrunt) toca la caja alineada (x, y, hw, hh).
pub fn touches_box(e: &Ground, x: f32, y: f32, hw: f32, hh: f32) -> bool {
    let (cx, cy, bhw, bhh) = e.bounds();
    if e.kind == GK_BLOB { circle_box(cx, cy, BLOB_R, x, y, hw, hh) } else { box_box(cx, cy, bhw, bhh, x, y, hw, hh) }
}

/// El collider toca un circulo (bala del jugador).
pub fn touches_circle(e: &Ground, x: f32, y: f32, r: f32) -> bool {
    let (cx, cy, hw, hh) = e.bounds();
    if e.kind == GK_BLOB {
        let (dx, dy) = (x - cx, y - cy);
        dx * dx + dy * dy <= (r + BLOB_R) * (r + BLOB_R)
    } else {
        circle_box(x, y, r, cx, cy, hw, hh)
    }
}

/// Curva de animacion por claves (interpolacion lineal entre claves).
pub fn curve(k: &[(f32, f32)], t: f32) -> f32 {
    if t <= k[0].0 {
        return k[0].1;
    }
    for w in k.windows(2) {
        if t <= w[1].0 {
            return w[0].1 + (w[1].1 - w[0].1) * (t - w[0].0) / (w[1].0 - w[0].0);
        }
    }
    k[k.len() - 1].1
}
