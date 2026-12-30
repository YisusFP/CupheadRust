//! Tabla de enganches por nivel: el juego (update, armas, combate, jugador) pregunta aqui en vez de
//! tener un `if level_id == X` por nivel. Un nivel nuevo solo agrega su fila en `hooks()`.
//! Devil/Slime/Veggies siguen con sus ramas antiguas; Ranas y Flor usan la tabla.
use crate::types::*;

/// u64 reservados en `GameState.level_data` (buffer unico compartido por los niveles de turno).
/// En PSP mide lo justo (ForestGame del arbol, Treetop Trouble, ocupa ~3700 bytes sin las mariposas); fuera de ella hay
/// lugar para los niveles custom. `shared/ffi_core.h` repite las dos medidas (`LEVEL_WORDS`).
pub const LEVEL_WORDS: usize = if cfg!(any(target_os = "psp", feature = "psp_layout")) { 528 } else { 1536 };

#[derive(Clone, Copy)]
pub struct LevelHooks {
    /// Simulacion de un cuadro de pelea.
    pub update: fn(&mut GameState, f32),
    /// Cuadros de introduccion (tarjetas y aparicion).
    pub update_intro: fn(&mut GameState, f32),
    /// Bala del jugador (circulo) toca algun objetivo.
    pub circle_hits: fn(&mut GameState, f32, f32, f32) -> bool,
    /// Los objetivos reciben dano ahora mismo.
    pub vulnerable: fn(&GameState) -> bool,
    /// DamageReceiver.enabled del ultimo objetivo tocado (carga cartas e impacta EX).
    pub target_damageable: fn(&GameState) -> bool,
    pub apply_damage: fn(&mut GameState, f32),
    /// Parry de algun objeto del nivel (true = el parry se consumio).
    pub try_parry: fn(&mut GameState, f32) -> bool,
    /// El jugador (x, cy, hw, hh) toca algo que lo daña.
    pub hits_player: fn(&mut GameState, f32, f32, f32, f32) -> bool,
    /// Fraccion de dano hecho al jefe, para la barra de la tarjeta de muerte.
    pub death_progress: fn(&GameState) -> f32,
    /// Plataformas moviles antes del paso del jugador.
    pub platforms_before_player: fn(&mut GameState),
    /// Limites horizontales del jugador (la arena de cada nivel).
    pub x_bounds: (f32, f32),
    /// Objetivo de la camara en x (None = formula comun).
    pub camera_x: Option<fn(&GameState) -> f32>,
}

fn none_parry(_: &mut GameState, _: f32) -> bool {
    false
}
fn none_platforms(_: &mut GameState) {}
fn always_damageable(_: &GameState) -> bool {
    true
}

static FROGS: LevelHooks = LevelHooks {
    update: super::frogs::update,
    update_intro: super::frogs::update_intro,
    circle_hits: super::frogs::circle_hits,
    vulnerable: super::frogs::vulnerable,
    target_damageable: super::frogs::target_damageable,
    apply_damage: super::frogs::apply_damage,
    try_parry: super::frogs::try_parry,
    hits_player: super::frogs::hits_player,
    death_progress: super::frogs::on_player_death_progress,
    platforms_before_player: super::frogs::platforms_before_player,
    x_bounds: (super::frogs::PLAYER_MIN, super::frogs::PLAYER_MAX),
    camera_x: Some(super::frogs::camera_target),
};

static FLOWER: LevelHooks = LevelHooks {
    update: super::flower::update,
    update_intro: super::flower::update_intro,
    circle_hits: super::flower::circle_hits,
    vulnerable: super::flower::vulnerable,
    target_damageable: always_damageable,
    apply_damage: super::flower::apply_damage,
    try_parry: super::flower::try_parry,
    hits_player: super::flower::hits_player,
    death_progress: super::flower::death_progress,
    platforms_before_player: super::flower::platforms_before_player,
    x_bounds: (super::flower::PLAYER_MIN, super::flower::PLAYER_MAX),
    camera_x: Some(super::flower::camera_target),
};

