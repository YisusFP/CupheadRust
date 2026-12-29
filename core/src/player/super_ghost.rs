//! Super Art III: el fantasma (PlayerSuperGhost.cs, Player_Super_Ghost.prefab) y su corazon (PlayerSuperGhostHeart.cs).
//! Sale con el jugador ya libre: vuela hacia donde el jugador apunta, dana lo que toca, y a los 5.6 s explota y deja un
//! corazon rosa. Si se sale de la pantalla solo desaparece (Object.Destroy en FixedUpdate: ni explosion ni corazon).
use super::super_arts::{CLIP_EPS, SuperArts, gravity_dir, wait_done};
use super::*;
use crate::math::sqrtf;
use crate::weapons::GhostTimers;
use crate::weapons::loadout::{ws, ws_ref};

/// Estados del Animator (animator_super_ghost.controller).
pub const GHOST_OFF: u8 = 0;
pub const GHOST_START: u8 = 1;
pub const GHOST_SLOW: u8 = 2;
pub const GHOST_FAST: u8 = 3;
pub const GHOST_DIE: u8 = 4;

/// WeaponProperties.LevelSuperGhost.
const INITIAL_SPEED: f32 = 700.0;
const MAX_SPEED: f32 = 1250.0;
const INITIAL_SPEED_TIME: f32 = 1.8;
/// 3.8 s son 228 cuadros justos, pero el bucle de super_cr da uno mas: 5 de los 6 fantasmas de Steam que explotan vuelan
/// 337 cuadros (108 + 229) y el otro, 336.
const MAX_SPEED_TIME: f32 = 3.8 + 0.5 / 60.0;
const ACCELERATION_TIME: f32 = 1.0;
const TURNAROUND_EASE: f32 = 4.0;
const HEART_SPEED: f32 = 100.0;
/// anim_super_ghost_start dura 2.6667 s, 160 cuadros justos: Steam pasa a Spin_Slow en el 161 (8 de 12 fantasmas
/// grabados) o en el 160, segun el deltaTime real.
const START_LEN: f32 = 2.666_666_7 + 0.5 / 60.0;
/// Eventos SpawnHeart y Die de anim_super_ghost_spin_die.
const HEART_AT: f32 = 0.916_666_7;
const DIE_AT: f32 = 1.041_666_6;
/// Super_Cuphead / Super_Mugman (0, 150) + offset (0, 25) del BoxCollider2D de 200x300.
const BOX_Y: f32 = 175.0;
/// HeartRoot.
const HEART_ROOT: (f32, f32) = (-20.0, 153.0);
const HEART_RADIUS: f32 = 25.0;
/// localRotation.z: pasos de 0.01 hasta pasar de PI / 90.
const TILT_STEP: f32 = 0.01;
const TILT_MAX: f32 = core::f32::consts::PI / 90.0;

// Replay asistido (solo tests): el cuadro en que super_cr ve acabar el clip Start depende del deltaTime real; Some(true)
// en la fila donde Steam toca `player_super_beam`.
#[cfg(test)]
std::thread_local! {
    pub(crate) static SPIN_ASSIST: core::cell::Cell<Option<bool>> = const { core::cell::Cell::new(None) };
}

#[derive(Clone, Copy)]
pub struct Ghost {
    /// GHOST_*.
    pub anim: u8,
    pub anim_t: f32,
    pub x: f32,
    pub y: f32,
    vx: f32,
    vy: f32,
    /// localRotation.z (componente del cuaternion).
    tilt: f32,
    scale: (i8, i8),
    /// State.Spinning: se mueve. `t` es el de FixedUpdate.
    spinning: bool,
    t: f32,
    look: (i8, i8),
    /// Corrutina super_cr: espera en curso y ya creo su DamageDealer.
    wait: f32,
    dealer: bool,
    scored: bool,
    timers: GhostTimers,
}

#[derive(Clone, Copy)]
pub struct Heart {
    pub active: bool,
    pub x: f32,
    pub y: f32,
    pub t: f32,
    /// GravityReversalMultiplier.
    pub dir: i8,
}

