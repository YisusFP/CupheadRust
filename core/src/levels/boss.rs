//! Vida de un jefe con fases: dano, cambios de fase por umbral de vida, K.O. y destello de golpe.
//! Reune lo que cada jefe de la isla 1 reescribe a mano (`hit_flash`, `death_progress`, rafaga de
//! explosiones del K.O.) para que los jefes nuevos solo declaren sus umbrales.
//!
//! Convenciones copiadas de flor y ranas (los traces de Steam las confirman):
//! - un golpe pone `enemy.hit_flash = 0.125` y baja 1 cuadro a 1 cuadro (`max(0)`);
//! - el K.O. fija `level_won`, `SFX_KNOCKOUT` y suelta el disparo del jugador;
//! - despues salen 9 explosiones, una cada 0.30 s, con sacudida de 10 px / 0.40 s y el sonido solo en la primera.
//!
//! Sin `Vec` y `Copy`: cabe en `GameState.level_data`.
#![allow(dead_code)] // biblioteca: no todos los jefes usan todas las piezas todavia
use super::rand::{rand_bool, rand_range};
use crate::types::*;

/// Fases maximas que reconoce `BossLife` (3 umbrales).
pub const MAX_PHASES: usize = 4;
/// Duracion del destello blanco tras un golpe (`hit_flash`).
pub const HIT_FLASH_TIME: f32 = 0.125;
/// Lo que `HitFlash.Flash` deja pendiente (`time = 0.1`).
const HIT_FLASH_HOLD: f32 = 0.1;
/// Una vuelta entera a 60 Hz: 3 cuadros encendida y 5 apagada.
const HIT_FLASH_TURN: f32 = 8.0 / 60.0;

/// `HitFlash.flash_cr` con otro golpe cuando al destello le quedan `left` segundos: la vuelta (0.0416 encendido y 0.0832
/// apagado) no se corta, y al acabar empieza otra si el golpe llego en sus ultimos 0.1 s. Asi, con fuego continuo
/// parpadea 3 cuadros de cada 8 en vez de quedarse encendido. Por encima de 0.13 hay otra vuelta en espera.
pub fn flash_again(left: f32) -> f32 {
    if left <= 0.0 {
        HIT_FLASH_TIME
    } else if left < HIT_FLASH_HOLD {
        left + HIT_FLASH_TURN
    } else {
        left
    }
}

/// Encendido o apagado dentro de la vuelta en curso.
pub fn flash_lit(left: f32) -> bool {
    let turn = if left > 0.13 { left - HIT_FLASH_TURN } else { left };
    turn > HIT_FLASH_TIME - 0.0416
}

/// Segundos entre explosiones del K.O.
pub const KO_BURST_PERIOD: f32 = 0.30;
/// Cantidad de explosiones del K.O.
pub const KO_BURSTS: u8 = 9;
/// Dispersion (+-px) de cada explosion alrededor del centro del jefe.
pub const KO_SPREAD: f32 = 150.0;

/// Resultado de un golpe sobre la vida del jefe.
#[derive(Clone, Copy, Debug, PartialEq)]
pub enum DamageOutcome {
    /// El jefe ya cayo, el nivel ya termino o el dano no era positivo.
    Ignored,
    /// Dano normal, sigue en la misma fase.
    Hit,
    /// Dano que cruza un umbral: lleva la fase nueva (1..=3).
    PhaseChanged(u8),
    /// La vida llego a cero.
    Knockout,
}

#[derive(Clone, Copy, Debug)]
pub struct BossLife {
    pub hp: f32,
    pub max_hp: f32,
    /// Fraccion de vida (descendente) a la que empieza la fase `i + 1`.
    pub thresholds: [f32; MAX_PHASES - 1],
    pub n_phases: u8,
    /// Fase actual, desde 0.
    pub phase: u8,
    pub dead: bool,
    /// Reloj de la rafaga de explosiones del K.O.
    pub ko_t: f32,
    pub ko_burst: u8,
}

impl BossLife {
    /// `n_phases` fases (1..=4) con los umbrales repartidos en partes iguales: 3 fases cambian al 66 % y al 33 %.
    pub fn new(max_hp: f32, n_phases: u8) -> Self {
        let n = n_phases.clamp(1, MAX_PHASES as u8);
        let mut th = [0.0; MAX_PHASES - 1];
        for (i, t) in th.iter_mut().enumerate().take(n as usize - 1) {
            *t = 1.0 - (i + 1) as f32 / n as f32;
        }
        Self::build(max_hp, n, th)
    }