static DJIMMI: LevelHooks = LevelHooks {
    update: super::djimmi::update,
    update_intro: super::djimmi::update_intro,
    circle_hits: super::djimmi::circle_hits,
    vulnerable: super::djimmi::vulnerable,
    target_damageable: always_damageable,
    apply_damage: super::djimmi::apply_damage,
    try_parry: super::djimmi::try_parry,
    hits_player: super::djimmi::hits_player,
    death_progress: super::djimmi::death_progress,
    platforms_before_player: super::djimmi::platforms_before_player,
    x_bounds: super::djimmi::X_BOUNDS,
    camera_x: Some(super::djimmi::camera_target),
};

static BLIMP: LevelHooks = LevelHooks {
    update: super::blimp::update,
    update_intro: super::blimp::update_intro,
    circle_hits: super::blimp::circle_hits,
    vulnerable: super::blimp::vulnerable,
    target_damageable: always_damageable,
    apply_damage: super::blimp::apply_damage,
    try_parry: super::blimp::try_parry,
    hits_player: super::blimp::hits_player,
    death_progress: super::blimp::death_progress,
    platforms_before_player: super::blimp::platforms_before_player,
    x_bounds: super::blimp::X_BOUNDS,
    camera_x: Some(super::blimp::camera_target),
};

/// Fila de un nivel del palacio del Rey Dado: todos sus modulos tienen las mismas funciones.
macro_rules! palace_hooks {
    ($m:ident) => {
        LevelHooks {
            update: super::dice_palace::$m::update,
            update_intro: super::dice_palace::$m::update_intro,
            circle_hits: super::dice_palace::$m::circle_hits,
            vulnerable: super::dice_palace::$m::vulnerable,
            target_damageable: super::dice_palace::$m::target_damageable,
            apply_damage: super::dice_palace::$m::apply_damage,
            try_parry: super::dice_palace::$m::try_parry,
            hits_player: super::dice_palace::$m::hits_player,
            death_progress: super::dice_palace::$m::death_progress,
            platforms_before_player: none_platforms,
            x_bounds: super::dice_palace::$m::X_BOUNDS,
            camera_x: Some(super::dice_palace::$m::camera_target),
        }
    };
}

static KING_DICE: LevelHooks = palace_hooks!(court);
static DICE_BOOZE: LevelHooks = palace_hooks!(booze);
/// Hopus Pocus: con plataforma.
static DICE_RABBIT: LevelHooks = LevelHooks {
    update: super::dice_palace::rabbit::update,
    update_intro: super::dice_palace::rabbit::update_intro,
    circle_hits: super::dice_palace::rabbit::circle_hits,
    vulnerable: super::dice_palace::rabbit::vulnerable,
    target_damageable: super::dice_palace::rabbit::target_damageable,
    apply_damage: super::dice_palace::rabbit::apply_damage,
    try_parry: super::dice_palace::rabbit::try_parry,
    hits_player: super::dice_palace::rabbit::hits_player,
    death_progress: super::dice_palace::rabbit::death_progress,
    platforms_before_player: super::dice_palace::rabbit::platforms_before_player,
    x_bounds: super::dice_palace::rabbit::X_BOUNDS,
    camera_x: Some(super::dice_palace::rabbit::camera_target),
};
static DICE_HORSE: LevelHooks = palace_hooks!(horse);
static DICE_MEMORY: LevelHooks = palace_hooks!(memory);
static DICE_ROULETTE: LevelHooks = LevelHooks {
    platforms_before_player: super::dice_palace::roulette::platforms_before_player,
    ..palace_hooks!(roulette)
};
/// Mr. Wheezy no tiene suelo: son dos ceniceros sobre un foso.
static DICE_CIGAR: LevelHooks = LevelHooks {
    platforms_before_player: super::dice_palace::cigar::platforms_before_player,
    ..palace_hooks!(cigar)
};
/// El piso arrastra al jugador: necesita entrar antes del motor.
static DICE_DOMINO: LevelHooks = LevelHooks {
    platforms_before_player: super::dice_palace::domino::platforms_before_player,
    ..palace_hooks!(domino)
};
static DICE_EIGHT_BALL: LevelHooks = palace_hooks!(eightball);
static DICE_CHIPS: LevelHooks = palace_hooks!(chips);

static FOREST: LevelHooks = LevelHooks {
    update: super::forest::update,
    update_intro: super::forest::update,
    circle_hits: super::forest::enemies::circle_hits,
    vulnerable: super::forest::always_vulnerable,
    target_damageable: super::forest::enemies::target_damageable,
    apply_damage: super::forest::enemies::apply_damage,
    try_parry: super::forest::enemies::try_parry,
    hits_player: super::forest::enemies::hits_player,
    death_progress: super::forest::death_progress,
    platforms_before_player: none_platforms,
    x_bounds: super::forest::X_BOUNDS,
    camera_x: Some(super::forest::camera_target),
};

