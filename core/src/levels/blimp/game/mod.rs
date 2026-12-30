//! Union entre BlimpSim y GameState: init, ciclo del cuadro, avion del jugador, daño y K.O.
use super::consts::*;
use super::hits;
use super::sim;
use super::state::*;
use crate::types::*;
mod plane;
pub use self::plane::step_plane;
use self::plane::*;

pub const BLIMP_WORDS: usize = crate::levels::LEVEL_WORDS;
const _: () = assert!(core::mem::size_of::<BlimpGame>() <= BLIMP_WORDS * 8);
const _: () = assert!(core::mem::align_of::<BlimpGame>() <= 8);

pub fn game(state: &mut GameState) -> &mut BlimpGame {
    unsafe { &mut *(state.level_data.as_mut_ptr() as *mut BlimpGame) }
}

pub fn game_ref(state: &GameState) -> &BlimpGame {
    unsafe { &*(state.level_data.as_ptr() as *const BlimpGame) }
}

/// Fija la dificultad (Simple 2200, Regular 2600, Experto 3000) y reinicia tablas del estado.
pub fn apply_difficulty(state: &mut GameState) {
    let diff = state.difficulty;
    let g = game(state);
    g.difficulty = diff;
    g.hp = g.max_hp();
    sim::init(g);
    let hp = g.hp;
    state.enemy.hp = hp;
    state.enemy.max_hp = hp;
}

pub fn init(state: &mut GameState) {
    let mut g = BlimpGame::new();
    g.difficulty = state.difficulty;
    g.rng = if state.rng != 0 { state.rng } else { 0x1234_5678 };
    g.hp = g.max_hp();
    sim::init(&mut g);
    g.plane.spawn(PLANE_START.0, PLANE_START.1);
    let max_hp = g.hp;
    unsafe { core::ptr::write(state.level_data.as_mut_ptr() as *mut BlimpGame, g) };
    state.enemy = crate::types::Enemy {
        alive: true,
        x: LADY_START.0,
        y: LADY_START.1,
        half_w: LADY_CIRCLE.2,
        half_h: LADY_CIRCLE.2,
        hp: max_hp,
        max_hp,
        hit_flash: 0.0,
        anim_id: 0,
        anim_time: 0.0,
        shot_fired: false,
        flash_again: false,
        burst_index: 0,
        phase: 0,
        beam_vx: 0.0,
        beam_vy: 0.0,
    };
    state.x = PLANE_START.0;
    state.y = PLANE_START.1;
    state.hp = 3; // PlanePlayerController: StartHealth = 3
    state.grounded = false;
    state.cam_x = 0.0;
    state.ground_y = PLANE_BOUNDS.2;
}

/// Objetivos del avion: `transform.position` (canoneros, tornado, OVNIs) y `player.center` =
/// position + collider.offset (HomingProjectile de Sagitario), con la caja actual (normal o encogida).
fn plane_aim(game: &BlimpGame) -> ((f32, f32), (f32, f32)) {
    let (cx, cy, _, _) = hits::plane_box(game);
    ((game.plane.motor.x, game.plane.motor.y), (cx, cy))
}

/// Intro del core (tarjetas y aparicion): la jefa empieza LADY_LEAD s antes del combate, como en
/// Unity, donde intro_cr corre en paralelo a Level.startBattle_cr.
pub fn update_intro(state: &mut GameState, dt: f32) {
    let total = INTRO_CARD_START + INTRO_READY_LEN + INTRO_SPAWN_DELAY;
    let elapsed = if state.intro_state == INTRO_STATE_BATTLE {
        state.intro_timer
    } else {
        INTRO_CARD_START + INTRO_READY_LEN + state.intro_timer
    };
    let g = game(state);
    step_camera(g, dt);
    if g.lady_started || total - elapsed <= LADY_LEAD {
        sim::lady_prestep(g, dt);
    }
    super::plane_intro::step(state, dt);
}

/// Avanza solo a la jefa `frames` cuadros de 1/60 s antes del combate (para empezar justo en
/// Level.Started, como las trazas Golden Master de Steam).
pub fn preroll_lady(state: &mut GameState, frames: u32) {
    let g = game(state);
    for _ in 0..frames {
        sim::lady_prestep(g, 1.0 / 60.0);
    }
}

