//! Union de Rugged Ridge con el GameState: estado en `level_data`, init, cuadro del nivel y linea de tiempo.
//! Es la version de forest/game con las piezas moviles propias (machines.rs) y la fuerza del ventilador; el pozo, la
//! salida y la caminata final se compilan desde forest/game/progress.rs.
use super::camera::{self, Cam};
use super::enemies::{Enemies, data::ELEVATOR};
use super::machines::{self, Machines};
use super::motor::{self, Rays};
use super::movers::{self, MoverState, N_MOVERS, col_offset};
use super::scene_gen::*;
use crate::types::*;
#[path = "../../forest/game/progress.rs"]
mod progress;
pub use self::progress::check_pit_before_player;
use self::progress::{check_pit, update_exit};

/// Estados de PlatformingLevelExit.
pub const EXIT_NONE: u8 = 0;
pub const EXIT_WALKING: u8 = 1;
pub const EXIT_DONE: u8 = 2;
/// LevelPlayerMotor.Properties.platformingPitKnockUpPower; LevelPit lo multiplica por 1.3 en plataformas.
pub const PIT_KNOCK_UP_POWER: f32 = -1.5;
pub const PIT_PLATFORMING_MULT: f32 = 1.3;
/// LevelCoin.COLLECT_RANGE.
pub const COIN_RANGE: f32 = 100.0;
/// OnWinComplete: se salta la tarjeta de KO (ver forest/game).
pub const WIN_SCREEN_T: f32 = 3.425;
/// Moneda hija de ScrollingPieces/END/DragUp (viaja con el elevador).
pub const SCROLL_COIN: usize = 2;

#[derive(Clone, Copy)]
pub struct Terrain {
    pub cam: Cam,
    pub movers: [MoverState; N_MOVERS],
    pub mach: Machines,
    pub rays: Rays,
    /// LevelPlatform de la que el jugador es hijo (-1 = ninguna).
    pub parent: i16,
    /// Escala x en mundo del jugador (ver forest/game).
    pub sx_world: f32,
    pub sx_pending: f32,
    pub look_x: i8,
    pub scaled_last: bool,
    /// localPosition del jugador como hijo de su LevelPlatform (`local_par`; -1 sin guardar).
    pub local: (f32, f32),
    pub local_par: i16,
    /// platformManager.Ignore (caida por plataforma) y su temporizador.
    pub ignore_col: i16,
    pub ignore_t: f32,
    /// hitManager.KnockedUp: tiempo desde el knock-up (-1 = inactivo).
    pub knock_t: f32,
    pub prev_x: f32,
    /// bit i = COINS[i] recogida / recogida en este cuadro.
    pub coins: u8,
    pub coin_events: u8,
    pub exit_state: u8,
    pub exit_t: f32,
    pub pit_hits: u16,
    /// bit i = COLLIDERS[i] apagado (Collider2D.enabled = false o GameObject inactivo/destruido).
    pub disabled: [u64; 3],
    pub fall_col: u8,
    pub able_to_land: bool,
    pub pit_extra: f32,
    /// VelocityManager.Force del FanBlow que ve el Move() del cuadro siguiente (px/s).
    pub fan_force: f32,
    /// Sin bajas por dano al terminar (Level.ScoringData.pacifistRun -> rango P).
    pub pacifist_run: bool,
}

#[derive(Clone, Copy)]
pub struct ForestGame {
    pub terrain: Terrain,
    pub en: Enemies,
}

const _: () = assert!(core::mem::size_of::<ForestGame>() <= crate::levels::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<ForestGame>() <= 8);
const _: () = assert!(COLLIDERS.len() <= 64 * 3);

pub fn game(state: &mut GameState) -> &mut ForestGame {
    unsafe { &mut *(state.level_data.as_mut_ptr() as *mut ForestGame) }
}
pub fn game_ref(state: &GameState) -> &ForestGame {
    unsafe { &*(state.level_data.as_ptr() as *const ForestGame) }
}

impl core::ops::Deref for ForestGame {
    type Target = Terrain;
    fn deref(&self) -> &Terrain {
        &self.terrain
    }
}
impl core::ops::DerefMut for ForestGame {
    fn deref_mut(&mut self) -> &mut Terrain {
        &mut self.terrain
    }
}

