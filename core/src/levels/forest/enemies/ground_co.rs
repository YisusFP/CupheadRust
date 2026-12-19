//! Corrutinas de PlatformingLevelGroundMovementEnemy (turn_cr, jump_cr, floatLand_cr), melt_cr del BlobRunner,
//! Animator simplificado (duraciones de los clips de animator_platforming_forest_blob_runner / _flower_grunt) y
//! spawners (PlatformingLevelGroundMovementEnemySpawner, PlatformingLevelFloatingSpawner) y JumpTrigger.
use super::super::camera::Cam;
use super::super::game::ForestGame;
use super::data::*;
use super::ground::*;
use super::props::*;
use super::types::*;
use super::util::*;

/// Duracion del clip de cada GA_* (0 = bucle sin fin para la logica).
pub fn clip_len(kind: u8, a: u8) -> f32 {
    match (kind, a) {
        (GK_BLOB, GA_TURN) => 0.291_666_66,
        (GK_BLOB, GA_MELT) => 0.541_666_7,
        (GK_BLOB, GA_UNMELT) => 0.625,
        (_, GA_TURN) => 0.75,
        (_, GA_LAND) => 0.458_333_3,
        (_, GA_LAND_END) => 0.25,
        (_, GA_JUMP) => 0.333_333_3,
        (_, GA_JUMP_LAND) => 0.416_666_66,
        (_, GA_JUMP_LAND_END) => 0.583_333_4 * 0.9,
        _ => 0.0,
    }
}

/// Paso del Animator (despues de Update): aplica Play pendiente, avanza y toma las salidas por Exit Time.
pub fn step_anim(e: &mut Ground, dt: f32) {
    if e.anim_pending != 0xFF {
        // Animator.Play: la primera actualizacion deja el estado nuevo en tiempo 0 (Steam BlobRunner de 134605: el giro
        // lo deja quieto 19 cuadros, f97-f115, con el clip de 0.2917 s)
        e.anim = e.anim_pending;
        e.anim_pending = 0xFF;
        e.anim_t = 0.0;
        return;
    }
    e.anim_t += dt;
    let len = clip_len(e.kind, e.anim);
    if len > 0.0 && e.anim_t >= len {
        let next = match e.anim {
            GA_TURN | GA_LAND_END | GA_UNMELT | GA_JUMP_LAND_END => GA_RUN,
            GA_LAND => GA_LAND_END,
            GA_JUMP => GA_AIR,
            GA_JUMP_LAND => GA_JUMP_LAND_END,
            GA_MELT => GA_MELT_LOOP,
            _ => e.anim,
        };
        if next != e.anim {
            e.anim_t -= len;
            e.anim = next;
        }
    }
}

/// Turn(): turning = true, timeSinceTurn = 0 y turn_cr (Play("Turn") con hasTurnAnimation, siempre en el bosque).
pub fn start_turn(e: &mut Ground) {
    e.turning = true;
    e.time_since_turn = 0.0;
    e.co = CO_TURN;
    e.co_phase = 0;
    e.play(GA_TURN);
}

/// floatLand_cr (arranca en HandleRaycasts al tocar suelo flotando).
pub fn start_float_land(e: &mut Ground, px: f32) {
    e.floating = false;
    e.landing = true;
    e.dir = if px > e.x { 1 } else { -1 }; // lockDirectionWhenLanding = false
    e.y = e.down_y;
    e.play(GA_LAND);
    e.co = CO_FLOAT_LAND;
    e.co_phase = 0;
}

/// Jump(): solo FlowerGrunt (canJump), con jumpManager Ready y sin girar.
pub fn jump(e: &mut Ground) {
    if e.kind == GK_GRUNT && e.jump_ready && !e.turning {
        e.jump_ready = false;
        e.co = CO_JUMP;
        e.co_phase = 0;
        e.jumping = true;
        e.play(GA_JUMP);
    }
}

/// Die(): BlobRunner se derrite (melt_cr); FlowerGrunt muere un cuadro despues (FrameDelayedCallback).
pub fn die(e: &mut Ground) {
    if e.kind == GK_BLOB {
        if !e.melted {
            e.melted = true;
            e.col_on = false;
            e.co = CO_MELT;
            e.co_phase = 0;
            e.play(GA_MELT);
        }
    } else if e.kill_in == 0 {
        e.kill_in = 1;
    }
}

/// `while (state == X && normalizedTime <= (len - Delta) / len) yield` tras esperar a que X empiece (turn_cr/jump_cr).
fn anim_done(e: &Ground, a: u8, len: f32, dt: f32) -> bool {
    e.anim == a && e.anim_pending == 0xFF && e.anim_t > len - dt
}

