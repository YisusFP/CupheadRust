//! Union de Forest Follies con el GameState: estado guardado en `level_data`, init, cuadro del nivel
//! (plataformas moviles, camara, LevelPit, monedas, PlatformingLevelExit) y linea de tiempo.
use super::camera::{self, Cam};
use super::motor::{self, Rays};
use super::movers::{self, MoverState, N_MOVERS, SagState, col_offset};
use super::scene_gen::*;
use crate::types::*;
mod progress;
pub use self::progress::check_pit_before_player;
use self::progress::*;

/// Plataformas que se hunden (PlatformingLevelPlatformSag con sagAmount != 0): Forest Follies tiene 6, el arbol 0.
pub const MAX_SAG: usize = {
    let mut n = 0;
    let mut i = 0;
    while i < COLLIDERS.len() {
        if COLLIDERS[i].sag != 0.0 {
            n += 1;
        }
        i += 1;
    }
    n
};

/// Estados de PlatformingLevelExit.
pub const EXIT_NONE: u8 = 0;
/// _activated: OnWinStartEvent, el jugador camina solo (platformingExit_cr).
pub const EXIT_WALKING: u8 = 1;
/// _exited / on_win_complete_cr: OnWinCompleteEvent (pantalla de victoria).
pub const EXIT_DONE: u8 = 2;

/// LevelPlayerMotor.Properties.platformingPitKnockUpPower; LevelPit lo multiplica por 1.3 en plataformas.
pub const PIT_KNOCK_UP_POWER: f32 = -1.5;
pub const PIT_PLATFORMING_MULT: f32 = 1.3;
/// LevelCoin.COLLECT_RANGE.
pub const COIN_RANGE: f32 = 100.0;
/// OnWinComplete -> zHack_OnWin: sin tarjeta de KO; se salta a la parte del fundido a negro de LevelEnd
/// (render_ui.cpp funde de 3.425 a 6.425 s y render_end.cpp abre la pantalla de victoria en 6.425 s).
pub const WIN_SCREEN_T: f32 = 3.425;

#[derive(Clone, Copy)]
pub struct Terrain {
    pub cam: Cam,
    pub movers: [MoverState; N_MOVERS],
    pub sag: [SagState; MAX_SAG],
    pub sag_col: [i16; MAX_SAG],
    pub rays: Rays,
    /// LevelPlatform de la que el jugador es hijo (-1 = ninguna).
    pub parent: i16,
    /// Escala x en mundo del jugador (lossyScale.x) que ve la fisica este cuadro. AddChild/ClearParent conservan la
    /// escala en mundo; solo LevelPlayerAnimationController.Update (SetScale(LookDirection.x) o DashDirection) la
    /// rehace como escala local 1 bajo el padre actual, y eso llega al collider en el cuadro siguiente.
    pub sx_world: f32,
    pub sx_pending: f32,
    pub look_x: i8,
    /// El SetScale del ultimo Update se aplico (ver motor::after_player).
    pub scaled_last: bool,
    /// localPosition del jugador como hijo de su LevelPlatform (`local_par`; -1 sin guardar). Move() suma ahi y el
    /// mundo se deriva con la jerarquia del cuadro (ver geom::chain_to_world).
    pub local: (f32, f32),
    pub local_par: i16,
    /// platformManager.Ignore (caida por plataforma) y su temporizador.
    pub ignore_col: i16,
    pub ignore_t: f32,
    /// hitManager.KnockedUp: tiempo desde el knock-up del pozo (-1 = inactivo).
    pub knock_t: f32,
    pub prev_x: f32,
    /// bit i = COINS[i] recogida.
    pub coins: u8,
    /// bit i = la moneda se recogio en este cuadro (sonido level_coin_pickup).
    pub coin_events: u8,
    pub exit_state: u8,
    pub exit_t: f32,
    pub pit_hits: u16,
    /// bit i = COLLIDERS[i] apagado (Collider2D.enabled = false, p. ej. la maquina de bellotas al morir).
    pub disabled: [u64; 3],
    /// Collider del cuadro de una caida por plataforma (ver motor::before_player); 0xFF = ninguno.
    pub fall_col: u8,
    /// jumpManager.ableToLand persistente: DashManager.State.Start no lo toca (LevelPlayerMotor.cs:1718-1757).
    pub able_to_land: bool,
    /// LevelPit.ExtraOffset (lo cambian los PlatformingLevelPitMoveTrigger).
    pub pit_extra: f32,
    /// Sin bajas por dano al terminar el nivel (Level.ScoringData.pacifistRun -> rango P).
    pub pacifist_run: bool,
}

// Split borrows let enemy AI query terrain without copying all enemies twice per tick.
#[derive(Clone, Copy)]
pub struct ForestGame {
    pub terrain: Terrain,
    /// Enemigos del nivel (enemies/).
    pub en: super::enemies::Enemies,
}