impl Terrain {
    pub fn col_enabled(&self, i: i16) -> bool {
        i < 0 || i as usize >= COLLIDERS.len() || self.disabled[i as usize / 64] & (1u64 << (i as usize % 64)) == 0
    }
    pub fn set_col_enabled(&mut self, i: i16, on: bool) {
        let (w, b) = (i as usize / 64, 1u64 << (i as usize % 64));
        if on {
            self.disabled[w] &= !b;
        } else {
            self.disabled[w] |= b;
        }
    }
    /// Este nivel no tiene PlatformingLevelPlatformSag (los pide el motor compartido).
    pub fn sag_y(&self, _col: i16) -> f32 {
        0.0
    }
    pub fn on_platform_add(&mut self, _col: i16) {}
    pub fn on_platform_exit(&mut self, _col: i16) {}
    /// Desplazamiento actual de ScrollingPieces respecto a la escena.
    pub fn scroll(&self) -> (f32, f32) {
        let m = &self.movers[MV_ELEVATOR];
        (m.x - ELEVATOR.start.0, m.y - ELEVATOR.start.1)
    }
    pub fn coin_pos(&self, i: usize) -> (f32, f32) {
        let (x, y) = COINS[i];
        if i == SCROLL_COIN {
            let s = self.scroll();
            return (x + s.0, y + s.1);
        }
        (x, y)
    }
}

pub fn init(state: &mut GameState) {
    super::projectiles::prepare();
    let mut terrain = Terrain {
        cam: camera::init(),
        movers: movers::init_movers(),
        mach: machines::init(),
        rays: Rays::NONE,
        parent: -1,
        sx_world: 1.0,
        sx_pending: 1.0,
        look_x: 0,
        scaled_last: false,
        local: (0.0, 0.0),
        local_par: -1,
        ignore_col: -1,
        ignore_t: 0.0,
        knock_t: -1.0,
        prev_x: SPAWN_P1.0,
        coins: 0,
        coin_events: 0,
        exit_state: EXIT_NONE,
        exit_t: 0.0,
        pit_hits: 0,
        disabled: [0; 3],
        fall_col: 0xFF,
        able_to_land: false,
        pit_extra: PIT_EXTRA_OFFSET,
        fan_force: 0.0,
        pacifist_run: true,
    };
    // ElevatorHandler.Start: invisibleWall.SetActive(false). Wall.Start: platform.gameObject.SetActive(false)
    for c in DOOR_COLS.iter().chain(WALL_COLS.iter().flatten()) {
        terrain.set_col_enabled(*c, false);
    }
    let g = ForestGame { terrain, en: super::enemies::init(state.rng) };
    unsafe { core::ptr::write(state.level_data.as_mut_ptr() as *mut ForestGame, g) };
    state.x = SPAWN_P1.0;
    state.y = SPAWN_P1.1;
    // El spawn (y 299) queda 290 px sobre la plataforma: Steam ya lo tiene en el suelo en la fila 0.
    let r = motor::raycasts(game_ref(state), state.x, state.y);
    state.y = r.down.pos;
    state.grounded = true;
    let r = motor::raycasts(game_ref(state), state.x, state.y);
    game(state).rays = r;
    state.ground_y = r.down.pos;
    state.cam_x = game_ref(state).cam.x;
    // Sin jefe: Enemy queda muerto para que la logica comun no lo dibuje ni le pegue.
    state.enemy.alive = false;
    state.enemy.hp = 0.0;
    state.enemy.max_hp = 1.0;
}

/// PlayerManager.Center / player.center: centro del collider actual.
pub fn player_center(state: &GameState) -> (f32, f32) {
    let (cy, _, _) = player_collider_box(state.y, state.p_collider);
    (state.x, cy)
}

/// Collider del jugador (centro, medios tamanos), con la escala de su plataforma.
pub fn player_box(state: &GameState) -> (f32, f32, f32, f32) {
    let (cy, hw, hh) = player_combat_box(state);
    (state.x, cy, hw, hh)
}

/// Cuadro del nivel: despues del FixedUpdate del jugador.
pub fn update(state: &mut GameState, dt: f32) {
    super::enemies::update(state, dt);
    update_exit(state, dt);
    update_coins(state);
    let c = player_center(state);
    let g = game(state);
    camera::update(&mut g.cam, c, dt);
    super::enemies::after_camera(state, dt);
    state.cam_x = game_ref(state).cam.x;
}

/// LevelCoin.Update: se recoge a menos de 100 px del centro del jugador.
fn update_coins(state: &mut GameState) {
    let (px, py) = player_center(state);
    let g = game(state);
    g.coin_events = 0;
    for i in 0..COINS.len() {
        let bit = 1u8 << i;
        if g.coins & bit != 0 {
            continue;
        }
        let (x, y) = g.coin_pos(i);
        let (dx, dy) = (x - px, y - py);
        if crate::math::sqrtf(dx * dx + dy * dy) < COIN_RANGE {
            g.coins |= bit;
            g.coin_events |= bit;
        }
    }
}