/// Corrutinas en Update (yield return null).
pub fn step_co(e: &mut Ground, rng: &mut u32, dt: f32) {
    match e.co {
        CO_TURN => {
            let len = clip_len(e.kind, GA_TURN);
            if anim_done(e, GA_TURN, len, dt) {
                e.dir = -e.dir;
                e.turning = false;
                e.co = CO_NONE;
            }
        }
        CO_JUMP => step_jump(e, dt),
        CO_FLOAT_LAND => {
            // WaitForAnimationToEnd("Land"): espera a que empiece y luego a que cambie.
            if e.co_phase == 0 && e.anim == GA_LAND && e.anim_pending == 0xFF {
                e.co_phase = 1;
            } else if e.co_phase == 1 && e.anim != GA_LAND {
                e.vy = 0.0;
                e.landing = false;
                e.co = CO_NONE;
            }
        }
        CO_MELT => step_melt(e, rng, dt),
        _ => {}
    }
}

fn step_jump(e: &mut Ground, dt: f32) {
    let tta = crate::math::sqrtf(2.0 * GRUNT_JUMP_HEIGHT / GRUNT_GRAVITY);
    match e.co_phase {
        0 => {
            if anim_done(e, GA_JUMP, clip_len(e.kind, GA_JUMP), dt) {
                leave_ground(e);
                e.vy = GRUNT_GRAVITY * tta;
                e.vx = e.dir as f32 * GRUNT_JUMP_LENGTH / (2.0 * tta);
                e.wait = Wait::start(tta, dt);
                e.co_phase = 1;
            }
        }
        1 => {
            if e.wait.poll(dt) {
                e.co_phase = 2; // animator.SetTrigger("Apex")
                step_jump(e, dt);
            }
        }
        2 => {
            if !e.jumping {
                e.landing = true;
                e.y = e.down_y;
                e.play(GA_JUMP_LAND); // SetTrigger("Land")
                e.co_phase = 3;
            }
        }
        3 => {
            if e.anim == GA_JUMP_LAND && e.anim_pending == 0xFF {
                e.co_phase = 4;
            }
        }
        _ => {
            if e.anim != GA_JUMP_LAND {
                e.landing = false;
                e.co = CO_NONE;
            }
        }
    }
}

fn step_melt(e: &mut Ground, rng: &mut u32, dt: f32) {
    match e.co_phase {
        0 => {
            if e.anim == GA_MELT && e.anim_pending == 0xFF {
                e.co_phase = 1;
            }
        }
        1 => {
            if e.anim != GA_MELT {
                e.wait = Wait::start(rnd(rng, BLOB_MELT_DELAY), dt);
                e.co_phase = 2;
            }
        }
        2 => {
            if e.wait.poll(dt) {
                e.play(GA_UNMELT_LOOP); // SetTrigger("Continue")
                e.wait = Wait::start(BLOB_UNMELT_LOOP, dt);
                e.co_phase = 3;
            }
        }
        3 => {
            if e.wait.poll(dt) {
                e.play(GA_UNMELT);
                e.co_phase = 4;
            }
        }
        4 => {
            if e.anim == GA_UNMELT && e.anim_pending == 0xFF {
                e.co_phase = 5;
            }
        }
        _ => {
            if e.anim != GA_UNMELT {
                e.melted = false;
                e.col_on = true;
                e.hp = BLOB_HP;
                e.turning = false;
                e.time_since_turn = 10000.0;
                e.co = CO_NONE;
            }
        }
    }
}

// Un bit por zona, en el mismo orden que la escena. El giro desplaza el
// centro hasta 120 px y el semiancho mayor es 37.5 (GA_FLOAT).
const fn jump_bin(x: f32) -> usize {
    let i = (x * (1.0 / 256.0)) as usize;
    if i < 100 { i } else { 99 }
}

static JUMP_MASK: [u32; 100] = {
    let mut masks = [0; 100];
    let mut i = 0;
    while i < JUMP_TRIGGERS.len() {
        let t = &JUMP_TRIGGERS[i];
        let mut b = jump_bin(t.x - t.hw - 160.0);
        while b <= jump_bin(t.x + t.hw + 160.0) {
            masks[b] |= 1 << i;
            b += 1;
        }
        i += 1;
    }
    masks
};

/// PlatformingLevelJumpTrigger.OnCollisionEnemy (Enter): salta si la direccion coincide.
pub fn jump_triggers(e: &mut Ground) {
    let mut now = 0u32;
    let mut mask = if e.col_on { JUMP_MASK[jump_bin(e.x)] } else { 0 };
    while mask != 0 {
        let i = mask.trailing_zeros() as usize;
        mask &= mask - 1;
        let t = &JUMP_TRIGGERS[i];
        if touches_box(e, t.x, t.y, t.hw, t.hh) {
            now |= 1 << i;
            if e.jt_in & (1 << i) == 0 && e.dir == t.dir {
                jump(e);
            }
        }
    }
    e.jt_in = now;
}

