// FrogsLevelMorphed.cs + Slots + FrogsLevelMorphedSlot/Switch/Coin + balas de la tragamonedas.
// Fase final de Ribby & Croaks: la maquina escupe monedas, se activa la palanca (parry) y lanza un ataque.
use super::consts::*;
use super::ease::*;
use super::rand::*;
use crate::math::{atan2f, cosf, sinf};

// posiciones de mundo: Frog_Morphed (594,-274) escala 0.9 + locales de la escena
pub const MORPH_POS: (f32, f32) = (594.0, -274.0);
// Switch_Root mientras el brazo esta abajo (clip arm_down_loop: local (-677.5, 330)); en reposo esta
// arriba en (-444.8, 588.1), fuera del alcance, pero la palanca solo se activa con el brazo abajo.
pub const SWITCH_POS: (f32, f32) = (594.0 - 677.5 * 0.9, -274.0 + 330.0 * 0.9);
pub const COIN_ROOT: (f32, f32) = (360.0, 149.0); // Coin_Root
pub const BULLET_ROOT: (f32, f32) = (382.5, -104.8); // Slot_Root
pub const DEMON_TRIGGER_POS: (f32, f32) = (-139.0, 81.0);
pub const SWITCH_RADIUS: f32 = 50.0;
pub const MAX_SLOT_BULLETS: usize = 8;
pub const MAX_COINS: usize = 6;

pub const MODE_SNAKE: u8 = 0;
pub const MODE_TIGER: u8 = 1;
pub const MODE_BISON: u8 = 2;
pub const MODE_ONI: u8 = 3;

// animaciones de la maquina (AnimatorController animator_level_frogs_morphed)
pub const MA_OPEN: u8 = 0;
pub const MA_IDLE: u8 = 1;
pub const MA_ARM_DOWN: u8 = 2; // luego Arm_Down_Loop
pub const MA_ARM_DOWN_LOOP: u8 = 3;
pub const MA_ARM_UP: u8 = 4;
pub const MA_ACTIVATED_IDLE: u8 = 5;
pub const MA_ATTACK: u8 = 6;
pub const MA_ATTACK_IDLE: u8 = 7;
pub const MA_ATTACK_END: u8 = 8;
pub const MA_DEATH: u8 = 9;
pub const MA_START_LOOP: u8 = 10; // antes de abrirse

const D_OPEN: f32 = 0.208_333_34;
const D_ARM_DOWN: f32 = 0.458_333_28;
const D_ARM_UP: f32 = 0.416_666_66;
const D_ATTACK: f32 = 0.291_666_66;
const D_ATTACK_END: f32 = 0.291_666_66;
const D_SHOOT: f32 = 0.25;
const SHOOT_EVENT: f32 = 0.125;
const SLOT_OFFSETS: [f32; 4] = [0.4, -0.095, 0.095, -0.4]; // snake, tiger, bison, oni

#[derive(Clone, Copy, Default, Debug)]
pub struct Coin {
    pub alive: bool,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
}

#[derive(Clone, Copy, Default, Debug)]
pub struct SlotBullet {
    pub alive: bool,
    pub kind: u8,
    pub x: f32,
    pub y: f32,
    y0: f32,
    t: f32,
    pub speed: f32,
    pub up: bool,       // bison: llama hacia arriba
    pub big: bool,      // bison: llama grande activa
    pub big_t: f32,     // bison: segundos desde el trigger Big (-1 = aun chica)
    pub flame_on: bool, // bison: la llama ya hace dano
    pub ball_off: f32,  // tigre: altura de la bola sobre la base
    pub oni_parry_h: f32,
    pub oni_flame_h: f32,
}

impl SlotBullet {
    /// Segundos de vida de la plataforma.
    pub fn age(&self) -> f32 {
        self.t
    }

    fn spawn(kind: u8, speed: f32, up: bool) -> SlotBullet {
        SlotBullet {
            alive: true,
            kind,
            x: BULLET_ROOT.0,
            y: BULLET_ROOT.1,
            y0: BULLET_ROOT.1,
            speed,
            up,
            oni_parry_h: DEMON.parry_height,
            oni_flame_h: DEMON.flame_height,
            big_t: -1.0,
            ..Default::default()
        }
    }