/// Corrutinas de plataformas del cuadro anterior y arrastre del jugador hijo de una de ellas (ver forest/game).
pub fn step_platforms(state: &mut GameState, dt: f32) {
    // Un golpe tras el FixedUpdate ya solto al jugador antes de las corrutinas (LeaveGround -> ClearParent).
    if !state.grounded && game_ref(state).parent >= 0 {
        game(state).parent = -1;
    }
    let (px, pbox) = (state.x, player_box(state));
    let alive = state.hp > 0;
    let g = game(state);
    let parent = g.parent;
    let before = if parent >= 0 { Some(col_offset(&COLLIDERS[parent as usize], &g.movers, 0.0)) } else { None };
    for (m, s) in MOVERS[..N_PINGPONG].iter().zip(g.movers.iter_mut()) {
        movers::step_mover(m, s, dt);
    }
    if alive {
        machines::step_scales(g, pbox, dt);
    }
    let ev = machines::step_elevator(g, px, dt);
    if let Some(b) = before {
        let a = col_offset(&COLLIDERS[parent as usize], &g.movers, 0.0);
        let chained = if g.local_par == parent { parent_chain(g, parent) } else { None };
        match chained {
            Some((ch, n)) => state.x = super::geom::chain_to_world(&ch[..n], g.local.0, g.local.1).0,
            None => state.x += a.0 - b.0,
        }
        state.y += a.1 - b.1;
    }
    super::enemies::elevator_event(state, ev);
}

/// LevelPlayerMotor.OnPitKnockUp(10) al romperse la plataforma en la que esta parado (MountainLevelGiantPlatform).
/// No resta vida: es el motor, no LevelPlayerController.OnPitKnockUp.
pub fn giant_knock_up(state: &mut GameState) {
    crate::weapons::loadout::ws(state).hard_exit_parry = true;
    state.y = 10.0;
    state.hit_stun_timer = 0.0;
    state.dash_timer = 0.0;
    state.ex_timer = 0.0;
    state.ex_fired = false;
    state.parry_timer = 0.0;
    game(state).parent = -1;
    motor::leave_ground(state, false);
    state.y_norm = PIT_KNOCK_UP_POWER;
    state.air_dash_used = false;
    state.parry_ready = true;
    game(state).knock_t = 0.0;
}

/// checkPosition_cr: camera.path.GetClosestNormalizedPoint(center, center, true, true).
pub fn death_progress(state: &GameState) -> f32 {
    let p = player_center(state);
    let len = |a: (f32, f32), b: (f32, f32)| crate::math::sqrtf((b.0 - a.0) * (b.0 - a.0) + (b.1 - a.1) * (b.1 - a.1));
    let total: f32 = CAMERA_PATH.windows(2).map(|w| len(w[0], w[1])).sum();
    let (mut best, mut out, mut cum) = (f32::MAX, 0.0f32, 0.0f32);
    for w in CAMERA_PATH.windows(2) {
        let (a, b) = (w[0], w[1]);
        let seg = (b.0 - a.0, b.1 - a.1);
        let l = len(a, b);
        for (delta, span) in [(p.0 - a.0, seg.0), (p.1 - a.1, seg.1)] {
            if span == 0.0 {
                continue; // sin divisiones por cero en la FPU de PSP
            }
            let t = (delta / span).clamp(0.0, 1.0);
            let d = len(p, (a.0 + seg.0 * t, a.1 + seg.1 * t));
            if d <= best {
                best = d;
                out = (cum + l * t) / total;
            }
        }
        cum += l;
    }
    out.clamp(0.0, 1.0)
}

/// Posicion de la camara (x, y) para el render.
pub fn camera_pos(state: &GameState) -> (f32, f32) {
    let c = &game_ref(state).cam;
    (c.x, c.y)
}

/// Tiempo desde que comenzo la salida (`-1.0` si aun no inicia).
pub fn exit_elapsed(state: &GameState) -> f32 {
    let g = game_ref(state);
    if g.exit_state >= EXIT_WALKING { g.exit_t } else { -1.0 }
}

/// Jerarquia de transforms (raiz -> LevelPlatform) del collider `p`; el nivel movil toma la posicion de su mover.
pub fn parent_chain(g: &ForestGame, p: i16) -> Option<([super::geom::Tr; 8], usize)> {
    if p < 0 || p as usize >= COLLIDERS.len() {
        return None;
    }
    let (c0, n, dyn_lv) = COL_CHAIN[p as usize];
    let n = n as usize;
    if n == 0 || n > 8 {
        return None;
    }
    let mut ch = [CHAIN[0]; 8];
    ch[..n].copy_from_slice(&CHAIN[c0 as usize..c0 as usize + n]);
    let d = dyn_lv as usize;
    if d < n {
        let mi = COLLIDERS[p as usize].mover;
        if mi < 0 {
            return None;
        }
        let m = &g.movers[mi as usize];
        (ch[d].x, ch[d].y) = super::geom::chain_to_local(&ch[..d], m.x, m.y);
    }
    Some((ch, n))
}
