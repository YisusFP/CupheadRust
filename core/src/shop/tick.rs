//! ShopScene: un cuadro de la tienda (entrada, seleccion, compra, reabastecido y salida).
use super::*;

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn shop_tick(st: *mut ShopState, dt: f32) {
    if st.is_null() || !dt.is_finite() || dt <= 0.0 {
        return;
    }
    let s = unsafe { &mut *st };
    s.sfx_flags = 0;
    if s.cant_buy_t > 0.0 {
        s.cant_buy_t = (s.cant_buy_t - dt).max(0.0);
    }

    tick_pig(s, dt);

    s.state_t += dt;
    match s.state {
        SHOP_STATE_INIT => {
            if s.state_t >= START_DELAY {
                let t_door = s.state_t - START_DELAY;
                if s.door_t == 0.0 && t_door > 0.0 {
                    s.sfx_flags |= SHOP_SFX_OPEN;
                }
                s.door_t = (t_door / DOOR_TIME).clamp(0.0, 1.0);
                if t_door >= DOOR_TIME {
                    s.state = SHOP_STATE_SELECTING;
                    s.state_t = 0.0;
                    s.door_t = 1.0;
                }
            }
        }
        SHOP_STATE_PURCHASING => {
            if s.restock_phase == 0 {
                if s.state_t >= PURCHASE_TIME {
                    let cnt = (s.shelf_count as usize).min(5);
                    if cnt == 0 {
                        s.sold_out = 1;
                        s.cursor = 0;
                        s.state = SHOP_STATE_SELECTING;
                        s.state_t = 0.0;
                    } else {
                        let idx = (s.cursor as usize).min(cnt - 1);
                        let kind = s.shelf_kind[idx];
                        if let Some((new_id, new_price)) = next_reserve_item(s, kind) {
                            s.shelf_id[idx] = new_id;
                            s.shelf_price[idx] = new_price;
                            s.shelf_purchased[idx] = 0;
                            s.rest_item(idx);
                            s.restock_slot = idx as u8;
                            s.restock_phase = 1;
                            s.restock_t = 0.0;
                            s.restock_y = 800.0;
                            s.restock_shadow = 0.0;
                        } else {
                            for j in idx..(cnt - 1) {
                                s.shelf_kind[j] = s.shelf_kind[j + 1];
                                s.shelf_id[j] = s.shelf_id[j + 1];
                                s.shelf_price[j] = s.shelf_price[j + 1];
                                s.shelf_purchased[j] = s.shelf_purchased[j + 1];
                                s.shelf_pos_idx[j] = s.shelf_pos_idx[j + 1];
                                s.item_float[j] = s.item_float[j + 1];
                                s.item_from[j] = s.item_from[j + 1];
                                s.item_t[j] = s.item_t[j + 1];
                                s.item_goal[j] = s.item_goal[j + 1];
                            }
                            let last = cnt - 1;
                            s.shelf_kind[last] = 0;
                            s.shelf_id[last] = 0;
                            s.shelf_price[last] = 0;
                            s.shelf_purchased[last] = 0;
                            s.shelf_pos_idx[last] = 0;
                            s.rest_item(last);
                            s.shelf_count = last as u8;
                            s.sold_out = u8::from(s.shelf_count == 0);
                            if s.shelf_count == 0 {
                                s.cursor = 0;
                            } else if s.cursor >= s.shelf_count {
                                s.cursor = s.shelf_count - 1;
                            }
                            s.state = SHOP_STATE_SELECTING;
                            s.state_t = 0.0;
                        }
                    }
                }
            } else {
                s.restock_t += dt;
                match s.restock_phase {
                    1 => {
                        let u = (s.restock_t / RESTOCK_FALL_TIME).clamp(0.0, 1.0);
                        s.restock_y = 800.0 * (1.0 - u);
                        s.restock_shadow = u;
                        if s.restock_t >= RESTOCK_FALL_TIME {
                            s.sfx_flags |= SHOP_SFX_DROP;
                            s.restock_phase = 2;
                            s.restock_t = 0.0;
                            s.restock_y = 0.0;
                            s.restock_shadow = 1.0;
                        }
                    }
                    2 => {
                        let u = (s.restock_t / RESTOCK_BOUNCE_TIME).clamp(0.0, 1.0);
                        s.restock_y = 30.0 * u;
                        if s.restock_t >= RESTOCK_BOUNCE_TIME {
                            s.restock_phase = 3;
                            s.restock_t = 0.0;
                            s.restock_y = 30.0;
                        }
                    }
                    3 => {
                        let u = (s.restock_t / RESTOCK_BOUNCE_TIME).clamp(0.0, 1.0);
                        s.restock_y = 30.0 * (1.0 - u);
                        if s.restock_t >= RESTOCK_BOUNCE_TIME {
                            s.restock_phase = 4;
                            s.restock_t = 0.0;
                            s.restock_y = 0.0;
                        }
                    }
                    _ => {
                        if s.restock_t >= RESTOCK_SETTLE_TIME {
                            s.restock_phase = 0;
                            s.restock_slot = 255;
                            s.restock_t = 0.0;
                            s.restock_y = 0.0;
                            s.restock_shadow = 1.0;
                            s.state = SHOP_STATE_SELECTING;
                            s.state_t = 0.0;
                        }
                    }
                }
            }
        }
        SHOP_STATE_EXITING => {
            s.door_t = (s.door_t - dt / DOOR_TIME).max(0.0);
            if s.state_t >= BYE_TIME {
                s.state = SHOP_STATE_EXITED;
                s.state_t = 0.0;
            }
        }
        _ => {}
    }

    let chosen = s.selected();
    for i in 0..(s.shelf_count as usize).min(5) {
        float_item(s, i, chosen == Some(i), dt);
    }
}

