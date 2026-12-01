// OVNIs de la fase luna (FlyingBlimpLevelUFO)
// Extraido de moon.rs (sin cambios de logica).
use super::*;

pub(super) fn spawn_ufo(game: &mut BlimpGame) {
    let p = props::STATES[game.state_index as usize].u_fo;
    let mut ty = [""; TOKENS];
    let n = split_row(p.ufostring[game.moon.ufo_row as usize], &mut ty, ',');
    let letter = if n > 0 { ty[(game.moon.ufo_idx as usize) % n] } else { "A" };
    let kind = if letter.starts_with('B') { 1 } else { 0 };
    game.moon.ufo_idx = if n > 0 { (((game.moon.ufo_idx as usize) + 1) % n) as u8 } else { 0 };
    for u in &mut game.ufos {
        if !u.active {
            *u = Ufo {
                x: UFO_POS[0].0,
                y: UFO_POS[0].1,
                t: 0.0,
                beam_t: 0.0,
                state: 0,
                kind,
                beam_clock: 0.0,
                beam_on: false,
                counted: false,
                active: true,
            };
            return;
        }
    }
}

fn move_towards(x: &mut f32, y: &mut f32, tx: f32, ty: f32, speed: f32, dt: f32) -> bool {
    let (dx, dy) = (tx - *x, ty - *y);
    let len = crate::math::sqrtf(dx * dx + dy * dy);
    let step = speed * dt;
    if len <= step || len < 0.0001 {
        *x = tx;
        *y = ty;
        return true;
    }
    *x += dx / len * step;
    *y += dy / len * step;
    false
}

pub(super) fn update_ufos(game: &mut BlimpGame, dt: f32, px: f32, _py: f32) {
    let p = props::STATES[game.state_index as usize].u_fo;
    for u in &mut game.ufos {
        if !u.active {
            continue;
        }
        u.t += dt;
        match u.state {
            0 => {
                if move_towards(&mut u.x, &mut u.y, UFO_POS[1].0, UFO_POS[1].1, p.ufospeed, dt) {
                    u.state = 1;
                }
            }
            1 => {
                if move_towards(&mut u.x, &mut u.y, UFO_POS[2].0, UFO_POS[2].1, p.ufospeed, dt) {
                    u.state = 2;
                }
            }
            _ => {
                u.x -= p.ufospeed * dt;
                let proximity = if u.kind == 0 { p.ufoproximity_a } else { p.ufoproximity_b };
                let dist = px - u.x;
                if !u.counted && dist > -proximity && dist < proximity {
                    u.counted = true;
                    u.beam_t = p.ufowarning_beam_duration + p.beam_duration;
                }
                if u.beam_t > 0.0 {
                    u.beam_t -= dt;
                    let elapsed = p.ufowarning_beam_duration + p.beam_duration - u.beam_t;
                    if u.beam_on {
                        u.beam_clock += dt;
                    }
                    if elapsed >= p.ufowarning_beam_duration && !u.beam_on {
                        u.beam_on = true;
                        u.beam_clock = 0.0;
                        game.sfx |= SFX_UFO_LASER;
                    }
                    if u.beam_t <= 0.0 {
                        u.beam_t = 0.0;
                        u.beam_on = false;
                        u.beam_clock = 0.0; // trigger End -> beam_end
                    }
                }
                if u.beam_ended() && u.beam_clock < UFO_BEAM_END_LEN + 1.0 {
                    u.beam_clock += dt;
                }
                if u.x < -690.0 {
                    u.active = false;
                }
            }
        }
    }
}
