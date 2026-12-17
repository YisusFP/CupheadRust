use super::*;

#[test]
fn shop_prefab_order_restock_drop_in_and_slot_removal() {
    assert_eq!(core::mem::size_of::<ShopState>(), 88);
    let mut st = ShopState {
        coins: 0,
        owned_weapons: 1,
        owned_charms: 0,
        cursor: 0,
        shelf_count: 0,
        sold_out: 0,
        state: 0,
        pig_state: 0,
        shelf_kind: [0; 5],
        shelf_id: [0; 5],
        shelf_price: [0; 5],
        shelf_purchased: [0; 5],
        shelf_pos_idx: [0; 5],
        restock_slot: 255,
        restock_phase: 0,
        _pad: 0,
        state_t: 0.0,
        pig_t: 0.0,
        door_t: 0.0,
        cant_buy_t: 0.0,
        restock_t: 0.0,
        restock_y: 0.0,
        restock_shadow: 1.0,
        item_float: [0.0; 5],
        sfx_flags: 0,
    };
    shop_init(&mut st, 40, 1, 0);
    // Orden exacto de prefabs [W, C, W, C, W]: Chaser(2), Heart(0), Spread(1), Smoke(2), Roundabout(5)
    assert_eq!(st.shelf_count, 5);
    assert_eq!(st.shelf_kind, [0, 1, 0, 1, 0]);
    assert_eq!(st.shelf_id, [2, 0, 1, 2, 5]);
    assert_eq!(st.shelf_price, [4, 3, 4, 3, 4]);
    assert_eq!(st.shelf_pos_idx, [0, 1, 2, 3, 4]);
    assert_eq!(st.state, SHOP_STATE_INIT);

    // Avanza intro 1.1s + puerta 1.0s -> Selecting
    for _ in 0..135 {
        shop_tick(&mut st, 1.0 / 60.0);
    }
    assert_eq!(st.state, SHOP_STATE_SELECTING);
    assert_eq!(shop_buy(&mut st), 1);
    assert_eq!(st.coins, 36);
    assert_eq!(st.shelf_purchased[0], 1);
    assert_eq!(st.pig_state, PIG_NOD);
    assert_ne!(st.owned_weapons & (1 << 2), 0);

    // Tras PURCHASE_TIME (0.45s) inicia caida de Lobber(3) en ranura 0 y emite SHOP_SFX_DROP al caer
    let mut saw_drop = false;
    let mut saw_falling = false;
    for _ in 0..95 {
        shop_tick(&mut st, 1.0 / 60.0);
        if st.restock_phase == 1 {
            saw_falling = true;
        }
        if (st.sfx_flags & SHOP_SFX_DROP) != 0 {
            saw_drop = true;
        }
    }
    assert!(saw_falling);
    assert!(saw_drop);
    assert_eq!(st.state, SHOP_STATE_SELECTING);
    assert_eq!(st.restock_phase, 0);
    assert_eq!(st.shelf_id[0], 3); // Lobber reemplazo a Chaser
    assert_eq!(st.shelf_purchased[0], 0);

    // Compramos Lobber(3) -> cae Charge(4)
    assert_eq!(shop_buy(&mut st), 1);
    for _ in 0..95 {
        shop_tick(&mut st, 1.0 / 60.0);
    }
    assert_eq!(st.state, SHOP_STATE_SELECTING);
    assert_eq!(st.shelf_id[0], 4); // Charge reemplazo a Lobber

    // Compramos Charge(4) -> ya no quedan armas en reserva, ranura 0 se elimina y los demas conservan pos_idx
    assert_eq!(shop_buy(&mut st), 1);
    for _ in 0..35 {
        shop_tick(&mut st, 1.0 / 60.0);
    }
    assert_eq!(st.state, SHOP_STATE_SELECTING);
    assert_eq!(st.shelf_count, 4);
    assert_eq!(st.shelf_pos_idx[..4], [1, 2, 3, 4]);
    assert_eq!(st.shelf_id[0], 0); // Heart pasa a cursor 0 pero en mesa fisica 1

    // Comprar todo lo restante termina en sold_out == 1
    while st.shelf_count > 0 {
        assert_eq!(shop_buy(&mut st), 1);
        for _ in 0..95 {
            shop_tick(&mut st, 1.0 / 60.0);
        }
        assert_eq!(st.state, SHOP_STATE_SELECTING);
    }
    assert_eq!(st.sold_out, 1);
    assert_eq!(st.shelf_count, 0);
}
