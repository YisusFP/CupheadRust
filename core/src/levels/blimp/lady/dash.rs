// Dash de Hilda (FlyingBlimpLevelBlimpLady: dash_cr)
// Extraido de lady.rs (sin cambios de logica).
use super::*;

/// Mezcla Dash_Start -> Dash_Hold de animator_level_flying_blimp_blimp_lady: 0.1 x 0.4583 s.
const DASH_START_BLEND: f32 = 0.1 * 0.4583333;

/// dash_cr: D0.5,1 -> inhala, Dash_Start, hold, exhala, vuela a -1280 y vuelve hasta startPos.
pub(super) fn dash(game: &mut BlimpGame, dt: f32) {
    let mut stop_pedal = false;
    let mut start_pedal = false;
    {
        let l = &mut game.lady;
        match l.sub {
            0 => {
                l.timer += dt; // patternString "D0.5,1"
                if l.timer >= 0.5 {
                    l.sub = 1;
                    l.timer = 0.0;
                }
            }
            1 => {
                l.timer += dt;
                if l.timer >= 0.1 {
                    stop_pedal = true;
                    game.sfx |= SFX_INHALE;
                    l.anim.play(la::S_DASH_START);
                    l.sub = 2;
                }
            }
            2 => {
                // WaitForAnimationToEnd("Dash_Start") mira el estado actual, que Unity no cambia hasta terminar la
                // mezcla Dash_Start -> Dash_Hold (m_TransitionDuration 0.1 de Dash_Start, no fija; gen_animator no
                // la exporta): ~3 cuadros despues de entrar a Dash_Hold (Steam 130144: exhale en 2218).
                if l.anim.state == la::S_DASH_HOLD && l.anim.t >= DASH_START_BLEND {
                    l.sub = 3;
                    l.timer = 0.0;
                }
            }
            3 => {
                l.timer += dt;
                let hold = props::STATES[game.state_index as usize].dash_summon.hold;
                if l.timer >= hold {
                    game.sfx |= SFX_EXHALE;
                    l.anim.set_bool(la::P_DEFLATE, true);
                    l.sub = 4;
                    l.timer = 0.0;
                }
            }
            4 => {
                l.timer += dt;
                if l.timer >= 0.2 {
                    l.fading = true;
                    start_constellation_fade(l, 1);
                    game.sfx |= SFX_CONST_LOOP;
                    let cs = constellation_state(l.constellation);
                    l.cst.play(cs);
                    l.trigger(la::P_MOVE);
                    l.sub = 5;
                }
            }
            5 => {
                l.x -= 2700.0 * dt; // dashSpeed
                if l.x <= -1280.0 {
                    l.dash_explosions = false;
                    l.trigger(la::P_TOOFF);
                    l.sub = 6;
                    l.timer = 0.0;
                }
            }
            6 => {
                l.timer += dt;
                let reeentry = props::STATES[game.state_index as usize].dash_summon.reeentry_delay;
                if l.timer >= reeentry {
                    l.trigger(la::P_STARTSUMMON);
                    game.sfx |= SFX_CONST_TRANSFORM;
                    start_pedal = true;
                    let mut end_x = LADY_START.0;
                    if l.constellation == C_GEMINI {
                        end_x += 100.0; // endPos.x = startPos.x + 100
                        reset_pivot(l, end_x, LADY_START.1);
                    }
                    l.end_x = end_x;
                    l.y = LADY_START.1;
                    l.sub = 7;
                    l.started_clouds = false;
                }
            }
            7 => {
                if !l.started_clouds && l.x >= TRANSFORMATION_X {
                    l.fading = false;
                    start_constellation_fade(l, 2); // dash_cr: fade + spawn_clouds_cr, sin sonido
                    l.started_clouds = true;
                }
                let summon_speed = props::STATES[game.state_index as usize].dash_summon.summon_speed;
                if l.x < l.end_x {
                    l.x = (l.x + summon_speed * dt).min(l.end_x);
                }
                if l.x >= l.end_x {
                    l.summon = props::STATES[game.state_index as usize].name != props::States::Generic;
                    stop_pedal = true;
                    l.l1.play(la::S_L1_BIG_CLOUD);
                    l.small_clouds = false;
                    l.anim.set_bool(la::P_DEFLATE, false);
                    l.sub = 8;
                }
            }
            _ => {}
        }
    }
    if stop_pedal {
        game.loops &= !SFX_PEDAL_LOOP;
    }
    if start_pedal {
        game.loops |= SFX_PEDAL_LOOP;
    }
}