impl Heart {
    pub const OFF: Heart = Heart { active: false, x: 0.0, y: 0.0, t: 0.0, dir: 1 };
}

impl Ghost {
    pub const OFF: Ghost = Ghost {
        anim: GHOST_OFF,
        anim_t: 0.0,
        x: 0.0,
        y: 0.0,
        vx: 0.0,
        vy: 0.0,
        tilt: 0.0,
        scale: (1, 1),
        spinning: false,
        t: 0.0,
        look: (1, 0),
        wait: 0.0,
        dealer: false,
        scored: false,
        timers: GhostTimers::NEW,
    };

    /// EndPlayerAnimation: el jugador queda libre con el clip Start aun en marcha.
    pub(super) fn released(a: &SuperArts) -> Ghost {
        Ghost { anim: GHOST_START, anim_t: a.clip_t, x: a.x, y: a.y, scale: (a.facing, a.scale_y), ..Ghost::OFF }
    }

    #[cfg(test)]
    pub fn just_hit(&self) -> bool {
        self.timers.just_hit()
    }

    pub fn active(&self) -> bool {
        self.anim != GHOST_OFF
    }

    /// (seno, coseno) de localRotation.
    pub fn rotation(&self) -> (f32, f32) {
        let z = self.tilt;
        (2.0 * z * sqrtf(1.0 - z * z), 1.0 - 2.0 * z * z)
    }

    /// Punto del prefab en mundo.
    fn place(&self, x: f32, y: f32) -> (f32, f32) {
        let (s, c) = self.rotation();
        let (x, y) = (x * self.scale.0 as f32, y * self.scale.1 as f32);
        (self.x + x * c - y * s, self.y + x * s + y * c)
    }

    /// Centro del BoxCollider2D.
    pub fn center(&self) -> (f32, f32) {
        self.place(0.0, BOX_Y)
    }
}

/// PlayerSuperGhost.FixedUpdate y OnCollisionEnemy. Con el jugador muerto acabo el nivel (OnLevelEnd lo desactiva).
pub(super) fn fixed(state: &mut GameState, dt: f32) {
    if state.hp <= 0 {
        return;
    }
    let mut g = ws_ref(state).arts.ghost;
    if g.spinning {
        g.fly(world_look(state), dt);
        let (x, y) = (g.x, g.y + 150.0 * g.scale.1 as f32);
        if !crate::weapons::on_screen(state, x, y, 200.0) {
            g = Ghost::OFF;
        }
    }
    if g.dealer {
        let (cx, cy) = g.center();
        ws(state).arts.hitting = true;
        let hit = crate::weapons::hit_super_ghost(state, cx, cy, g.rotation(), &mut g.timers);
        ws(state).arts.hitting = false;
        if hit && !g.scored {
            // MeterScoreTracker: una vez por super
            g.scored = true;
            state.super_used = state.super_used.saturating_add(5);
        }
    }
    ws(state).arts.ghost = g;
}

/// LookDirection en mundo: el port refleja la entrada mientras el jugador cuelga del techo.
fn world_look(state: &GameState) -> (i8, i8) {
    let (x, y) = ws_ref(state).arts.look;
    (x, y * gravity_dir(state))
}

impl Ghost {
    fn fly(&mut self, look: (i8, i8), dt: f32) {
        self.t += dt;
        let speed = if self.t < INITIAL_SPEED_TIME {
            (self.t / ACCELERATION_TIME).clamp(0.0, 1.0) * INITIAL_SPEED
        } else {
            let k = ((self.t - INITIAL_SPEED_TIME) / ACCELERATION_TIME).clamp(0.0, 1.0);
            INITIAL_SPEED + (MAX_SPEED - INITIAL_SPEED) * k
        };
        if look != (0, 0) {
            self.look = look;
        }
        let (lx, ly) = (self.look.0 as f32, self.look.1 as f32);
        let len = sqrtf(lx * lx + ly * ly).max(1.0);
        let k = (dt * TURNAROUND_EASE).clamp(0.0, 1.0);
        self.vx += (lx / len * speed - self.vx) * k;
        self.vy += (ly / len * speed - self.vy) * k;
        self.x += self.vx * dt;
        self.y += self.vy * dt;
        if self.look.0 > 0 {
            if self.tilt < TILT_MAX {
                self.tilt += TILT_STEP;
            }
        } else if self.tilt > -TILT_MAX {
            self.tilt -= TILT_STEP;
        }
    }
}

