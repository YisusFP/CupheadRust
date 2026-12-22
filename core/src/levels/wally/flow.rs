//! Lo que en Unity hacen `LevelProperties.DealDamage` + `OnStateChanged` + `skybirdPattern_cr`: pasar de estado
//! segun la vida y repartir los patrones.
use super::props::*;
use super::*;

impl WallyState {
    /// El estado que pide la vida actual (umbral estricto, como `num2 < healthTrigger`).
    fn wanted_stage(&self) -> usize {
        let frac = self.life.hp / self.life.max_hp;
        self.props().states.iter().rposition(|&(th, _)| frac < th).unwrap_or(0)
    }

    /// Avanza de estado. No se salta la caida de la casa: el `BirdRevival` espera a que el hijo este peleando.
    pub(super) fn step_flow(&mut self, state: &mut GameState) {
        let want = self.wanted_stage();
        if want <= self.stage as usize {
            return;
        }
        let states = self.props().states;
        let fall = states.iter().position(|s| s.1 == HOUSE_DEATH).unwrap_or(0);
        let next = if (self.stage as usize) < fall {
            want.min(fall)
        } else if self.son.fighting() {
            want
        } else {
            return;
        };
        self.stage = next as u8;
        self.enter_stage(&mut state.rng);
        match self.state_id() {
            WHISTLE => self.start_whistle(),
            HOUSE_DEATH => self.start_fall(state),
            REVIVAL => self.kill_son(state),
            _ => {}
        }
    }

    /// `AbstractLevelState`: cada estado empieza su lista en un lugar al azar.
    pub(super) fn enter_stage(&mut self, rng: &mut u32) {
        let n = self.props().patterns[self.state_id()].len();
        self.pattern = rand_int(rng, 0, n as i32) as u8;
    }

    /// `CurrentState.NextPattern` (avanza antes de devolver).
    pub(super) fn next_pattern(&mut self) -> Option<u8> {
        let list = self.props().patterns[self.state_id()];
        if list.is_empty() {
            return None;
        }
        self.pattern = ((self.pattern as usize + 1) % list.len()) as u8;
        Some(list[self.pattern as usize])
    }
}
