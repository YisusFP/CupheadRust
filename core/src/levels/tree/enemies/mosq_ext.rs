//! Mosquitos: lo que pasa fuera de sus corrutinas de cada Update: balas que los apagan (fase de colisiones), cuadros
//! en la pausa del parry y la fase de goTo_cr que el arnes corrige.
use super::*;

/// BoxCollider2D del mosquito (sin la plataforma): (medio lado, offset y) en mundo. Los 5 de DragonflyMiniBoss
/// llevan 60 x 60 centrado; los de Gameplay 25 x 25 con offset y -23.4 (escala 0.94).
fn body(k: usize) -> (f32, f32) {
    if k < 5 { (30.0 * 0.94, 0.0) } else { (12.5 * 0.94, -23.4 * 0.94) }
}

/// Fase de colisiones: una TreePlatformingLevelDragonflyProjectile que toca el collider del mosquito -> KillPlatform
/// (die_cr da su primer paso aqui y el Update de este cuadro no lo repite).
pub fn shots_hit(g: &mut ForestGame) {
    for k in 0..MOSQS.len() {
        let s = g.en.mosq[k];
        if s.phase == P_SYNC || s.flags & F_PLATFORM == 0 {
            continue;
        }
        let (h, oy) = body(k);
        let b = (MOSQS[k].x, s.y + oy, h, h);
        if g.en.df_shots.iter().any(|sh| sh.active() && super::super::df_shot::touches(sh, b)) {
            kill(g, k, 1.0 / 60.0);
            g.en.mosq_hit |= 1 << k;
        }
    }
}

/// Cuadro en la pausa del parry (PauseManager: sin Update; Time.deltaTime sigue, CupheadTime.Delta es 0):
/// - goTo_cr espera en WaitForPause_CR despues de sumar su t; si la pausa acaba en este cuadro sigue antes de las
///   corrutinas (144823 f3901: el mosquito ya baja en la fila siguiente).
/// - WaitForSeconds(0) de down_cr/up_cr y el de delay_start_cr cuentan tiempo de Unity: arrancan su goTo_cr.
/// - activate_cr sigue con Delta 0 (su Lerp aun acerca la y); die_cr y reappear no avanzan.
pub fn paused(g: &mut ForestGame, ending: bool) {
    const DT: f32 = 1.0 / 60.0;
    for k in 0..MOSQS.len() {
        let s = g.en.mosq[k];
        match s.phase {
            P_START => step_one(g, k, DT),
            P_RISE => {
                let q = &MOSQS[k];
                let t = g.movers[N_PINGPONG + k].t;
                if t < q.return_time {
                    let val = ease_in_out_sine(0.0, 1.0, t / q.return_time);
                    let y = y_of(g, k);
                    set_y(g, k, y + (q.y - y) * val);
                }
            }
            P_W0_DOWN | P_W0_UP | P_HOLD => step_one(g, k, DT),
            P_DOWN | P_UP | P_FALL | P_BOUNCE => {
                if !check(g, k, DT) && ending {
                    goto_body(g, k, DT);
                }
            }
            _ => {}
        }
    }
}

/// Golden Master (replay asistido, como flower::plats::sync_y): goTo_cr suma el Time.deltaTime de render, que la
/// traza no graba, y al cabo de unos ciclos el cruce de `t >= 1.5` cae un cuadro antes o despues. Con la y de Steam
/// del mismo cuadro se corrige la fase del vaiven libre (lejos de los extremos, donde el arco coseno es ambiguo).
#[cfg(test)]
pub fn harness_sync_y(g: &mut ForestGame, k: usize, y: f32) {
    let s = g.en.mosq[k];
    if s.phase != P_DOWN && s.phase != P_UP {
        return;
    }
    let (a, b, time, _) = leg(&s);
    let sy = MOSQS[k].y;
    let phase = |yy: f32| -> Option<f32> {
        let u = (yy - sy - a) / (b - a);
        (0.05..=0.95).contains(&u).then(|| (1.0 - 2.0 * u).acos() / core::f32::consts::PI)
    };
    if let (Some(ps), Some(pr)) = (phase(y), phase(s.y)) {
        g.movers[N_PINGPONG + k].t += (ps - pr) * time;
        g.en.mosq[k].y = y;
    }
}

/// Solo dibujo: check_platform_cr en su `while (childCount > 0)` (Animator "Struggling").
pub fn struggling(s: &MosqState) -> bool {
    s.flags & F_ON != 0
}

/// Solo dibujo: die_cr en marcha (trigger "Death").
pub fn dying(s: &MosqState) -> bool {
    s.phase == P_DIE
}

/// Solo dibujo: el Animator ya tiene FirstLetter/SecondLetter.
pub fn letters_set(s: &MosqState) -> bool {
    s.flags & F_LETTERS != 0
}