    /// Umbrales explicitos como fraccion de vida (p. ej. `[0.6, 0.25]` = 3 fases). Se ignoran los que sobran de 3,
    /// se recortan a 0..=1 y se obliga a que no suban entre si.
    pub fn with_thresholds(max_hp: f32, fracs: &[f32]) -> Self {
        let n = fracs.len().min(MAX_PHASES - 1);
        let mut th = [0.0; MAX_PHASES - 1];
        let mut prev = 1.0f32;
        for (t, f) in th.iter_mut().zip(fracs.iter()).take(n) {
            prev = f.clamp(0.0, 1.0).min(prev);
            *t = prev;
        }
        Self::build(max_hp, n as u8 + 1, th)
    }

    fn build(max_hp: f32, n_phases: u8, thresholds: [f32; MAX_PHASES - 1]) -> Self {
        let max_hp = if max_hp > 0.0 { max_hp } else { 1.0 };
        BossLife { hp: max_hp, max_hp, thresholds, n_phases, phase: 0, dead: false, ko_t: 0.0, ko_burst: 0 }
    }

    /// Fase que corresponde a una fraccion de vida (0..=1).
    pub fn phase_for(&self, frac: f32) -> u8 {
        let last = self.n_phases.saturating_sub(1) as usize;
        self.thresholds.iter().take(last).filter(|&&t| frac <= t).count() as u8
    }

    /// Fraccion de vida que queda (1 = intacto).
    pub fn fraction(&self) -> f32 {
        if self.max_hp > 0.0 { (self.hp / self.max_hp).clamp(0.0, 1.0) } else { 0.0 }
    }

    /// Fraccion de dano hecho al jefe, para la barra de la tarjeta de muerte (`hooks.death_progress`).
    pub fn death_progress(&self) -> f32 {
        if self.max_hp > 0.0 { ((self.max_hp - self.hp) / self.max_hp).clamp(0.0, 1.0) } else { 0.0 }
    }

    /// Solo la vida: baja `dmg`, cruza umbrales y decide si es K.O. No toca el `GameState`.
    pub fn damage(&mut self, dmg: f32) -> DamageOutcome {
        if self.dead || dmg <= 0.0 {
            return DamageOutcome::Ignored;
        }
        self.hp = (self.hp - dmg).max(0.0);
        if self.hp <= 0.0 {
            self.dead = true;
            self.ko_t = 0.0;
            self.ko_burst = 0;
            return DamageOutcome::Knockout;
        }
        let p = self.phase_for(self.fraction());
        if p > self.phase {
            self.phase = p;
            DamageOutcome::PhaseChanged(p)
        } else {
            DamageOutcome::Hit
        }
    }

    /// Un golpe del jugador: igual que `damage` pero ademas pone el destello, copia vida y fase a `state.enemy`
    /// y, en el K.O., fija `level_won`, `SFX_KNOCKOUT` y suelta el disparo (como flor y ranas).
    pub fn hit(&mut self, state: &mut GameState, dmg: f32) -> DamageOutcome {
        if state.level_won || state.hp <= 0 {
            return DamageOutcome::Ignored;
        }
        let out = self.damage(dmg);
        if out == DamageOutcome::Ignored {
            return out;
        }
        state.enemy.hit_flash = HIT_FLASH_TIME;
        state.enemy.hp = self.hp;
        state.enemy.max_hp = self.max_hp;
        state.enemy.phase = self.phase;
        if out == DamageOutcome::Knockout {
            state.level_won = true;
            state.is_shooting = false;
            state.sfx_flags |= SFX_KNOCKOUT;
        }
        out
    }

