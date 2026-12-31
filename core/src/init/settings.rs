//! Ajustes de la partida (dificultad, armas, amuleto, super, bomba del avion) y consultas de los run and gun.
use super::*;

/// Fija la dificultad del combate (Level.Mode). Se llama justo despues de cualquier
/// game_init_*: el combate todavia esta en el intro, asi que ningun patron ha empezado.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_set_difficulty(state: *mut GameState, difficulty: u8) {
    if state.is_null() {
        return;
    }
    let s = unsafe { &mut *state };
    s.difficulty = difficulty.min(DIFF_HARD);
    if s.level_id == LEVEL_SLIME {
        levels::slime::apply_difficulty(s); // vida del timeline segun Level.Mode
    }
    if s.level_id == LEVEL_FROGS {
        levels::frogs::apply_difficulty(s); // LevelProperties.Frogs.GetMode: vida, estados y patrones
    }
    if s.level_id == LEVEL_FLOWER {
        levels::flower::apply_difficulty(s); // LevelProperties.Flower.GetMode: vida, linea de tiempo y estados
    }
    if s.level_id == LEVEL_BLIMP {
        levels::blimp::apply_difficulty(s); // LevelProperties.FlyingBlimp.GetMode: Simple 2200 | Normal 2600 | Hard 3000
    }
    if s.level_id == LEVEL_DJIMMI {
        levels::djimmi::apply_difficulty(s); // LevelProperties.FlyingGenie.GetMode: 2200 | 2600 | 3000
    }
    if s.level_id == LEVEL_CUSTOM && levels::custom::FITS {
        levels::custom::apply_difficulty(s);
    }
    if s.level_id == LEVEL_BARONESS {
        levels::baroness::apply_difficulty(s);
    }
    if s.level_id == LEVEL_CLOWN {
        levels::clown::apply_difficulty(s); // LevelProperties.Clown.GetMode: Simple 1200 (3 fases) | Normal 1550 | Hard 1850
    }
    if s.level_id == LEVEL_WALLY {
        levels::wally::apply_difficulty(s); // LevelProperties.FlyingBird.GetMode: Simple 2000 | Normal 2400 | Hard 2800
    }
    if s.level_id == LEVEL_BEE {
        levels::bee::apply_difficulty(s); // LevelProperties.Bee.GetMode: Simple 1000 (sin avion) | Normal 1200 | Hard 1400
    }
    if s.level_id == LEVEL_GRIM {
        levels::grim::apply_difficulty(s); // LevelProperties.Dragon.GetMode: 1200 (2 fases) | 1700 | 1900
    }
    if s.level_id == LEVEL_PIRATE {
        levels::pirate::apply_difficulty(s); // LevelProperties.Pirate.GetMode: 1000 (sin barco) | 1200 | 1400
    }
    if s.level_id == LEVEL_MOUSE {
        levels::mouse::apply_difficulty(s); // LevelProperties.Mouse.GetMode: 1500 (2 fases) | 2000 | 2100
    }
    if s.level_id == LEVEL_ROBOT {
        levels::robot::apply_difficulty(s); // LevelProperties.Robot: Simple 500 | Normal 1400 | Hard 1800
    }
    if s.level_id == LEVEL_SALLY {
        levels::sally::apply_difficulty(s); // LevelProperties.SallyStagePlay: 1100 (2 fases) | 1400 | 1700
    }
    if s.level_id == LEVEL_MERMAID {
        levels::mermaid::apply_difficulty(s); // LevelProperties.FlyingMermaid.GetMode
    }
    if levels::dice_palace::is_palace(s.level_id) {
        levels::dice_palace::apply_difficulty(s); // LevelProperties.DicePalace*.GetMode
    }
    if s.level_id == LEVEL_TRAIN {
        levels::train::apply_difficulty(s); // LevelProperties.Train.GetMode
    }
    if s.level_id == LEVEL_VEGGIES && s.enemy.phase == 0 {
        // LevelProperties.Veggies.Potato.hp: Easy 450 | Normal 360 | Hard 400
        let hp = levels::veggies::potato::props(s.difficulty).hp;
        s.enemy.hp = hp;
        s.enemy.max_hp = hp;
    }
}

