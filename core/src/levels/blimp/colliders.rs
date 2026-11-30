//! Colliders animados de Hilda Berg: las curvas m_FloatCurves de cada clip (colliders_gen.rs, generado
//! por tools/gen_collider_curves.py) evaluadas como AnimationCurve.Evaluate (Hermite; pendiente
//! infinita = escalon). Todos los estados del controller tienen Write Defaults, asi que lo que un
//! clip no anima vuelve al valor del prefab.

#[derive(Clone, Copy, Debug)]
pub struct Key {
    pub t: f32,
    pub v: f32,
    /// tangente de entrada / salida
    pub i: f32,
    pub o: f32,
}

#[derive(Clone, Copy, Debug)]
pub struct Track {
    /// 0 collider de la raiz, 1 hijo (TaurusCollider / Beam)
    pub target: u8,
    /// 0 enabled, 1 offset.x, 2 offset.y, 3 radius, 4 size.x, 5 size.y, 6/7 localPosition x/y del hijo
    pub prop: u8,
    pub keys: &'static [Key],
}

/// AnimationCurve.Evaluate con PreInfinity/PostInfinity = Constant.
pub fn eval(keys: &[Key], t: f32) -> f32 {
    let (first, last) = (keys[0], keys[keys.len() - 1]);
    if keys.len() == 1 || t <= first.t {
        return first.v;
    }
    if t >= last.t {
        return last.v;
    }
    let mut k = 0;
    while k + 1 < keys.len() && keys[k + 1].t < t {
        k += 1;
    }
    let (a, b) = (keys[k], keys[k + 1]);
    if !a.o.is_finite() || !b.i.is_finite() {
        return a.v;
    }
    let dt = b.t - a.t;
    let s = (t - a.t) / dt;
    let (s2, s3) = (s * s, s * s * s);
    let h00 = 2.0 * s3 - 3.0 * s2 + 1.0;
    let h10 = s3 - 2.0 * s2 + s;
    let h01 = -2.0 * s3 + 3.0 * s2;
    let h11 = s3 - s2;
    h00 * a.v + h10 * dt * a.o + h01 * b.v + h11 * dt * b.i
}

/// CircleCollider2D de la raiz en el clip `tracks` a `t` s: (offset x, offset y, radio), o None si
/// el clip lo apaga (m_Enabled = 0). `default` es el collider del prefab.
pub fn root_circle(tracks: &[Track], t: f32, default: (f32, f32, f32)) -> Option<(f32, f32, f32)> {
    let (mut ox, mut oy, mut r) = default;
    let mut enabled = true;
    for tr in tracks.iter().filter(|tr| tr.target == 0) {
        let v = eval(tr.keys, t);
        match tr.prop {
            0 => enabled = v > 0.5,
            1 => ox = v,
            2 => oy = v,
            3 => r = v,
            _ => {}
        }
    }
    enabled.then_some((ox, oy, r))
}

/// BoxCollider2D de la raiz (target 0) en el clip `tracks` a `t` s: (offset x, offset y, size x, size y),
/// o None si esta apagado. `default` es (enabled, offset x, offset y, size x, size y) del prefab.
pub fn root_box(tracks: &[Track], t: f32, default: (bool, f32, f32, f32, f32)) -> Option<(f32, f32, f32, f32)> {
    let (mut enabled, mut ox, mut oy, mut sx, mut sy) = default;
    for tr in tracks.iter().filter(|tr| tr.target == 0) {
        let v = eval(tr.keys, t);
        match tr.prop {
            0 => enabled = v > 0.5,
            1 => ox = v,
            2 => oy = v,
            4 => sx = v,
            5 => sy = v,
            _ => {}
        }
    }
    enabled.then_some((ox, oy, sx, sy))
}

/// BoxCollider2D del hijo (target 1) en el clip `tracks` a `t` s: (offset x, offset y, size x, size y),
/// o None si esta apagado. `default` es (enabled, offset x, offset y, size x, size y) de la escena.
pub fn child_box(tracks: &[Track], t: f32, default: (bool, f32, f32, f32, f32)) -> Option<(f32, f32, f32, f32)> {
    let (mut enabled, mut ox, mut oy, mut sx, mut sy) = default;
    for tr in tracks.iter().filter(|tr| tr.target == 1) {
        let v = eval(tr.keys, t);
        match tr.prop {
            0 => enabled = v > 0.5,
            1 => ox = v,
            2 => oy = v,
            4 => sx = v,
            5 => sy = v,
            _ => {}
        }
    }
    enabled.then_some((ox, oy, sx, sy))
}

/// localPosition del hijo (m_PositionCurves): Taurus_Attack mueve TaurusCollider de (-344.5, 167.4)
/// a (117, 4.9) en 0.4167 s y lo deja en (-37, 1) desde 0.5 s. Sin curva vuelve al valor del prefab.
pub fn child_pos(tracks: &[Track], t: f32, default: (f32, f32)) -> (f32, f32) {
    let (mut x, mut y) = default;
    for tr in tracks.iter().filter(|tr| tr.target == 1) {
        match tr.prop {
            6 => x = eval(tr.keys, t),
            7 => y = eval(tr.keys, t),
            _ => {}
        }
    }
    (x, y)
}

#[cfg(test)]
mod tests {
    use super::super::anim_lady_gen as la;
    use super::super::colliders_gen::LADY;
    use super::super::consts::LADY_CIRCLE;
    use super::*;

    #[test]
    fn hermite_matches_linear_tangents_and_steps() {
        let lin = [Key { t: 0.0, v: 0.0, i: 0.0, o: 10.0 }, Key { t: 1.0, v: 10.0, i: 10.0, o: 0.0 }];
        assert!((eval(&lin, 0.5) - 5.0).abs() < 1e-4);
        assert_eq!(eval(&lin, -1.0), 0.0);
        assert_eq!(eval(&lin, 2.0), 10.0);
        let step = [Key { t: 0.0, v: 1.0, i: 0.0, o: f32::INFINITY }, Key { t: 0.5, v: 0.0, i: 0.0, o: 0.0 }];
        assert_eq!(eval(&step, 0.49), 1.0);
        assert_eq!(eval(&step, 0.5), 0.0);
    }

    #[test]
    fn lady_idle_intro_end_and_taurus_attack_colliders_follow_the_clips() {
        // anim_level_flying_blimp_blimp_idle: radio 110, offset (80, 25)
        assert_eq!(root_circle(LADY[la::S_IDLE as usize], 0.1, LADY_CIRCLE), Some((80.0, 25.0, 110.0)));
        // intro_start no anima el collider: queda el del prefab
        assert_eq!(root_circle(LADY[la::S_INTRO_START as usize], 0.5, LADY_CIRCLE), Some(LADY_CIRCLE));
        // intro_end solo cambia el radio (110)
        assert_eq!(root_circle(LADY[la::S_INTRO_END as usize], 0.5, LADY_CIRCLE).map(|c| c.2), Some(110.0));
        // Taurus_Attack apaga el collider de la raiz en mitad del clip (m_Enabled 1 1 0 0 0 1)
        let taurus = LADY[la::S_TAURUS_ATTACK as usize];
        let off = (0..200).any(|k| root_circle(taurus, k as f32 / 60.0, LADY_CIRCLE).is_none());
        assert!(off);
    }
}
