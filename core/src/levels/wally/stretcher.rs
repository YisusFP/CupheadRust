//! Fase final (`OnBossRevival`, `FlyingBirdLevelNurses`): Wally vuelve en camilla; las enfermeras lanzan pildoras
//! y el alterna basura con el corazon.
use super::props::*;
use super::shots::Kind;
use super::*;

/// `Level.Right + 250`, `Level.Ground - 150` y la altura a la que queda (`Ground + 250`).
const ENTER_FROM: (f32, f32) = (890.0, -510.0);
pub const BED_Y: f32 = -110.0;
const BED_RIGHT: f32 = 290.0;
const BED_LEFT: f32 = -240.0;
/// Raices de las enfermeras respecto al pajaro (izquierda, derecha).
pub const NURSE_ROOTS: [(f32, f32); 2] = [(-408.0, 201.0), (362.0, 198.0)];
/// `ShootLeft/ShootRight` del clip de ataque.
const NURSE_EVENT: f32 = 0.5417;
/// `garbage_start`, `stretcher_garbage` (dispara al acabar), lo que sigue tras el ultimo tiro y `garbage_end`.
const GARBAGE_IN: f32 = 20.0 / 60.0;
const GARBAGE_SHOT: f32 = 20.0 / 60.0;
const GARBAGE_TAIL: f32 = 30.0 / 60.0;
/// Entre tiros pasan 40 cuadros en Regular (`garbageShotDelay` 0.5): 20 del clip y esto menos 10.
const GARBAGE_TRIM: f32 = 10.0 / 60.0;
const GARBAGE_ROOT: (f32, f32) = (225.0, 40.0);
/// Cuadros desde que la camilla llega hasta la primera tanda de enfermeras.
const NURSE_FIRST: f32 = 21.0 / 60.0;
/// `Stretcher::act`.
pub const REST: u8 = 0;
pub const DUMPING: u8 = 1;
pub const SPITTING_HEART: u8 = 2;