    /// Un cuadro: baja el destello y, ya caido, suelta las explosiones del K.O. alrededor de (`cx`, `cy`).
    pub fn tick(&mut self, state: &mut GameState, dt: f32, cx: f32, cy: f32) {
        state.enemy.hit_flash = (state.enemy.hit_flash - dt).max(0.0);
        if !self.dead {
            return;
        }
        self.ko_t += dt;
        if self.ko_burst < KO_BURSTS && self.ko_t >= KO_BURST_PERIOD {
            self.ko_t -= KO_BURST_PERIOD;
            self.ko_burst += 1;
            let ox = rand_range(&mut state.vfx_rng, -KO_SPREAD, KO_SPREAD);
            let oy = rand_range(&mut state.vfx_rng, -KO_SPREAD, KO_SPREAD);
            crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 0, cx + ox, cy + oy, 0.0, 0.0, 0.0, 0.0, 1);
            crate::vfx::trigger_shake(state, 10.0, 0.40);
            if self.ko_burst == 1 {
                state.sfx_flags |= SFX_BOSS_EXPLO;
            }
        }
    }

    /// Las explosiones ya terminaron (el nivel puede cerrar la tarjeta de K.O.).
    pub fn ko_finished(&self) -> bool {
        self.dead && self.ko_burst >= KO_BURSTS
    }

    /// Copia la posicion y el tamano del cuerpo a `state.enemy` (lo que leen las balas del jugador y la vista).
    /// `alive` pasa a false al caer: el cuerpo deja de ser objetivo aunque las explosiones sigan.
    pub fn sync_enemy(&self, state: &mut GameState, x: f32, y: f32, half_w: f32, half_h: f32) {
        let e = &mut state.enemy;
        e.alive = !self.dead;
        e.x = x;
        e.y = y;
        e.half_w = half_w;
        e.half_h = half_h;
        e.hp = self.hp;
        e.max_hp = self.max_hp;
        e.phase = self.phase;
    }
}

/// `LevelBossDeathExploder` fuera del K.O.: una explosion cada 0.3 s, con sacudida, mientras un jefe se va.
#[derive(Clone, Copy, Default)]
pub struct Bursts {
    wait: f32,
}

impl Bursts {
    pub fn start(&mut self) {
        self.wait = 0.0;
    }

    /// `(x, y)` es el centro y `radius` el del componente. Usa `vfx_rng`: no cambia la pelea. True si estallo una (el
    /// `HitFlash` del objeto, si tiene, se enciende con ella).
    pub fn step(&mut self, state: &mut GameState, (x, y): (f32, f32), radius: f32, dt: f32) -> bool {
        self.wait -= dt;
        if self.wait > 1e-4 {
            return false;
        }
        self.wait = super::seq::uwait(KO_BURST_PERIOD);
        // GetRandomPoint: Random.Range(-1, 1) entero solo da -1 y 0
        let rng = &mut state.vfx_rng;
        let (dx, dy) = (-(rand_bool(rng) as u8 as f32), -(rand_bool(rng) as u8 as f32));
        let mut reach = 2.0 * radius * rand_range(rng, 0.0, 1.0);
        if dx * dy != 0.0 {
            reach *= core::f32::consts::FRAC_1_SQRT_2;
        }
        crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 0, x + dx * reach, y + dy * reach, 0.0, 0.0, 0.0, 0.0, 1);
        crate::vfx::trigger_shake(state, 10.0, 0.4);
        true
    }
}