pub fn update(state: &mut GameState, dt: f32) {
    let (pos, center) = plane_aim(game_ref(state));
    let g = game(state);
    step_camera(g, dt);
    sim::step(g, dt, pos, center);
    drop_pieces(state, dt);
    let g = game(state);
    // Sincroniza el estado visible en GameState (HUD, muerte, etc.)
    let hp = g.hp;
    let lady_x = if g.moon_started { g.moon.x } else { g.lady.x };
    let lady_y = if g.moon_started { g.moon.y } else { g.lady.y };
    let player_hp = g.plane.status.health;
    let dead = g.plane.dead();
    state.enemy.hp = hp;
    state.enemy.alive = hp > 0.0;
    state.enemy.x = lady_x;
    state.enemy.y = lady_y;
    state.hp = player_hp;
    state.enemy.hit_flash = (state.enemy.hit_flash - dt).max(0.0);
    if dead && state.death_timer == 0.0 {
        state.sfx_flags |= SFX_PLAYER_DEATH;
    }
    if dead {
        state.death_timer += dt;
        state.anim_id = 41;
        state.anim_time = state.death_timer;
        state.death_progress = death_progress(state);
    }
    if hp <= 0.0 && !state.level_won {
        state.level_won = true;
        state.is_shooting = false;
        state.sfx_flags |= crate::types::SFX_KNOCKOUT;
        // zHack_OnWin -> LevelBossDeathExploder.StartExplosion: go_cr suena al empezar (Steam 130144: 5429).
        game(state).psfx |= crate::plane::sfx::PSFX_BOSS_DEATH;
    }
    if state.level_won {
        knockout(state, dt);
    }
}

/// `CupheadLevelCamera.Update` corre antes que el paso del avion: mira donde quedo el cuadro pasado.
fn step_camera(g: &mut BlimpGame, dt: f32) {
    g.cam_y += (camera_goal(g.plane.motor.y) - g.cam_y) * (5.0 * dt).min(1.0);
}

/// FlyingBlimpLevelEnemy.CreatePieces: evento de Enemy_Explode en su segundo cuadro. EnemyA suelta seis piezas
/// (FlyingBlimp_PieceA_B a F_B) y EnemyB cinco (PieceA_A a E_A); caen fuera de la pantalla.
fn drop_pieces(state: &mut GameState, dt: f32) {
    const AT: f32 = 1.0 / 24.0;
    /// `velocity.x - gear.bounceSpeed` (-255 en todos los modos).
    const DRIFT: f32 = 255.0;
    for i in 0..game_ref(state).enemies.len() {
        let e = game_ref(state).enemies[i];
        if !e.active || e.state != 4 || e.anim_t < AT || e.anim_t - dt >= AT {
            continue;
        }
        let (first, count) = if e.variant == 0 { (5, 6) } else { (0, 5) };
        for piece in first..first + count {
            let vx = crate::levels::common::rand_range(&mut state.vfx_rng, -500.0, 500.0) + DRIFT;
            let vy = crate::levels::common::rand_range(&mut state.vfx_rng, 500.0, 1200.0);
            crate::vfx::spawn_vfx(state, VFX_BLIMP_PIECE, piece, e.x, e.y, vx, vy, -6000.0, 0.0, 1);
        }
    }
}

/// LevelEnd.win_cr: explosiones repartidas sobre la jefa/luna.
fn knockout(state: &mut GameState, dt: f32) {
    let g = game(state);
    g.ko_t += dt;
    if g.ko_burst < 12 && g.ko_t >= 0.30 {
        g.ko_t -= 0.30;
        g.ko_burst += 1;
        let (cx, cy) =
            if g.moon_started { (g.moon.x + 60.0, g.moon.y + 60.0) } else { (g.lady.x + 60.0, g.lady.y + 20.0) };
        let ox = crate::levels::common::rand_range(&mut state.vfx_rng, -160.0, 160.0);
        let oy = crate::levels::common::rand_range(&mut state.vfx_rng, -120.0, 120.0);
        crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 0, cx + ox, cy + oy, 0.0, 0.0, 0.0, 0.0, 1);
        crate::vfx::trigger_shake(state, 10.0, 0.40);
    }
}

pub fn apply_damage(state: &mut GameState, dmg: f32) {
    if state.level_won || state.hp < 0 {
        return;
    }
    let g = game(state);
    hits::apply_damage(g, dmg);
    state.enemy.hp = g.hp.max(0.0);
}

pub fn vulnerable(state: &GameState) -> bool {
    !state.level_won && hits::vulnerable(game_ref(state))
}

pub fn death_progress(state: &GameState) -> f32 {
    let max_hp = game_ref(state).max_hp();
    ((max_hp - game_ref(state).hp) / max_hp).clamp(0.0, 1.0)
}

