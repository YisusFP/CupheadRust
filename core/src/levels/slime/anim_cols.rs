// Colliders animados de Goopy: el original mueve CircleCollider2D / BoxCollider2D por fotograma
// (el cuerpo acompaña al puno, la lapida baja al aplastar). Tablas de colliders.rs, generadas de los clips.
use super::colliders::*;
use super::*;

#[derive(Clone, Copy)]
pub struct Cols {
    /// Circulos del cuerpo en mundo (x, y, r): hurtbox y dano al tocar.
    pub circles: [(f32, f32, f32); 2],
    pub n_circles: usize,
    /// BoxCollider2D raiz del Big Slime durante el puno (x, y, mitad ancho, mitad alto): hurtbox y dano.
    pub root_box: Option<(f32, f32, f32, f32)>,
    /// ArmCollider (DamageReceiverChild): solo recibe disparos (cx, cy, hw, hh, ang_rad).
    pub arm_box: Option<(f32, f32, f32, f32, f32)>,
    /// Centro de los dos CircleCollider2D (r 80 y 160) del BigSlime aplastado antes de Explode().
    pub big_body: Option<(f32, f32)>,
}

fn clip_for(s: &SlimeState) -> Option<(&'static ClipTable, f32)> {
    let t = s.anim_time;
    Some(match (s.mode, s.anim) {
        (MODE_SMALL, A_SMALL_PUNCH_START) => (&SMALL_CLIPS[0], t),
        (MODE_SMALL, A_SMALL_PUNCH_START_TURN) => (&SMALL_CLIPS[1], t),
        (MODE_SMALL, A_SMALL_PUNCH_PRE) => (&SMALL_CLIPS[2], t),
        (MODE_SMALL, A_SMALL_PUNCH_HOLD) => (&SMALL_CLIPS[3], t),
        (MODE_SMALL, A_SMALL_PUNCH_CLIP) => (&SMALL_CLIPS[4], t),
        (MODE_SMALL, A_SMALL_PUNCH_END) => (&SMALL_CLIPS[5], t),
        (MODE_SMALL, A_SMALL_TRANSFORM) => (&SMALL_CLIPS[6], t),
        (MODE_BIG, A_BIG_PUNCH_START) => (&BIG_CLIPS[0], t),
        (MODE_BIG, A_BIG_PUNCH_START_TURN) => (&BIG_CLIPS[1], t),
        (MODE_BIG, A_BIG_PUNCH_PRE) => (&BIG_CLIPS[2], t),
        (MODE_BIG, A_BIG_PUNCH_HOLD) => (&BIG_CLIPS[3], t),
        (MODE_BIG, A_BIG_PUNCH_END) => (&BIG_CLIPS[4], t),
        (MODE_BIG, A_BIG_PUNCH_BLINK) => (&BIG_CLIPS[5], t),
        (MODE_BIG, A_BIG_PUNCH_BLINK_TURN) => (&BIG_CLIPS[6], t),
        (MODE_BIG, A_BIG_PUNCH) => (&BIG_CLIPS[7], t),
        // El golpe de la lapida corre por su propio reloj aunque el Animator ya cambie de estado.
        (MODE_TOMB, _) if s.tomb_smash_timer > 0.0 => (&TOMB_CLIPS[2], s.tomb_smash_timer),
        (MODE_TOMB, A_TOMB_MOVE_LEFT) => (&TOMB_CLIPS[0], t),
        (MODE_TOMB, A_TOMB_MOVE_RIGHT) => (&TOMB_CLIPS[1], t),
        _ => return None,
    })
}

