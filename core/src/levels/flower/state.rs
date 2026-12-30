//! Objetos de la arena de Cagney Carnation (datos puros, copiables, sin asignaciones).
use super::anim_mini_gen as mg;
use crate::animctl::Animator;
use crate::levels::hit_flash::HitFlash;
pub const MAX_SEEDS: usize = 8;
pub const MAX_BOOM: usize = 2;
pub const MAX_BUL: usize = 6;
pub const MAX_CLOUD: usize = 3;
pub const MAX_POLLEN: usize = 4;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Petal {
    pub x: f32,
    pub y: f32,
    pub age: f32,
    pub variant: u32,
}

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct PollenFx {
    pub remaining: f32,
    pub serial: u32,
    pub petals: [Petal; 16],
}
pub const MAX_MBUL: usize = 4;
pub const MAX_VENUS: usize = 3;
pub const MAX_CHOMP: usize = 3;
pub const MAX_HANDS: usize = 4;
pub const MAX_SPROUT: usize = 4;
pub const MAX_PUFF: usize = 4;

/// Plataforma (FlowerLevelPlatform): modos 0 ciclo, 1 cayendo, 2 rebote, 3 abajo mientras el jugador esta encima.
#[derive(Clone, Copy)]
pub struct Plat {
    pub y: f32,
    pub from: f32,
    pub to: f32,
    pub t: f32,
    pub mode: u8,
    /// duracion de goTo_cr en segundos
    pub time: f32,
    /// que hace la coroutine al terminar goTo_cr (NEXT_*)
    pub next: u8,
    /// el jugador estaba parado encima el cuadro anterior
    pub on: bool,
}

/// Semilla enemiga: kind 0 A (venus), 1 B (chomper), 2 C (mini flor). `land_t` > 0 una vez en el suelo.
#[derive(Clone, Copy)]
pub struct Seed {
    pub alive: bool,
    pub kind: u8,
    pub x: f32,
    pub y: f32,
    pub age: f32,
    pub landed: bool,
    pub land_t: f32,
    pub spawned: bool,
    /// diseno al caer (Variant del Animator): uno de tres
    pub look: u8,
}

#[derive(Clone, Copy)]
pub struct Boom {
    pub alive: bool,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub stage: u8,
    pub t: f32,
}

#[derive(Clone, Copy)]
pub struct Bul {
    pub alive: bool,
    pub launched: bool,
    pub x: f32,
    pub y: f32,
    pub dx: f32,
    pub dy: f32,
    pub t: f32,
    pub spin_t: f32,
    /// > 0: choco con el suelo y corre Flower_Bullet_Poof (segundos desde el choque)
    pub dead_t: f32,
}

/// Flower_Puff (FlowerLevelSeedBullet.spawn_effect_cr): soplo al lanzar la bellota, en PuffRoot y mirando al jugador.
#[derive(Clone, Copy)]
pub struct Puff {
    pub alive: bool,
    pub flip_y: bool,
    pub x: f32,
    pub y: f32,
    pub ang: f32,
    pub t: f32,
}

#[derive(Clone, Copy)]
pub struct Cloud {
    pub alive: bool,
    pub x: f32,
    pub y: f32,
    pub tx: f32,
    pub ty: f32,
    pub t: f32,
    pub exploding: bool,
}

#[derive(Clone, Copy)]
pub struct Pollen {
    pub alive: bool,
    pub pink: bool,
    pub moving: bool,
    pub x: f32,
    pub y: f32,
    pub y0: f32,
    pub time: f32,
    pub pct: f32,
    pub age: f32,
}

#[derive(Clone, Copy)]
pub struct MBul {
    pub alive: bool,
    pub friendly: bool,
    pub x: f32,
    pub y: f32,
    pub dx: f32,
    pub dy: f32,
    pub age: f32,
}

#[derive(Clone, Copy)]
pub struct Venus {
    pub variant: u8,
    pub alive: bool,
    pub x: f32,
    pub y: f32,
    pub ang: f32,
    pub hp: f32,
    pub t: f32,
    /// segundos que le quedan muriendo (VENUS_DEATH)
    pub dying: f32,
    pub flash: HitFlash,
    pub lock: bool,
    pub off: f32,
}