static TREE: LevelHooks = LevelHooks {
    update: super::tree::update,
    update_intro: super::tree::update,
    circle_hits: super::tree::enemies::circle_hits,
    vulnerable: super::tree::always_vulnerable,
    target_damageable: super::tree::enemies::target_damageable,
    apply_damage: super::tree::enemies::apply_damage,
    try_parry: super::tree::enemies::try_parry,
    hits_player: super::tree::enemies::hits_player,
    death_progress: super::tree::death_progress,
    platforms_before_player: none_platforms,
    x_bounds: super::tree::X_BOUNDS,
    camera_x: Some(super::tree::camera_target),
};

static CIRCUS: LevelHooks = LevelHooks {
    update: super::circus::update,
    update_intro: super::circus::update,
    circle_hits: super::circus::enemies::circle_hits,
    vulnerable: super::circus::always_vulnerable,
    target_damageable: super::circus::enemies::target_damageable,
    apply_damage: super::circus::enemies::apply_damage,
    try_parry: super::circus::enemies::try_parry,
    hits_player: super::circus::enemies::hits_player,
    death_progress: super::circus::death_progress,
    platforms_before_player: none_platforms,
    x_bounds: super::circus::X_BOUNDS,
    camera_x: Some(super::circus::camera_target),
};

static FUNHOUSE: LevelHooks = LevelHooks {
    update: super::funhouse::update,
    update_intro: super::funhouse::update,
    circle_hits: super::funhouse::enemies::hits::circle_hits,
    vulnerable: super::funhouse::always_vulnerable,
    target_damageable: super::funhouse::enemies::hits::target_damageable,
    apply_damage: super::funhouse::enemies::hits::apply_damage,
    try_parry: super::funhouse::enemies::hits::try_parry,
    hits_player: super::funhouse::enemies::hits::hits_player,
    death_progress: super::funhouse::death_progress,
    platforms_before_player: none_platforms,
    x_bounds: super::funhouse::X_BOUNDS,
    camera_x: Some(super::funhouse::camera_target),
};

static MOUNTAIN: LevelHooks = LevelHooks {
    update: super::mountain::update,
    update_intro: super::mountain::update,
    circle_hits: super::mountain::enemies::circle_hits,
    vulnerable: super::mountain::always_vulnerable,
    target_damageable: super::mountain::enemies::target_damageable,
    apply_damage: super::mountain::enemies::apply_damage,
    try_parry: super::mountain::enemies::try_parry,
    hits_player: super::mountain::enemies::hits_player,
    death_progress: super::mountain::death_progress,
    platforms_before_player: none_platforms,
    x_bounds: super::mountain::X_BOUNDS,
    camera_x: Some(super::mountain::camera_target),
};

static HARBOUR: LevelHooks = LevelHooks {
    update: super::harbour::update,
    update_intro: super::harbour::update,
    circle_hits: super::harbour::enemies::circle_hits,
    vulnerable: super::harbour::always_vulnerable,
    target_damageable: super::harbour::enemies::target_damageable,
    apply_damage: super::harbour::enemies::apply_damage,
    try_parry: super::harbour::enemies::try_parry,
    hits_player: super::harbour::enemies::hits_player,
    death_progress: super::harbour::death_progress,
    platforms_before_player: none_platforms,
    x_bounds: super::harbour::X_BOUNDS,
    camera_x: Some(super::harbour::camera_target),
};

static MAUSOLEUM: LevelHooks = LevelHooks {
    update: super::mausoleum::update,
    update_intro: super::mausoleum::update_intro,
    circle_hits: super::mausoleum::circle_hits,
    vulnerable: super::mausoleum::vulnerable,
    target_damageable: always_damageable,
    apply_damage: super::mausoleum::apply_damage,
    try_parry: super::mausoleum::try_parry,
    hits_player: super::mausoleum::hits_player,
    death_progress: super::mausoleum::death_progress,
    platforms_before_player: super::mausoleum::platforms_before_player,
    x_bounds: super::mausoleum::X_BOUNDS,
    camera_x: Some(super::mausoleum::camera_target),
};