/// super_cr (Update) y, despues, el Animator con sus eventos.
pub(super) fn late(state: &mut GameState, dt: f32) {
    let mut g = ws_ref(state).arts.ghost;
    let true_look = (state.facing, world_look(state).1);
    // OnLevelEnd: StopAllCoroutines. El Animator sigue.
    let anim = if state.hp > 0 { g.coroutine(true_look, dt) } else { g.anim };
    if anim != g.anim {
        (g.anim, g.anim_t) = (anim, 0.0);
    } else {
        let before = g.anim_t;
        g.anim_t += dt;
        let passed = |t: f32| before + CLIP_EPS < t && g.anim_t + CLIP_EPS >= t;
        if g.anim == GHOST_START && passed(START_LEN) {
            (g.anim, g.anim_t) = (GHOST_SLOW, 0.0);
        } else if g.anim == GHOST_DIE && passed(HEART_AT) {
            let (x, y) = g.place(HEART_ROOT.0, HEART_ROOT.1);
            ws(state).arts.heart = Heart { active: true, x, y, t: 0.0, dir: gravity_dir(state) };
        } else if g.anim == GHOST_DIE && passed(DIE_AT) {
            g = Ghost::OFF;
        }
    }
    ws(state).arts.ghost = g;
}

impl Ghost {
    /// Un Update de super_cr. Devuelve el estado que el Animator toma este cuadro.
    fn coroutine(&mut self, true_look: (i8, i8), dt: f32) -> u8 {
        if self.dealer {
            self.timers.tick(dt);
        }
        #[cfg(test)]
        if let (Some(v), false) = (SPIN_ASSIST.with(|c| c.get()), self.dealer) {
            self.anim = if v { GHOST_SLOW } else { GHOST_START };
        }
        match self.anim {
            // WaitForAnimationToEnd("Start"): lo ve en el Update siguiente al cambio de estado
            GHOST_SLOW if !self.dealer => {
                self.spinning = true;
                self.dealer = true;
                self.look = true_look;
                self.wait = dt;
            }
            GHOST_SLOW if wait_done(&mut self.wait, INITIAL_SPEED_TIME, dt) => {
                self.wait = dt;
                return GHOST_FAST;
            }
            GHOST_FAST if wait_done(&mut self.wait, MAX_SPEED_TIME, dt) => {
                self.spinning = false;
                return GHOST_DIE;
            }
            _ => {}
        }
        self.anim
    }
}

/// PlayerSuperGhostHeart.FixedUpdate.
pub(super) fn raise_heart(state: &mut GameState, dt: f32) {
    if state.hp <= 0 {
        return;
    }
    let mut h = ws_ref(state).arts.heart;
    h.t += dt;
    h.y += HEART_SPEED * dt * h.dir as f32;
    h.active = crate::weapons::on_screen(state, h.x, h.y, 50.0);
    ws(state).arts.heart = h;
}

/// Parry del corazon (AbstractLevelEntity._canParry). AddEx da una carta, pero no pasa por PlayerStatsManager.OnParry:
/// ni cuenta para la nota ni suena `player_parry_power_up` (Steam 113249 f2649: solo `player_parry`).
pub fn try_parry_heart(state: &mut GameState, parry_cy: f32) -> bool {
    let h = ws_ref(state).arts.heart;
    if !h.active || !crate::levels::common::can_parry(state) {
        return false;
    }
    let (dx, dy) = (h.x - state.x, h.y - parry_cy);
    let reach = PARRY_RADIUS + HEART_RADIUS;
    if dx * dx + dy * dy > reach * reach {
        return false;
    }
    ws(state).arts.heart.active = false;
    let count = state.parries_count;
    crate::levels::common::do_parry(state, h.x, h.y);
    state.parries_count = count;
    state.sfx_flags &= !(SFX_PARRY_FULL | SFX_PARRY_POWER);
    true
}
