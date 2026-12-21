//! Dificultades al estilo de Cuphead: el nivel tal como esta escrito es Regular; Simple y Expert lo ajustan.
use super::super::boss::{BossLife, MAX_PHASES};
use super::spec::{BossSpec, LevelSpec};

/// `Level.Mode`, con los mismos numeros que `GameState.difficulty` (`DIFF_EASY`, `DIFF_NORMAL`, `DIFF_HARD`).
#[repr(u8)]
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Difficulty {
    Simple = 0,
    Regular = 1,
    Expert = 2,
}

impl Difficulty {
    /// Desde `GameState.difficulty` (lo que no exista es Regular).
    pub const fn from_index(i: u8) -> Self {
        match i {
            0 => Difficulty::Simple,
            2 => Difficulty::Expert,
            _ => Difficulty::Regular,
        }
    }
}

/// Que cambia en una dificultad.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct DifficultySpec {
    /// Multiplica la vida del jefe (los umbrales son fracciones: siguen en su sitio).
    pub hp_scale: f32,
    /// Multiplica la velocidad con la que salen los proyectiles.
    pub speed_scale: f32,
    /// Ultima fase que se juega (desde 0). El jefe cae donde habria empezado la siguiente, asi que las que quedan duran
    /// lo mismo que si estuvieran todas. Un valor que el nivel no alcanza no cambia nada.
    pub max_phase: u8,
}

const _: () = assert!(core::mem::size_of::<DifficultySpec>() == 12);

impl DifficultySpec {
    /// Igual que Regular.
    pub const SAME: DifficultySpec =
        DifficultySpec { hp_scale: 1.0, speed_scale: 1.0, max_phase: MAX_PHASES as u8 - 1 };

    /// Deja valores seguros.
    pub fn sanitized(mut self) -> Self {
        self.hp_scale = if self.hp_scale > 0.0 { self.hp_scale } else { 1.0 };
        self.speed_scale = self.speed_scale.max(0.0);
        self
    }

    /// La vida del jefe en esta dificultad.
    pub(super) fn boss_life(&self, b: &BossSpec) -> BossLife {
        let last = b.n_phases.clamp(1, MAX_PHASES as u8) as usize - 1;
        let all = BossLife::with_thresholds(b.max_hp * self.hp_scale, &b.thresholds[..last]);
        let stop = self.max_phase as usize;
        if stop >= last {
            return all;
        }
        // la barra termina en `end`: se quita ese tramo y los umbrales que quedan se miden sobre el resto
        let end = all.thresholds[stop];
        let rest = 1.0 - end;
        let mut th = all.thresholds;
        for t in th.iter_mut() {
            *t = if rest > 0.0 { (*t - end) / rest } else { 0.0 };
        }
        BossLife::with_thresholds(all.max_hp * rest, &th[..stop])
    }
}

impl LevelSpec {
    /// Ajustes de la dificultad `d`.
    pub fn difficulty(&self, d: Difficulty) -> DifficultySpec {
        match d {
            Difficulty::Simple => self.simple,
            Difficulty::Regular => DifficultySpec::SAME,
            Difficulty::Expert => self.expert,
        }
    }
}
