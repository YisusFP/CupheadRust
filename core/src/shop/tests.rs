use super::*;

const DT: f32 = 1.0 / 60.0;

fn shop(coins: u8, weapons: u8, charms: u8) -> ShopState {
    let mut st = core::mem::MaybeUninit::<ShopState>::uninit();
    shop_init(st.as_mut_ptr(), coins, weapons, charms);
    unsafe { st.assume_init() }
}

fn run(st: &mut ShopState, frames: usize) -> u32 {
    let mut sounds = 0;
    for _ in 0..frames {
        shop_tick(st, DT);
        sounds |= st.sfx_flags;
    }
    sounds
}

/// Hasta que se puede elegir: 1,1 s de espera y 1 s de puerta.
fn open(st: &mut ShopState) {
    run(st, 135);
    assert_eq!(st.state, SHOP_STATE_SELECTING);
}

#[test]
fn shop_prefab_order_restock_drop_in_and_slot_removal() {
    assert_eq!(core::mem::size_of::<ShopState>(), 136);
    let mut st = shop(40, 1, 0);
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

#[test]
fn nothing_is_chosen_until_the_door_opens() {
    let mut st = shop(10, 1, 0);
    run(&mut st, 60);
    assert_eq!((st.selected(), st.door_t), (None, 0.0));
    assert_eq!(st.item_float, [0.0; 5]);
    // Con la puerta abriendose ya flota, pero el jugador no puede irse ni comprar.
    let sounds = run(&mut st, 30);
    assert_ne!(sounds & SHOP_SFX_OPEN, 0);
    assert_eq!((st.selected(), st.item_float[0]), (Some(0), 1.0));
    shop_exit(&mut st);
    assert_eq!((st.state, shop_buy(&mut st)), (SHOP_STATE_INIT, 0));
}

#[test]
fn the_cursor_stops_at_both_ends() {
    let mut st = shop(10, 1, 0);
    open(&mut st);
    st.sfx_flags = 0;
    shop_move(&mut st, -1);
    assert_eq!((st.cursor, st.sfx_flags), (0, SHOP_SFX_MOVE)); // suena, como en UpdateSelection
    for _ in 0..7 {
        shop_move(&mut st, 1);
    }
    assert_eq!(st.cursor, 4);
}

#[test]
fn items_float_like_float_cr() {
    let mut st = shop(10, 1, 0);
    open(&mut st);
    shop_move(&mut st, 1);
    run(&mut st, 9); // la mitad de 0,3 s
    let half = core::f32::consts::FRAC_PI_4.sin();
    assert!((st.item_float[1] - half).abs() < 0.01, "{}", st.item_float[1]);
    assert!((st.item_float[0] - (1.0 - half)).abs() < 0.01, "{}", st.item_float[0]); // baja igual de rapido al principio
    // A medio camino tarda menos: 0,3 s por lo que falta.
    let from = st.item_float[1];
    shop_move(&mut st, -1);
    let frames = (0.3 * from * 60.0) as usize;
    run(&mut st, frames - 1);
    assert!(st.item_float[1] > 0.0);
    run(&mut st, 3);
    assert_eq!(st.item_float[1], 0.0);
}

#[test]
fn porkrind_looks_at_his_watch_after_35_loops() {
    let mut st = shop(10, 1, 0);
    let mut frame = 0;
    while st.pig_state != PIG_CLOCK {
        shop_tick(&mut st, DT);
        frame += 1;
        assert!(frame < 2000);
    }
    let seconds = frame as f32 / 60.0;
    assert!((seconds - (27.0 / 24.0 + 35.0 * 0.625)).abs() < 0.05, "{seconds}");
    assert!((20..35).contains(&st.pig_loops));
    run(&mut st, 66); // 26 cuadros a 24
    assert_eq!(st.pig_state, PIG_IDLE);
}

#[test]
fn no_money_only_shakes_the_item() {
    let mut st = shop(2, 1, 0);
    open(&mut st);
    assert_eq!(shop_buy(&mut st), 0);
    assert_eq!((st.coins, st.state), (2, SHOP_STATE_SELECTING));
    run(&mut st, 22);
    assert!(st.cant_buy_t > 0.0);
    run(&mut st, 2);
    assert_eq!(st.cant_buy_t, 0.0);
}

#[test]
fn leaving_takes_the_whole_goodbye() {
    let mut st = shop(2, 1, 0);
    open(&mut st);
    shop_exit(&mut st);
    assert_eq!((st.pig_state, st.selected()), (PIG_BYE, None));
    run(&mut st, 86);
    assert_eq!((st.state, st.door_t), (SHOP_STATE_EXITING, 0.0));
    run(&mut st, 3); // 35 cuadros a 24
    assert_eq!(st.state, SHOP_STATE_EXITED);
}