static SHMUP_TUTORIAL: LevelHooks = LevelHooks {
    update: super::shmup_tutorial::update,
    update_intro: super::shmup_tutorial::update_intro,
    circle_hits: super::shmup_tutorial::circle_hits,
    vulnerable: super::shmup_tutorial::vulnerable,
    target_damageable: always_damageable,
    apply_damage: super::shmup_tutorial::apply_damage,
    try_parry: super::shmup_tutorial::try_parry,
    hits_player: super::shmup_tutorial::hits_player,
    death_progress: super::shmup_tutorial::death_progress,
    platforms_before_player: none_platforms,
    x_bounds: (super::shmup_tutorial::BOUNDS.left, super::shmup_tutorial::BOUNDS.right),
    camera_x: None,
};

static DICE_GATE: LevelHooks = LevelHooks {
    update: super::dice_gate::update,
    update_intro: super::dice_gate::update_intro,
    circle_hits: super::dice_gate::circle_hits,
    vulnerable: super::dice_gate::vulnerable,
    target_damageable: always_damageable,
    apply_damage: super::dice_gate::apply_damage,
    try_parry: super::dice_gate::try_parry,
    hits_player: super::dice_gate::hits_player,
    death_progress: super::dice_gate::death_progress,
    platforms_before_player: none_platforms,
    x_bounds: super::dice_gate::X_BOUNDS,
    camera_x: None,
};

static BEE: LevelHooks = LevelHooks {
    update: super::bee::update,
    update_intro: super::bee::update_intro,
    circle_hits: super::bee::circle_hits,
    vulnerable: super::bee::vulnerable,
    target_damageable: always_damageable,
    apply_damage: super::bee::apply_damage,
    try_parry: super::bee::try_parry,
    hits_player: super::bee::hits_player,
    death_progress: super::bee::death_progress,
    platforms_before_player: super::bee::platforms_before_player,
    x_bounds: super::bee::X_BOUNDS,
    camera_x: Some(super::bee::camera_target),
};

static CUSTOM: LevelHooks = LevelHooks {
    update: super::custom::step,
    update_intro: super::custom::update_intro,
    circle_hits: super::custom::circle_hits,
    vulnerable: super::custom::vulnerable,
    target_damageable: always_damageable,
    apply_damage: super::custom::apply_damage,
    try_parry: super::custom::try_parry,
    hits_player: super::custom::hits_player,
    death_progress: super::custom::death_progress,
    platforms_before_player: super::custom::platforms_before_player,
    x_bounds: (-615.0, 615.0),
    camera_x: None,
};

static CLOWN: LevelHooks = LevelHooks {
    update: super::clown::update,
    update_intro: super::clown::update_intro,
    circle_hits: super::clown::circle_hits,
    vulnerable: super::clown::vulnerable,
    target_damageable: super::clown::target_damageable,
    apply_damage: super::clown::apply_damage,
    try_parry: super::clown::try_parry,
    hits_player: super::clown::hits_player,
    death_progress: super::clown::death_progress,
    platforms_before_player: super::clown::platforms_before_player,
    x_bounds: super::clown::X_BOUNDS,
    camera_x: Some(super::clown::camera_target),
};

static BARONESS: LevelHooks = LevelHooks {
    update: super::baroness::update,
    update_intro: super::baroness::update_intro,
    circle_hits: super::baroness::circle_hits,
    vulnerable: super::baroness::vulnerable,
    target_damageable: always_damageable,
    apply_damage: super::baroness::apply_damage,
    try_parry: super::baroness::try_parry,
    hits_player: super::baroness::hits_player,
    death_progress: super::baroness::death_progress,
    platforms_before_player: super::baroness::platforms_before_player,
    x_bounds: super::baroness::X_BOUNDS,
    camera_x: Some(super::baroness::camera_target),
};

static WALLY: LevelHooks = LevelHooks {
    update: super::wally::update,
    update_intro: super::wally::update_intro,
    circle_hits: super::wally::circle_hits,
    vulnerable: super::wally::vulnerable,
    target_damageable: super::wally::target_damageable,
    apply_damage: super::wally::apply_damage,
    try_parry: super::wally::try_parry,
    hits_player: super::wally::hits_player,
    death_progress: super::wally::death_progress,
    platforms_before_player: super::wally::platforms_before_player,
    x_bounds: super::wally::X_BOUNDS,
    camera_x: Some(super::wally::camera_target),
};

