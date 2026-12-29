//! Golpes del Super Art III: DamageDealer(5.1, 0.22) del BoxCollider2D de 200x300 de Player_Super_Ghost.prefab, con un
//! temporizador por objetivo.
use super::*;

/// DamageDealer.timers: segundos que faltan para volver a danar a cada objetivo.
#[derive(Clone, Copy)]
pub struct GhostTimers {
    boss: f32,
    side: f32,
    minis: [f32; MAX_ENEMY_BULLETS],
}

impl GhostTimers {
    pub const NEW: GhostTimers = GhostTimers { boss: 0.0, side: 0.0, minis: [0.0; MAX_ENEMY_BULLETS] };

    /// Dano al jefe en este cuadro (ya con su primer `tick`).
    #[cfg(test)]
    pub fn just_hit(&self) -> bool {
        self.boss > SUPER_GHOST_RATE - 0.02
    }

    /// DamageDealer.Update: corren aunque ya no lo toque.
    pub fn tick(&mut self, dt: f32) {
        for t in self.minis.iter_mut().chain([&mut self.boss, &mut self.side]) {
            *t = (*t - dt).max(0.0);
        }
    }
}

/// Circulos que cubren la caja de 200x300 (dx, dy, radio); solo quedan fuera las puntas de las esquinas (17 px).
const BOX: [(f32, f32, f32); 7] = [
    (0.0, 0.0, 100.0),
    (0.0, 50.0, 100.0),
    (0.0, -50.0, 100.0),
    (60.0, 110.0, 40.0),
    (-60.0, 110.0, 40.0),
    (60.0, -110.0, 40.0),
    (-60.0, -110.0, 40.0),
];
const HALF_W: f32 = 100.0;
const HALF_H: f32 = 150.0;

/// Un paso de fisica con la caja en (cx, cy), girada (seno, coseno). true si dano a alguien. Los niveles con tabla de
/// enganches solo dicen un objetivo por circulo: si toca a la vez al jefe y a un esbirro, golpea al primero que den.
pub(crate) fn hit_super_ghost(
    state: &mut GameState,
    cx: f32,
    cy: f32,
    (s, c): (f32, f32),
    timers: &mut GhostTimers,
) -> bool {
    if state.hp <= 0 || state.level_won {
        return false;
    }
    let circles = BOX.map(|(x, y, r)| (cx + x * c - y * s, cy + x * s + y * c, r));
    // semiejes de la caja alineada que la contiene
    let (hw, hh) = (HALF_W * c.abs() + HALF_H * s.abs(), HALF_W * s.abs() + HALF_H * c.abs());
    let mut any = false;
    if timers.boss <= 0.0
        && circles
            .iter()
            .any(|&(x, y, r)| enemy_hit_circle(x, y, r, state) && damage_boss(state, SUPER_GHOST_DAMAGE, false, false))
    {
        timers.boss = SUPER_GHOST_RATE;
        any = true;
    }
    if timers.side <= 0.0
        && state.level_id == LEVEL_DEVIL
        && crate::levels::devil::check_devil_minion_beam(state, cx, cy, hw, hh, SUPER_GHOST_DAMAGE)
    {
        timers.side = SUPER_GHOST_RATE;
        any = true;
    }
    if timers.side <= 0.0 && state.veggies.radish.active && !state.veggies.radish.dead {
        let (rx, ry, rhw, rhh) = radish_hurtbox(&state.veggies.radish);
        if (cx - rx).abs() < hw + rhw && (cy - ry).abs() < hh + rhh {
            damage_radish(state, SUPER_GHOST_DAMAGE, false, false);
            timers.side = SUPER_GHOST_RATE;
            any = true;
        }
    }
    for i in 0..MAX_ENEMY_BULLETS {
        let eb = state.enemy_bullets[i];
        if !eb.active || eb.kind != 2 {
            timers.minis[i] = 0.0; // el siguiente en ocupar el espacio es otro objetivo
            continue;
        }
        if timers.minis[i] <= 0.0
            && crate::levels::veggies::carrot_minis::collider_on(&eb)
            && circles.iter().any(|&(x, y, r)| mini_carrot_hurtbox_hit(x, y, r, &eb, mini_scale(i)))
        {
            timers.minis[i] = SUPER_GHOST_RATE;
            state.enemy_bullets[i].hp -= SUPER_GHOST_DAMAGE;
            if eb.hp > 0.0 && state.enemy_bullets[i].hp <= 0.0 {
                state.enemy_bullets[i].death_delay = 0.10;
                state.sfx_flags |= SFX_CARROT_BOMB;
            }
            any = true;
        }
    }
    if any {
        // DamageReceiver.pauseAnim_cr: todo golpe de un super sacude la camara
        crate::vfx::trigger_shake(state, 10.0, 0.6);
    }
    any
}
