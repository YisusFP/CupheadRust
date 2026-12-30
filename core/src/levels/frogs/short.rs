// FrogsLevelShort.cs: lineas de tiempo de rage, clap y roll (propiedades del estado actual, ver props.rs).
use super::consts::*;
use super::rand::*;
use super::sched::{Sched, UNITY_DT, uwait};

// Tipos de evento de la rana baja
pub const K_ANIM: u8 = 1; // a = animacion (SA_*)
pub const K_FIREBALL: u8 = 2; // a = indice de raiz, b = 1 si es parry
pub const K_CLAP: u8 = 3; // a = angulo (grados), b = 0 arriba / 1 abajo
pub const K_DONE: u8 = 4; // estado -> Complete
pub const K_HIDE: u8 = 5;
pub const K_FLIP_RIGHT: u8 = 6; // gira (scale -1), mira a la derecha y reaparece en x = b
pub const K_ROLL_MOVE: u8 = 7; // empieza a rodar: a = duracion
pub const K_SHAKE: u8 = 8; // temblor continuo de camara: a = intensidad (0 = EndShake)

pub const SA_IDLE: u8 = 0;
pub const SA_RAGE_START: u8 = 1;
pub const SA_RAGE_ANTIC_LOOP: u8 = 2;
pub const SA_RAGE_ANTIC_END: u8 = 3;
pub const SA_RAGE_ATTACK_LOOP: u8 = 4;
pub const SA_RAGE_ATTACK_END: u8 = 5;
pub const SA_CLAP_START: u8 = 6;
pub const SA_CLAP_SHOOT: u8 = 7;
pub const SA_CLAP_END: u8 = 8;
pub const SA_ROLL_START: u8 = 9;
pub const SA_ROLL_DELAY: u8 = 10;
pub const SA_ROLLING_START: u8 = 11;
pub const SA_ROLLING_LOOP: u8 = 12;
pub const SA_ROLLING_END: u8 = 13;

/// rage_cr: Rage -> espera anticipationDelay -> ataque; shotCount bolas cada shotDelay.
/// `w` = espera hasta que el Animator sale de Idle (WaitForAnimationToEnd("Rage") la incluye).
pub fn build_rage(s: &mut Sched, rng: &mut u32, w: f32, p: &ShortRage) {
    s.clear();
    s.push(w, K_ANIM, SA_RAGE_START as f32, 0.0);
    let mut t = w + D_RAGE_START;
    s.push(t, K_ANIM, SA_RAGE_ANTIC_LOOP as f32, 0.0);
    t += uwait(p.anticipation_delay);
    s.push(t, K_ANIM, SA_RAGE_ANTIC_END as f32, 0.0);
    t += D_RAGE_ANTIC_END;
    s.push(t, K_ANIM, SA_RAGE_ATTACK_LOOP as f32, 0.0);
    let parry = p.parry_patterns[rand_int(rng, 0, p.parry_patterns.len() as i32) as usize].as_bytes();
    let (mut root, mut pi) = (0usize, 0usize);
    for shot in 0..p.shot_count {
        // 0,65 s son 39 cuadros justos: con el Delta real de Unity caen en 39 o en 40, mitad y mitad (14 peleas de Steam).
        t += uwait(p.shot_delay) + (shot & 1) as f32 * UNITY_DT;
        s.push(t, K_FIREBALL, root as f32, if parry[pi].eq_ignore_ascii_case(&b'p') { 1.0 } else { 0.0 });
        root = (root + 1) % RAGE_ROOTS.len();
        pi = (pi + 1) % parry.len();
    }
    t += uwait(p.shot_delay);
    s.push(t, K_ANIM, SA_RAGE_ATTACK_END as f32, 0.0);
    t += uwait(p.hesitate);
    s.push(t, K_DONE, 0.0, 0.0);
}

/// clap_cr. Devuelve el angulo elegido para el clapRoot.
/// `w` = espera del Animator en Idle; el codigo no la espera (Play("Clap_Shoot") corta el clip).
pub fn build_clap(s: &mut Sched, rng: &mut u32, w: f32, p: &ShortClap) {
    s.clear();
    let angle = p.angles[rand_int(rng, 0, p.angles.len() as i32) as usize];
    let dir_down = rand_bool(rng); // clapDirection inicial (Down/Up)
    #[allow(unused_mut)]
    let mut i = rand_int(rng, 0, p.patterns.len() as i32) as usize;
    #[cfg(test)]
    {
        // Golden Master: clap.patterns[Random.Range] cuya duracion (Clap_Start -> Idle) es la de Steam
        let span = |j: usize| {
            let mut s2 = Sched::new();
            build_clap_with(&mut s2, w, p, angle, dir_down, p.patterns[j]);
            s2.anim_at(K_ANIM, SA_IDLE as f32).map(|t| t - w)
        };
        if let Some(j) = super::assist::pick_by_span(super::assist::SPAN_SHORT_CLAP, p.patterns.len(), span) {
            i = j;
        }
    }
    build_clap_with(s, w, p, angle, dir_down, p.patterns[i]);
}

