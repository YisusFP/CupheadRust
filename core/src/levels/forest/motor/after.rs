//! LevelPlayerMotor despues del jugador: Move() del hijo de la plataforma, aterrizaje (OnGrounded) y ClampToBounds.
use super::*;

pub(super) fn clear_parent(state: &mut GameState) {
    let g = game(state);
    if g.parent >= 0 {
        let p = g.parent;
        g.parent = -1;
        g.on_platform_exit(p);
    }
}

pub(super) fn set_parent(state: &mut GameState, i: i16) {
    let g = game(state);
    if g.parent != i {
        clear_parent(state);
        let g = game(state);
        g.parent = i;
        g.on_platform_add(i);
    }
}

/// Move() de un hijo de una LevelPlatform girada/escalada: Unity pasa la posicion a localPosition del padre,
/// suma vector * dt en ese espacio (numeros pequenos) y la devuelve a mundo. Sumar `d * cos` directamente en
/// coordenadas de mundo (~10 000) redondea el paso de 8.1665 a 8.1660/8.1670 y acumula error: en Collider (3)
/// (13.6249 grados) Rust avanzaba 7.9375 px/cuadro en vez de 7.93655 (trazas 135212 f3013-3045, 134605 f1470-1481).
/// Paso que sumo player.rs, sin el redondeo de x en mundo.
pub(super) fn local_step(d: f32) -> f32 {
    let mut step = d;
    let walk = MOVE_SPEED * (1.0 / 60.0);
    let dash = DASH_SPEED * (1.0 / 60.0);
    for k in [walk, -walk, dash, -dash] {
        if (d - k).abs() < 0.004 {
            step = k;
        }
    }
    step
}

pub(super) fn local_move_x(col: &Col, px: f32, py: f32, d: f32) -> f32 {
    let step = local_step(d);
    let r = col.rot.to_radians();
    let (c, s) = (crate::math::cosf(r), crate::math::sinf(r));
    let (rx, ry) = (px - col.cx, py - col.cy);
    let lx = (rx * c + ry * s) / col.sx + step;
    let ly = -rx * s + ry * c;
    col.cx + (c * col.sx * lx - s * ly)
}

