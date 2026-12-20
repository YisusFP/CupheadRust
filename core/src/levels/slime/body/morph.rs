// Extraido de mod.rs (sin cambios de logica).
use super::*;

pub(super) fn update_morph(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    s.morph_timer += dt;
    s.timer += dt;
    let on = s.morph_timer >= MORPH_QMARK_ON && s.morph_timer < MORPH_QMARK_OFF;
    if on && !s.qmarks_on {
        s.qmark_timer = 0.0; // QuestionMarksOn: los signos arrancan su propio reloj
    }
    s.qmarks_on = on;
    if s.qmarks_on {
        s.qmark_timer += dt;
    }
    if s.morph_timer >= MORPH_TO_BIG {
        // evento TurnBig: desaparece el pequeno y arranca el grande en su sitio
        s.mode = MODE_BIG;
        s.first_time = true;
        s.first_punch = false;
        s.punch_blink = true; // FirstPunch = true hasta el primer punetazo
        // jumps_before_punch se conserva: el grande lo recibio en LevelInit (Main: 3 Regular/Experto, 4 Simple).
        s.wants_transform = false;
        s.qmarks_on = false;
        s.in_air = false;
        s.vy = 0.0;
        s.turn_timer = 0.0;
        s.move_dir = s.facing;
        state.enemy.y = state.ground_y;
        let p = mode_props(state);
        if p.tomb_trigger > 0.0 && state.enemy.hp / p.hp < p.tomb_trigger {
            // Un golpe grande pudo cruzar ambos umbrales del timeline antes del morph.
            begin_big_death(s);
        } else {
            start_jump_cycle(state, s);
        }
    }
}

pub(super) fn update_dying(state: &mut GameState, s: &mut SlimeState, dt: f32) {
    if s.die_on_land {
        // AirDeath: cae hasta el suelo y luego reproduce la muerte en tierra
        s.vy = s.vy.min(0.0);
        s.vy -= s.gravity.max(6500.0) * dt;
        state.enemy.y += s.vy * dt;
        set_anim(s, A_BIG_DEATH_FALLING);
        if state.enemy.y <= state.ground_y {
            state.enemy.y = state.ground_y;
            s.in_air = false;
            s.die_on_land = false;
            crate::vfx::spawn_vfx(state, VFX_GROUND_DUST, 0, state.enemy.x, state.ground_y, 0.0, 0.0, 0.0, 0.0, 1);
            crate::vfx::trigger_shake(state, 12.5, 0.5); // 5 * 2.5 / 0.2 * 2.5
            s.death_timer = 0.0;
            set_anim(s, A_BIG_DEATH_LOOP);
            s.sfx_flags |= SLIME_SFX_BIG_DEATH;
        }
        return;
    }
    s.death_timer += dt;
    if s.anim == A_BIG_DEATH_GROUND && s.death_timer >= DEATH_GROUND_LEN {
        s.death_timer = 0.0;
        set_anim(s, A_BIG_DEATH_LOOP);
        s.sfx_flags |= SLIME_SFX_BIG_DEATH;
    }
    // transformToTombstone_cr: espera Death_Loop y luego 3.5s (tanto AirDeath como GroundDeath reinician death_timer al entrar)
    if s.anim == A_BIG_DEATH_LOOP && s.death_timer >= TOMB_WAIT_AFTER_DEATH {
        tombstone::start_intro(state, s);
    }
}
