//! Die House (DiceGateLevel.cs + scene_level_dice_gate.unity).
use crate::types::*;

pub const GROUND_Y: f32 = -255.0;
pub const SPAWN_P1: (f32, f32) = (-440.0, -253.0);
pub const X_BOUNDS: (f32, f32) = (-640.0, 640.0);

pub const KING_DICE_X: f32 = 303.90;
pub const KING_DICE_HW: f32 = 56.47;
pub const PLAYER_STOP_X: f32 = KING_DICE_X - KING_DICE_HW - 25.0; // 222.43

pub const PREV_POS: (f32, f32) = (-666.0, -145.0);
pub const PREV_DIST: f32 = 155.73;

pub const DLG_POS: (f32, f32) = (253.03, -209.28);
pub const DLG_DIST: f32 = 100.0;

pub const NEXT_POS: (f32, f32) = (547.93, -144.29);
pub const NEXT_DIST: f32 = 155.73;

pub const PROMPT_NONE: u8 = 0;
pub const PROMPT_PREV: u8 = 1;
pub const PROMPT_DICE: u8 = 2;
pub const PROMPT_NEXT: u8 = 3;

pub const ACT_NONE: u8 = 0;
pub const ACT_PREV_WORLD: u8 = 1;
pub const ACT_NEXT_WORLD: u8 = 2;

pub const DLG_FIRST_INCOMPLETE: u8 = 0; // 6 paginas (579..584)
pub const DLG_RETURN_INCOMPLETE: u8 = 1; // 4 paginas (585..588)
pub const DLG_WORLD1_COMPLETE: u8 = 2; // 4 paginas (589..592)
pub const DLG_WORLD2_INCOMPLETE: u8 = 3; // KingDice_W2_S1_Initial, 4 paginas
pub const DLG_WORLD2_COMPLETE: u8 = 4; // KingDice_W2_S2_World2Done, 4 paginas

pub const KING_DICE_EXIT_TIME: f32 = 32.0 / 24.0;

#[derive(Clone, Copy)]
pub struct DiceGateGame {
    pub world: u8,          // PlayerData.CurrentMap: 1 o 2
    pub contracts_mask: u8, // bit 0..4 = chalkboardCrosses: Veggies, Slime, Frogs, Blimp, Flower; o Baroness, Genie, Clown, Bird, Dragon
    pub visited: bool,
    pub king_dice_gone: bool,
    pub king_dice_exiting: bool,
    pub king_dice_exit_t: f32,
    pub dlg_open: bool,
    pub dlg_variant: u8,
    pub dlg_page: u8,
    pub prompt: u8,
    pub action: u8,
}

const _: () = assert!(core::mem::size_of::<DiceGateGame>() <= crate::levels::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<DiceGateGame>() <= 8);

pub fn game(state: &mut GameState) -> &mut DiceGateGame {
    unsafe { &mut *(state.level_data.as_mut_ptr() as *mut DiceGateGame) }
}

pub fn game_ref(state: &GameState) -> &DiceGateGame {
    unsafe { &*(state.level_data.as_ptr() as *const DiceGateGame) }
}

pub fn init(state: &mut GameState) {
    let g = DiceGateGame {
        world: 1,
        contracts_mask: 0,
        visited: false,
        king_dice_gone: false,
        king_dice_exiting: false,
        king_dice_exit_t: 0.0,
        dlg_open: false,
        dlg_variant: DLG_FIRST_INCOMPLETE,
        dlg_page: 0,
        prompt: PROMPT_NONE,
        action: ACT_NONE,
    };
    unsafe { core::ptr::write(state.level_data.as_mut_ptr() as *mut DiceGateGame, g) };
    state.ground_y = GROUND_Y;
    state.x = SPAWN_P1.0;
    state.y = SPAWN_P1.1;
    state.grounded = true;
    state.cam_x = 0.0;
    state.intro_state = INTRO_STATE_FIGHT;
    state.intro_timer = 0.0;
}

pub fn update_intro(_state: &mut GameState, _dt: f32) {}

fn in_range(px: f32, py: f32, t: (f32, f32), d: f32) -> bool {
    let dx = px - t.0;
    let dy = py - t.1;
    dx * dx + dy * dy <= d * d
}

