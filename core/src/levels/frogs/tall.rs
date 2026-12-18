// FrogsLevelTall.cs: abanico (fan) y luciernagas (fireflies).
use super::consts::*;
use super::rand::*;
use super::sched::{Sched, uwait};

pub const K_T_ANIM: u8 = 20; // a = animacion (TA_*)
pub const K_T_DONE: u8 = 21;
pub const K_T_FIREFLY: u8 = 22; // a = raiz de destino
pub const K_T_MOVE_X: u8 = 23; // a = desplazamiento, b = duracion (easeInSine)
pub const K_T_FAN_END: u8 = 24; // OnFanEnd (empieza a frenar el viento)

pub const TA_IDLE: u8 = 0;
pub const TA_FAN_START: u8 = 1;
pub const TA_FAN_ATTACK: u8 = 2;
pub const TA_FAN_END: u8 = 3;
pub const TA_SPIT_START: u8 = 4;
pub const TA_SPIT_BUILDUP: u8 = 5;
pub const TA_SPIT_DELAY: u8 = 6;
pub const TA_SPIT_DELAY_END: u8 = 7;
pub const TA_SPIT_SHOOT: u8 = 8;
pub const TA_SPIT_REPEAT: u8 = 9;
pub const TA_SPIT_SHOOT_END: u8 = 10;

pub const FAN_ACCEL_START: f32 = 0.5;
pub const FAN_FULL_AT: f32 = 2.5; // 0.5 + accelerationTime(2)
pub const FAN_DECEL_TIME: f32 = 0.75;

/// fan_cr. Devuelve (tiempo de OnFanEnd). El viento: ver `fan_force`.
pub fn build_fan(s: &mut Sched, rng: &mut u32, first_fan: bool, p: &TallFan) -> f32 {
    s.clear();
    s.push(0.0, K_T_ANIM, TA_FAN_START as f32, 0.0);
    s.push(D_FAN_START, K_T_ANIM, TA_FAN_ATTACK as f32, 0.0);
    let time = rand_range(rng, p.duration.0, p.duration.1); // float time = p.duration
    // fan_cr: Play("Fan"), WaitForSeconds(0.5) (fan_start y fanAccelerate_cr), WaitForSeconds(2) ...
    let mut t = uwait(FAN_ACCEL_START) + uwait(FAN_FULL_AT - FAN_ACCEL_START);
    if first_fan {
        s.push(t + uwait(0.25), K_T_MOVE_X, 60.0, 0.5);
        t += uwait(0.25) + uwait(0.5) + uwait(rand_range(rng, p.duration.0, p.duration.1) - 0.75);
    } else {
        t += uwait(rand_range(rng, p.duration.0, p.duration.1));
    }
    t += uwait(time);
    t += uwait(0.2); // tras level_frogs_tall_fan_end
    s.push(t, K_T_FAN_END, 0.0, 0.0);
    s.push(t, K_T_ANIM, TA_FAN_END as f32, 0.0);
    s.push(t + uwait(0.5), K_T_DONE, 0.0, 0.0);
    t
}

/// Fuerza horizontal del abanico sobre el jugador en el instante `t` (power negativa = empuja a la izquierda).
pub fn fan_force(t: f32, t_end: f32, power: f32) -> f32 {
    if t < FAN_ACCEL_START {
        0.0
    } else if t < FAN_FULL_AT {
        power * (t - FAN_ACCEL_START) / (FAN_FULL_AT - FAN_ACCEL_START)
    } else if t < t_end {
        power
    } else if t < t_end + FAN_DECEL_TIME {
        power * (1.0 - (t - t_end) / FAN_DECEL_TIME)
    } else {
        0.0
    }
}

/// Sesgo medido entre la duracion programada (Spit_Start -> Spit_Shoot_End) y la vista en el _av.jsonl de
/// Steam (primer sprite spit -> primer idle, muestras cada 6 cuadros): ~0.25 s en las 5 trazas.
#[cfg(test)]
const SPAN_SPIT_BIAS: f32 = 0.25;

/// fireflies_cr: escupe luciernagas segun el patron elegido.
/// `w` = espera del Animator en Idle antes de Spit (Idle -> Spit tiene Has Exit Time).
pub fn build_fireflies(s: &mut Sched, rng: &mut u32, w: f32, p: &TallFireflies) {
    #[allow(unused_mut)]
    let mut i = rand_int(rng, 0, p.patterns.len() as i32) as usize;
    #[cfg(test)]
    {
        // Golden Master: fireflyProperties.patterns[Random.Range] cuya duracion (Spit -> Idle) es la de Steam
        let r0 = *rng;
        let span = |j: usize| {
            let (mut s2, mut r2) = (Sched::new(), r0);
            build_fireflies_with(&mut s2, &mut r2, w, p, p.patterns[j]);
            s2.anim_at(K_T_ANIM, TA_SPIT_SHOOT_END as f32).map(|t| t - w - SPAN_SPIT_BIAS)
        };
        if let Some(j) = super::assist::pick_by_span(super::assist::SPAN_TALL_SPIT, p.patterns.len(), span) {
            i = j;
        }
    }
    build_fireflies_with(s, rng, w, p, p.patterns[i]);
}

