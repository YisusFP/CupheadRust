//! Laseres con aviso de un nivel de datos: la linea de tiempo de `LevelSpec::beams`, con un haz vivo por casilla.
use super::super::beam::{Beam, BeamPose};
use super::MAX_BEAMS;
use super::state::CustomState;

impl CustomState {
    /// Arma los haces de la fase actual.
    pub(super) fn arm_beams(&mut self) {
        let ph = self.life.phase.min(7);
        self.clear_beams();
        for (i, b) in self.spec().active_beams().iter().enumerate() {
            if (b.phase_mask >> ph) & 1 == 1 {
                self.next_beam[i] = b.at_time;
            }
        }
    }

    /// Apaga los haces vivos, en aviso o ya danando, y los pendientes (cambio de fase o K.O.).
    pub(super) fn clear_beams(&mut self) {
        self.beams = [Beam::default(); MAX_BEAMS];
        self.next_beam = [f32::INFINITY; MAX_BEAMS];
    }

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
            if self.phase_t >= self.next_beam[i] {
                self.beams[i] = Beam::start(s, boss, (px, py));
                self.next_beam[i] =
                    if s.repeat_every > 0.0 { self.next_beam[i] + s.repeat_every } else { f32::INFINITY };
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