pub fn update(state: &mut GameState, dt: f32) {
    let (px, py) = (state.x, state.y + 57.0);
    let clamp_king_dice;
    {
        let g = game(state);
        if g.king_dice_exiting {
            g.king_dice_exit_t += dt;
            if g.king_dice_exit_t >= KING_DICE_EXIT_TIME {
                g.king_dice_exiting = false;
                g.king_dice_gone = true;
            }
        }
        clamp_king_dice = !g.king_dice_gone && px > PLAYER_STOP_X;
        let final_px = if clamp_king_dice { PLAYER_STOP_X } else { px };
        let way_open = (g.contracts_mask & 31) == 31 && g.king_dice_gone;

        g.prompt = if g.dlg_open || g.king_dice_exiting {
            PROMPT_NONE
        } else if in_range(final_px, py, PREV_POS, PREV_DIST) {
            PROMPT_PREV
        } else if !g.king_dice_gone && !g.king_dice_exiting && in_range(final_px, py, DLG_POS, DLG_DIST) {
            PROMPT_DICE
        } else if way_open && in_range(final_px, py, NEXT_POS, NEXT_DIST) {
            PROMPT_NEXT
        } else {
            PROMPT_NONE
        };
    }
    if clamp_king_dice {
        state.x = PLAYER_STOP_X;
    }
    // Congelar movimiento si el dialogo esta abierto
    if game_ref(state).dlg_open {
        state.dash_timer = 0.0;
    }
}

