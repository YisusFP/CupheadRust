// Colisiones de Ribby & Croaks: balas del jugador contra los objetivos, dano al jugador y parry.
use super::anim::*;
use super::consts::{CEILING_Y, DEMON, GROUND_Y};
use super::game::*;
use super::morph::*;
use crate::levels::common::{box_box, circle_box, do_parry};
use crate::types::*;

/// Caja de la rana baja (BoxCollider2D de Frog_Short; los clips la mueven y la escalan por fotograma,
/// ver colliders.rs). Con scale -1 (mirando a la derecha) el offset x se voltea.
pub fn short_box(g: &FrogsGame) -> (f32, f32, f32, f32) {
    let s = &g.sim;
    let c = short_col(s.short.anim, g.short_anim_t);
    let sg = if s.short.facing_right { -1.0 } else { 1.0 };
    (s.short.x + c.0 * sg, s.short.y + c.1, c.2 * 0.5, c.3 * 0.5)
}
pub fn tall_box(g: &FrogsGame) -> (f32, f32, f32, f32) {
    let s = &g.sim;
    let c = tall_col(s.tall.anim, g.tall_anim_t);
    (s.tall.x + c.0, -233.0 + c.1, c.2 * 0.5, c.3 * 0.5)
}
pub fn morph_box() -> (f32, f32, f32, f32) {
    (MORPH_POS.0 - 180.3 * 0.9, MORPH_POS.1 + 329.2 * 0.9, 282.0 * 0.9, 338.3 * 0.9)
}
/// El objetivo secreto del demonio esta desactivado en el original.
pub(super) const DEMON_TRIGGER_ACTIVE: bool = false;
pub(super) const DEMON_BOX: (f32, f32, f32) = (-139.0, 81.0, 42.8);

#[inline]
fn sq(x: f32) -> f32 {
    x * x
}

/// Una bala del jugador (circulo) toca algun objetivo. Guarda cual en FrogsGame.last_target.
pub fn circle_hits(state: &mut GameState, cx: f32, cy: f32, r: f32) -> bool {
    let g = game(state);
    let s = &g.sim;
    let (sb, tb) = (short_box(g), tall_box(g));
    let mut found = (T_NONE, 0u8);
    for (i, f) in s.fireflies.iter().enumerate() {
        if f.collidable() && sq(cx - f.x + 7.0) + sq(cy - f.y) <= sq(50.0 + r) {
            found = (T_FIREFLY, i as u8);
            break;
        }
    }
    // scene_level_frogs: DEMONTRIGGER tiene m_IsActive = 0 y ningun script ni clip lo activa: nunca se puede golpear.
    if DEMON_TRIGGER_ACTIVE && found.0 == T_NONE && s.demon_alive && s.state != super::consts::State::Morph {
        let (x, y, h) = DEMON_BOX;
        if circle_box(cx, cy, r, x, y, h, h) {
            found = (T_DEMON, 0);
        }
    }
    // Los colliders siguen activos aunque no reciban dano (FINAL_FORM / maquina cerrada): la bala choca igual.
    if found.0 == T_NONE && !s.short.hidden {
        let b = sb;
        if circle_box(cx, cy, r, b.0, b.1, b.2, b.3) {
            found = (T_SHORT, 0);
        }
    }
    if found.0 == T_NONE && !s.tall_hidden {
        let b = tb;
        if circle_box(cx, cy, r, b.0, b.1, b.2, b.3) {
            found = (T_TALL, 0);
        }
    }
    if found.0 == T_NONE && s.morphed.active && !s.morphed.dead {
        let b = morph_box();
        if circle_box(cx, cy, r, b.0, b.1, b.2, b.3) {
            found = (T_MORPHED, 0);
        }
    }
    g.last_target = found.0;
    g.last_idx = found.1;
    found.0 != T_NONE
}

/// "Damage Shit!": caja 240x40 en el centro de la bala (AbstractFrogsLevelSlotBullet.Start).
/// La caja del prefab (185x40, +15) NO hace dano: es la plataforma donde se para el jugador.
pub(super) fn slot_damage_box(b: &SlotBullet) -> (f32, f32, f32, f32) {
    (b.x, b.y, 120.0, 20.0)
}