    fn step(&mut self, dt: f32, px: f32) {
        self.x -= self.speed * dt;
        let (ty, tt) = if self.kind == MODE_BISON { (-60.0, 2.0) } else { (GROUND_Y + 50.0, 0.45) };
        if self.t < tt {
            let v = (self.t / tt).min(1.0);
            self.y = if self.kind == MODE_BISON {
                ease_out_elastic(self.y0, ty, v)
            } else {
                ease_out_bounce(self.y0, ty, v)
            };
        }
        match self.kind {
            MODE_TIGER => {
                let c = self.t % 1.0;
                self.ball_off = if c < 0.5 {
                    ease_out_sine(0.0, 500.0, c / 0.5)
                } else {
                    ease_in_sine(500.0, 0.0, (c - 0.5) / 0.5)
                };
            }
            MODE_BISON => {
                if self.t >= 0.1 {
                    self.flame_on = true;
                }
                if !self.big && self.t >= 0.05 && self.x - px <= MORPH.bison_big_x {
                    self.big = true;
                    self.flame_on = true;
                    self.big_t = 0.0;
                } else if self.big {
                    self.big_t += dt;
                }
            }
            _ => {}
        }
        self.t += dt;
        if self.x < -1280.0 {
            self.alive = false;
        }
    }
}

#[derive(Clone, Copy, Debug)]
pub struct Morphed {
    pub active: bool,
    pub demon: bool,
    pub anim: u8,
    pub phase: u8, // 0 cerrada, 1 abriendo, 2 monedas, 3 espera palanca, 4 patron, 5 ataque
    pub dead: bool,
    pub handle_enabled: bool,
    pub damageable: bool,
    pub slots_visible: bool,
    pub slots_spinning: bool,
    pub slot_offset: [f32; 3],
    pub slot_flash: [bool; 3],
    pub mode: u8,
    pub mouth_t: f32, // >0 mientras suena la animacion Shoot de la boca
    pub coins: [Coin; MAX_COINS],
    pub bullets: [SlotBullet; MAX_SLOT_BULLETS],
    t: f32,
    pt: f32,
    anim_t: f32,
    coin_t: f32,
    coin_delay: f32,
    coin_val: f32,
    coin_shoot_at: f32,
    atk_t: f32,
    atk_val: f32,
    atk_bd: f32,
    atk_delay: f32,
    atk_speed: f32,
    same_dir: u8,
    dir_up: bool,
    main_idx: usize,
    idx: usize,
    shot_pending: f32,
    trigger_arm: bool,
}

fn lerp(r: (f32, f32), v: f32) -> f32 {
    r.0 + (r.1 - r.0) * v
}

impl Morphed {
    pub const fn new() -> Self {
        Morphed {
            active: false,
            demon: false,
            anim: MA_OPEN,
            phase: 0,
            dead: false,
            handle_enabled: false,
            damageable: false,
            slots_visible: false,
            slots_spinning: false,
            slot_offset: [0.4; 3],
            slot_flash: [false; 3],
            mode: MODE_SNAKE,
            mouth_t: 0.0,
            coins: [Coin { alive: false, x: 0.0, y: 0.0, vx: 0.0, vy: 0.0 }; MAX_COINS],
            bullets: [SlotBullet {
                alive: false,
                kind: 0,
                x: 0.0,
                y: 0.0,
                y0: 0.0,
                t: 0.0,
                speed: 0.0,
                up: false,
                big: false,
                big_t: -1.0,
                flame_on: false,
                ball_off: 0.0,
                oni_parry_h: 0.0,
                oni_flame_h: 0.0,
            }; MAX_SLOT_BULLETS],
            t: 0.0,
            pt: 0.0,
            anim_t: 0.0,
            coin_t: 0.0,
            coin_delay: 0.0,
            coin_val: 0.0,
            coin_shoot_at: -1.0,
            atk_t: 0.0,
            atk_val: 0.0,
            atk_bd: 0.0,
            atk_delay: 0.0,
            atk_speed: 0.0,
            same_dir: 0,
            dir_up: true,
            main_idx: 0,
            idx: 0,
            shot_pending: -1.0,
            trigger_arm: false,
        }
    }

    pub fn enable(&mut self, demon: bool, rng: &mut u32) {
        *self = Morphed::new();
        self.active = true;
        self.demon = demon;
        self.phase = 1;
        self.slots_visible = true;
        self.anim = MA_START_LOOP;
        if demon {
            self.main_idx = rand_int(rng, 0, DEMON.strings.len() as i32) as usize;
            self.idx = rand_int(rng, 0, 12) as usize;
        }
    }

    /// El jugador hizo parry a la palanca (FrogsLevelMorphedSwitch).
    pub fn parry_switch(&mut self) {
        if self.handle_enabled {
            self.handle_enabled = false;
            self.trigger_arm = true;
        }
    }

    fn set_anim(&mut self, a: u8) {
        self.anim = a;
        self.anim_t = 0.0;
    }