/// Estado de pruebas: `game_init` sobre memoria en el heap (el `GameState` pesa varios KB).
#[cfg(test)]
pub(crate) fn test_state(seed: u32) -> std::boxed::Box<GameState> {
    let mut s = std::boxed::Box::new(core::mem::MaybeUninit::<GameState>::zeroed());
    crate::game_init(s.as_mut_ptr(), seed);
    let mut s = unsafe { s.assume_init() };
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn even_thresholds_and_phase_changes_are_reported_once() {
        let mut b = BossLife::new(300.0, 3);
        assert_eq!(b.thresholds[..2], [1.0 - 1.0 / 3.0, 1.0 - 2.0 / 3.0]);
        assert_eq!(b.damage(10.0), DamageOutcome::Hit);
        assert_eq!(b.damage(100.0), DamageOutcome::PhaseChanged(1)); // 190/300 = 0.63 <= 0.67
        assert_eq!(b.damage(5.0), DamageOutcome::Hit);
        assert_eq!(b.damage(100.0), DamageOutcome::PhaseChanged(2));
        assert_eq!(b.phase, 2);
        assert_eq!(b.damage(500.0), DamageOutcome::Knockout);
        assert_eq!(b.damage(1.0), DamageOutcome::Ignored);
        assert!((b.death_progress() - 1.0).abs() < 1e-6 && b.hp == 0.0);
    }

    #[test]
    fn one_big_hit_can_skip_phases_and_custom_thresholds_are_sanitised() {
        let mut b = BossLife::with_thresholds(100.0, &[0.6, 0.25]);
        assert_eq!(b.n_phases, 3);
        assert_eq!(b.damage(80.0), DamageOutcome::PhaseChanged(2));
        // umbrales que suben o se pasan de 3 se corrigen
        let b = BossLife::with_thresholds(100.0, &[0.5, 0.9, 2.0, 0.1, 0.0]);
        assert_eq!((b.n_phases, b.thresholds), (4, [0.5, 0.5, 0.5]));
        let b = BossLife::new(0.0, 9);
        assert_eq!((b.max_hp, b.n_phases), (1.0, MAX_PHASES as u8));
        assert_eq!(BossLife::new(10.0, 1).phase_for(0.0), 0);
        let mut b = BossLife::new(10.0, 2);
        assert_eq!(b.damage(0.0), DamageOutcome::Ignored);
        assert_eq!(b.damage(-4.0), DamageOutcome::Ignored);
        assert_eq!(b.hp, 10.0);
    }

    #[test]
    fn steady_fire_blinks_three_frames_out_of_eight() {
        for every in [1, 2, 4, 5, 6] {
            let (mut left, mut lit) = (0.0f32, 0);
            for n in 0..800 {
                left = (left - 1.0 / 60.0).max(0.0);
                if n % every == 0 {
                    left = flash_again(left);
                }
                lit += flash_lit(left) as u32;
            }
            assert!((280..=330).contains(&lit), "un golpe cada {every}: {lit} de 800");
        }
        // un golpe suelto: tres cuadros y ya
        let mut left = flash_again(0.0);
        let mut lit = 0;
        for _ in 0..60 {
            lit += flash_lit(left) as u32;
            left = (left - 1.0 / 60.0).max(0.0);
        }
        assert_eq!(lit, 3);
    }

    #[test]
    fn hit_sets_flash_syncs_enemy_and_decays() {
        let mut s = test_state(1);
        let mut b = BossLife::new(100.0, 2);
        b.sync_enemy(&mut s, 120.0, -40.0, 60.0, 90.0);
        assert!(s.enemy.alive && (s.enemy.x, s.enemy.half_h, s.enemy.max_hp) == (120.0, 90.0, 100.0));
        assert_eq!(b.hit(&mut s, 30.0), DamageOutcome::Hit);
        assert_eq!((s.enemy.hit_flash, s.enemy.hp), (HIT_FLASH_TIME, 70.0));
        b.tick(&mut s, 0.05, 0.0, 0.0);
        assert!((s.enemy.hit_flash - 0.075).abs() < 1e-6);
        b.tick(&mut s, 1.0, 0.0, 0.0);
        assert_eq!(s.enemy.hit_flash, 0.0);
        assert_eq!(b.hit(&mut s, 25.0), DamageOutcome::PhaseChanged(1));
        assert_eq!(s.enemy.phase, 1);
    }

    #[test]
    fn knockout_wins_the_level_and_bursts_nine_explosions() {
        let mut s = test_state(2);
        s.is_shooting = true;
        let mut b = BossLife::new(50.0, 2);
        assert_eq!(b.hit(&mut s, 80.0), DamageOutcome::Knockout);
        assert!(s.level_won && !s.is_shooting && s.sfx_flags & SFX_KNOCKOUT != 0);
        b.sync_enemy(&mut s, 0.0, 0.0, 10.0, 10.0);
        assert!(!s.enemy.alive);
        assert_eq!(b.hit(&mut s, 5.0), DamageOutcome::Ignored);
        let mut sfx_frames = 0;
        let mut frames = 0;
        while !b.ko_finished() && frames < 1000 {
            s.sfx_flags = 0;
            b.tick(&mut s, 1.0 / 60.0, 0.0, 0.0);
            sfx_frames += (s.sfx_flags & SFX_BOSS_EXPLO != 0) as u32;
            frames += 1;
        }
        assert_eq!((b.ko_burst, sfx_frames), (KO_BURSTS, 1));
        // 9 rafagas * 0.30 s a 60 Hz = 162 cuadros +- el redondeo del reloj
        assert!((160..=166).contains(&frames), "frames={frames}");
        assert_eq!(s.vfx.iter().filter(|v| v.active && v.kind == VFX_BOSS_EXPLO).count(), 9);
    }
}
