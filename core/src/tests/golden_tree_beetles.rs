//! Escarabajos del arbol en BossCapture: activaciones (paso de quieto a moverse) y muertes (fila H con el collider
//! apagado) que el arnes toma de Steam, y su estado en la fila de arranque.
use super::*;

pub(super) fn beetle_state(clip: &str) -> u8 {
    match clip {
        "anim_platforming_level_beetle_turn_1" => beetle_anim::S_TURN,
        "anim_platforming_level_beetle_idle_2" => beetle_anim::S_IDLE_2,
        _ => beetle_anim::S_IDLE,
    }
}

impl Audit {
    /// Activaciones y muertes de los escarabajos en Steam. Activate en el Update del cuadro A: OnStart en A+1 (primer
    /// paso del tween en el punto de salida) y el primer movimiento en la fila A+3; si estaba en otro sitio (fin del
    /// path anterior) el salto al punto de salida ya se ve en la fila A+2. Muerte: fila H con el collider apagado en esa
    /// misma fila y encendido en la anterior (Die en el cuadro anterior).
    pub(super) fn load_beetles(&mut self) {
        let max_f = self.rows.keys().map(|k| k.0).max().unwrap_or(0);
        let mut acts = Vec::new();
        let mut kills = Vec::new();
        for (i, d) in BEETLES.iter().enumerate() {
            let s = beetle::path_lerp(BEETLE_PATHS[d.path], 0.0);
            let start = (d.x + s.0, d.y + s.1);
            let pos = |f: u32| self.a(f, d.name).map(|a| (a.0, a.1));
            let col = |f: u32| self.rows.get(&(f, d.name.to_string())).and_then(|r| r.b).map(|b| b.4);
            for f in 2..=max_f {
                let (Some(p0), Some(p1), Some(p2)) = (pos(f - 2), pos(f - 1), pos(f)) else { continue };
                if p0 == p1 && p1 != p2 {
                    let at_start = (p1.0 - start.0).abs() < 0.01 && (p1.1 - start.1).abs() < 0.01;
                    let act = if at_start { f.saturating_sub(3) } else { f.saturating_sub(2) };
                    acts.push((act, i));
                }
                // impacto que lo mata: el collider se apaga en esa fila o, tras la pausa del golpe (EX, Steam 151004
                // f3695-3702), en la primera fila que vuelve a correr; un impacto que no mata lo deja encendido
                if self.rows.get(&(f, d.name.to_string())).is_some_and(|r| r.hit) && col(f - 1) == Some(true) {
                    let norm = |g: u32| self.a(g, d.name).map(|a| a.3);
                    let mut g = f;
                    while g < f + 12 && col(g) == Some(true) && norm(g) == norm(g - 1) {
                        g += 1;
                    }
                    if col(g) == Some(false) {
                        // bits 16+: el golpe abre la pausa en el acto (sin LateUpdate): el collider sigue hasta el final
                        kills.push((f - 1, if g > f { i + 16 } else { i }));
                    }
                }
            }
        }
        for (f, i) in acts {
            self.beetle_act.insert(f, i);
        }
        for (f, i) in kills {
            *self.beetle_kill.entry(f).or_default() |= 1 << i;
        }
    }

    /// Escarabajos como en la fila `f`: fase del Animator y, si ya iban por el path (se movio en la fila f+1), el tramo
    /// y el progreso de su tween.
    pub(super) fn init_state(&self, f: u32, state: &mut GameState) {
        for (i, d) in BEETLES.iter().enumerate() {
            let Some((x, y, clip, n)) = self.a(f, d.name).cloned() else { continue };
            crate::levels::tree::enemies::harness_beetle_anim(state, i, beetle_state(&clip), n * clip_len(&clip));
            let moving = self.a(f + 1, d.name).is_some_and(|b| b.0 != x || b.1 != y);
            if moving {
                crate::levels::tree::enemies::harness_beetle_midpath(state, i, x, y);
            }
        }
    }
}