    fn start_coin_loop(&mut self) {
        self.coin_t = 0.0;
        self.coin_val = 0.0;
        self.coin_delay = 0.0;
    }

    fn coin_step(&mut self, dt: f32, px: f32, py: f32) {
        let delay = lerp(MORPH.coin_delay, self.coin_val);
        if self.coin_delay >= delay {
            self.coin_delay = 0.0;
            self.shot_pending = SHOOT_EVENT;
            self.mouth_t = D_SHOOT;
        }
        if self.coin_val < 1.0 {
            self.coin_val = self.coin_t / MORPH.coin_min_max_time;
            self.coin_t += dt;
        } else {
            self.coin_val = 1.0;
        }
        self.coin_delay += dt;
        if self.shot_pending >= 0.0 {
            self.shot_pending -= dt;
            if self.shot_pending < 0.0 {
                let a = atan2f(py - COIN_ROOT.1, px - COIN_ROOT.0);
                let sp = lerp(MORPH.coin_speed, self.coin_val);
                if let Some(c) = self.coins.iter_mut().find(|c| !c.alive) {
                    *c = Coin { alive: true, x: COIN_ROOT.0, y: COIN_ROOT.1, vx: cosf(a) * sp, vy: sinf(a) * sp };
                }
                self.shot_pending = -1.0;
            }
        }
    }

    fn spawn(&mut self, kind: u8, speed: f32, up: bool) {
        if let Some(b) = self.bullets.iter_mut().find(|b| !b.alive) {
            *b = SlotBullet::spawn(kind, speed, up);
        }
    }

    /// Un tick de los bucles de disparo (snake_cr / bison_cr / tiger_cr / oni_cr). Devuelve true al terminar.
    fn attack_step(&mut self, dt: f32, rng: &mut u32) -> bool {
        let m = &MORPH;
        let (dur, spd, dly): (f32, (f32, f32), (f32, f32)) = match self.mode {
            MODE_SNAKE => (m.snake_duration, m.snake_speed, m.snake_delay),
            MODE_BISON => (m.bison_duration as f32, m.bison_speed, m.bison_delay),
            MODE_TIGER => (m.tiger_duration, (m.tiger_speed, m.tiger_speed), m.tiger_delay),
            _ => (DEMON.max_time, DEMON.speed, DEMON.delay),
        };
        let oni = self.mode == MODE_ONI;
        if !oni && self.atk_t >= dur {
            return true;
        }
        if self.atk_bd >= self.atk_delay {
            self.atk_speed = lerp(spd, self.atk_val);
            match self.mode {
                MODE_SNAKE => self.spawn(MODE_SNAKE, self.atk_speed, false),
                MODE_TIGER => self.spawn(MODE_TIGER, self.atk_speed, false),
                MODE_BISON => {
                    let up = self.dir_up;
                    self.spawn(MODE_BISON, self.atk_speed, up);
                    let last = self.dir_up;
                    self.dir_up = rand_int(rng, 0, 2) == 0;
                    self.same_dir = if last == self.dir_up { self.same_dir + 1 } else { 0 };
                    if self.same_dir >= 3 {
                        self.dir_up = !self.dir_up;
                        self.same_dir = 0;
                    }
                }
                _ => {
                    let s = DEMON.strings[self.main_idx];
                    let c = s.split(',').nth(self.idx).unwrap_or("S").as_bytes()[0];
                    match c {
                        b'S' => self.spawn(MODE_SNAKE, self.atk_speed, false),
                        b'T' => self.spawn(MODE_TIGER, self.atk_speed, false),
                        b'B' => {
                            let up = rand_int(rng, 0, 2) == 0;
                            self.spawn(MODE_BISON, self.atk_speed, up);
                        }
                        _ => self.spawn(MODE_ONI, self.atk_speed, false),
                    }
                    if self.idx < 11 {
                        self.idx += 1;
                    } else {
                        self.main_idx = (self.main_idx + 1) % DEMON.strings.len();
                        self.idx = 0;
                    }
                }
            }
            self.atk_bd = 0.0;
        }
        self.atk_delay = lerp(dly, self.atk_val);
        self.atk_bd += dt;
        if self.atk_val < 1.0 {
            self.atk_val = self.atk_t / dur;
            self.atk_t += dt;
        } else {
            self.atk_val = 1.0;
        }
        false
    }

    /// Bucle del dial: suena desde que giran las ruedas hasta que para la primera (Slot.StopSpin corta la clave).
    pub fn spin_loop(&self) -> bool {
        self.phase == 4 && self.pt >= 0.0 && self.pt < 3.0 * MORPH.slot_selection_duration_pct
    }

