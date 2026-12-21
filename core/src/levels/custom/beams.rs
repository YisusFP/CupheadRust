//! Laseres con aviso de un nivel de datos: la linea de tiempo de `LevelSpec::beams`, con un haz vivo por casilla.
use super::super::beam::{Beam, BeamPose};
use super::state::CustomState;

impl CustomState {
    pub(super) fn step_beams(&mut self, dt: f32) {
        let specs = self.spec().active_beams();
        for (b, s) in self.beams.iter_mut().zip(specs) {
            b.step(s, dt);
        }
    }

    /// Empieza el aviso de los haces que ya tocan; (`px`, `py`) es el centro del jugador.
    pub(super) fn fire_beams(&mut self, px: f32, py: f32) {
        let boss = self.boss_pos();
        for (i, s) in self.spec().active_beams().iter().enumerate() {
            if self.next_beam.take(i, self.phase_t, s.repeat_every) {
                self.beams[i] = Beam::start(s, boss, (px, py));
            }
        }
    }

    /// Haces encendidos con su indice, para dibujar el aviso y el disparo.
    pub fn beam_poses(&self) -> impl Iterator<Item = (usize, BeamPose)> + '_ {
        let (boss, specs) = (self.boss_pos(), self.spec().active_beams());
        let live = self.beams.iter().zip(specs).enumerate();
        live.filter_map(move |(i, (b, s))| Some((i, b.pose(s, boss)?)))
    }

    /// Un haz que ya dana toca al jugador (centro y semiejes).
    pub(super) fn beam_touches(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        self.beam_poses().any(|(_, b)| b.hits_box(px, py, hw, hh))
    }
}