#[derive(Clone, Copy)]
pub struct Chomp {
    pub variant: u8,
    pub alive: bool,
    pub x: f32,
    pub y: f32,
    pub hp: f32,
    pub t: f32,
    pub dying: f32,
    pub flash: HitFlash,
}

#[derive(Clone, Copy)]
pub struct Mini {
    pub alive: bool,
    pub friendly: bool,
    pub active: bool,
    pub attacking: bool,
    pub dead: bool,
    pub x: f32,
    pub y: f32,
    pub hp: f32,
    pub fly_t: f32,
    pub dir: f32,
    pub shoot_in: f32,
    pub dying: f32,
    pub flash: HitFlash,
    /// giro z en grados (move_cr: RotateTowards 8/10 grados por cuadro)
    pub rot: f32,
    pub anim: Animator,
}

impl Mini {
    pub fn empty() -> Self {
        Mini {
            alive: false,
            friendly: false,
            active: false,
            attacking: false,
            dead: false,
            x: 0.0,
            y: 0.0,
            hp: 0.0,
            fly_t: 0.0,
            dir: 1.0,
            shoot_in: 0.0,
            dying: 0.0,
            flash: HitFlash::NEW,
            rot: 0.0,
            anim: Animator::new(&mg::TABLE),
        }
    }
}

/// Mano de enredadera: stage 0 start, 1 first hold, 2 grow, 3 second hold, 4 retract.
#[derive(Clone, Copy)]
pub struct Hand {
    pub alive: bool,
    pub x: f32,
    pub stage: u8,
    pub t: f32,
}

/// Brote de enredadera que hace crecer una planta (kind 0 venus, 2 mini flor).
#[derive(Clone, Copy)]
pub struct Sprout {
    pub alive: bool,
    pub kind: u8,
    pub x: f32,
    pub t: f32,
}

pub const PLAT0: Plat = Plat { y: 0.0, from: 0.0, to: 0.0, t: 0.0, mode: 0, time: 0.0, next: 0, on: false };
pub const SEED0: Seed =
    Seed { alive: false, kind: 0, x: 0.0, y: 0.0, age: 0.0, landed: false, land_t: 0.0, spawned: false, look: 0 };
pub const BOOM0: Boom = Boom { alive: false, x: 0.0, y: 0.0, vx: 0.0, stage: 0, t: 0.0 };
pub const BUL0: Bul =
    Bul { alive: false, launched: false, x: 0.0, y: 0.0, dx: 0.0, dy: 0.0, t: 0.0, spin_t: 0.0, dead_t: 0.0 };
pub const PUFF0: Puff = Puff { alive: false, flip_y: false, x: 0.0, y: 0.0, ang: 0.0, t: 0.0 };
pub const CLOUD0: Cloud = Cloud { alive: false, x: 0.0, y: 0.0, tx: 0.0, ty: 0.0, t: 0.0, exploding: false };
pub const POLLEN0: Pollen =
    Pollen { alive: false, pink: false, moving: false, x: 0.0, y: 0.0, y0: 0.0, time: 0.0, pct: 0.0, age: 0.0 };
pub const MBUL0: MBul = MBul { alive: false, friendly: false, x: 0.0, y: 0.0, dx: 0.0, dy: 0.0, age: 0.0 };
pub const VENUS0: Venus =
    Venus { variant: 0, alive: false, x: 0.0, y: 0.0, ang: 0.0, hp: 0.0, t: 0.0, dying: 0.0, flash: HitFlash::NEW, lock: false, off: 0.0 };
pub const CHOMP0: Chomp = Chomp { variant: 0, alive: false, x: 0.0, y: 0.0, hp: 0.0, t: 0.0, dying: 0.0, flash: HitFlash::NEW };
pub const HAND0: Hand = Hand { alive: false, x: 0.0, stage: 0, t: 0.0 };
pub const SPROUT0: Sprout = Sprout { alive: false, kind: 0, x: 0.0, t: 0.0 };