    /// La rueda `i` ya paro (suena Slot.StopSpin una vez por rueda).
    pub fn slot_stopped(&self, i: usize) -> bool {
        self.phase == 4 && self.pt - 0.2 * i as f32 >= 3.0 * MORPH.slot_selection_duration_pct
    }

    /// pattern_cr: PlayLoop("level_frogs_platform_loop") al acabar la animacion Attack y mientras duran las balas.
    pub fn platform_loop(&self) -> bool {
        self.phase == 5 && self.t >= D_ATTACK && !self.dead
    }

    fn slots_update(&mut self) {
        let s = MORPH.slot_selection_duration_pct;
        let stop = 3.0 * s;
        let flash0 = stop + 1.0 * s;
        let fl = 0.8 * s;
        let mode_off = SLOT_OFFSETS[self.mode as usize];
        for i in 0..3 {
            let d = 0.2 * i as f32;
            let tt = self.pt - d;
            if tt < 0.0 {
                continue;
            }
            if self.pt - d < stop {
                self.slot_offset[i] = (tt * 5.0) % 1.0;
                self.slots_spinning = true;
            } else {
                let v = ((self.pt - stop - d) / 1.0).clamp(0.0, 1.0);
                self.slot_offset[i] = ease_out_elastic(-3.0, mode_off, v);
            }
            self.slot_flash[i] = (0..3).any(|k| {
                let a = flash0 + fl * k as f32 + d;
                self.pt >= a && self.pt < a + 0.2
            });
        }
        self.slots_spinning = self.pt < stop + 0.4;
    }