/// Pelota del tigre (circulo que dana).
pub(super) fn tiger_ball(b: &SlotBullet) -> (f32, f32, f32) {
    (b.x + 7.0, b.y - 30.0 + b.ball_off, 40.0)
}

/// Llama del bisonte (si esta encendida): local (0,30); hacia abajo gira 180 y baja 115. Su caja la anima Big.
pub(super) fn bison_flame(b: &SlotBullet) -> Option<(f32, f32, f32, f32)> {
    if b.kind != MODE_BISON || !b.flame_on {
        return None;
    }
    let c = bison_flame_col(if b.big { b.big_t } else { -1.0 });
    let cy = if b.up { b.y + 30.0 + c.1 } else { b.y + 30.0 - 115.0 - c.1 };
    Some((b.x + c.0, cy, c.2 * 0.5, c.3 * 0.5))
}

/// HurtBox del oni (columna de llamas) y su ParryBox.
pub(super) fn oni_flame(b: &SlotBullet) -> (f32, f32, f32, f32) {
    (b.x + 0.7, b.y + 114.0, 16.0, 16.0 * DEMON.flame_height)
}
pub(super) fn oni_parry(b: &SlotBullet) -> (f32, f32, f32, f32) {
    (b.x + 1.0, b.y + 118.0, 27.0, 16.0 * DEMON.parry_height)
}

fn slot_hits(b: &SlotBullet, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let d = slot_damage_box(b);
    if box_box(d.0, d.1, d.2, d.3, px, py, hw, hh) {
        return true;
    }
    match b.kind {
        MODE_TIGER => {
            let (x, y, r) = tiger_ball(b);
            circle_box(x, y, r, px, py, hw, hh)
        }
        MODE_BISON => bison_flame(b).is_some_and(|f| box_box(f.0, f.1, f.2, f.3, px, py, hw, hh)),
        MODE_ONI => {
            let f = oni_flame(b);
            box_box(f.0, f.1, f.2, f.3, px, py, hw, hh)
        }
        _ => false,
    }
}

/// Media anchura y altura de la cara superior de la plataforma de cada bala (BoxCollider2D del prefab).
/// LevelPlayerMotor.HandleRaycasts lanza los rayos hacia abajo a lo ancho del collider del jugador (50):
/// sigue parado mientras el borde de su caja pisa la plataforma (Steam 232809 f4217: centro a 93.6 px del
/// centro de la tapa del tigre, que mide 90 de semiancho, y todavia salta desde ella).
const FEET_HW: f32 = 25.0;

pub(super) fn platform(b: &SlotBullet) -> (f32, f32) {
    let hw = if b.kind == MODE_TIGER { 90.0 } else { 92.5 };
    (hw, b.y + 15.0 + 20.0)
}

/// Antes de mover al jugador: lo arrastra con la plataforma donde esta parado y fija el suelo
/// (ground_y) bajo sus pies. Las plataformas son de un solo sentido (se atraviesan desde abajo).
pub fn platforms_before_player(state: &mut GameState) {
    let (x, y, grounded, won) = (state.x, state.y, state.grounded, state.level_won);
    let g = game(state);
    let bullets = g.sim.morphed.bullets;
    let mut gy = GROUND_Y;
    let mut carry = 0.0;
    let mut fall = false;
    if grounded && g.ride >= 0 {
        let b = &bullets[g.ride as usize];

        // Sigue siendo hijo de la plataforma hasta el HandleRaycasts de este cuadro: la arrastra y el Move()
        // lo deja sobre la tapa aunque ya se pase del borde; platforms_after_player lo suelta despues
        // (Steam 232809 f4289: arrastre de -8 y y fija en el cuadro en que deja de estar grounded).
        // En el cuadro exacto del K.O. (dead_t == 0), la tapa aun no arrastra (Steam 232809 f5658, 181624 f5158).
        if b.alive {
            carry = if won && g.dead_t == 0.0 { 0.0 } else { b.x - g.ride_x };
            // Move() fija y con directionManager.down del HandleRaycasts del cuadro anterior: la tapa de antes
            // del ultimo paso de y_cr (Steam 232809 f5423: la serpiente aun rebota, y = -159.15 y no -158.64).
            gy = g.ride_top;
        } else {
            g.ride = -1;
            fall = true;
        }
    } else if !grounded {
        for b in bullets.iter().filter(|b| b.alive) {
            let (hw, top) = platform(b);
            // HandleRaycasts acepta la tapa hasta 20 px por encima de los pies (Steam 232809 f5709: cae a -175.3
            // con la tapa en -158.6 y aterriza)
            if (x - b.x).abs() <= hw + FEET_HW && top < y + 20.0 && top > gy {
                gy = top;
            }
        }
    }
    state.ground_y = gy;
    // ClampToBounds corre al final del FixedUpdate (tras el movimiento del jugador), no antes: si la tapa
    // lo arrastra mas alla de -615 y pulsa derecha, primero suma +vx y luego recorta a -615
    // (Steam frogs 180851 f3434, 181624 f4726, 181819 f5300).
    let carried = state.x + carry;
    state.x = carried;
    game(state).wall_overshoot = carried - carried.clamp(super::consts::PLAYER_MIN, super::consts::PLAYER_MAX);
    if grounded && game(state).ride >= 0 {
        state.y = gy;
    }
    if fall {
        state.grounded = false;
        state.y_norm = 0.0;
        state.ground_y = GROUND_Y;
    }
}

