//! Plataformas que mueven los enemigos del arbol (LevelPlatform de los mosquitos) antes del arrastre del jugador.
use super::*;

/// Plataformas que mueven los enemigos (mosquitos): corrutinas de Update antes del arrastre del jugador.
pub fn step_platforms(g: &mut ForestGame, _dt: f32) {
    mosquito::place(g);
    #[cfg(test)]
    MOVER_SYNC.with(|v| {
        for &(i, x, y, on) in v.borrow().iter() {
            let k = i.wrapping_sub(super::super::movers::N_PINGPONG);
            if i >= super::super::movers::N_PINGPONG && g.en.mosq[k].phase != mosquito::P_SYNC {
                continue;
            }
            g.movers[i].x = x;
            g.movers[i].y = y;
            if i >= super::super::movers::N_PINGPONG {
                let q = &super::super::scene_gen::MOSQS[k];
                g.en.mosq[k].y = y - q.plat.1;
                // isActive mientras Rust no lo lleva: encendido y fuera de activate_cr (en su vaiven)
                let dy = y - q.plat.1 - q.y;
                let letters = g.en.mosq[k].flags & mosquito::F_LETTERS;
                g.en.mosq[k].flags = if on { mosquito::F_PLATFORM } else { 0 }
                    | if on && (-36.0..=0.01).contains(&dy) {
                        mosquito::F_ACTIVE | mosquito::F_LETTERS
                    } else {
                        letters
                    };
                for (c, col) in super::super::scene_gen::COLLIDERS.iter().enumerate() {
                    if col.mover >= 0 && col.mover as usize == i {
                        g.set_col_enabled(c as i16, on);
                    }
                }
            }
        }
    });
    // Only the current parent can detach the player. Check all its
    // colliders, as before, even if a future platform has several.
    if g.parent < 0 {
        return;
    }
    let parent = super::super::scene_gen::COLLIDERS[g.parent as usize].mover;
    if parent < super::super::movers::N_PINGPONG as i8 {
        return;
    }
    let on = super::super::scene_gen::COLLIDERS
        .iter()
        .enumerate()
        .any(|(c, col)| col.mover == parent && g.col_enabled(c as i16));
    if !on {
        // TreePlatformingLevelMosquito.KillPlatform: platform.transform.DetachChildren() suelta al jugador sin
        // ClearParent (conserva la escala en mundo); el Move() siguiente ya no va en su espacio local
        // (Steam 150445 f6034: 8.166 px en vez de 7.676).
        g.parent = -1;
        g.local_par = -1;
        // KillPlatform corre en la fase de colisiones, antes del Update del cuadro anterior: su SetScale ya
        // fue sin padre (escala 1; Steam 150445 f6034 vuelve a 25 de ancho)
        if g.scaled_last {
            g.sx_world = 1.0;
            g.sx_pending = 1.0;
        }
    }
}