fn build_clap_with(s: &mut Sched, w: f32, p: &ShortClap, angle: f32, mut dir_down: bool, pat: &str) {
    s.clear();
    let mut kv = [(0u8, 0.0f32); 12];
    let n = parse_kv(pat, &mut kv);
    let mut t = uwait(1.0 + p.shot_delay);
    if w < t {
        s.push(w, K_ANIM, SA_CLAP_START as f32, 0.0);
    }
    for i in 0..n {
        let (k, v) = kv[i];
        if k == b'S' {
            for ii in 0..(v as i32) {
                dir_down = !dir_down;
                let last = i == n - 1 && ii as f32 >= v - 1.0;
                s.push(t, K_ANIM, if last { SA_CLAP_END } else { SA_CLAP_SHOOT } as f32, 0.0);
                s.push(t + D_CLAP_SHOOT_EVENT, K_CLAP, angle, if dir_down { 1.0 } else { 0.0 });
                if last {
                    t += D_CLAP_END;
                }
                t += uwait(0.5);
            }
        } else {
            t += uwait(v);
        }
    }
    s.push(t, K_ANIM, SA_IDLE as f32, 0.0);
    t += uwait(p.hesitate);
    s.push(t, K_DONE, 0.0, 0.0);
}

/// roll_cr (state Roll de ShortRoll). Rueda hasta -(x+240), reaparece en -(x+140) mirando a la derecha.
pub fn build_roll(s: &mut Sched, start_x: f32, w: f32, p: &ShortRoll) {
    s.clear();
    s.push(w, K_ANIM, SA_ROLL_START as f32, 0.0);
    // roll_cr: yield null (un cuadro) y WaitForSeconds(1.2 + delay) -> OnRollContinue
    let t_cont = UNITY_DT + uwait(1.2 + p.delay);
    s.push(t_cont, K_ANIM, SA_ROLLING_START as f32, 0.0);
    s.push(t_cont, K_SHAKE, 4.0, 0.0); // CupheadLevelCamera.StartShake(4)
    let t_loop = t_cont + D_ROLLING_START;
    s.push(t_loop, K_ANIM, SA_ROLLING_LOOP as f32, 0.0);
    let t_move = (t_cont + uwait(1.0)).max(t_loop); // espera 1 s y a que arranque Roll_Loop
    s.push(t_move, K_ROLL_MOVE, p.time, -(start_x + 240.0));
    let mut t = t_move + uwait(p.time) + UNITY_DT; // bucle de t < time y el yield null del choque
    s.push(t, K_SHAKE, 0.0, 0.0); // EndShake(0.5) al chocar
    s.push(t, K_HIDE, 0.0, 0.0);
    t += uwait(p.return_delay);
    s.push(t, K_FLIP_RIGHT, 0.0, -(start_x + 140.0));
    s.push(t, K_ANIM, SA_ROLLING_END as f32, 0.0);
    t += uwait(1.0 + p.hesitate);
    s.push(t, K_DONE, 0.0, 0.0);
}

#[cfg(test)]
mod tests {
    use super::*;

    fn count(s: &Sched, kind: u8) -> usize {
        s.ev[..s.len()].iter().filter(|e| e.kind == kind).count()
    }

    #[test]
    fn rage_fires_shot_count_with_one_parry_per_three() {
        let mut s = Sched::new();
        let mut rng = 7;
        build_rage(&mut s, &mut rng, 0.0, &SHORT_RAGE);
        assert_eq!(count(&s, K_FIREBALL), 9);
        let parries = s.ev[..s.len()].iter().filter(|e| e.kind == K_FIREBALL && e.b == 1.0).count();
        assert_eq!(parries, 3);
        // primer disparo: Rage(0.875) + WaitForSeconds(1.0) + 0.2917 + WaitForSeconds(0.65), en frames de Unity
        let first = s.ev[..s.len()].iter().find(|e| e.kind == K_FIREBALL).unwrap();
        assert!((first.t - (0.875 + uwait(1.0) + 0.29166666 + uwait(0.65))).abs() < 1e-3);
        assert!(s.ev[s.len() - 1].kind == K_DONE);
    }

    #[test]
    fn clap_alternates_direction_and_shots_follow_pattern_sum() {
        let mut s = Sched::new();
        let mut rng = 3;
        build_clap(&mut s, &mut rng, 0.0, &SHORT_CLAP);
        let shots = count(&s, K_CLAP);
        assert_eq!(shots, 3); // los tres patrones de Normal tienen 3 "S:1"
        let dirs: Vec<f32> = s.ev[..s.len()].iter().filter(|e| e.kind == K_CLAP).map(|e| e.b).collect();
        assert!(dirs[0] != dirs[1] && dirs[1] != dirs[2]);
        assert!(s.ev[..s.len()].windows(2).all(|w| w[0].t <= w[1].t));
    }

    #[test]
    fn roll_total_time_matches_original() {
        let mut s = Sched::new();
        build_roll(&mut s, 543.0, 0.0, &SHORT_ROLL);
        // 1.2+2 =3.2 ; +1 =4.2 (mueve 1.7) ; 5.9 ; +0.8 ; +1+0.1, cada espera redondeada a frames de Unity
        let t_cont = UNITY_DT + uwait(1.2 + SHORT_ROLL.delay);
        let t_move = (t_cont + uwait(1.0)).max(t_cont + D_ROLLING_START);
        let t_crash = t_move + uwait(SHORT_ROLL.time) + UNITY_DT;
        let total = t_crash + uwait(SHORT_ROLL.return_delay) + uwait(1.0 + SHORT_ROLL.hesitate);
        assert!((s.ev[s.len() - 1].t - total).abs() < 1e-3);
        let m = s.ev[..s.len()].iter().find(|e| e.kind == K_ROLL_MOVE).unwrap();
        assert!((m.b - (-783.0)).abs() < 1e-3);
    }
}