/// Despues de mover al jugador y antes de mover las balas: anota sobre que plataforma aterrizo.
pub fn platforms_after_player(state: &mut GameState) {
    let raw_x = state.x;
    state.x = raw_x.clamp(super::consts::PLAYER_MIN, super::consts::PLAYER_MAX);
    let (y, grounded, won) = (state.y, state.grounded, state.level_won);
    let at_wall = state.x <= super::consts::PLAYER_MIN || state.x >= super::consts::PLAYER_MAX;
    let x = if at_wall { raw_x } else { state.x };
    let on_platform = state.ground_y > GROUND_Y + 0.5; // el suelo de este cuadro era una tapa
    let g = game(state);
    // En el cuadro exacto del K.O. (dead_t == 0) no avanzaron ni el jugador ni las balas:
    // conservar ride_x/ride_top del cuadro previo (Steam 232809 f5658-f5689, 181624 f5158-f5189).
    if won && g.dead_t == 0.0 {
        return;
    }
    g.ride = -1;
    if !grounded || !on_platform {
        return;
    }
    for (i, b) in g.sim.morphed.bullets.iter().enumerate() {
        let (hw, top) = platform(b);
        // HandleRaycasts aterriza a menos de 20 px de la tapa; el Move() del cuadro siguiente baja y
        if b.alive && (x - b.x).abs() <= hw + FEET_HW && (y - top).abs() < 20.0 {
            g.ride = i as i8;
            g.ride_x = b.x;
            g.ride_top = top;
            return;
        }
    }
    // ya no hay tapa bajo sus pies: deja de estar grounded y cae desde el cuadro siguiente
    state.grounded = false;
    state.jump_timer = -crate::player::COYOTE_TIME;
    state.y_norm = 0.0;
    state.ground_y = GROUND_Y;
}

