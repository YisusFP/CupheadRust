// Ataques base de Hilda: disparo y tornado (shoot_cr / tornado_cr)
// Extraido de attacks.rs (sin cambios de logica).
use super::*;

/// shoot_cr: espera 0.5, Shoot_Start, proyectil "HA", 0.7 s + hesitacion, vuelve a Idle.
pub fn shoot_update(game: &mut BlimpGame, dt: f32) {
    let hesitate = sp(game).shoot.hesitate_after_attack_range;
    let mut fire = false;
    let l = &mut game.lady;
    match l.sub {
        0 => {
            l.timer += dt;
            if l.timer >= 0.5 {
                game.sfx |= SFX_FIRE;
                l.anim.play(la::S_SHOOT_START);
                l.sub = 1;
                l.timer = 0.0;
            }
        }
        1 => {
            if l.anim.state == la::S_SHOOT_END {
                fire = true;
                l.timer = 0.0;
                l.sub = 2;
            }
        }
        2 => {
            l.timer += dt;
            if l.timer >= 0.7 {
                #[allow(unused_mut)]
                let mut d = rand_range(&mut game.rng, hesitate.0, hesitate.1);
                #[cfg(test)]
                if let Some(w) = super::super::sync::wait_for(
                    &[super::super::sync::K_SHOOT, super::super::sync::K_TORNADO],
                    hesitate,
                    0.0,
                ) {
                    d = w;
                }
                l.timer = d;
                l.sub = 3;
            }
        }
        _ => {
            l.timer -= dt;
            if l.timer <= 0.0 {
                l.state = S_IDLE;
                l.sub = 0;
                l.pattern_ready = true;
            }
        }
    }
    if fire {
        shots::spawn_ha(game);
    }
}

/// tornado_cr: para, invoca el tornado, Tornado_Start/Hold, espera y vuelve a Idle.
pub fn tornado_update(game: &mut BlimpGame, dt: f32) {
    let p = sp(game).tornado;
    let mut spawn = false;
    let l = &mut game.lady;
    match l.sub {
        0 => {
            l.timer += dt;
            if l.timer >= 0.2 {
                game.loops &= !SFX_PEDAL_LOOP;
                game.sfx |= SFX_TORNADO;
                spawn = true;
                l.anim.play(la::S_TORNADO_START);
                l.sub = 1;
                l.timer = 0.0;
            }
        }
        1 => {
            if l.anim.state == la::S_TORNADO_HOLD {
                l.timer = 0.0;
                l.sub = 2;
            }
        }
        2 => {
            l.timer += dt;
            if l.timer >= p.loop_duration {
                l.trigger(la::P_FINISHTORNADO);
                l.sub = 3;
            }
        }
        3 => {
            if l.anim.state == la::S_IDLE {
                game.loops |= SFX_PEDAL_LOOP;
                l.moving = true;
                l.timer = 0.0;
                l.sub = 4;
            }
        }
        _ => {
            l.timer += dt;
            if l.timer >= p.hesitate_after_attack {
                l.state = S_IDLE;
                l.sub = 0;
                l.pattern_ready = true;
            }
        }
    }
    if spawn {
        shots::spawn_tornado(game);
    }
}