/// ShopSceneItem.float_cr: easeOutSine desde donde este, y tarda segun lo que le falte (0,3 s el viaje entero).
fn float_item(s: &mut ShopState, i: usize, up: bool, dt: f32) {
    if s.item_goal[i] != u8::from(up) {
        s.item_goal[i] = u8::from(up);
        s.item_from[i] = s.item_float[i];
        s.item_t[i] = 0.0;
    }
    let goal = f32::from(s.item_goal[i]);
    let trip = goal - s.item_from[i];
    if s.item_float[i] == goal {
        return;
    }
    s.item_t[i] += dt;
    let time = FLOAT_TIME * trip.abs();
    s.item_float[i] = if s.item_t[i] >= time {
        goal
    } else {
        s.item_from[i] + trip * crate::math::sinf(s.item_t[i] / time * core::f32::consts::FRAC_PI_2)
    };
}

/// animator_shop_pig y ShopScenePig.OnIdleLoop.
fn tick_pig(s: &mut ShopState, dt: f32) {
    s.pig_t += dt;
    let time = match s.pig_state {
        PIG_WELCOME => PIG_WELCOME_TIME,
        PIG_NOD => PIG_NOD_TIME,
        PIG_CLOCK => PIG_CLOCK_TIME,
        PIG_IDLE => PIG_IDLE_TIME,
        _ => return,
    };
    if s.pig_t < time {
        return;
    }
    s.pig_t -= time;
    if s.pig_state != PIG_IDLE {
        s.pig_state = PIG_IDLE;
        return;
    }
    s.pig_loops = s.pig_loops.saturating_sub(1);
    if s.pig_loops == 0 {
        s.pig_state = PIG_CLOCK;
        // Random.Range(20, 35): aqui sale de lo que hay en la tienda.
        let mix = (u32::from(s.coins) * 31 + u32::from(s.owned_weapons) * 17 + u32::from(s.owned_charms) * 7 + u32::from(s.cursor)).wrapping_mul(2_654_435_761);
        s.pig_loops = (CLOCK_LOOPS_MIN + (mix >> 16) % CLOCK_LOOPS_SPAN) as u8;
    }
}