    /// Un paso. `hp` es la vida del jefe (solo para marcar la muerte).
    pub fn step(&mut self, dt: f32, px: f32, py: f32, rng: &mut u32, hp: f32) {
        for c in self.coins.iter_mut().filter(|c| c.alive) {
            c.x += c.vx * dt;
            c.y += c.vy * dt;
            if c.x.abs() > 1000.0 || c.y.abs() > 700.0 {
                c.alive = false;
            }
        }
        for b in self.bullets.iter_mut().filter(|b| b.alive) {
            b.step(dt, px);
        }
        if !self.active || self.dead {
            return;
        }
        if hp <= 0.0 {
            self.dead = true;
            self.damageable = false;
            self.handle_enabled = false;
            self.slots_visible = false;
            self.set_anim(MA_DEATH);
            return;
        }
        self.t += dt;
        self.anim_t += dt;
        if self.mouth_t > 0.0 {
            self.mouth_t -= dt;
        }
        // transiciones de animacion por fin de clip
        match self.anim {
            MA_OPEN if self.anim_t >= D_OPEN => self.set_anim(MA_IDLE),
            MA_ARM_DOWN if self.anim_t >= D_ARM_DOWN => self.set_anim(MA_ARM_DOWN_LOOP),
            MA_ARM_UP if self.anim_t >= D_ARM_UP => self.set_anim(MA_ACTIVATED_IDLE),
            MA_ATTACK if self.anim_t >= D_ATTACK => self.set_anim(MA_ATTACK_IDLE),
            MA_ATTACK_END if self.anim_t >= D_ATTACK_END => self.set_anim(MA_IDLE),
            _ => {}
        }
        match self.phase {
            1 => {
                // loop_cr: espera 1 s, "Open", espera 1 s
                if self.t >= 1.0 && self.anim == MA_START_LOOP {
                    self.set_anim(MA_OPEN);
                }
                if self.t >= 2.0 {
                    self.phase = 2;
                    self.t = 0.0;
                    self.start_coin_loop();
                }
            }
            2 | 3 => {
                self.coin_step(dt, px, py);
                if self.phase == 2 && self.t >= MORPH.arm_down_delay {
                    self.phase = 3;
                    self.handle_enabled = true;
                    self.set_anim(MA_ARM_DOWN);
                }
                if self.phase == 3 && self.trigger_arm {
                    self.trigger_arm = false;
                    self.handle_enabled = false;
                    self.phase = 4;
                    self.t = 0.0;
                    self.pt = if self.demon { -dt } else { 0.0 };
                    self.mode = if self.demon { MODE_ONI } else { rand_int(rng, 0, 3) as u8 };
                    self.set_anim(MA_ARM_UP);
                }
            }
            4 => {
                self.pt += dt;
                self.slots_update();
                let s = MORPH.slot_selection_duration_pct;
                if self.pt >= 3.0 * s + 1.0 * s + 2.4 * s {
                    self.damageable = true;
                    self.set_anim(MA_ATTACK);
                    self.phase = 5;
                    self.t = 0.0;
                    self.slots_visible = false;
                    self.atk_t = 0.0;
                    self.atk_val = 0.0;
                    self.atk_bd = 1000.0;
                    self.atk_delay = 0.0;
                    self.dir_up = true;
                    self.same_dir = 0;
                    self.slot_flash = [false; 3];
                }
            }
            5 => {
                if self.t >= D_ATTACK && self.attack_step(dt, rng) {
                    self.damageable = false;
                    self.slots_visible = true;
                    self.slot_offset = [SLOT_OFFSETS[MODE_SNAKE as usize]; 3];
                    self.set_anim(MA_ATTACK_END);
                    self.phase = 6;
                    self.t = 0.0;
                }
            }
            _ => {
                // 6: Attack_End -> vuelve a disparar monedas
                if self.t >= D_ATTACK_END {
                    self.phase = 2;
                    self.t = 0.0;
                    self.start_coin_loop();
                }
            }
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn tick(m: &mut Morphed, rng: &mut u32, secs: f32, hp: f32) {
        let mut t = 0.0;
        while t < secs {
            m.step(1.0 / 60.0, -300.0, -200.0, rng, hp);
            t += 1.0 / 60.0;
        }
    }

    #[test]
    fn opens_then_shoots_coins_and_enables_handle_after_delay() {
        let mut m = Morphed::new();
        let mut rng = 3;
        m.enable(false, &mut rng);
        let mut seen = false;
        for _ in 0..(60 * 9 / 2) {
            m.step(1.0 / 60.0, -300.0, -200.0, &mut rng, 100.0);
            seen |= m.coins.iter().any(|c| c.alive);
        }
        assert!(seen && !m.handle_enabled);
        tick(&mut m, &mut rng, 1.0, 100.0);
        assert!(m.handle_enabled && m.anim == MA_ARM_DOWN_LOOP);
    }

    #[test]
    fn parry_runs_slots_then_attack_with_bullets_then_loops() {
        let mut m = Morphed::new();
        let mut rng = 8;
        m.enable(false, &mut rng);
        tick(&mut m, &mut rng, 5.5, 100.0);
        m.parry_switch();
        tick(&mut m, &mut rng, 4.0, 100.0);
        assert!(m.slots_visible && m.phase == 4);
        tick(&mut m, &mut rng, 1.0, 100.0);
        assert!(m.damageable && m.phase == 5);
        tick(&mut m, &mut rng, 3.0, 100.0);
        assert!(m.bullets.iter().any(|b| b.alive));
        let first = m.mode;
        assert!(first <= MODE_BISON);
        tick(&mut m, &mut rng, 11.0, 100.0);
        assert!(!m.damageable && m.phase <= 3);
    }

    #[test]
    fn demon_mode_never_ends_and_fires_all_flames() {
        let mut m = Morphed::new();
        let mut rng = 21;
        m.enable(true, &mut rng);
        tick(&mut m, &mut rng, 5.5, 100.0);
        m.parry_switch();
        let mut kinds = [false; 4];
        for _ in 0..(60 * 60) {
            m.step(1.0 / 60.0, -300.0, -200.0, &mut rng, 100.0);
            for b in m.bullets.iter().filter(|b| b.alive) {
                kinds[b.kind as usize] = true;
            }
        }
        assert!(m.phase == 5 && m.damageable);
        assert!(kinds[MODE_SNAKE as usize] && kinds[MODE_TIGER as usize]);
    }

    #[test]
    fn bison_flame_gets_big_when_player_close_and_bullets_leave_screen() {
        let mut b = SlotBullet::spawn(MODE_BISON, 600.0, true);
        for _ in 0..30 {
            b.step(1.0 / 60.0, 0.0);
        }
        assert!(b.flame_on);
        for _ in 0..200 {
            b.step(1.0 / 60.0, 0.0);
        }
        assert!(b.big);
        for _ in 0..400 {
            b.step(1.0 / 60.0, 0.0);
        }
        assert!(!b.alive);
    }

    #[test]
    fn tiger_ball_goes_up_500_and_back() {
        let mut b = SlotBullet::spawn(MODE_TIGER, 478.0, false);
        let mut max: f32 = 0.0;
        for _ in 0..60 {
            b.step(1.0 / 60.0, -9999.0);
            max = max.max(b.ball_off);
        }
        assert!(max > 480.0 && max <= 500.1);
    }

    #[test]
    fn death_stops_the_machine() {
        let mut m = Morphed::new();
        let mut rng = 1;
        m.enable(false, &mut rng);
        tick(&mut m, &mut rng, 1.0, 100.0);
        tick(&mut m, &mut rng, 0.1, 0.0);
        assert!(m.dead && m.anim == MA_DEATH);
    }
}