pub fn circle_hits(state: &mut GameState, cx: f32, cy: f32, r: f32) -> bool {
    hits::circle_hits(game(state), cx, cy, r)
}

pub fn x_bounds() -> (f32, f32) {
    X_BOUNDS
}

pub fn camera_target(_state: &GameState) -> f32 {
    0.0
}

pub fn platforms_before_player(_state: &mut GameState) {}

/// LevelHooks::hits_player: el avion usa su propia caja (los argumentos del jugador de suelo no aplican).
pub fn hits_player(state: &mut GameState, _x: f32, _cy: f32, _hw: f32, _hh: f32) -> bool {
    hits::hits_player(game_ref(state))
}

/// LevelHooks::try_parry: parrea si la ventana de parry del avion (boton de salto) esta abierta.
pub fn try_parry(state: &mut GameState, _cy: f32) -> bool {
    if !game_ref(state).plane.parrying() || !hits::try_parry(game(state)) {
        return false;
    }
    let pl = &mut game(state).plane;
    pl.attack_parry_used = true;
    pl.parry_hit();
    state.parries_count = state.parries_count.saturating_add(1);
    // AbstractParryEffect.hit_cr: PauseManager.Pause() durante 0.185 s.
    state.hitstop_timer = crate::types::HITSTOP_TIME;
    state.super_meter = (state.super_meter + crate::types::EX_COST).min(crate::types::SUPER_METER_MAX);
    true
}

/// Fisica y Update del cuadro: golpes al avion, explosion del super y corrutinas del super.
pub fn combat(state: &mut GameState, dt: f32) {
    combat_hits(state);
    pweapons_super(state, dt);
    game(state).flash_update(dt); // HitFlash.Update + flash_cr
}

/// PlaneSuperBomb tras las colisiones: daño de la explosion (fisica) y luego Update + Animator
/// (WeaponManager.super_cr, super_cr con earlyExplosion, eventos del clip Explode).
fn pweapons_super(state: &mut GameState, dt: f32) {
    if !game_ref(state).plane.super_active() && !game_ref(state).plane.weapons.in_super {
        return;
    }
    super::pweapons::super_hits(state);
    game(state).plane.post_step(dt);
}

/// El super tiene el juego pausado (PauseManager.Pause de StartSuper hasta EndIntroAnimation).
pub fn super_paused(state: &GameState) -> bool {
    game_ref(state).plane.world_paused()
}

/// Cuadro con PauseManager en pausa por el super: solo corre el Animator del super (IgnoreGlobal).
pub fn step_super_paused(state: &mut GameState, dt: f32) {
    game(state).plane.super_intro_step(dt);
}

/// Combate del avion: parry rosa, contacto con peligros e invulnerabilidad.
/// Tras el K.O. los proyectiles, OVNIs y colliders hijos de la luna siguen activos (LevelEnd.win_cr
/// solo los mata `BossDeathTime + 0.3` s despues): un golpe da invulnerabilidad y damageStun, sin vida.
/// Con PauseAll (intro y explosion del super) el PlayerDamageReceiver esta apagado.
fn combat_hits(state: &mut GameState) {
    if state.hp <= 0 || game_ref(state).plane.paused {
        return;
    }
    if !state.level_won
        && !try_parry(state, 0.0)
        && crate::weapons::loadout::charm(state) == CHARM_PARRY_ATTACK
        && !game_ref(state).plane.attack_parry_used
        && game_ref(state).plane.parrying()
        && super::pweapons::try_whetstone(state)
    {
        let pl = &mut game(state).plane;
        pl.attack_parry_used = true;
        // AbstractParryEffect.hit_cr(hitEnemy=true): sin stats.OnParry() ni parry power-up SFX.
        pl.sfx |= crate::plane::sfx::PSFX_PARRY;
        state.hitstop_timer = 0.13875;
    }
    if !game_ref(state).plane.invulnerable() && hits::hits_player(game_ref(state)) {
        if state.level_won {
            game(state).plane.hit_ending();
        } else if game_ref(state).plane.weapons.in_super {
            game(state).plane.hit(); // State == Super: invulnerable y earlyExplosion, sin perder vida
        } else if !(crate::weapons::loadout::charm(state) == CHARM_SMOKE_DASH && game_ref(state).plane.shrinking) {
            damage_player(state);
        }
    }
    // OnCollisionPlayer de los proyectiles que mueren al tocar (tambien con el avion invulnerable).
    hits::contact_deaths(game(state));
}
