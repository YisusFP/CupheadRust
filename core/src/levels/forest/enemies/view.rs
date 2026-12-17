//! Vista plana (repr(C)) de los enemigos de Forest Follies para el render de plataform_pc: tipo, estado del Animator
//! (en el orden de estados de su controller), tiempo dentro del clip, transform, centro del collider y vida. El render
//! traduce (tipo, anim) a su clip del atlas; el core no sabe de sprites. Tambien expone los sonidos del cuadro
//! (AudioManager.Play/PlayLoop/Stop de los scripts C#), que se limpian al empezar cada tick (update_frame).
use super::super::game::game_ref;
use super::Enemies;
use super::acorn::*;
use super::chomper::{self, CA_BITE, CA_DOWN};
use super::data::*;
use super::ground::*;
use super::ground_co::clip_len;
use super::props::*;
use super::shooter::{self, SA_SHOOT, SH_LOBBER, SH_MUSHROOM};
use super::types::GK_BLOB;
use crate::types::*;

/// Tipos (ForestEnemySprite.kind).
pub const EK_BLOB: u8 = 0;
pub const EK_GRUNT: u8 = 1;
pub const EK_CHOMPER: u8 = 2;
pub const EK_LOBBER: u8 = 3;
pub const EK_MUSHROOM: u8 = 4;
pub const EK_ACORN: u8 = 5;
pub const EK_PROPELLER: u8 = 6;
pub const EK_MAKER: u8 = 7;
pub const EK_MAKER_GRUNT: u8 = 8;
pub const EK_SPIKER: u8 = 9;
pub const EK_LOBBER_SEED: u8 = 10;
pub const EK_MUSH_CLOUD: u8 = 11;
pub const EK_LOBBER_EXPLOSION: u8 = 12;
pub const EK_BUTTERFLY: u8 = 13;

/// Sonidos del cuadro (ForestEnemyView.sfx): clave de AudioManager entre parentesis.
pub const SFX_MAKER_IDLE: u32 = 1 << 0; // level_acorn_maker_idle (evento PlayIdleSFX)
pub const SFX_MAKER_GRUNT: u32 = 1 << 1; // level_acorn_maker_grunt (evento PlayGruntSFX)
pub const SFX_MAKER_DEATH: u32 = 1 << 2; // level_acorn_maker_death
pub const SFX_ACORN_FLY: u32 = 1 << 3; // PlayLoop(level_acorn_fly) en Awake
pub const SFX_ACORN_FLY_STOP: u32 = 1 << 4; // Stop(level_acorn_fly)
pub const SFX_ACORN_DROP: u32 = 1 << 5; // level_acorn_drop
pub const SFX_ACORN_DROP_STOP: u32 = 1 << 6; // Stop(level_acorn_drop)
pub const SFX_DIE_ACORN: u32 = 1 << 7; // level_flowergrunt_death + explosion
pub const SFX_DIE_GRUNT: u32 = 1 << 8; // level_flowergrunt_death + explosion
pub const SFX_DIE_LOBBER: u32 = 1 << 9; // level_mermaid_turtle_shell_pop + explosion
pub const SFX_DIE_MUSH: u32 = 1 << 10; // level_mermaid_turtle_shell_pop + explosion
pub const SFX_BLOB_MELT: u32 = 1 << 11; // Stop(level_blobrunner)
pub const SFX_BLOB_DEATH: u32 = 1 << 12; // level_frogs_tall_firefly_death (solo en camara)
pub const SFX_BLOB_REFORM: u32 = 1 << 13; // level_blobrunner_reform
pub const SFX_GRUNT_FLOAT: u32 = 1 << 14; // level_flowergrunt_float
pub const SFX_GRUNT_LAND: u32 = 1 << 15; // level_flowergrunt_land
pub const SFX_CHOMPER_UP: u32 = 1 << 16; // level_chomper_up
pub const SFX_CHOMPER_BITE: u32 = 1 << 17; // level_chomper_bite
pub const SFX_MUSH_SHOOT: u32 = 1 << 18; // level_mushroom_shoot (evento PlayMushroomSound)
pub const SFX_LOBBER_SHOOT: u32 = 1 << 19; // level_forestlobber_shoot (evento PlayLobberSound)
pub const SFX_LOBBER_EXPLODE: u32 = 1 << 20; // level_lobber_projectile_explosion