pub fn current(state: &GameState) -> Cols {
    let s = &state.slime;
    let (ox, oy, mirror) = match s.mode {
        MODE_TOMB => (state.enemy.x, s.tomb_y, 1.0),
        // SlimeLevelSlime.cs: SetScale(facing == Right ? -1 : 1): los offsets x se espejan.
        _ => (state.enemy.x, state.enemy.y, if s.facing > 0 { -1.0 } else { 1.0 }),
    };
    let default = match s.mode {
        MODE_TOMB => SC(0.0, 170.0, 100.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0),
        MODE_BIG => SC(0.0, 130.0, 80.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0),
        _ => SC(0.0, 75.0, 80.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0),
    };
    let c = clip_for(s).map_or(default, |(clip, t)| clip.at(t));
    let rect =
        |x: f32, y: f32, w: f32, h: f32| (w > 2.0 && h > 2.0).then_some((ox + x * mirror, oy + y, w * 0.5, h * 0.5));
    let arm_box =
        (c.9 > 2.0 && c.10 > 2.0).then_some((ox + c.7 * mirror, oy + c.8, c.9 * 0.5, c.10 * 0.5, c.11 * mirror));
    let mut circles = [(ox + c.0 * mirror, oy + c.1, c.2), (0.0, 0.0, 0.0)];
    // anim_level_slime_small_slime_punch_start_turn.anim: CircleCollider2D.m_Enabled 1 @0, 0 @0.25,
    // 1 @0.625 (escalonado). Sin ese circulo no hay contacto ni impactos en el cuerpo (Steam 122534:
    // b_box "off" 498-519). El ArmCollider no tiene curva m_Enabled.
    let body_off = s.mode == MODE_SMALL && s.anim == A_SMALL_PUNCH_START_TURN && (0.25..0.625).contains(&s.anim_time);
    let mut n_circles = if body_off { 0 } else { 1 };
    if s.mode == MODE_BIG {
        // Segundo CircleCollider2D del BigSlime: offset (0, 130) radio 160, sin curvas.
        circles[1] = (ox, oy + 130.0, 160.0);
        n_circles = 2;
    }
    // SlimeLevelTombstone.crush_slime_cr: los colliders del BigSlime siguen activos hasta Explode() (y <= 70).
    let big_body = (s.mode == MODE_TOMB && !s.body_exploded).then_some((state.enemy.x, state.enemy.y + 130.0));
    Cols { circles, n_circles, root_box: rect(c.3, c.4, c.5, c.6), arm_box, big_body }
}

fn circle_vs_box(cx: f32, cy: f32, r: f32, b: (f32, f32, f32, f32)) -> bool {
    let dx = ((cx - b.0).abs() - b.2).max(0.0);
    let dy = ((cy - b.1).abs() - b.3).max(0.0);
    dx * dx + dy * dy <= r * r
}

fn circle_vs_obb(cx: f32, cy: f32, r: f32, b: (f32, f32, f32, f32, f32)) -> bool {
    let (s, c) = (crate::math::sinf(b.4), crate::math::cosf(b.4));
    let (dx, dy) = (cx - b.0, cy - b.1);
    circle_vs_box(dx * c + dy * s, -dx * s + dy * c, r, (0.0, 0.0, b.2, b.3))
}

impl Cols {
    /// Un disparo (circulo) toca algun collider que recibe dano.
    pub fn hit_by_circle(&self, cx: f32, cy: f32, r: f32) -> bool {
        self.circles[..self.n_circles].iter().any(|&(x, y, cr)| {
            let (dx, dy, rr) = (cx - x, cy - y, cr + r);
            dx * dx + dy * dy < rr * rr
        }) || self.root_box.is_some_and(|b| circle_vs_box(cx, cy, r, b))
            || self.arm_box.is_some_and(|b| circle_vs_obb(cx, cy, r, b))
            || self.big_body.is_some_and(|(x, y)| {
                let (dx, dy, rr) = (cx - x, cy - y, 160.0 + r);
                dx * dx + dy * dy < rr * rr
            })
    }

    /// Contacto con el cuerpo del BigSlime que la lapida aun no aplasto (el circulo r 160 contiene al de 80).
    pub fn big_body_hits_player(&self, px: f32, py: f32, phw: f32, phh: f32) -> bool {
        self.big_body.is_some_and(|(x, y)| circle_vs_box(x, y, 160.0, (px, py, phw, phh)))
    }

    /// El jugador toca un collider que hace dano (circulos y caja raiz; el ArmCollider no).
    pub fn hits_player(&self, px: f32, py: f32, phw: f32, phh: f32) -> bool {
        self.circles[..self.n_circles].iter().any(|&(x, y, r)| circle_vs_box(x, y, r, (px, py, phw, phh)))
            || self.root_box.is_some_and(|(x, y, hw, hh)| (px - x).abs() < hw + phw && (py - y).abs() < hh + phh)
    }
}
