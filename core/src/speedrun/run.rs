//! Una carrera: reloj, objetivos cumplidos, parciales y cuando termina.
use super::categories::*;
use super::stages::*;
use crate::types::DIFF_EASY;

pub const RUN_OFF: u8 = 0;
/// Categoria elegida, esperando a que empiece.
pub const RUN_ARMED: u8 = 1;
pub const RUN_ON: u8 = 2;
pub const RUN_DONE: u8 = 3;

/// Por que una carrera no cuenta. El reloj sigue, pero no se guarda como marca.
pub const FAULT_NONE: u8 = 0;
/// Low%: hizo un run and gun, un mausoleo, tomo una moneda o compro algo.
pub const FAULT_LOW: u8 = 1;
/// Siguio en otra partida guardada.
pub const FAULT_OTHER_FILE: u8 = 2;
/// NMG: uso una tecnica prohibida.
pub const FAULT_TECH: u8 = 3;
/// Uso atajos de prueba, modo foto o cajas de colision.
pub const FAULT_DEBUG: u8 = 4;

/// Eligio una partida. `level` = ranura, `value` = 1 si sirve para empezar la categoria.
pub const EV_FILE: u8 = 0;
/// Confirmo la tarjeta de dificultad de `level` en el mapa.
pub const EV_SELECT: u8 = 1;
/// Entro a un nivel o tutorial, o reintento.
pub const EV_ENTER: u8 = 2;
/// K.O. o meta de `level`. `ms` = tiempo de la tarjeta.
pub const EV_WIN: u8 = 3;
/// Nota de ese mismo intento en `value` (1 = D-, 13 = S, 14 = P).
pub const EV_GRADE: u8 = 4;
/// Uso la tecnica `value` (`TECH_*`).
pub const EV_TECH: u8 = 5;
/// `value` = `FAULT_*`.
pub const EV_FAULT: u8 = 6;

pub const TECH_BEPPI_FREEZE: u8 = 0;
pub const TECH_SALLY_SKIP: u8 = 1;
/// No anula la carrera NMG: suma 4 segundos.
pub const TECH_LUIGI_SWAP: u8 = 2;
const LUIGI_PENALTY_MS: u32 = 4000;

#[repr(C)]
#[derive(Clone, Copy, Debug, Default)]
pub struct Event {
    pub kind: u8,
    pub level: u8,
    pub difficulty: u8,
    pub value: u8,
    pub ms: u32,
}

const NO_SLOT: u8 = 0xFF;

/// La guarda la plataforma (`#[repr(C)]`, sin punteros).
#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct Run {
    pub rta_us: u64,
    /// `rta_us` sin las pantallas de carga.
    pub loadless_us: u64,
    /// Objetivos cumplidos (bit = indice de `STAGES`).
    pub done: u32,
    /// Vencidos solo en una dificultad que no toca.
    pub wrong: u32,
    /// Reloj en el ultimo K.O. (en niveles sueltos, tiempo de la tarjeta).
    pub win_ms: u32,
    pub win_rta_ms: u32,
    pub final_ms: u32,
    pub final_rta_ms: u32,
    pub penalty_ms: u32,
    pub split_ms: [u32; STAGE_COUNT],
    pub split_stage: [u8; STAGE_COUNT],
    pub minibosses: u16,
    pub splits: u8,
    pub category: u8,
    pub difficulty: u8,
    pub nmg: u8,
    /// Nivel del ultimo K.O. que espera su nota; en niveles sueltos, el nivel de la marca.
    pub stage: u8,
    pub state: u8,
    pub fault: u8,
    pub slot: u8,
    pub coins: u8,
    pub weapons: u8,
    pub charms: u8,
    pub pad: [u8; 3],
}

const _: () = assert!(core::mem::size_of::<Run>() == 200 && core::mem::size_of::<Event>() == 8);

impl Run {
    pub fn off() -> Run {
        Run {
            rta_us: 0,
            loadless_us: 0,
            done: 0,
            wrong: 0,
            win_ms: 0,
            win_rta_ms: 0,
            final_ms: 0,
            final_rta_ms: 0,
            penalty_ms: 0,
            split_ms: [0; STAGE_COUNT],
            split_stage: [NO_STAGE; STAGE_COUNT],
            minibosses: 0,
            splits: 0,
            category: 0,
            difficulty: NO_DIFFICULTY,
            nmg: 0,
            stage: NO_STAGE,
            state: RUN_OFF,
            fault: FAULT_NONE,
            slot: NO_SLOT,
            coins: 0,
            weapons: 0,
            charms: 0,
            pad: [0; 3],
        }
    }

