//! Tienda de Porkrind (ShopScene.cs + ShopScenePlayer.cs + ShopScenePig.cs + scene_shop.unity).
mod tick;
pub use self::tick::shop_tick;

pub const SHOP_KIND_WEAPON: u8 = 0;
pub const SHOP_KIND_CHARM: u8 = 1;

pub const SHOP_STATE_INIT: u8 = 0;
pub const SHOP_STATE_SELECTING: u8 = 1;
pub const SHOP_STATE_PURCHASING: u8 = 3;
pub const SHOP_STATE_EXITING: u8 = 4;
pub const SHOP_STATE_EXITED: u8 = 5;

pub const PIG_WELCOME: u8 = 0;
pub const PIG_IDLE: u8 = 1;
pub const PIG_NOD: u8 = 2;
pub const PIG_BYE: u8 = 3;
pub const PIG_CLOCK: u8 = 4;

pub const SHOP_SFX_WELCOME: u32 = 1 << 0;
pub const SHOP_SFX_OPEN: u32 = 1 << 1;
pub const SHOP_SFX_MOVE: u32 = 1 << 2;
pub const SHOP_SFX_BUY: u32 = 1 << 3;
pub const SHOP_SFX_CANT_BUY: u32 = 1 << 4;
pub const SHOP_SFX_NOD: u32 = 1 << 5;
pub const SHOP_SFX_BYE: u32 = 1 << 6;
pub const SHOP_SFX_DROP: u32 = 1 << 7;

const START_DELAY: f32 = 1.1; // ShopScenePlayer.in_cr()
const DOOR_TIME: f32 = 1.0;
const FLOAT_TIME: f32 = 0.3;
// scaleCoin_cr: el contador crece de 1,21 a 1,4 veces eso sumando 0,03 por cuadro y vuelve igual: 17 cuadros y 17.
const PURCHASE_TIME: f32 = 34.0 / 60.0;
// cantBuy_cr: baja 10 a 1 por cuadro, espera 0,1 s y sube a 1,5 por cuadro.
const CANT_BUY_TIME: f32 = 10.0 / 60.0 + 0.1 + 7.0 / 60.0;
const RESTOCK_FALL_TIME: f32 = 0.50;
const RESTOCK_BOUNCE_TIME: f32 = 0.10;
const RESTOCK_SETTLE_TIME: f32 = 0.20;
// Lo que duran anim_shop_pig_*. Welcome, Nod y Clock vuelven a Idle al acabar; al acabar Bye se carga el mapa.
const PIG_WELCOME_TIME: f32 = 27.0 / 24.0;
const PIG_IDLE_TIME: f32 = 15.0 / 24.0;
const PIG_NOD_TIME: f32 = 14.0 / 24.0;
const PIG_CLOCK_TIME: f32 = 26.0 / 24.0;
const BYE_TIME: f32 = 35.0 / 24.0;
// ShopScenePig: vueltas de Idle antes de mirar el reloj. La primera vez son 35; despues, de 20 a 34 al azar.
const CLOCK_LOOPS_FIRST: u8 = 35;
const CLOCK_LOOPS_MIN: u32 = 20;
const CLOCK_LOOPS_SPAN: u32 = 15;

// ShopScenePlayer.weaponItemPrefabs (scene_shop.unity, juego base sin DLC)
const WEAPON_PREFABS: [(u8, u8); 5] = [
    (2, 4), // Chaser
    (1, 4), // Spread
    (5, 4), // Roundabout
    (3, 4), // Lobber
    (4, 4), // Charge
];

// ShopScenePlayer.charmItemPrefabs (scene_shop.unity, indice de equip_menu_data 0..5, sin DLC)
const CHARM_PREFABS: [(u8, u8); 6] = [
    (0, 3), // Heart
    (2, 3), // Smoke Bomb
    (3, 3), // P. Sugar
    (1, 3), // Coffee
    (5, 3), // Whetstone
    (4, 5), // Twin Heart
];

// Slot itemTypes en PlayerOne (scene_shop.unity): W, C, W, C, W
const SLOT_TYPES: [u8; 5] = [SHOP_KIND_WEAPON, SHOP_KIND_CHARM, SHOP_KIND_WEAPON, SHOP_KIND_CHARM, SHOP_KIND_WEAPON];