static GRIM: LevelHooks = LevelHooks {
    update: super::grim::update,
    update_intro: super::grim::update_intro,
    circle_hits: super::grim::circle_hits,
    vulnerable: super::grim::vulnerable,
    target_damageable: always_damageable,
    apply_damage: super::grim::apply_damage,
    try_parry: super::grim::try_parry,
    hits_player: super::grim::hits_player,
    death_progress: super::grim::death_progress,
    platforms_before_player: super::grim::platforms_before_player,
    x_bounds: super::grim::X_BOUNDS,
    camera_x: Some(super::grim::camera_target),
};

static PIRATE: LevelHooks = LevelHooks {
    update: super::pirate::update,
    update_intro: super::pirate::update_intro,
    circle_hits: super::pirate::circle_hits,
    vulnerable: super::pirate::vulnerable,
    target_damageable: always_damageable,
    apply_damage: super::pirate::apply_damage,
    try_parry: super::pirate::try_parry,
    hits_player: super::pirate::hits_player,
    death_progress: super::pirate::death_progress,
    platforms_before_player: none_platforms,
    x_bounds: super::pirate::X_BOUNDS,
    camera_x: Some(super::pirate::camera_target),
};

static MOUSE: LevelHooks = LevelHooks {
    update: super::mouse::update,
    update_intro: super::mouse::update_intro,
    circle_hits: super::mouse::circle_hits,
    vulnerable: super::mouse::vulnerable,
    target_damageable: always_damageable,
    apply_damage: super::mouse::apply_damage,
    try_parry: super::mouse::try_parry,
    hits_player: super::mouse::hits_player,
    death_progress: super::mouse::death_progress,
    platforms_before_player: super::mouse::platforms_before_player,
    x_bounds: super::mouse::X_BOUNDS,
    camera_x: Some(super::mouse::camera_target),
};

static ROBOT: LevelHooks = LevelHooks {
    update: super::robot::update,
    update_intro: super::robot::update_intro,
    circle_hits: super::robot::circle_hits,
    vulnerable: super::robot::vulnerable,
    target_damageable: super::robot::target_damageable,
    apply_damage: super::robot::apply_damage,
    try_parry: super::robot::try_parry,
    hits_player: super::robot::hits_player,
    death_progress: super::robot::death_progress,
    platforms_before_player: super::robot::platforms_before_player,
    x_bounds: super::robot::X_BOUNDS,
    camera_x: Some(super::robot::camera_target),
};

static SALLY: LevelHooks = LevelHooks {
    update: super::sally::update,
    update_intro: super::sally::update_intro,
    circle_hits: super::sally::circle_hits,
    vulnerable: super::sally::vulnerable,
    target_damageable: always_damageable,
    apply_damage: super::sally::apply_damage,
    try_parry: super::sally::try_parry,
    hits_player: super::sally::hits_player,
    death_progress: super::sally::death_progress,
    platforms_before_player: super::sally::platforms_before_player,
    x_bounds: super::sally::X_BOUNDS,
    camera_x: Some(super::sally::camera_target),
};

static MERMAID: LevelHooks = LevelHooks {
    update: super::mermaid::update,
    update_intro: super::mermaid::update_intro,
    circle_hits: super::mermaid::circle_hits,
    vulnerable: super::mermaid::vulnerable,
    target_damageable: super::mermaid::target_damageable,
    apply_damage: super::mermaid::apply_damage,
    try_parry: super::mermaid::try_parry,
    hits_player: super::mermaid::hits_player,
    death_progress: super::mermaid::death_progress,
    platforms_before_player: super::mermaid::platforms_before_player,
    x_bounds: super::mermaid::X_BOUNDS,
    camera_x: Some(super::mermaid::camera_target),
};

static TRAIN: LevelHooks = LevelHooks {
    update: super::train::update,
    update_intro: super::train::update_intro,
    circle_hits: super::train::circle_hits,
    vulnerable: super::train::vulnerable,
    target_damageable: always_damageable,
    apply_damage: super::train::apply_damage,
    try_parry: super::train::try_parry,
    hits_player: super::train::hits_player,
    death_progress: super::train::death_progress,
    platforms_before_player: super::train::platforms_before_player,
    x_bounds: super::train::X_BOUNDS,
    camera_x: Some(super::train::camera_target),
};

