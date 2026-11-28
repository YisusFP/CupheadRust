// Sonidos de Ribby & Croaks: eventos (one-shot) y bucles que el original dispara con AudioManager.Play / PlayLoop / Stop.
// Los bits siguen el orden de plataform_pc/frogs_sfx_table.h (generado por tools/pack_frogs_audio.py).
use super::anim::*;
use super::consts::State;
use super::morph::*;
use super::short::*;
use super::sim::*;
use super::tall::*;

pub const FSFX_FIREBALL: u32 = 1 << 0;
pub const FSFX_CLAP_SHOCK: u32 = 1 << 1;
pub const FSFX_CLAP_BOUNCE: u32 = 1 << 2;
pub const FSFX_INTRO_START: u32 = 1 << 3;
pub const FSFX_ROLL_START: u32 = 1 << 4;
pub const FSFX_ROLL_CRASH: u32 = 1 << 5;
pub const FSFX_ROLL_END: u32 = 1 << 6;
pub const FSFX_SHORT_DEATH: u32 = 1 << 7;
pub const FSFX_TALL_DEATH: u32 = 1 << 8;
pub const FSFX_TALL_INTRO: u32 = 1 << 9;
pub const FSFX_FAN_START: u32 = 1 << 10;
pub const FSFX_FAN_END: u32 = 1 << 11;
pub const FSFX_SPIT: u32 = 1 << 12;
pub const FSFX_FIREFLY_DIE: u32 = 1 << 13;
pub const FSFX_MORPH_END: u32 = 1 << 14;
pub const FSFX_OPEN: u32 = 1 << 15;
pub const FSFX_MOUTH: u32 = 1 << 16;
pub const FSFX_ARM_DOWN: u32 = 1 << 17;
pub const FSFX_ARM_UP: u32 = 1 << 18;
pub const FSFX_ATTACK: u32 = 1 << 19;
pub const FSFX_SPIN_STOP: u32 = 1 << 20;
pub const FSFX_BALL_LAUNCH: u32 = 1 << 21;
pub const FSFX_FLAME_BURST: u32 = 1 << 22;

pub const FLOOP_INTRO: u32 = 1 << 0;
pub const FLOOP_RAGE: u32 = 1 << 1;
pub const FLOOP_ROLLING: u32 = 1 << 2;
pub const FLOOP_SHORT_DEATH: u32 = 1 << 3;
pub const FLOOP_FAN: u32 = 1 << 4;
pub const FLOOP_DIAL_SPIN: u32 = 1 << 5;
pub const FLOOP_PLATFORM: u32 = 1 << 6;
pub const FLOOP_FLAME: u32 = 1 << 7;
pub const FLOOP_MORPH_DEATH: u32 = 1 << 8;

/// Estado del cuadro anterior para detectar flancos.
#[derive(Clone, Copy)]
pub struct Prev {
    short_seq: u8,
    tall_seq: u8,
    pub morph_anim: u8,
    n_fire: u8,
    n_clap: u8,
    n_fly: u8,
    n_coin: u8,
    bounced: [u8; MAX_CLAPS],
    dying: [bool; MAX_FIREFLIES],
    slot_stopped: [bool; 3],
    hidden: bool,
    rolling_loop: bool,
    ball: [i8; MAX_SLOT_BULLETS],
    flame: [bool; MAX_SLOT_BULLETS],
}

impl Prev {
    pub const fn new() -> Self {
        Prev {
            short_seq: 255,
            tall_seq: 255,
            morph_anim: 255,
            n_fire: 0,
            n_clap: 0,
            n_fly: 0,
            n_coin: 0,
            bounced: [0; MAX_CLAPS],
            dying: [false; MAX_FIREFLIES],
            slot_stopped: [false; 3],
            hidden: false,
            rolling_loop: false,
            ball: [-1; MAX_SLOT_BULLETS],
            flame: [false; MAX_SLOT_BULLETS],
        }
    }
}

fn count<T>(items: &[T], alive: impl Fn(&T) -> bool) -> u8 {
    items.iter().filter(|x| alive(x)).count() as u8
}