#[repr(C)]
#[derive(Clone, Copy)]
pub struct ShopState {
    pub coins: u8,
    pub owned_weapons: u8,
    pub owned_charms: u8,
    pub cursor: u8,
    pub shelf_count: u8,
    pub sold_out: u8,
    pub state: u8,
    pub pig_state: u8,
    pub shelf_kind: [u8; 5],
    pub shelf_id: [u8; 5],
    pub shelf_price: [u8; 5],
    pub shelf_purchased: [u8; 5],
    pub shelf_pos_idx: [u8; 5],
    pub restock_slot: u8,
    pub restock_phase: u8,
    pub pig_loops: u8, // vueltas de Idle que faltan para mirar el reloj
    pub state_t: f32,
    pub pig_t: f32,
    pub door_t: f32,
    pub cant_buy_t: f32,
    pub restock_t: f32,
    pub restock_y: f32,
    pub restock_shadow: f32,
    pub item_float: [f32; 5], // 0 en la mesa, 1 arriba (40 unidades), ya suavizado
    pub item_from: [f32; 5],  // float_cr: de donde salio y cuanto lleva
    pub item_t: [f32; 5],
    pub item_goal: [u8; 5],
    pub _pad: [u8; 3],
    pub sfx_flags: u32,
}

impl ShopState {
    fn rest_item(&mut self, i: usize) {
        self.item_float[i] = 0.0;
        self.item_from[i] = 0.0;
        self.item_t[i] = 0.0;
        self.item_goal[i] = 0;
    }

    /// El articulo elegido: brilla y flota. Nadie lo esta hasta que se abre la puerta, ni al irse.
    fn selected(&self) -> Option<usize> {
        let on = self.state == SHOP_STATE_SELECTING || (self.state == SHOP_STATE_INIT && self.state_t >= START_DELAY);
        (on && self.shelf_count > 0).then_some(self.cursor as usize)
    }
}

fn next_reserve_item(s: &ShopState, kind: u8) -> Option<(u8, u8)> {
    let cnt = (s.shelf_count as usize).min(5);
    if kind == SHOP_KIND_WEAPON {
        for &(id, price) in &WEAPON_PREFABS {
            if (s.owned_weapons & (1u8 << id)) != 0 {
                continue;
            }
            let on_shelf = (0..cnt).any(|i| s.shelf_kind[i] == SHOP_KIND_WEAPON && s.shelf_id[i] == id);
            if !on_shelf {
                return Some((id, price));
            }
        }
        None
    } else {
        for &(id, price) in &CHARM_PREFABS {
            if (s.owned_charms & (1u8 << id)) != 0 {
                continue;
            }
            let on_shelf = (0..cnt).any(|i| s.shelf_kind[i] == SHOP_KIND_CHARM && s.shelf_id[i] == id);
            if !on_shelf {
                return Some((id, price));
            }
        }
        None
    }
}