#[derive(Clone, Copy, Default)]
pub struct Stretcher {
    pub act: u8,
    pub step: u8,
    pub t: f32,
    pub wait: f32,
    /// Reloj del clip en curso, cuando salio el ultimo tiro y si el reposo viene de `garbage_end`.
    pub clip_t: f32,
    pub shot_at: f32,
    pub after_dump: bool,
    /// Camilla: reloj, origen y si va a la derecha.
    move_t: f32,
    from: f32,
    right: bool,
    /// Enfermeras: tanda, pildoras que van, cual toca, espera y clip en curso (< 0 = ninguno).
    group: u8,
    thrown: u8,
    pub right_next: bool,
    nurse_wait: f32,
    pub nurse_t: f32,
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
        self.bed = Stretcher { nurse_t: -1.0, ..Stretcher::default() };
    }

    fn start_stretcher(&mut self, rng: &mut u32) {
        let p = self.props();
        self.form = STRETCHER;
        self.idle = 1.0;
        let b = &mut self.bed;
        b.nurse_wait = NURSE_FIRST;
        b.right = rand_bool(rng);
        (b.from, b.move_t) = (self.x, 0.0);
        b.group = rand_int(rng, 0, p.nurses.counts.len() as i32) as u8;
        b.right_next = !rand_bool(rng);
        b.pink = Cue::start(p.nurses.pink, rng);
        b.row = rand_int(rng, 0, p.garbage.types.len() as i32) as u8;
    }

    pub(super) fn step_stretcher(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        self.bed.t += dt;
        self.bed.clip_t += dt;
        if self.form == REVIVING {
            let time = self.props().floating[REVIVAL].time;
            let k = Ease::InOutSine.apply((self.bed.t / time).min(1.0));
            self.x = ENTER_FROM.0 * (1.0 - k);
            self.y = ENTER_FROM.1 + (BED_Y - ENTER_FROM.1) * k;
            if self.bed.t >= time {
                self.start_stretcher(&mut state.rng);
            }
            return;
        }
        // solo se detiene con el corazon fuera y mientras cierra la boca
        if self.bed.act != SPITTING_HEART || !matches!(self.bed.step, 1 | 2) {
            self.step_bed(dt);
        }
        self.step_nurses(dt);
        match self.bed.act {
            REST => {
                if expired(&mut self.idle, dt) {
                    self.begin_final_pattern(&mut state.rng);
                }
            }
            DUMPING => self.step_garbage(state, dt),
            _ => self.step_regurgitate(state, player, dt),
        }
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

    fn begin_final_pattern(&mut self, rng: &mut u32) {
        match self.next_pattern() {
            Some(GARBAGE) => {
                let g = self.props().garbage;
                let (lo, hi) = g.shots;
                let b = &mut self.bed;
                (b.act, b.step, b.wait) = (DUMPING, 0, uwait(GARBAGE_IN));
                (b.clip_t, b.after_dump) = (0.0, false);
                b.left = if rand_bool(rng) { hi } else { lo };
                b.speed_x = g.speed_x;
            }
            Some(HEART) => self.start_heart_attack(),
            _ => self.idle = 1.0,
        }
    }

    /// Siguiente letra de `garbageTypeString` (la columna se conserva entre ataques).
    fn next_garbage(&mut self) -> u8 {
        let rows = self.props().garbage.types;
        let b = &mut self.bed;
        let row = rows[b.row as usize % rows.len()];
        let ch = row.split(',').nth(b.col as usize).and_then(|s| s.bytes().next()).unwrap_or(b'B');
        b.col += 1;
        if b.col as usize >= row.split(',').count() {
            b.col = 0;
            b.row = ((b.row as usize + 1) % rows.len()) as u8;
        }
        ch
    }

    fn step_garbage(&mut self, state: &mut GameState, dt: f32) {
        if !expired(&mut self.bed.wait, dt) {
            return;
        }
        let g = self.props().garbage;
        match self.bed.step {
            0 => (self.bed.step, self.bed.wait) = (1, uwait(GARBAGE_SHOT)),
            1 => {
                let kind = match self.next_garbage() {
                    b'A' => Kind::Apple,
                    b'F' => Kind::Fish,
                    b'P' => Kind::PinkBoot,
                    _ => Kind::Boot,
                };
                let at = (self.x + GARBAGE_ROOT.0, self.y + GARBAGE_ROOT.1);
                self.spawn_shot(kind, at.0, at.1, -self.bed.speed_x, g.speed_y);
                self.bed.speed_x += g.speed_x_inc;
                self.bed.left = self.bed.left.saturating_sub(1);
                if self.bed.left == 0 {
                    (self.bed.step, self.bed.wait) = (2, uwait(GARBAGE_TAIL));
                    self.bed.shot_at = self.bed.clip_t;
                } else {
                    self.bed.step = 0;
                    self.bed.wait = uwait((g.shot_delay - GARBAGE_TRIM).max(0.0));
                }
            }
            _ => {
                (self.bed.act, self.bed.clip_t, self.bed.after_dump) = (REST, 0.0, true);
                self.idle = rand_range(&mut state.rng, g.hesitate.0, g.hesitate.1);
            }
        }
    }

    fn step_nurses(&mut self, dt: f32) {
        let n = self.props().nurses;
        if self.bed.nurse_t >= 0.0 {
            let prev = self.bed.nurse_t;
            self.bed.nurse_t += dt;
            if prev < NURSE_EVENT && self.bed.nurse_t >= NURSE_EVENT {
                // `right_next` ya apunta a la otra: esta es la contraria
                let (ox, oy) = NURSE_ROOTS[usize::from(!self.bed.right_next)];
                let kind = if self.bed.pink.next(n.pink) == "P" { Kind::PinkPill } else { Kind::Pill };
                self.spawn_shot(kind, self.x + ox, self.y + oy, 0.0, n.pill_speed);
                self.bed.nurse_t = -1.0;
            }
            return;
        }
        if !expired(&mut self.bed.nurse_wait, dt) {
            return;
        }
        let max = n.counts[self.bed.group as usize % n.counts.len()];
        if self.bed.thrown >= max {
            self.bed.thrown = 0;
            self.bed.group = ((self.bed.group as usize + 1) % n.counts.len()) as u8;
            self.bed.nurse_wait = uwait(n.main_delay);
            return;
        }
        self.bed.thrown += 1;
        self.bed.nurse_t = 0.0;
        self.bed.right_next = !self.bed.right_next;
        self.bed.nurse_wait = if self.bed.thrown < max { uwait(n.repeat_delay) } else { 0.0 };
    }
}
