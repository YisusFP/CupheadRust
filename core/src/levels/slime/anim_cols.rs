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
    /// ArmCollider (DamageReceiverChild): solo recibe disparos.
    pub arm_box: Option<(f32, f32, f32, f32)>,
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
        MODE_TOMB => SC(0.0, 170.0, 100.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 1.0),
        MODE_BIG => SC(0.0, 130.0, 80.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 1.0),
        _ => SC(0.0, 75.0, 80.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 1.0, 1.0),
    };
    let c = clip_for(s).map_or(default, |(clip, t)| clip.at(t));
    let rect =
        |x: f32, y: f32, w: f32, h: f32| (w > 2.0 && h > 2.0).then_some((ox + x * mirror, oy + y, w * 0.5, h * 0.5));
    let mut circles = [(ox + c.0 * mirror, oy + c.1, c.2), (0.0, 0.0, 0.0)];
    let mut n_circles = 1;
    if s.mode == MODE_BIG {
        // Segundo CircleCollider2D del BigSlime: offset (0, 130) radio 160, sin curvas.
        circles[1] = (ox, oy + 130.0, 160.0);
        n_circles = 2;
    }
    Cols { circles, n_circles, root_box: rect(c.3, c.4, c.5, c.6), arm_box: rect(c.7, c.8, c.9, c.10) }
}

fn circle_vs_box(cx: f32, cy: f32, r: f32, b: (f32, f32, f32, f32)) -> bool {
    let dx = ((cx - b.0).abs() - b.2).max(0.0);
    let dy = ((cy - b.1).abs() - b.3).max(0.0);
    dx * dx + dy * dy <= r * r
}

impl Cols {
    /// Un disparo (circulo) toca algun collider que recibe dano.
    pub fn hit_by_circle(&self, cx: f32, cy: f32, r: f32) -> bool {
        self.circles[..self.n_circles].iter().any(|&(x, y, cr)| {
            let (dx, dy, rr) = (cx - x, cy - y, cr + r);
            dx * dx + dy * dy < rr * rr
        }) || self.root_box.is_some_and(|b| circle_vs_box(cx, cy, r, b))
            || self.arm_box.is_some_and(|b| circle_vs_box(cx, cy, r, b))
    }

    /// El jugador toca un collider que hace dano (circulos y caja raiz; el ArmCollider no).
    pub fn hits_player(&self, px: f32, py: f32, phw: f32, phh: f32) -> bool {
        self.circles[..self.n_circles].iter().any(|&(x, y, r)| circle_vs_box(x, y, r, (px, py, phw, phh)))
            || self.root_box.is_some_and(|(x, y, hw, hh)| (px - x).abs() < hw + phw && (py - y).abs() < hh + phh)
    }
}
