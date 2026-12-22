//! Fase final (`OnBossRevival`, `FlyingBirdLevelNurses`): Wally vuelve en camilla; las enfermeras lanzan pildoras
//! y el alterna basura con el corazon. Los tiempos los marcan los clips de `anim.rs`.
use super::anim::{ASK_CONTINUE, ASK_GARBAGE, Clip, NurseAnim};
use super::props::*;
use super::shots::Kind;
use super::*;

/// `Level.Right + 250`, `Level.Ground - 150` y la altura a la que queda (`Ground + 250`).
const ENTER_FROM: (f32, f32) = (890.0, -510.0);
pub const BED_Y: f32 = -110.0;
const BED_RIGHT: f32 = 290.0;
const BED_LEFT: f32 = -240.0;
/// `LeftRoot` y `RightRoot` respecto al pajaro.
const NURSE_ROOTS: [(f32, f32); 2] = [(-408.0, 201.0), (362.0, 198.0)];
/// `GarbageRoot` (225, 23) mas el primer paso de 17 px, que la basura da al nacer.
const GARBAGE_ROOT: (f32, f32) = (225.0, 40.0);
/// `Stretcher::act`.
pub const REST: u8 = 0;
pub const DUMPING: u8 = 1;
pub const SPITTING_HEART: u8 = 2;

#[derive(Clone, Copy, Default)]
pub struct Stretcher {
    pub act: u8,
    pub step: u8,
    pub wait: f32,
    enter_t: f32,
    /// Camilla: reloj, origen y si va a la derecha.
    move_t: f32,
    from: f32,
    right: bool,
    /// Enfermeras (izquierda, derecha): sus clips, a cual le toca, tanda, pildoras que van y espera.
    pub nurses: [NurseAnim; 2],
    right_next: bool,
    group: u8,
    thrown: u8,
    nurse_wait: f32,
    pink: Cue,
    /// Basura: fila, columna, disparos que faltan y velocidad horizontal.
    row: u8,
    col: u8,
    left: u8,
    speed_x: f32,
}

impl WallyState {
    pub(super) fn start_revival(&mut self) {
        self.form = REVIVING;
        (self.x, self.y) = ENTER_FROM;
        self.bed = Stretcher::default();
        self.anim = BirdAnim::default();
        self.anim.play(Clip::BedIdle);
    }

    fn start_stretcher(&mut self, rng: &mut u32) {
        let p = self.props();
        self.form = STRETCHER;
        self.idle = 1.0;
        self.init_heart(rng);
        let b = &mut self.bed;
        b.right = rand_bool(rng);
        (b.from, b.move_t) = (self.x, 0.0);
        b.group = rand_int(rng, 0, p.nurses.counts.len() as i32) as u8;
        b.right_next = rand_bool(rng);
        b.pink = Cue::start(p.nurses.pink, rng);
        b.row = rand_int(rng, 0, p.garbage.types.len() as i32) as u8;
    }

    pub(super) fn step_stretcher(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        if self.form == REVIVING {
            self.bed.enter_t += dt;
            let k = (self.bed.enter_t / self.props().floating[REVIVAL].time).min(1.0);
            let e = Ease::InOutSine.apply(k);
            (self.x, self.y) = (ENTER_FROM.0 * (1.0 - e), ENTER_FROM.1 + (BED_Y - ENTER_FROM.1) * e);
            if k >= 1.0 {
                self.start_stretcher(&mut state.rng);
            }
        } else {
            // solo se detiene con el corazon fuera y mientras cierra la boca
            if self.bed.act != SPITTING_HEART || !matches!(self.bed.step, 1 | 2) {
                self.step_bed(dt);
            }
            self.command_nurses(dt);
            match self.bed.act {
                REST => {
                    if expired(&mut self.idle, dt) {
                        self.begin_final_pattern();
                    }
                }
                DUMPING => self.step_garbage(state, dt),
                _ => self.step_regurgitate(state, player, dt),
            }
        }
        self.anim.step(&mut state.rng, dt);
        self.step_nurses(dt);
    }

    fn step_bed(&mut self, dt: f32) {
        let secs = self.props().stretcher_secs;
        let b = &mut self.bed;
        b.move_t += dt;
        let to = if b.right { BED_RIGHT } else { BED_LEFT };
        let p = (b.move_t / secs).min(1.0);
        self.x = b.from + (to - b.from) * Ease::InOutSine.apply(p);
        if p >= 1.0 {
            (b.from, b.move_t, b.right) = (to, 0.0, !b.right);
        }
    }