/// Despues de player.rs: frenado contra paredes, HandleRaycasts y ClampToBounds.
pub fn after_player(state: &mut GameState) {
    if state.hp <= 0 {
        return;
    }
    let fc = game_ref(state).fall_col;
    if fc != 0xFF {
        state.p_collider = fc;
        game(state).fall_col = 0xFF;
    }
    // Avance propio del cuadro (Move() con la pared de la camara en el rayo da vector.x = 0; Rust la aplica como
    // limite de player.rs): solo cuenta si va hacia donde mira.
    let walked = (state.x - game_ref(state).prev_x) * game_ref(state).look_x as f32 > 0.0;
    // Move(): transform.localPosition += vector * dt. Como hijo de una LevelPlatform girada, el
    // desplazamiento va en el eje local de la plataforma: en x avanza v * cos(rot) (la y la fija despues el
    // snap al suelo). Plataforma 127 (-3.0716 grados): 8.1548 px/cuadro en vez de 8.1667 (trazas 134914 f1399).
    // La escala x en mundo del padre tambien multiplica: Ground_002 (1)/Collider (3.7898 grados, lossyScale.x
    // 1.0006475) da 8.1543 px/cuadro (traza 135433 f3717-3726).
    {
        let g = game_ref(state);
        let p = g.parent;
        // Si este cuadro salto, HandleJumping -> LeaveGround -> ClearParent corre antes de Move(): sin giro
        // (traza 134914 f1623).
        let chained = if state.grounded { super::super::game::parent_chain(g, p) } else { None };
        if let Some((ch, n)) = chained {
            // Move(): localPosition += vector * dt; el mundo se deriva con la jerarquia
            let l = if g.local_par == p {
                g.local
            } else {
                super::super::geom::chain_to_local(&ch[..n], g.prev_x, state.y)
            };
            state.x = super::super::geom::chain_to_world(&ch[..n], l.0 + local_step(state.x - g.prev_x), l.1).0;
        } else if state.grounded
            && p >= 0
            && (p as usize) < N_COLS
            && (COLLIDERS[p as usize].rot != 0.0 || COLLIDERS[p as usize].sx != 1.0)
        {
            let col = &COLLIDERS[p as usize];
            state.x = local_move_x(col, g.prev_x, state.y, state.x - g.prev_x);
        }
    }
    if !state.grounded {
        clear_parent(state); // LeaveGround() -> ClearParent() (salto, golpe, dash en el aire)
    }
    let g = game_ref(state);
    let prev = g.rays;
    // Move(): vector.x = 0 contra una pared (left/right.able del cuadro anterior)
    if (state.x > g.prev_x && !prev.right.able) || (state.x < g.prev_x && !prev.left.able) {
        state.x = g.prev_x;
    }
    // Move() con Grounded: hijo de la LevelPlatform que tiene debajo.
    if state.grounded {
        let d = prev.down.col;
        if is_platform(d) {
            set_parent(state, d);
        } else {
            clear_parent(state);
        }
    }
    let flag = prev.up.able;
    let mut r = raycasts(game_ref(state), state.x, state.y);
    game(state).rays = r;
    if !state.grounded {
        // OnGrounded(): requiere jumpManager.ableToLand (cayendo) y que la plataforma no este ignorada.
        // jumpManager.ableToLand (LevelPlayerMotor.cs:1718-1757, 1932): en DashManager.State.Start HandleDash
        // hace return true sin tocarlo (conserva el del cuadro anterior); en State.Dashing en el aire pasa a
        // true; fuera del dash lo fija HandleFalling (velocity.y > 0). Start = primer cuadro, en el que
        // player::dash deja dash_timer == DASH_TIME tras restar dt (Steam 134605 f634).
        let in_start = state.dash_timer > DASH_TIME - 0.008;
        let able_to_land = if state.dash_timer > 0.0 && in_start {
            game_ref(state).able_to_land
        } else {
            state.y_norm > 0.0 || state.dash_timer > 0.0
        };
        game(state).able_to_land = able_to_land;
        let ignored = r.down.col >= 0 && r.down.col == game_ref(state).ignore_col;
        if !r.down.able {
            if able_to_land && !ignored {
                on_grounded(state, r.down.col);
            }
            // HandleRaycasts: tras llamar OnGrounded() (aterrice o no) pone left/right.able = true. Por eso el
            // cuadro del salto o del aterrizaje junto a una pared no se recorta en ClampToBounds y el Move()
            // siguiente tampoco se frena (trazas platforming_level_1_1 134733 f327 y 135433 f454).
            r.left.able = true;
            r.right.able = true;
            let g = game(state);
            g.rays.left.able = true;
            g.rays.right.able = true;
        }
        if !r.up.able && r.up.able != flag && !able_to_land {
            // OnHitCeiling: velocityManager.y = 0 si aun sube
            state.y_norm = 0.0;
            state.jump_holding = false;
        }
    }
    if state.grounded && (state.y - r.down.pos).abs() > MAX_GROUNDED_FALL {
        leave_ground(state, true);
    }
    clamp_to_bounds(state, &r);
    // transform.position = (x, suelo): Unity guarda la localPosition que resulta bajo el padre de este cuadro
    let p = game_ref(state).parent;
    let l = super::super::game::parent_chain(game_ref(state), p)
        .map(|(ch, n)| super::super::geom::chain_to_local(&ch[..n], state.x, state.y));
    let g = game(state);
    match l {
        Some(l) => {
            g.local = l;
            g.local_par = p;
        }
        None => g.local_par = -1,
    }
    // LevelPlayerAnimationController.Update: SetScale(x) si mira a un lado o esta en dash. La escala nueva solo llega
    // al BoxCollider2D si el jugador avanzo por si mismo: mirando a la derecha empujado por la pared de la camara
    // (145127 f7189-7193) sigue en 25 y cambia al cuadro siguiente de empezar a caminar (f7195).
    let scaled = walked || state.dash_timer > 0.0;
    game(state).scaled_last = scaled;
    if scaled {
        let p = game_ref(state).parent;
        game(state).sx_pending =
            if p >= 0 && (p as usize) < super::super::movers::N_COLS { COLLIDERS[p as usize].sx.abs() } else { 1.0 };
    }
}

pub(super) fn on_grounded(state: &mut GameState, col: i16) {
    if is_platform(col) {
        set_parent(state, col);
    }
    let g = game(state);
    g.ignore_col = -1; // platformManager.ResetAll()
    g.ignore_t = 0.0;
    state.ground_y = g.rays.down.pos;
    crate::player::land_player_pub(state);
}

/// ClampToBounds().
pub(super) fn clamp_to_bounds(state: &mut GameState, r: &Rays) {
    let half = DEFAULT_W * 0.5; // colliderManager.Width: todas las cajas miden 50 de ancho
    let (cy, _, hh) = player_collider_box(state.y, state.p_collider);
    let top_y = cy + hh - state.y; // boundsManager.TopY
    let mut x = state.x;
    let mut y = state.y;
    if !r.left.able && state.x < r.left.pos + half {
        x = r.left.pos + half;
    }
    if !r.right.able && state.x > r.right.pos - half {
        x = r.right.pos - half;
    }
    if !r.up.able && state.y > r.up.pos - top_y {
        y = r.up.pos - top_y;
    }
    state.x = x.clamp(LEVEL_LEFT + half, LEVEL_RIGHT - half);
    state.y = y;
}