pub fn hooks(level_id: u8) -> Option<&'static LevelHooks> {
    match level_id {
        LEVEL_FROGS => Some(&FROGS),
        LEVEL_FLOWER => Some(&FLOWER),
        LEVEL_BLIMP => Some(&BLIMP),
        LEVEL_DJIMMI => Some(&DJIMMI),
        LEVEL_FOREST => Some(&FOREST),
        LEVEL_TREE => Some(&TREE),
        LEVEL_CIRCUS => Some(&CIRCUS),
        LEVEL_FUNHOUSE => Some(&FUNHOUSE),
        LEVEL_MOUNTAIN => Some(&MOUNTAIN),
        LEVEL_HARBOUR => Some(&HARBOUR),
        LEVEL_MAUSOLEUM | LEVEL_MAUSOLEUM_2 | LEVEL_MAUSOLEUM_3 => Some(&MAUSOLEUM),
        LEVEL_SHMUP_TUTORIAL => Some(&SHMUP_TUTORIAL),
        LEVEL_DICE_GATE => Some(&DICE_GATE),
        LEVEL_KING_DICE if crate::types::ISLAS_2_3 => Some(&KING_DICE),
        LEVEL_DICE_BOOZE if crate::types::ISLAS_2_3 => Some(&DICE_BOOZE),
        LEVEL_DICE_RABBIT if crate::types::ISLAS_2_3 => Some(&DICE_RABBIT),
        LEVEL_DICE_HORSE if crate::types::ISLAS_2_3 => Some(&DICE_HORSE),
        LEVEL_DICE_MEMORY if crate::types::ISLAS_2_3 => Some(&DICE_MEMORY),
        LEVEL_DICE_ROULETTE if crate::types::ISLAS_2_3 => Some(&DICE_ROULETTE),
        LEVEL_DICE_CIGAR if crate::types::ISLAS_2_3 => Some(&DICE_CIGAR),
        LEVEL_DICE_DOMINO if crate::types::ISLAS_2_3 => Some(&DICE_DOMINO),
        LEVEL_DICE_EIGHT_BALL if crate::types::ISLAS_2_3 => Some(&DICE_EIGHT_BALL),
        LEVEL_DICE_CHIPS if crate::types::ISLAS_2_3 => Some(&DICE_CHIPS),
        LEVEL_CUSTOM if super::custom::FITS => Some(&CUSTOM),
        LEVEL_CLOWN => Some(&CLOWN),
        LEVEL_BARONESS => Some(&BARONESS),
        LEVEL_WALLY => Some(&WALLY),
        LEVEL_GRIM => Some(&GRIM),
        LEVEL_BEE => Some(&BEE),
        LEVEL_PIRATE => Some(&PIRATE),
        LEVEL_MOUSE => Some(&MOUSE),
        LEVEL_ROBOT => Some(&ROBOT),
        LEVEL_SALLY => Some(&SALLY),
        LEVEL_MERMAID => Some(&MERMAID),
        LEVEL_TRAIN => Some(&TRAIN),
        _ => None,
    }
}

#[allow(dead_code)]
pub(crate) const NO_PARRY: fn(&mut GameState, f32) -> bool = none_parry;
#[allow(dead_code)]
pub(crate) const NO_PLATFORMS: fn(&mut GameState) = none_platforms;

#[cfg(test)]
mod isle2_wire_tests {
    use super::*;
    use crate::{game_init_baroness, game_init_djimmi, game_init_grim, game_init_wally, game_update};

    fn zero_state() -> GameState {
        // SAFETY: `GameState` is plain data and initialized by `game_init_*` immediately after.
        unsafe { core::mem::zeroed() }
    }

    fn zero_input() -> InputState {
        unsafe { core::mem::zeroed() }
    }

    #[test]
    fn djimmi_and_wally_run_through_game_update() {
        let mut s = zero_state();
        game_init_djimmi(&mut s, 42);
        let inp = InputState { move_y: 1, shoot_held: true, ..zero_input() };
        for _ in 0..240 {
            game_update(&mut s, &inp, 1.0 / 60.0);
        }
        assert_eq!(s.level_id, LEVEL_DJIMMI);
        assert!(s.fight_time > 0.5);
        assert!(s.y > 0.0, "Djimmi plane should fly up via game_update");

        let mut w = zero_state();
        game_init_wally(&mut w, 42);
        for _ in 0..240 {
            game_update(&mut w, &inp, 1.0 / 60.0);
        }
        assert_eq!(w.level_id, LEVEL_WALLY);
        assert!(w.fight_time > 0.5);
        assert!(w.y > 0.0, "Wally plane should fly up via game_update");
    }