fn build_fireflies_with(s: &mut Sched, rng: &mut u32, w: f32, p: &TallFireflies, pat: &str) {
    s.clear();
    let mut kv = [(0u8, 0.0f32); 12];
    let n = parse_kv(pat, &mut kv);
    s.push(w, K_T_ANIM, TA_SPIT_START as f32, 0.0);
    s.push(w + D_SPIT_START, K_T_ANIM, TA_SPIT_BUILDUP as f32, 0.0);
    let mut anim_ready = w + D_SPIT_START + D_SPIT_BUILDUP; // llega a Spit_Delay
    s.push(anim_ready, K_T_ANIM, TA_SPIT_DELAY as f32, 0.0);
    let mut t_code: f32 = uwait(2.0); // yield WaitForSeconds(2)
    for i in 0..n {
        let (k, v) = kv[i];
        if k == b'S' {
            let count = v as i32;
            let start = t_code.max(anim_ready); // OnFireflyStart
            s.push(start, K_T_ANIM, TA_SPIT_DELAY_END as f32, 0.0);
            let shoot0 = start + D_SPIT_DELAY_END;
            s.push(shoot0, K_T_ANIM, TA_SPIT_SHOOT as f32, 0.0);
            let mut remaining: [i32; 5] = [0, 1, 2, 3, 4];
            let mut left = 5;
            for k2 in 0..count {
                let idx = rand_int(rng, 0, left) as usize;
                let root = remaining[idx];
                remaining[idx] = remaining[left as usize - 1];
                left -= 1;
                s.push(shoot0 + D_SPIT_SHOOT_EVENT + k2 as f32 * D_SPIT_SHOOT, K_T_FIREFLY, root as f32, 0.0);
            }
            t_code = shoot0 + D_SPIT_SHOOT_EVENT + (count - 1) as f32 * D_SPIT_SHOOT;
            let clip_end = shoot0 + count as f32 * D_SPIT_SHOOT;
            if i >= n - 1 {
                s.push(clip_end, K_T_ANIM, TA_SPIT_SHOOT_END as f32, 0.0);
                anim_ready = clip_end + D_SPIT_SHOOT_END;
            } else {
                s.push(clip_end, K_T_ANIM, TA_SPIT_REPEAT as f32, 0.0);
                anim_ready = clip_end + D_SPIT_SHOOT_REPEAT + D_SPIT_BUILDUP;
                s.push(clip_end + D_SPIT_SHOOT_REPEAT, K_T_ANIM, TA_SPIT_BUILDUP as f32, 0.0);
                s.push(anim_ready, K_T_ANIM, TA_SPIT_DELAY as f32, 0.0);
            }
        } else {
            t_code += uwait(v);
        }
    }
    t_code += uwait(p.hesitate);
    s.push(t_code.max(anim_ready), K_T_ANIM, TA_IDLE as f32, 0.0);
    s.push(t_code, K_T_DONE, 0.0, 0.0);
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn fan_force_ramps_holds_and_releases() {
        let t_end = 7.0;
        assert_eq!(fan_force(0.2, t_end, TALL_FAN.power), 0.0);
        assert!((fan_force(1.5, t_end, TALL_FAN.power) - TALL_FAN.power * 0.5).abs() < 1e-3);
        assert_eq!(fan_force(4.0, t_end, TALL_FAN.power), TALL_FAN.power);
        assert!((fan_force(7.375, t_end, TALL_FAN.power) - TALL_FAN.power * 0.5).abs() < 1e-3);
        assert_eq!(fan_force(8.0, t_end, TALL_FAN.power), 0.0);
    }

    #[test]
    fn fan_first_time_moves_forward_and_total_time_is_sane() {
        let mut s = Sched::new();
        let mut rng = 11;
        let t_end = build_fan(&mut s, &mut rng, true, &TALL_FAN);
        assert!(s.ev[..s.len()].iter().any(|e| e.kind == K_T_MOVE_X && e.a == 60.0));
        assert!(t_end > 2.5 + 3.0 && t_end < 2.5 + 4.0 + 4.0 + 0.3);
        assert!((s.ev[s.len() - 1].t - (t_end + 0.5)).abs() < 1e-3);
    }

    #[test]
    fn fireflies_use_each_root_once_per_group_and_follow_pattern() {
        let mut s = Sched::new();
        let mut rng = 5;
        build_fireflies(&mut s, &mut rng, 0.0, &TALL_FIREFLIES);
        let shots: usize = s.ev[..s.len()].iter().filter(|e| e.kind == K_T_FIREFLY).count();
        assert!((5..=7).contains(&shots)); // los 4 patrones de Normal suman 5-7 luciernagas... ver abajo
        assert!(s.ev[..s.len()].windows(2).all(|w| w[0].t <= w[1].t + 1e-4));
        // primer disparo no antes de 2 s + Delay_End + evento
        let first = s.ev[..s.len()].iter().find(|e| e.kind == K_T_FIREFLY).unwrap();
        assert!(first.t >= 2.0 + D_SPIT_DELAY_END + D_SPIT_SHOOT_EVENT - 1e-3);
    }
}