/// Compara el cuadro actual con el anterior: devuelve (one-shots, bucles activos).
pub fn derive(s: &FrogsSim, p: &mut Prev) -> (u32, u32) {
    let (mut one, mut lp) = (0u32, 0u32);
    let n = [
        count(&s.fireballs, |f| f.alive),
        count(&s.claps, |f| f.alive),
        count(&s.fireflies, |f| f.alive),
        count(&s.morphed.coins, |c| c.alive),
    ];
    if n[0] > p.n_fire {
        one |= FSFX_FIREBALL; // Short.Shoot
    }
    if n[1] > p.n_clap {
        one |= FSFX_CLAP_SHOCK; // Short.SfxClap
    }
    if n[2] > p.n_fly {
        one |= FSFX_SPIT; // Tall.ShootFirefly
    }
    if n[3] > p.n_coin {
        one |= FSFX_MOUTH; // Morphed.ShootCoin
    }
    (p.n_fire, p.n_clap, p.n_fly, p.n_coin) = (n[0], n[1], n[2], n[3]);

    for (i, c) in s.claps.iter().enumerate() {
        if c.alive && c.bounced > p.bounced[i] {
            one |= FSFX_CLAP_BOUNCE; // ClapBullet.go_cr
        }
        p.bounced[i] = if c.alive { c.bounced } else { 0 };
    }
    for (i, f) in s.fireflies.iter().enumerate() {
        let d = f.alive && f.dying > 0.0;
        if d && !p.dying[i] {
            one |= FSFX_FIREFLY_DIE; // TallFirefly.Die
        }
        p.dying[i] = d;
    }

    let (short, tall) = (&s.short, &s.tall);
    if short.anim_seq != p.short_seq {
        match short.anim {
            SA_INTRO_END => one |= FSFX_INTRO_START, // SfxEndIntro
            SA_ROLLING_START => {
                one |= FSFX_ROLL_START; // PlayRollSfx
                p.rolling_loop = true;
            }
            _ => {}
        }
        p.short_seq = short.anim_seq;
    }
    if tall.anim_seq != p.tall_seq {
        match tall.anim {
            TA_INTRO => one |= FSFX_TALL_INTRO,
            TA_FAN_START => one |= FSFX_FAN_START,
            TA_FAN_END => one |= FSFX_FAN_END,
            TA_MORPH_CONTINUE => one |= FSFX_MORPH_END, // MorphSFX
            _ => {}
        }
        p.tall_seq = tall.anim_seq;
    }
    // roll_cr: al chocar con la pared se corta el bucle y suena el crash; al volver suena rolling_end.
    if short.hidden != p.hidden {
        if s.state != State::Morph {
            one |= if short.hidden { FSFX_ROLL_CRASH } else { FSFX_ROLL_END };
        }
        if short.hidden {
            p.rolling_loop = false;
        }
        p.hidden = short.hidden;
    }

    let m = &s.morphed;
    if m.anim != p.morph_anim {
        match m.anim {
            MA_OPEN => one |= FSFX_OPEN,
            MA_ARM_DOWN => one |= FSFX_ARM_DOWN,
            MA_ARM_UP => one |= FSFX_ARM_UP,
            MA_ATTACK => one |= FSFX_ATTACK,
            _ => {}
        }
        p.morph_anim = m.anim;
    }
    for i in 0..3 {
        let st = m.slot_stopped(i);
        if st && !p.slot_stopped[i] {
            one |= FSFX_SPIN_STOP; // Slot.StopSpin
        }
        p.slot_stopped[i] = st;
    }
    for (i, b) in m.bullets.iter().enumerate() {
        let cycle = if b.alive && b.kind == MODE_TIGER { b.age() as i8 } else { -1 };
        if cycle > p.ball[i] {
            one |= FSFX_BALL_LAUNCH; // TigerBullet.bullet_cr: una vez por vuelta
        }
        p.ball[i] = cycle;
        let fl = b.alive && b.kind == MODE_BISON && b.flame_on;
        if fl && !p.flame[i] {
            one |= FSFX_FLAME_BURST; // BisonBullet.bison_cr
        }
        p.flame[i] = fl;
        if fl {
            lp |= FLOOP_FLAME;
        }
    }

    if matches!(short.anim, SA_INTRO_START | SA_INTRO_LOOP) {
        lp |= FLOOP_INTRO;
    }
    if short.anim == SA_RAGE_ATTACK_LOOP {
        lp |= FLOOP_RAGE;
    }
    if p.rolling_loop {
        lp |= FLOOP_ROLLING;
    }
    if tall.anim == TA_FAN_ATTACK {
        lp |= FLOOP_FAN;
    }
    if m.spin_loop() {
        lp |= FLOOP_DIAL_SPIN;
    }
    if m.platform_loop() {
        lp |= FLOOP_PLATFORM;
    }
    (one, lp)
}