#[test]
fn indexed_jumps_match_scene_scan() {
    for zone in &JUMP_TRIGGERS {
        for dx in -220..=220 {
            for (kind, anim, dir) in [(GK_GRUNT, GA_TURN, 1), (GK_GRUNT, GA_TURN, -1),
                                       (GK_GRUNT, GA_FLOAT, 1), (GK_BLOB, GA_RUN, -1)] {
                let mut e = Ground::new(kind, zone.x + dx as f32, zone.y, dir, false);
                e.anim = anim;
                e.anim_t = 0.375;
                e.jump_ready = true;
                e.jt_in = u32::from(dx % 2 == 0);
                let mut full = e;
                let mut mask = 0;
                for (i, t) in JUMP_TRIGGERS.iter().enumerate() {
                    if full.col_on && touches_box(&full, t.x, t.y, t.hw, t.hh) {
                        mask |= 1 << i;
                        if full.jt_in & (1 << i) == 0 && full.dir == t.dir {
                            jump(&mut full);
                        }
                    }
                }
                jump_triggers(&mut e);
                assert_eq!((e.jt_in, e.jumping, e.jump_ready), (mask, full.jumping, full.jump_ready));
            }
        }
    }
}

/// PlatformingLevelEnemySpawner (start/stop por rectangulo y loop_cr).
#[derive(Clone, Copy, Default)]
pub struct SpawnLoop {
    pub started: bool,
    pub ended: bool,
    pub wait: Wait,
    pub idx: u8,
    pub idx2: u8,
}

impl SpawnLoop {
    /// Update + loop_cr: true = Spawn() en este cuadro.
    pub fn step(&mut self, d: &SpawnerDef, pc: (f32, f32), rng: &mut u32, dt: f32) -> bool {
        // Update() del spawner (triggers) y despues loop_cr; StopAllCoroutines corta el cuadro de la parada.
        let was_running = self.started && !self.ended;
        let (sx, sy, sw, sh) = d.start;
        if !self.started && rect_contains(d.x + sx, d.y + sy, sw, sh, pc) {
            self.started = true;
            self.wait = Wait::start(rnd(rng, d.initial), dt);
        }
        let (ex, ey, ew, eh) = d.stop;
        if self.started && !self.ended && rect_contains(d.x + ex, d.y + ey, ew, eh, pc) {
            self.ended = true;
        }
        let mut spawn = false;
        if was_running && !self.ended && self.wait.poll(dt) {
            spawn = true;
            self.wait = Wait::start(rnd(rng, d.delay), dt);
        }
        spawn
    }
}

/// PlatformingLevelGroundMovementEnemySpawner.Spawn: FlowerGrunt desde el borde de la camara y GoToGround().
pub fn spawn_grunt(
    d: &GruntSpawnerDef,
    lp: &mut SpawnLoop,
    cam: &Cam,
    g: &ForestGame,
    rng: &mut u32,
    px: f32,
) -> Option<Ground> {
    let dir = if d.random_side {
        if !rnd_bool(rng) { 1 } else { -1 }
    } else {
        lp.idx = ((lp.idx as usize + 1) % d.pattern.len()) as u8;
        if d.pattern[lp.idx as usize] != b'L' { 1 } else { -1 }
    };
    let b = cam_bounds(cam);
    let x = if dir != -1 { b.0 - 50.0 } else { b.1 + 50.0 };
    let mut e = Ground::new(GK_GRUNT, x, b.3, dir, true);
    go_to_ground(&mut e, g, px);
    e.active.then_some(e)
}

/// PlatformingLevelFloatingSpawner.spawn_cr.
#[derive(Clone, Copy, Default)]
pub struct FloatLoop {
    pub wait: Wait,
    pub success: bool,
    pub begun: bool,
}

pub fn step_float(d: &FloatSpawnerDef, s: &mut FloatLoop, cam: &Cam, rng: &mut u32, dt: f32) -> Option<Ground> {
    if !s.begun {
        s.begun = true;
        s.wait = Wait::start(rnd(rng, d.initial), dt);
        return None;
    }
    if !s.wait.poll(dt) {
        return None;
    }
    let x = d.x + rnd(rng, (-d.x_range, d.x_range));
    let mut out = None;
    if cam_contains(cam, (x, d.y), (0.0, 1000.0)) {
        let dir = if !rnd_bool(rng) { 1 } else { -1 };
        let mut e = Ground::new(GK_GRUNT, x, d.y, dir, true);
        // Float(): Play("Float", 0, Random.Range(0, 1))
        e.anim = GA_FLOAT;
        e.anim_t = rnd(rng, (0.0, 1.0)) * 1.166_666_6;
        e.floating = true;
        out = Some(e);
        s.success = true;
    }
    let time = if s.success { rnd(rng, d.every) } else { rnd(rng, d.initial) };
    s.wait = Wait::start(time, dt);
    out
}