    /// Ya vencido termina el tramo que llevaba, sin enfermeras (`stretcherMove_cr` mira la vida al llegar).
    pub(super) fn step_defeated(&mut self, state: &mut GameState, dt: f32) {
        if self.form == STRETCHER {
            self.anim.play(Clip::BedDeath);
            if !self.bed.arrived() {
                self.step_bed(dt);
            }
        }
        self.anim.step(&mut state.rng, dt);
        if self.form == FALLING && self.anim.ended.is_some() {
            self.form = GONE;
        }
    }

    fn begin_final_pattern(&mut self) {
        match self.next_pattern() {
            Some(GARBAGE) => {
                (self.bed.act, self.bed.step) = (DUMPING, 0);
                self.anim.ask(ASK_GARBAGE, true);
            }
            Some(HEART) => self.start_heart_attack(),
            _ => self.idle = 1.0,
        }
    }

    /// Siguiente letra de `garbageTypeString` (la columna se conserva entre ataques).
    fn next_garbage(&mut self) -> Kind {
        let rows = self.props().garbage.types;
        let b = &mut self.bed;
        let row = rows[b.row as usize % rows.len()];
        let ch = row.split(',').nth(b.col as usize).and_then(|s| s.bytes().next());
        b.col += 1;
        if b.col as usize >= row.split(',').count() {
            b.col = 0;
            b.row = ((b.row as usize + 1) % rows.len()) as u8;
        }
        match ch {
            Some(b'A') => Kind::Apple,
            Some(b'F') => Kind::Fish,
            Some(b'P') => Kind::PinkBoot,
            _ => Kind::Boot,
        }
    }

    /// `garbage_cr`: un tiro cada vez que termina el clip `Garbage` con la espera ya cumplida.
    fn step_garbage(&mut self, state: &mut GameState, dt: f32) {
        let g = self.props().garbage;
        match self.bed.step {
            0 => {
                if self.anim.ended == Some(Clip::DumpIn) {
                    self.bed.left = if rand_bool(&mut state.rng) { g.shots.1 } else { g.shots.0 };
                    (self.bed.step, self.bed.wait, self.bed.speed_x) = (1, 0.0, g.speed_x);
                }
            }
            1 => {
                if !expired(&mut self.bed.wait, dt) || self.anim.ended != Some(Clip::Dump) {
                    return;
                }
                let kind = self.next_garbage();
                let at = (self.x + GARBAGE_ROOT.0, self.y + GARBAGE_ROOT.1);
                self.spawn_shot(kind, at.0, at.1, -self.bed.speed_x, g.speed_y);
                self.bed.speed_x += g.speed_x_inc;
                self.bed.left = self.bed.left.saturating_sub(1);
                self.bed.wait = uwait(g.shot_delay);
                if self.bed.left == 0 {
                    self.anim.ask(ASK_CONTINUE, true);
                    self.anim.ask(ASK_GARBAGE, false);
                    (self.bed.step, self.bed.wait) = (2, rand_range(&mut state.rng, g.hesitate.0, g.hesitate.1));
                }
            }
            _ => {
                if expired(&mut self.bed.wait, dt) {
                    (self.bed.act, self.idle) = (REST, 0.0);
                }
            }
        }
    }

    /// `attack_cr`: pide pildoras a una y otra enfermera; cada una lanza cuando su aleteo lo permite.
    fn command_nurses(&mut self, dt: f32) {
        let n = self.props().nurses;
        let b = &mut self.bed;
        if !expired(&mut b.nurse_wait, dt) {
            return;
        }
        b.nurses[usize::from(b.right_next)].armed = true;
        b.right_next = !b.right_next;
        b.thrown += 1;
        if b.thrown < n.counts[b.group as usize % n.counts.len()] {
            b.nurse_wait = uwait(n.repeat_delay);
        } else {
            (b.thrown, b.nurse_wait) = (0, uwait(n.main_delay));
            b.group = ((b.group as usize + 1) % n.counts.len()) as u8;
        }
    }

    fn step_nurses(&mut self, dt: f32) {
        let n = self.props().nurses;
        for (i, (ox, oy)) in NURSE_ROOTS.into_iter().enumerate() {
            if self.bed.nurses[i].step(dt) {
                let kind = if self.bed.pink.next(n.pink) == "P" { Kind::PinkPill } else { Kind::Pill };
                self.spawn_shot(kind, self.x + ox, self.y + oy + self.anim.nurse_lift(), 0.0, n.pill_speed);
            }
        }
    }
}

impl Stretcher {
    /// Pruebas: fija la tanda y la enfermera que en la pelea salen al azar.
    #[cfg(test)]
    pub fn set_nurse_turn(&mut self, group: u8, right: bool) {
        (self.group, self.right_next) = (group, right);
    }

    fn arrived(&self) -> bool {
        self.move_t == 0.0
    }
}