/// Dano al jugador (rana baja/alta, maquina, proyectiles). Quita los proyectiles que mueren al tocar.
pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let (sb, tb) = (short_box(game(state)), tall_box(game(state)));
    let s = &mut game(state).sim;
    let mut hit = false;
    if !s.short.hidden {
        let b = sb;
        hit |= box_box(b.0, b.1, b.2, b.3, px, py, hw, hh);
    }
    if !s.tall_hidden {
        let b = tb;
        hit |= box_box(b.0, b.1, b.2, b.3, px, py, hw, hh);
    }
    // FrogsLevelMorphed.OnCollisionPlayer: el choque con la maquina suena como el aplauso (clap_shock)
    let morph_hit = s.morphed.active && !s.morphed.dead && {
        let b = morph_box();
        box_box(b.0, b.1, b.2, b.3, px, py, hw, hh)
    };
    hit |= morph_hit;
    for f in s.fireballs.iter_mut().filter(|f| f.alive) {
        let dir = if f.vx >= 0.0 { 1.0 } else { -1.0 };
        if circle_box(f.x + 35.0 * dir, f.y, 35.0, px, py, hw, hh) {
            f.alive = false;
            hit = true;
        }
    }
    for c in s.claps.iter_mut().filter(|c| c.alive) {
        if circle_box(c.x, c.y, 40.0, px, py, hw, hh) {
            c.alive = false;
            hit = true;
        }
    }
    for f in s.fireflies.iter_mut() {
        if f.alive && f.dying <= 0.0 && f.inv <= 0.0 && circle_box(f.x - 7.0, f.y, 50.0, px, py, hw, hh) {
            f.kill();
            hit = true;
        }
    }
    for c in s.morphed.coins.iter_mut().filter(|c| c.alive) {
        if circle_box(c.x, c.y, 30.0, px, py, hw, hh) {
            hit = true; // la moneda no muere al tocar (CollisionDeath.None)
        }
    }
    for b in s.morphed.bullets.iter() {
        if b.alive && slot_hits(b, px, py, hw, hh) {
            hit = true;
        }
    }
    if morph_hit {
        game(state).pend |= FSFX_CLAP_SHOCK;
    }
    hit
}

/// Parry: bolas de fuego rosas, caja de parry del oni y la palanca de la maquina.
pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if state.hp <= 0 || state.level_won || state.hit_stun_timer > 0.0 || state.parry_timer <= 0.0 {
        return false;
    }
    if super::assist::trace_assist() {
        return false;
    }
    let (px, py) = (state.x, player_cy);
    let mut hit: Option<(f32, f32, u8, usize)> = None;
    {
        let s = &game(state).sim;
        for (i, f) in s.fireballs.iter().enumerate() {
            if f.alive && f.parry {
                let dir = if f.vx >= 0.0 { 1.0 } else { -1.0 };
                let (cx, cy) = (f.x + 35.0 * dir, f.y);
                if sq(cx - px) + sq(cy - py) <= sq(PARRY_RADIUS + 35.0) {
                    hit = Some((cx, cy, 0, i));
                }
            }
        }
        if hit.is_none() && s.morphed.handle_enabled {
            let (cx, cy) = SWITCH_POS;
            if sq(cx - px) + sq(cy - py) <= sq(PARRY_RADIUS + SWITCH_RADIUS) {
                hit = Some((cx, cy, 1, 0));
            }
        }
        if hit.is_none() {
            for (i, b) in s.morphed.bullets.iter().enumerate() {
                if b.alive && b.kind == MODE_ONI {
                    let (cx, cy, phw, hh) = oni_parry(b);
                    if circle_box(px, py, PARRY_RADIUS, cx, cy, phw, hh) {
                        hit = Some((cx.clamp(px - 40.0, px + 40.0), py, 2, i));
                    }
                }
            }
        }
    }
    let Some((cx, cy, kind, i)) = hit else { return false };
    let s = &mut game(state).sim;
    match kind {
        0 => s.fireballs[i].alive = false,
        1 => s.morphed.parry_switch(),
        _ => s.morphed.bullets[i].alive = false,
    }
    do_parry(state, cx, cy);
    true
}

/// Arnes: parry grabado en Steam. Consume el objeto parryable del nivel mas cercano (la palanca si esta
/// activa); el rebote del jugador lo hace el arnes con do_parry.
pub fn parry_from_trace(state: &mut GameState) {
    let px = state.x;
    let s = &mut game(state).sim;
    if s.morphed.handle_enabled {
        s.morphed.parry_switch();
        return;
    }
    let near = |x: f32| (x - px).abs();
    if let Some(f) =
        s.fireballs.iter_mut().filter(|f| f.alive && f.parry).min_by(|a, b| near(a.x).total_cmp(&near(b.x)))
    {
        f.alive = false;
    } else if let Some(b) = s
        .morphed
        .bullets
        .iter_mut()
        .filter(|b| b.alive && b.kind == MODE_ONI)
        .min_by(|a, b| near(a.x).total_cmp(&near(b.x)))
    {
        b.alive = false;
    }
}

pub const FROGS_LIMITS: (f32, f32) = (GROUND_Y, CEILING_Y);
