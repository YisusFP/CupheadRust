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

    s.pig_t += dt;
    let clock_wait = 14.0 + ((s.cursor as usize * 5 + s.coins as usize * 3 + s.owned_weapons as usize) % 13) as f32;
    match s.pig_state {
        PIG_WELCOME if s.pig_t >= PIG_WELCOME_TIME => {
            s.pig_state = PIG_IDLE;
            s.pig_t = 0.0;
        }
        PIG_NOD if s.pig_t >= 0.65 => {
            s.pig_state = PIG_IDLE;
            s.pig_t = 0.0;
        }
        PIG_CLOCK if s.pig_t >= 1.2 => {
            s.pig_state = PIG_IDLE;
            s.pig_t = 0.0;
        }
        PIG_IDLE if s.pig_t >= clock_wait => {
            s.pig_state = PIG_CLOCK;
            s.pig_t = 0.0;
        }
        _ => {}
    }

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
                            s.item_float[idx] = 0.0;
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
                            }
                            let last = cnt - 1;
                            s.shelf_kind[last] = 0;
                            s.shelf_id[last] = 0;
                            s.shelf_price[last] = 0;
                            s.shelf_purchased[last] = 0;
                            s.shelf_pos_idx[last] = 0;
                            s.item_float[last] = 0.0;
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

    for i in 0..(s.shelf_count as usize).min(5) {
        let restocking = s.restock_phase != 0 && i == s.restock_slot as usize;
        let sel = !restocking
            && i == s.cursor as usize
            && (s.state == SHOP_STATE_SELECTING || s.state == SHOP_STATE_PURCHASING);
        let step = dt / FLOAT_TIME;
        s.item_float[i] = if sel { (s.item_float[i] + step).min(1.0) } else { (s.item_float[i] - step).max(0.0) };
    }
}