/// Equipa las armas (WEAPON_*; secundaria WEAPON_NONE si no hay) y limpia sus proyectiles. Va despues del init.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_set_weapon(state: *mut GameState, primary: u8, secondary: u8) {
    if state.is_null() {
        return;
    }
    let s = unsafe { &mut *state };
    let ok = |w: u8| if w <= WEAPON_BOOMERANG { w } else { WEAPON_NONE };
    s.weapon_primary = if primary <= WEAPON_BOOMERANG { primary } else { WEAPON_PEASHOT };
    s.weapon_secondary = ok(secondary);
    s.weapon_slot = 0;
    crate::weapons::loadout::reset(s);
}

/// Amuleto equipado (CHARM_*). Va despues de game_set_weapon.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_set_charm(state: *mut GameState, charm: u8) {
    if state.is_null() {
        return;
    }
    let s = unsafe { &mut *state };
    let c = if charm <= CHARM_PARRY_ATTACK { charm } else { CHARM_NONE };
    crate::weapons::loadout::ws(s).charm = c;
    let hp = match c {
        CHARM_HEALTH_UP_1 => 4,
        CHARM_HEALTH_UP_2 => 5,
        _ => 3,
    };
    set_start_hp(s, hp);
}

/// Modo 1 HP: la pelea empieza con una sola vida, lleve el amuleto que lleve. Va despues de game_set_charm.
/// El amuleto conserva lo demas (los corazones siguen quitando dano).
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_set_one_hp(state: *mut GameState) {
    if state.is_null() {
        return;
    }
    set_start_hp(unsafe { &mut *state }, 1);
}

/// Solo para pruebas automatizadas de rendimiento en CupheadLive: mantiene >= 3 HP durante
/// la reproduccion de trazas de Steam para recorrer todas las fases sin morir por RNG.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_bench_keep_alive(state: *mut GameState) {
    if state.is_null() {
        return;
    }
    let s = unsafe { &mut *state };
    if s.level_won {
        return;
    }
    if s.hp < 3 {
        s.hp = 3;
        if s.level_id == LEVEL_BLIMP {
            levels::blimp::game(s).plane.status.health = 3;
        } else if s.level_id == LEVEL_DJIMMI {
            levels::djimmi::set_plane_health(s, 3);
        } else if s.level_id == LEVEL_WALLY {
            levels::wally::set_plane_health(s, 3);
        } else if s.level_id == LEVEL_ROBOT {
            levels::robot::set_plane_health(s, 3);
        } else if s.level_id == LEVEL_MERMAID {
            levels::mermaid::set_plane_health(s, 3);
        } else if s.level_id == LEVEL_DICE_HORSE {
            levels::dice_palace::horse::set_plane_health(s, 3);
        } else if s.level_id == LEVEL_DICE_MEMORY {
            levels::dice_palace::memory::set_plane_health(s, 3);
        }
    }
}

/// Vida con la que se entra. Los aviones llevan su propia cuenta. Con la pelea ya empezada no hace nada.
pub(crate) fn set_start_hp(s: &mut GameState, hp: i32) {
    if s.world_time == 0.0 && s.fight_time == 0.0 {
        s.hp = hp;
        if s.level_id == LEVEL_BLIMP {
            levels::blimp::game(s).plane.status.health = hp;
        } else if s.level_id == LEVEL_DJIMMI {
            levels::djimmi::set_plane_health(s, hp);
        } else if s.level_id == LEVEL_WALLY {
            levels::wally::set_plane_health(s, hp);
        } else if s.level_id == LEVEL_ROBOT {
            levels::robot::set_plane_health(s, hp);
        } else if s.level_id == LEVEL_MERMAID {
            levels::mermaid::set_plane_health(s, hp);
        } else if s.level_id == LEVEL_DICE_HORSE {
            levels::dice_palace::horse::set_plane_health(s, hp);
        } else if s.level_id == LEVEL_DICE_MEMORY {
            levels::dice_palace::memory::set_plane_health(s, hp);
        } else if levels::custom::flying(s) {
            levels::custom::set_plane_health(s, hp);
        } else if s.level_id == LEVEL_SHMUP_TUTORIAL {
            levels::shmup_tutorial::game(s).rig.set_health(hp);
        } else if s.level_id == LEVEL_SALLY {
            levels::sally::set_start_health(s, hp);
        }
    }
}