    #[test]
    fn baroness_and_grim_run_through_game_update_and_drop_through() {
        let mut b = zero_state();
        game_init_baroness(&mut b, 42);
        let idle = zero_input();
        for _ in 0..200 {
            game_update(&mut b, &idle, 1.0 / 60.0);
        }
        let mut bv = crate::levels::baroness::BaronessView::of(&b);
        assert!(bv.n_pieces > 0);
        // Drop onto Baroness platform and press down + jump.
        let plat_top = bv.pieces()[0].y + bv.pieces()[0].half_h;
        b.x = bv.pieces()[0].x;
        b.y = plat_top;
        b.grounded = true;
        b.ground_y = plat_top;
        game_update(&mut b, &idle, 1.0 / 60.0);
        if crate::levels::baroness::can_drop_through(&b) {
            let drop = InputState { move_y: -1, jump_pressed: true, jump_held: true, ..zero_input() };
            game_update(&mut b, &drop, 1.0 / 60.0);
            assert!(!b.grounded, "player should drop through Baroness platform");
        }
        bv = crate::levels::baroness::BaronessView::of(&b);
        assert!(bv.max_hp > 0.0);

        let mut g = zero_state();
        game_init_grim(&mut g, 42);
        for _ in 0..200 {
            game_update(&mut g, &idle, 1.0 / 60.0);
        }
        assert!(g.fight_time > 0.0);
        if crate::levels::grim::can_drop_through(&g) {
            let drop = InputState { move_y: -1, jump_pressed: true, jump_held: true, ..zero_input() };
            game_update(&mut g, &drop, 1.0 / 60.0);
            assert!(!g.grounded, "player should drop through Grim cloud");
        }
    }
}

#[cfg(test)]
mod isle3_wire_tests {
    use super::*;
    use crate::{
        game_init_bee, game_init_mermaid, game_init_mouse, game_init_pirate, game_init_robot, game_init_sally,
        game_init_train, game_update,
    };

    fn zero_state() -> GameState {
        // SAFETY: `GameState` is plain data and initialized by `game_init_*` immediately after.
        unsafe { core::mem::zeroed() }
    }

    fn zero_input() -> InputState {
        unsafe { core::mem::zeroed() }
    }

    #[test]
    fn robot_and_mermaid_run_through_game_update() {
        let inp = InputState { move_y: 1, shoot_held: true, ..zero_input() };

        let mut r = zero_state();
        game_init_robot(&mut r, 42);
        for _ in 0..240 {
            game_update(&mut r, &inp, 1.0 / 60.0);
        }
        assert_eq!(r.level_id, LEVEL_ROBOT);
        assert!(r.fight_time > 0.5);
        assert!(r.y > 0.0, "Robot plane should fly up via game_update");

        let mut m = zero_state();
        game_init_mermaid(&mut m, 42);
        for _ in 0..240 {
            game_update(&mut m, &inp, 1.0 / 60.0);
        }
        assert_eq!(m.level_id, LEVEL_MERMAID);
        assert!(m.fight_time > 0.5);
        assert!(m.y > 0.0, "Mermaid plane should fly up via game_update");
    }

    #[test]
    fn ground_isle3_bosses_run_through_game_update() {
        let idle = zero_input();
        let inits: &[(u8, extern "C" fn(*mut GameState, u32))] = &[
            (LEVEL_BEE, game_init_bee),
            (LEVEL_PIRATE, game_init_pirate),
            (LEVEL_MOUSE, game_init_mouse),
            (LEVEL_SALLY, game_init_sally),
            (LEVEL_TRAIN, game_init_train),
        ];
        for &(id, init_fn) in inits {
            let mut s = zero_state();
            init_fn(&mut s, 42);
            for _ in 0..200 {
                game_update(&mut s, &idle, 1.0 / 60.0);
            }
            assert_eq!(s.level_id, id);
            assert!(s.fight_time > 0.0, "level {id} should advance fight_time");
        }
    }
}