    /// Prepara una categoria. `None` si no admite esa dificultad o no tiene tabla NMG.
    pub fn armed(category: u8, difficulty: u8, nmg: bool) -> Option<Run> {
        let cat = CATEGORIES.get(category as usize)?;
        if !cat.accepts(difficulty) || (nmg && !cat.nmg) {
            return None;
        }
        Some(Run { category, difficulty, nmg: nmg as u8, state: RUN_ARMED, ..Run::off() })
    }

    pub fn cat(&self) -> &'static Category {
        &CATEGORIES[(self.category as usize).min(CATEGORIES.len() - 1)]
    }

    pub fn tick(&mut self, real_us: u32, loading: bool) {
        if self.state == RUN_ON {
            self.rta_us += real_us as u64;
            if !loading {
                self.loadless_us += real_us as u64;
            }
        }
    }

    /// Tiempo que se muestra, con castigos.
    pub fn time_ms(&self, loadless: bool) -> u32 {
        match (self.state, loadless) {
            (RUN_DONE, true) => self.final_ms,
            (RUN_DONE, false) => self.final_rta_ms,
            (_, true) => to_ms(self.loadless_us) + self.penalty_ms,
            (_, false) => to_ms(self.rta_us) + self.penalty_ms,
        }
    }

    pub fn event(&mut self, e: &Event) {
        if self.state == RUN_OFF {
            return;
        }
        match e.kind {
            EV_FILE => self.file(e.level, e.value != 0),
            EV_SELECT => self.select(e),
            EV_ENTER => self.enter(),
            EV_WIN => self.win(e),
            EV_GRADE => self.graded(e),
            EV_TECH => self.tech(e.value),
            EV_FAULT => self.fail(e.value),
            _ => {}
        }
    }

    /// Lo que lleva la partida: monedas encontradas en total (no las que quedan), armas y amuletos comprados.
    pub fn inventory(&mut self, coins: u8, weapons: u8, charms: u8) {
        let weapons = weapons & SHOP_WEAPONS;
        if self.state != RUN_ON || (coins, weapons, charms) == (self.coins, self.weapons, self.charms) {
            return;
        }
        (self.coins, self.weapons, self.charms) = (coins, weapons, charms);
        if self.cat().low {
            self.fail(FAULT_LOW);
        }
        self.finish_if_complete(NO_STAGE, self.now());
    }

    fn now(&self) -> (u32, u32) {
        (to_ms(self.loadless_us), to_ms(self.rta_us))
    }

    fn restart(&mut self) {
        // en niveles sueltos `difficulty` es la del ultimo K.O., no una eleccion
        let chosen = if self.cat().difficulties == 0 { NO_DIFFICULTY } else { self.difficulty };
        if let Some(fresh) = Run::armed(self.category, chosen, self.nmg != 0) {
            *self = fresh;
        }
    }

    fn fail(&mut self, why: u8) {
        if self.state == RUN_DONE && self.cat().start == Start::Card {
            self.restart(); // la marca ya quedo; lo que siga con ayuda es otro intento
        }
        if self.fault == FAULT_NONE && self.state != RUN_DONE {
            self.fault = why;
        }
    }

    /// Una partida limpia siempre empieza de nuevo. Salir al titulo y volver a la misma no corta la carrera.
    fn file(&mut self, slot: u8, clean: bool) {
        let start = self.cat().start;
        if start == Start::Card {
            return;
        }
        if clean {
            self.restart();
            self.slot = slot;
            if start == Start::File {
                self.state = RUN_ON;
            }
        } else if self.state == RUN_ON && slot != self.slot {
            self.fail(FAULT_OTHER_FILE);
        } else if self.state == RUN_ARMED {
            self.slot = NO_SLOT; // esa partida no sirve para empezar
        }
    }

    fn enter(&mut self) {
        match self.cat().start {
            Start::Card => self.restart(),
            Start::FirstLevel if self.state == RUN_ARMED && self.slot != NO_SLOT => self.state = RUN_ON,
            _ => {}
        }
    }

    /// "Timing ends on selecting difficulty on All Bets Are Off!"
    fn select(&mut self, e: &Event) {
        let cat = self.cat();
        if self.state == RUN_ON
            && stage_of(e.level) == Some(KING_DICE)
            && e.difficulty == DIFF_EASY
            && cat.ends_at_the_door(self.difficulty)
            && self.complete()
        {
            let now = self.now();
            self.split(KING_DICE, now.0);
            self.finish(now);
        }
    }

    fn win(&mut self, e: &Event) {
        if let Some(i) = miniboss_of(e.level) {
            if self.state == RUN_ON && self.counts(e.difficulty) {
                self.minibosses |= 1 << i;
                self.finish_if_complete(NO_STAGE, self.now());
            }
            return;
        }
        let Some(stage) = stage_of(e.level) else { return };
        let cat = self.cat();
        if cat.start == Start::Card {
            if cat.goals & bit(stage) == 0 {
                return;
            }
            if self.state == RUN_DONE {
                self.restart();
            }
            self.stage = stage;
            self.difficulty = if has_difficulty(stage) { e.difficulty } else { NO_DIFFICULTY };
            (self.win_ms, self.win_rta_ms) = (e.ms, e.ms);
            if cat.grade == Grade::Any {
                self.finish((e.ms, e.ms));
            }
            return;
        }
        if self.state != RUN_ON {
            return;
        }
        if cat.low && (RUN_GUNS | MAUSOLEUMS) & bit(stage) != 0 {
            self.fail(FAULT_LOW);
        }
        if has_difficulty(stage) && !self.counts(e.difficulty) {
            if cat.rule == Rule::Same && self.done & bit(stage) == 0 {
                self.wrong |= bit(stage);
            }
            return;
        }
        (self.win_ms, self.win_rta_ms) = self.now();
        if cat.min_grade(stage, self.difficulty) == 0 {
            self.reach(stage);
        } else {
            self.stage = stage; // falta su nota
        }
    }

    fn graded(&mut self, e: &Event) {
        let Some(stage) = stage_of(e.level).filter(|&s| s == self.stage) else { return };
        let cat = self.cat();
        if cat.grade == Grade::Any || e.value < cat.min_grade(stage, self.difficulty) {
            return;
        }
        match (cat.start, self.state) {
            (Start::Card, RUN_ARMED) => self.finish((self.win_ms, self.win_rta_ms)),
            (Start::File | Start::FirstLevel, RUN_ON) => {
                self.stage = NO_STAGE;
                self.reach(stage);
            }
            _ => {}
        }
    }

    fn tech(&mut self, tech: u8) {
        if self.nmg == 0 || self.state != RUN_ON {
            return;
        }
        match tech {
            TECH_LUIGI_SWAP => self.penalty_ms += LUIGI_PENALTY_MS,
            TECH_BEPPI_FREEZE | TECH_SALLY_SKIP => self.fail(FAULT_TECH),
            _ => {}
        }
    }

    fn counts(&self, difficulty: u8) -> bool {
        match self.cat().rule {
            Rule::Same => difficulty == self.difficulty,
            Rule::AtLeast(d) => difficulty >= d,
        }
    }

    /// Cumplio un objetivo en el ultimo K.O. El tiempo es el del K.O. aunque la nota llegue despues.
    fn reach(&mut self, stage: u8) {
        self.wrong &= !bit(stage);
        self.done |= bit(stage);
        self.split(stage, self.win_ms);
        self.finish_if_complete(stage, (self.win_ms, self.win_rta_ms));
    }

    fn split(&mut self, stage: u8, ms: u32) {
        let n = self.splits as usize;
        if n < STAGE_COUNT && !self.split_stage[..n].contains(&stage) {
            (self.split_stage[n], self.split_ms[n]) = (stage, ms);
            self.splits += 1;
        }
    }

    pub fn complete(&self) -> bool {
        let cat = self.cat();
        self.wrong == 0
            && cat.goals(self.difficulty) & !self.done == 0
            && cat.minibosses & !self.minibosses == 0
            && self.coins >= cat.coins
            && (!cat.shop || (self.weapons, self.charms) == (SHOP_WEAPONS, SHOP_CHARMS))
    }

    fn finish_if_complete(&mut self, last: u8, at: (u32, u32)) {
        let cat = self.cat();
        let here = match cat.end {
            End::Goals => true,
            End::Devil => last == DEVIL && !cat.ends_at_the_door(self.difficulty),
        };
        if here && self.complete() {
            self.finish(at);
        }
    }

    fn finish(&mut self, (ms, rta_ms): (u32, u32)) {
        self.final_ms = ms + self.penalty_ms;
        self.final_rta_ms = rta_ms + self.penalty_ms;
        self.state = RUN_DONE;
    }
}

fn to_ms(us: u64) -> u32 {
    (us / 1000).min(u32::MAX as u64) as u32
}