pub const FOREST_EN_MAX: usize = 80;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct ForestEnemySprite {
    /// transform.position.
    pub x: f32,
    pub y: f32,
    /// collider.bounds.center (explosion de muerte).
    pub cx: f32,
    pub cy: f32,
    /// Tiempo dentro del clip del estado (s; en bucle puede pasar de la duracion).
    pub t: f32,
    /// localScale (x = -1: espejo) y rotacion z en grados.
    pub sx: f32,
    pub sy: f32,
    pub rot: f32,
    /// Health (destello de HitFlash al bajar); < 0 si no recibe dano.
    pub hp: f32,
    pub kind: u8,
    /// Estado del Animator en el orden de su controller (mariposa: color 1..3).
    pub anim: u8,
    /// tipo << 8 | ranura: identifica el objeto entre cuadros.
    pub id: u16,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct ForestEnemyView {
    pub count: u32,
    pub sfx: u32,
    pub items: [ForestEnemySprite; FOREST_EN_MAX],
}

/// Estado del controller animator_platforming_forest_flower_grunt / _blob_runner que corresponde a GA_* y su tiempo.
/// GA_AIR agrupa Up -> Up_Loop -> (Apex al llegar a timeToApex: jump_cr) -> Down_Loop.
fn ground_anim(e: &Ground) -> (u8, f32) {
    let t = e.anim_t;
    if e.kind == GK_BLOB {
        let a = match e.anim {
            GA_TURN => 1,
            GA_MELT => 2,
            GA_MELT_LOOP => 3,
            GA_UNMELT_LOOP => 4,
            GA_UNMELT => 5,
            _ => 0,
        };
        return (a, t);
    }
    match e.anim {
        GA_FLOAT => (1, t),
        GA_LAND => (2, t),
        GA_TURN => (3, t),
        GA_LAND_END => (4, t),
        GA_JUMP => (5, t),
        GA_AIR => {
            const UP: f32 = 0.125;
            const APEX: f32 = 0.5;
            if e.co == CO_JUMP && e.co_phase <= 1 {
                return if t < UP { (6, t) } else { (7, t - UP) };
            }
            let tta = crate::math::sqrtf(2.0 * GRUNT_JUMP_HEIGHT / GRUNT_GRAVITY);
            let after = (t - tta).max(0.0);
            if after < APEX { (8, after) } else { (9, after - APEX) }
        }
        GA_JUMP_LAND => (10, t),
        GA_JUMP_LAND_END => (11, t.min(clip_len(e.kind, GA_JUMP_LAND_END) / 0.9)),
        _ => (0, t),
    }
}

fn push(out: &mut ForestEnemyView, cam_x: f32, it: ForestEnemySprite) {
    if (it.x - cam_x).abs() > 1700.0 || out.count as usize >= FOREST_EN_MAX {
        return;
    }
    out.items[out.count as usize] = it;
    out.count += 1;
}

fn item(kind: u8, slot: usize, x: f32, y: f32, t: f32) -> ForestEnemySprite {
    ForestEnemySprite {
        x,
        y,
        cx: x,
        cy: y,
        t,
        sx: 1.0,
        sy: 1.0,
        hp: -1.0,
        kind,
        id: (kind as u16) << 8 | slot as u16,
        ..Default::default()
    }
}

fn face(dir: i8) -> f32 {
    if dir > 0 { -1.0 } else { 1.0 }
}

pub fn fill(en: &Enemies, cam_x: f32, out: &mut ForestEnemyView) {
    out.count = 0;
    out.sfx = en.sfx;
    let m = &en.maker;
    if !m.dead {
        let mut it = item(EK_MAKER, 0, ACORN_MAKER.x, ACORN_MAKER.y, if m.dying { m.die_t } else { m.anim_t });
        it.anim = m.dying as u8;
        it.cy = ACORN_MAKER.y + MAKER_OFF_Y;
        it.hp = m.hp;
        push(out, cam_x, it);
        if !m.dying {
            push(out, cam_x, item(EK_MAKER_GRUNT, 0, ACORN_MAKER.x, ACORN_MAKER.y, m.anim_t));
        }
    }
    for (i, e) in en.ground.iter().enumerate().filter(|(_, e)| e.active) {
        let (a, t) = ground_anim(e);
        let mut it = item(if e.kind == GK_BLOB { EK_BLOB } else { EK_GRUNT }, i, e.x, e.y, t);
        it.anim = a;
        it.sx = face(e.dir);
        let b = e.bounds();
        (it.cx, it.cy) = (b.0, b.1);
        it.hp = if e.melted { 0.0 } else { e.hp };
        push(out, cam_x, it);
    }
    for (i, c) in en.chompers.iter().enumerate().filter(|(_, c)| c.alive) {
        let mut it = item(EK_CHOMPER, i, c.x, c.y, c.anim_t);
        it.anim = match c.anim {
            CA_BITE => 1,
            CA_DOWN => 2,
            _ => 0,
        };
        (it.cx, it.cy) = chomper::center(c);
        push(out, cam_x, it);
    }
    for (k, (list, defs)) in
        [(&en.lobbers[..], &LOBBERS[..]), (&en.mushrooms[..], &MUSHROOMS[..])].into_iter().enumerate()
    {
        let kind = if k == 0 { SH_LOBBER } else { SH_MUSHROOM };
        for (i, (s, d)) in list.iter().zip(defs.iter()).enumerate().filter(|(_, (s, _))| s.alive) {
            let mut it = item(if k == 0 { EK_LOBBER } else { EK_MUSHROOM }, i, d.x, d.y, s.anim_t);
            it.anim = (s.anim == SA_SHOOT) as u8;
            it.sx = if kind == SH_MUSHROOM { face(s.dir) } else { 1.0 };
            let c = shooter::collider(s, kind, d);
            (it.cx, it.cy) = (c.0, c.1);
            it.hp = s.hp;
            push(out, cam_x, it);
        }
    }
    for (i, a) in en.acorns.iter().enumerate().filter(|(_, a)| a.active) {
        let mut it = item(EK_ACORN, i, a.x, a.y, a.anim_t);
        if a.phase == AC_DROP || a.phase == AC_FALL {
            const DROP: f32 = 0.125;
            (it.anim, it.t) = if a.anim_t < DROP { (1, a.anim_t) } else { (2, a.anim_t - DROP) };
        }
        it.sx = face(a.dir);
        (it.cx, it.cy) = a.center();
        it.hp = a.hp;
        push(out, cam_x, it);
    }
    for (i, p) in en.propellers.iter().enumerate().filter(|(_, p)| p.active) {
        push(out, cam_x, item(EK_PROPELLER, i, p.x, p.y, p.t));
    }
    for (i, s) in en.spikers.iter().enumerate().filter(|(_, s)| s.alive) {
        push(out, cam_x, item(EK_SPIKER, i, s.x, s.y, s.anim_t));
    }
    for (i, p) in en.shots.iter().enumerate().filter(|(_, p)| p.active) {
        let mut it = item(if p.kind == SH_LOBBER { EK_LOBBER_SEED } else { EK_MUSH_CLOUD }, i, p.x, p.y, p.life);
        // BasicProjectile: eulerAngles.z = angulo del disparo; la nube de la seta tiene flipX en su SpriteRenderer
        it.rot = crate::math::atan2f(p.sy, p.sx).to_degrees();
        it.anim = p.pink as u8;
        if p.kind == SH_MUSHROOM {
            it.sx = -1.0;
        }
        push(out, cam_x, it);
    }
    for (i, e) in en.explosions.iter().enumerate().filter(|(_, e)| e.active) {
        push(out, cam_x, item(EK_LOBBER_EXPLOSION, i, e.x, e.y, e.t));
    }
    for (i, b) in en.butterflies.iter().enumerate().filter(|(_, b)| b.active && b.color <= 3) {
        let mut it = item(EK_BUTTERFLY, i, b.x, b.y, 0.0);
        it.anim = b.color;
        it.sx = b.scale as f32;
        it.sy = b.scale as f32;
        // Init: SetScale(scale) y eulerAngles.z del prefab (-20) con signo cambiado si scale < 0
        it.rot = -20.0 * b.scale as f32;
        push(out, cam_x, it);
    }
}

/// Rellena `out` con los enemigos cerca de la camara y los sonidos de este tick. Devuelve 0 fuera del bosque.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn forest_enemy_view(state: *const GameState, out: *mut ForestEnemyView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let s = unsafe { &*state };
    if s.level_id != LEVEL_FOREST {
        return 0;
    }
    let g = game_ref(s);
    fill(&g.en, g.cam.x, unsafe { &mut *out });
    1
}