const _: () = assert!(core::mem::size_of::<ForestGame>() <= crate::levels::LEVEL_WORDS * 8);
const _: () = assert!(core::mem::align_of::<ForestGame>() <= 8);

pub fn game(state: &mut GameState) -> &mut ForestGame {
    unsafe { &mut *(state.level_data.as_mut_ptr() as *mut ForestGame) }
}
pub fn game_ref(state: &GameState) -> &ForestGame {
    unsafe { &*(state.level_data.as_ptr() as *const ForestGame) }
}

const _: () = assert!(COLLIDERS.len() <= 64 * 3);

impl core::ops::Deref for ForestGame {
    type Target = Terrain;
    fn deref(&self) -> &Terrain { &self.terrain }
}
impl core::ops::DerefMut for ForestGame {
    fn deref_mut(&mut self) -> &mut Terrain { &mut self.terrain }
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
    pub(crate) fn sag_slot(&self, col: i16) -> Option<usize> {
        self.sag_col.iter().position(|&c| c == col && c >= 0)
    }
    pub fn sag_y(&self, col: i16) -> f32 {
        self.sag_slot(col).map_or(0.0, |s| self.sag[s].y)
    }
    /// LevelPlatform.AddChild (PlatformingLevelPlatformSag: fall_cr).
    pub fn on_platform_add(&mut self, col: i16) {
        if let Some(s) = self.sag_slot(col) {
            let amount = COLLIDERS[col as usize].sag;
            movers::start_sag(&mut self.sag[s], -amount, movers::SAG_FALL_TIME);
        }
    }
    /// LevelPlatform.OnPlayerExit (PlatformingLevelPlatformSag: go_up_cr).
    pub fn on_platform_exit(&mut self, col: i16) {
        if let Some(s) = self.sag_slot(col) {
            movers::start_sag(&mut self.sag[s], 0.0, movers::SAG_RISE_TIME);
        }
    }
}