pub fn circle_hits(_: &mut GameState, _: f32, _: f32, _: f32) -> bool {
    false
}
pub fn vulnerable(_: &GameState) -> bool {
    false
}
pub fn apply_damage(_: &mut GameState, _: f32) {}
pub fn try_parry(_: &mut GameState, _: f32) -> bool {
    false
}
pub fn hits_player(_: &mut GameState, _: f32, _: f32, _: f32, _: f32) -> bool {
    false
}
pub fn death_progress(_: &GameState) -> f32 {
    0.0
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn dice_gate_set_state(state: *mut GameState, contracts_mask: u8, visited: u8, king_dice_gone: u8) {
    if state.is_null() {
        return;
    }
    let s = unsafe { &mut *state };
    if s.level_id != LEVEL_DICE_GATE {
        return;
    }
    let g = game(s);
    g.contracts_mask = contracts_mask & 31;
    g.visited = visited != 0;
    g.king_dice_gone = king_dice_gone != 0 && g.contracts_mask == 31;
}

/// De que isla se viene (1 o 2): cambia el fondo, el pizarron y lo que dice King Dice.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn dice_gate_set_world(state: *mut GameState, world: u8) {
    if state.is_null() {
        return;
    }
    let s = unsafe { &mut *state };
    if s.level_id == LEVEL_DICE_GATE {
        game(s).world = if world == 2 { 2 } else { 1 };
    }
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn dice_gate_confirm(state: *mut GameState) {
    if state.is_null() {
        return;
    }
    let s = unsafe { &mut *state };
    if s.level_id != LEVEL_DICE_GATE {
        return;
    }
    let g = game(s);
    if g.dlg_open {
        let total = match g.dlg_variant {
            DLG_FIRST_INCOMPLETE => 6,
            _ => 4,
        };
        if g.dlg_page + 1 < total {
            g.dlg_page += 1;
        } else {
            g.dlg_open = false;
            g.visited = true;
            if matches!(g.dlg_variant, DLG_WORLD1_COMPLETE | DLG_WORLD2_COMPLETE) && !g.king_dice_gone {
                g.king_dice_exiting = true;
                g.king_dice_exit_t = 0.0;
            }
        }
        return;
    }
    match g.prompt {
        PROMPT_PREV => {
            g.visited = true; // DiceGateLevelToPrevWorld.cs: siempre marca hasVisitedDieHouse al salir.
            g.action = ACT_PREV_WORLD;
        }
        PROMPT_NEXT => g.action = ACT_NEXT_WORLD,
        PROMPT_DICE => {
            g.dlg_open = true;
            g.dlg_page = 0;
            g.dlg_variant = match ((g.contracts_mask & 31) == 31, g.world, g.visited) {
                (true, 2, _) => DLG_WORLD2_COMPLETE,
                (false, 2, _) => DLG_WORLD2_INCOMPLETE,
                (true, ..) => DLG_WORLD1_COMPLETE,
                (false, _, true) => DLG_RETURN_INCOMPLETE,
                (false, _, false) => DLG_FIRST_INCOMPLETE,
            };
        }
        _ => {}
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct DiceGateView {
    pub contracts_mask: u8,
    pub visited: u8,
    pub king_dice_gone: u8,
    pub king_dice_exiting: u8,
    pub dlg_open: u8,
    pub dlg_variant: u8,
    pub dlg_page: u8,
    pub prompt: u8,
    pub action: u8,
    pub way_open: u8,
    pub world: u8,
    pub _pad: u8,
    pub king_dice_exit_t: f32,
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn dice_gate_view(state: *const GameState, out: *mut DiceGateView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_DICE_GATE {
        return 0;
    }
    let g = game_ref(s);
    let v = DiceGateView {
        contracts_mask: g.contracts_mask,
        visited: u8::from(g.visited),
        king_dice_gone: u8::from(g.king_dice_gone),
        king_dice_exiting: u8::from(g.king_dice_exiting),
        dlg_open: u8::from(g.dlg_open),
        dlg_variant: g.dlg_variant,
        dlg_page: g.dlg_page,
        prompt: g.prompt,
        action: g.action,
        way_open: u8::from((g.contracts_mask & 31) == 31 && g.king_dice_gone),
        world: g.world,
        _pad: 0,
        king_dice_exit_t: g.king_dice_exit_t,
    };
    unsafe { *out = v };
    1
}

#[cfg(test)]
mod tests {
    use super::*;
    use core::mem::MaybeUninit;

    #[test]
    fn dice_gate_blocks_until_five_contracts_then_unlocks_next_world() {
        let dt = 1.0 / 60.0;
        let idle = InputState {
            move_x: 0,
            jump_pressed: false,
            jump_held: false,
            dash_pressed: false,
            move_y: 0,
            lock_held: false,
            shoot_held: false,
            ex_pressed: false,
            dash_held: false,
        };
        let mut s = Box::new(MaybeUninit::<GameState>::zeroed());
        crate::game_init_dice_gate(s.as_mut_ptr(), 1);
        let s = unsafe { s.assume_init_mut() };
        assert_eq!(s.intro_state, INTRO_STATE_FIGHT);
        dice_gate_set_state(s, 0b00111, 0, 0);

        // Caminar hacia King Dice debe frenarse en PLAYER_STOP_X
        let right = InputState { move_x: 1, ..idle };
        for _ in 0..240 {
            crate::game_update(s, &right, dt);
        }
        assert!(s.x <= PLAYER_STOP_X + 0.1, "x={}", s.x);
        assert_eq!(game_ref(s).prompt, PROMPT_DICE);

        // Dialogo de 1a visita (6 paginas)
        dice_gate_confirm(s);
        assert!(game_ref(s).dlg_open);
        assert_eq!(game_ref(s).dlg_variant, DLG_FIRST_INCOMPLETE);
        for _ in 0..6 {
            dice_gate_confirm(s);
        }
        assert!(!game_ref(s).dlg_open);
        assert!(game_ref(s).visited);

        // Segunda interaccion muestra dialogo de regreso (4 paginas)
        dice_gate_confirm(s);
        assert_eq!(game_ref(s).dlg_variant, DLG_RETURN_INCOMPLETE);
        for _ in 0..4 {
            dice_gate_confirm(s);
        }
        assert!(!game_ref(s).king_dice_gone);

        // Con 5 contratos: dialogo completo -> King Dice sale en 1.5s -> puerta derecha abre
        dice_gate_set_state(s, 31, 1, 0);
        dice_gate_confirm(s);
        assert_eq!(game_ref(s).dlg_variant, DLG_WORLD1_COMPLETE);
        for _ in 0..4 {
            dice_gate_confirm(s);
        }
        assert!(game_ref(s).king_dice_exiting);
        for _ in 0..95 {
            crate::game_update(s, &idle, dt);
        }
        assert!(game_ref(s).king_dice_gone);

        for _ in 0..150 {
            crate::game_update(s, &right, dt);
        }
        assert_eq!(game_ref(s).prompt, PROMPT_NEXT);
        dice_gate_confirm(s);
        assert_eq!(game_ref(s).action, ACT_NEXT_WORLD);
    }

    #[test]
    fn second_dice_gate_has_its_own_dialogue_and_opens_isle_three() {
        let dt = 1.0 / 60.0;
        let idle: InputState = unsafe { core::mem::zeroed() };
        let right = InputState { move_x: 1, ..idle };
        let mut s = Box::new(MaybeUninit::<GameState>::zeroed());
        crate::game_init_dice_gate(s.as_mut_ptr(), 1);
        let s = unsafe { s.assume_init_mut() };
        dice_gate_set_state(s, 0b01111, 0, 0);
        dice_gate_set_world(s, 2);
        for _ in 0..240 {
            crate::game_update(s, &right, dt);
        }
        assert!(s.x <= PLAYER_STOP_X + 0.1, "x={}", s.x);
        // Falta un jefe: King Dice no se quita, y no suelta la bienvenida de la primera isla.
        dice_gate_confirm(s);
        assert_eq!(game_ref(s).dlg_variant, DLG_WORLD2_INCOMPLETE);
        for _ in 0..12 {
            if game_ref(s).dlg_open {
                dice_gate_confirm(s);
            }
        }
        assert!(!game_ref(s).king_dice_exiting && !game_ref(s).king_dice_gone);

        dice_gate_set_state(s, 31, 1, 0);
        dice_gate_confirm(s);
        assert_eq!(game_ref(s).dlg_variant, DLG_WORLD2_COMPLETE);
        for _ in 0..12 {
            if game_ref(s).dlg_open {
                dice_gate_confirm(s);
            }
        }
        for _ in 0..95 {
            crate::game_update(s, &idle, dt);
        }
        assert!(game_ref(s).king_dice_gone);
        assert_eq!(game_ref(s).world, 2);
    }
}