fn populate_shelf(st: &mut ShopState) {
    let mut wi = 0usize;
    let mut ci = 0usize;
    let mut n = 0usize;
    for (slot_idx, &kind) in SLOT_TYPES.iter().enumerate() {
        if kind == SHOP_KIND_WEAPON {
            while wi < WEAPON_PREFABS.len() && (st.owned_weapons & (1u8 << WEAPON_PREFABS[wi].0)) != 0 {
                wi += 1;
            }
            if wi < WEAPON_PREFABS.len() {
                st.shelf_kind[n] = SHOP_KIND_WEAPON;
                st.shelf_id[n] = WEAPON_PREFABS[wi].0;
                st.shelf_price[n] = WEAPON_PREFABS[wi].1;
                st.shelf_purchased[n] = 0;
                st.shelf_pos_idx[n] = slot_idx as u8;
                wi += 1;
                n += 1;
            }
        } else {
            while ci < CHARM_PREFABS.len() && (st.owned_charms & (1u8 << CHARM_PREFABS[ci].0)) != 0 {
                ci += 1;
            }
            if ci < CHARM_PREFABS.len() {
                st.shelf_kind[n] = SHOP_KIND_CHARM;
                st.shelf_id[n] = CHARM_PREFABS[ci].0;
                st.shelf_price[n] = CHARM_PREFABS[ci].1;
                st.shelf_purchased[n] = 0;
                st.shelf_pos_idx[n] = slot_idx as u8;
                ci += 1;
                n += 1;
            }
        }
    }
    for i in n..5 {
        st.shelf_kind[i] = 0;
        st.shelf_id[i] = 0;
        st.shelf_price[i] = 0;
        st.shelf_purchased[i] = 0;
        st.shelf_pos_idx[i] = 0;
    }
    st.shelf_count = n as u8;
    st.sold_out = u8::from(n == 0);
    st.cursor = 0;
    st.restock_slot = 255;
    st.restock_phase = 0;
    st.restock_t = 0.0;
    st.restock_y = 0.0;
    st.restock_shadow = 1.0;
    for i in 0..5 {
        st.rest_item(i);
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn shop_init(st: *mut ShopState, coins: u8, owned_weapons: u8, owned_charms: u8) {
    if st.is_null() {
        return;
    }
    let mut s = ShopState {
        coins,
        owned_weapons: owned_weapons | 1,
        owned_charms,
        cursor: 0,
        shelf_count: 0,
        sold_out: 0,
        state: SHOP_STATE_INIT,
        pig_state: PIG_WELCOME,
        shelf_kind: [0; 5],
        shelf_id: [0; 5],
        shelf_price: [0; 5],
        shelf_purchased: [0; 5],
        shelf_pos_idx: [0; 5],
        restock_slot: 255,
        restock_phase: 0,
        pig_loops: CLOCK_LOOPS_FIRST,
        state_t: 0.0,
        pig_t: 0.0,
        door_t: 0.0,
        cant_buy_t: 0.0,
        restock_t: 0.0,
        restock_y: 0.0,
        restock_shadow: 1.0,
        item_float: [0.0; 5],
        item_from: [0.0; 5],
        item_t: [0.0; 5],
        item_goal: [0; 5],
        _pad: [0; 3],
        sfx_flags: SHOP_SFX_WELCOME,
    };
    populate_shelf(&mut s);
    unsafe { *st = s };
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn shop_move(st: *mut ShopState, dir: i8) {
    if st.is_null() {
        return;
    }
    let s = unsafe { &mut *st };
    if s.state != SHOP_STATE_SELECTING || s.shelf_count <= 1 || dir == 0 {
        return;
    }
    // CurrentItem hace Clamp: en la punta suena, pero no da la vuelta.
    let last = s.shelf_count as i32 - 1;
    s.cursor = (s.cursor as i32 + if dir > 0 { 1 } else { -1 }).clamp(0, last) as u8;
    s.cant_buy_t = 0.0;
    s.sfx_flags |= SHOP_SFX_MOVE;
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn shop_buy(st: *mut ShopState) -> u8 {
    if st.is_null() {
        return 0;
    }
    let s = unsafe { &mut *st };
    if s.state != SHOP_STATE_SELECTING || s.shelf_count == 0 {
        return 0;
    }
    let idx = (s.cursor as usize).min(s.shelf_count as usize - 1);
    let price = s.shelf_price[idx];
    if s.shelf_purchased[idx] != 0 || s.coins < price {
        s.cant_buy_t = CANT_BUY_TIME;
        s.sfx_flags |= SHOP_SFX_CANT_BUY;
        return 0;
    }
    s.coins -= price;
    s.shelf_purchased[idx] = 1;
    let id = s.shelf_id[idx];
    if s.shelf_kind[idx] == SHOP_KIND_WEAPON {
        s.owned_weapons |= 1u8 << id;
    } else {
        s.owned_charms |= 1u8 << id;
    }
    s.state = SHOP_STATE_PURCHASING;
    s.state_t = 0.0;
    s.cant_buy_t = 0.0;
    s.pig_state = PIG_NOD;
    s.pig_t = 0.0;
    s.sfx_flags |= SHOP_SFX_BUY | SHOP_SFX_NOD;
    1
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn shop_exit(st: *mut ShopState) {
    if st.is_null() {
        return;
    }
    let s = unsafe { &mut *st };
    if s.state != SHOP_STATE_SELECTING {
        return; // ShopScenePlayer.Update solo mira el boton mientras se elige
    }
    s.state = SHOP_STATE_EXITING;
    s.state_t = 0.0;
    s.restock_phase = 0;
    s.restock_slot = 255;
    s.restock_y = 0.0;
    s.restock_shadow = 1.0;
    s.cant_buy_t = 0.0;
    s.pig_state = PIG_BYE;
    s.pig_t = 0.0;
    s.sfx_flags |= SHOP_SFX_BYE;
}

#[cfg(test)]
mod tests;