/// Super Art equipado (SUPER_*). Va despues de game_set_weapon.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_set_super(state: *mut GameState, super_art: u8) {
    if state.is_null() {
        return;
    }
    let s = unsafe { &mut *state };
    crate::weapons::loadout::ws(s).super_art = if super_art <= SUPER_GHOST { super_art } else { SUPER_NONE };
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct SuperBeamView {
    pub state: u8,
    pub facing: i8,
    pub _pad: [u8; 2],
    pub t: f32,
    pub x: f32,
    pub y: f32,
}

#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_super_beam_view(state: *const GameState, out: *mut SuperBeamView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    let w = crate::weapons::loadout::ws_ref(s);
    if w.super_state == 0 {
        return 0;
    }
    unsafe {
        *out = SuperBeamView {
            state: w.super_state,
            facing: w.super_facing,
            _pad: [0; 2],
            t: w.super_t,
            x: w.super_x,
            y: w.super_y,
        };
    }
    1
}

/// Desbloquea o bloquea las mini-bombas del avion (Canteen Hughes).
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_set_plane_bomb(state: *mut GameState, unlocked: u8) {
    if state.is_null() {
        return;
    }
    let s = unsafe { &mut *state };
    crate::weapons::loadout::ws(s).plane_bomb_unlocked = unlocked != 0;
}

fn on_plane(s: &GameState) -> bool {
    matches!(
        s.level_id,
        LEVEL_BLIMP
            | LEVEL_SHMUP_TUTORIAL
            | LEVEL_DJIMMI
            | LEVEL_WALLY
            | LEVEL_ROBOT
            | LEVEL_MERMAID
            | LEVEL_DICE_HORSE
            | LEVEL_DICE_MEMORY
    ) || levels::custom::flying(s)
}

/// Icono de LevelHUDWeapon en avion: (cambios << 8) | arma elegida (0 peashot, 1 bombas). -1 si no es un nivel de avion.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_plane_weapon(state: *const GameState) -> i32 {
    if state.is_null() {
        return -1;
    }
    let s = unsafe { &*state };
    if !on_plane(s) {
        return -1;
    }
    let [weapon, changes] = crate::weapons::loadout::ws_ref(s).plane_changed;
    i32::from(changes) << 8 | i32::from(weapon)
}

/// Cambia entre arma primaria y secundaria (boton de cambio de arma). En avion alterna peashot <-> bombas.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn game_switch_weapon(state: *mut GameState) {
    if state.is_null() {
        return;
    }
    let s = unsafe { &mut *state };
    if on_plane(s) {
        crate::weapons::loadout::ws(s).plane_switch_pending = true;
        return;
    }
    if s.weapon_secondary != WEAPON_NONE {
        s.weapon_slot ^= 1;
        crate::weapons::loadout::on_switch(s);
    }
}

/// Run & Gun: 1 si el jugador termino sin matar enemigos (rango P).
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn platforming_is_pacifist(state: *const GameState) -> i32 {
    if state.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    let pacifist = match s.level_id {
        LEVEL_FOREST => levels::forest::is_pacifist(s),
        LEVEL_TREE => levels::tree::is_pacifist(s),
        LEVEL_CIRCUS => levels::circus::is_pacifist(s),
        LEVEL_FUNHOUSE => levels::funhouse::is_pacifist(s),
        LEVEL_MOUNTAIN => levels::mountain::is_pacifist(s),
        LEVEL_HARBOUR => levels::harbour::is_pacifist(s),
        _ => false,
    };
    if pacifist { 1 } else { 0 }
}

/// Run & Gun: segundos desde que cruzo `EXIT_X` (`-1.0` si aun no activa la salida).
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn platforming_exit_time(state: *const GameState) -> f32 {
    if state.is_null() {
        return -1.0;
    }
    let s = unsafe { &*state };
    match s.level_id {
        LEVEL_FOREST => levels::forest::exit_elapsed(s),
        LEVEL_TREE => levels::tree::exit_elapsed(s),
        LEVEL_CIRCUS => levels::circus::exit_elapsed(s),
        LEVEL_FUNHOUSE => levels::funhouse::exit_elapsed(s),
        LEVEL_MOUNTAIN => levels::mountain::exit_elapsed(s),
        LEVEL_HARBOUR => levels::harbour::exit_elapsed(s),
        _ => -1.0,
    }
}