pub fn init(state: &mut GameState) {
    super::projectiles::prepare();
    let mut sag_col = [-1i16; MAX_SAG];
    let mut n = 0;
    for (i, c) in COLLIDERS.iter().enumerate() {
        if c.sag > 0.0 && n < MAX_SAG {
            sag_col[n] = i as i16;
            n += 1;
        }
    }
    let rest = SagState::rest();
    let terrain = Terrain {
        cam: camera::init(),
        movers: movers::init_movers(),
        sag: [rest; MAX_SAG],
        sag_col,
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
        able_to_land: false,
        disabled: [0; 3],
        fall_col: 0xFF,
        pit_extra: PIT_EXTRA_OFFSET,
        pacifist_run: true,
    };
    let g = ForestGame {
        terrain,
        en: super::enemies::init(state.rng),
    };
    unsafe { core::ptr::write(state.level_data.as_mut_ptr() as *mut ForestGame, g) };
    state.x = SPAWN_P1.0;
    state.y = SPAWN_P1.1;
    state.grounded = false;
    // Primer HandleRaycasts: el jugador aparece sobre el suelo y aterriza en su primer FixedUpdate.
    let r = motor::raycasts(game_ref(state), state.x, state.y);
    game(state).rays = r;
    if !r.down.able {
        state.grounded = true;
        state.y = r.down.pos;
    }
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

/// Cuadro del nivel (corre despues del jugador, como los Update/FixedUpdate del resto de objetos).
pub fn update(state: &mut GameState, dt: f32) {
    // Enemigos: sus Update leen la camara del cuadro anterior (CupheadLevelCamera la mueve en LateUpdate).
    super::enemies::update(state, dt);
    update_pit_triggers(state);
    update_exit(state, dt);
    update_coins(state);
    let c = player_center(state);
    let g = game(state);
    camera::update(&mut g.cam, c, dt);
    state.cam_x = game_ref(state).cam.x;
}

/// Corrutinas de plataformas (Update) y arrastre del jugador hijo de una de ellas.
/// Corre al inicio del tick (motor::before_player): son las corrutinas del Update del cuadro anterior, que en
/// Unity van despues del FixedUpdate del jugador. Asi el arrastre de una plataforma aparece en la fila siguiente
/// de la traza, como en Steam (134733 f514: al aterrizar en Platform_Floating_001 no hay arrastre ese cuadro).
pub fn step_platforms(state: &mut GameState, dt: f32) {
    // Un golpe (OnDamageTaken -> LeaveGround -> ClearParent) despues del FixedUpdate ya solto al jugador antes de
    // las corrutinas de Update: la plataforma no lo arrastra (traza 145127 f2746, mosca que sube).
    if !state.grounded && game_ref(state).parent >= 0 {
        let g = game(state);
        let p = g.parent;
        g.parent = -1;
        g.on_platform_exit(p);
        if let Some(s) = g.sag_slot(p) {
            movers::advance_last_sag(&mut g.sag[s], dt);
        }
    }
    let g = game(state);
    let parent = g.parent;
    let before =
        if parent >= 0 { Some(col_offset(&COLLIDERS[parent as usize], &g.movers, g.sag_y(parent))) } else { None };
    for (m, s) in MOVERS.iter().zip(g.movers.iter_mut()) {
        movers::step_mover(m, s, dt);
    }
    for s in g.sag.iter_mut() {
        movers::step_sag(s, dt);
    }
    // plataformas que mueven los enemigos (mosquitos del arbol): tambien son corrutinas de Update
    super::enemies::step_platforms(g, dt);
    if let Some(b) = before {
        let a = col_offset(&COLLIDERS[parent as usize], &g.movers, g.sag_y(parent));
        // el mundo del hijo sale de su localPosition con la jerarquia nueva
        let chained = if g.local_par == parent { parent_chain(g, parent) } else { None };
        match chained {
            Some((ch, n)) => state.x = super::geom::chain_to_world(&ch[..n], g.local.0, g.local.1).0,
            None => state.x += a.0 - b.0,
        }
        state.y += a.1 - b.1;
    }
}

/// checkPosition_cr: camera.path.GetClosestNormalizedPoint(center, center, true, true) * 100 / 100.
pub fn death_progress(state: &GameState) -> f32 {
    let p = player_center(state);
    let mut total = 0.0f32;
    let mut cum = [0.0f32; CAMERA_PATH.len()];
    for i in 1..CAMERA_PATH.len() {
        let (a, b) = (CAMERA_PATH[i - 1], CAMERA_PATH[i]);
        total += crate::math::sqrtf((b.0 - a.0) * (b.0 - a.0) + (b.1 - a.1) * (b.1 - a.1));
        cum[i] = total;
    }
    let mut best = f32::MAX;
    let mut out = 0.0f32;
    for i in 0..CAMERA_PATH.len() - 1 {
        let (a, b) = (CAMERA_PATH[i], CAMERA_PATH[i + 1]);
        let seg = (b.0 - a.0, b.1 - a.1);
        let len = cum[i + 1] - cum[i];
        // VectorPath.GetClosestNormalizedPoint: no evaluar divisiones por cero en
        // la FPU de PSP. El filtro de no finitos ya descartaba esos candidatos.
        for (delta, span) in [(p.0 - a.0, seg.0), (p.1 - a.1, seg.1)] {
            if span == 0.0 {
                continue;
            }
            let t = delta / span;
            if !t.is_finite() {
                continue;
            }
            let tc = t.clamp(0.0, 1.0);
            let z = (a.0 + seg.0 * tc, a.1 + seg.1 * tc);
            let d = crate::math::sqrtf((p.0 - z.0) * (p.0 - z.0) + (p.1 - z.1) * (p.1 - z.1));
            if d <= best {
                best = d;
                out = (cum[i] + len * tc) / total;
            }
        }
    }
    out.clamp(0.0, 1.0)
}

/// Posicion de la camara (x, y) para el render.
pub fn camera_pos(state: &GameState) -> (f32, f32) {
    let c = &game_ref(state).cam;
    (c.x, c.y)
}

/// Tiempo transcurrido desde que comenzo la salida de Run & Gun (`-1.0` si aun no inicia).
pub fn exit_elapsed(state: &GameState) -> f32 {
    let g = game_ref(state);
    if g.exit_state >= EXIT_WALKING { g.exit_t } else { -1.0 }
}

/// Jerarquia de transforms (raiz -> LevelPlatform) del collider `p` en este cuadro: el nivel del
/// PlatformingLevelMovingPlatform toma su localPosition de la posicion del mover (transform.position = _offset +
/// path.Lerp, pasado a local por sus padres).
pub fn parent_chain(g: &ForestGame, p: i16) -> Option<([super::geom::Tr; 8], usize)> {
    use super::scene_gen::{CHAIN, COL_CHAIN};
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
        // mosquito: el mover es su LevelPlatform hija; el nivel movil es el mosquito (plat = hija - mosquito)
        let (wx, wy) = match (mi as usize).checked_sub(movers::N_PINGPONG) {
            Some(k) => (m.x - super::scene_gen::MOSQS[k].plat.0, m.y - super::scene_gen::MOSQS[k].plat.1),
            None => (m.x, m.y),
        };
        let (lx, ly) = super::geom::chain_to_local(&ch[..d], wx, wy);
        ch[d].x = lx;
        ch[d].y = ly;
    }
    Some((ch, n))
}
