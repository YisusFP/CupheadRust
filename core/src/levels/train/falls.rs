//! Lo que pasa mientras un jefe cae: las explosiones de su `LevelBossDeathExploder` y, tras el K.O., la locomotora que
//! se sigue meciendo (`die_cr`; 235541 f7024 en adelante).
use super::*;

/// `offset` y `radius` de cada `LevelBossDeathExploder` de la escena, en mundo.
const SPECTER_AT: (f32, f32) = (396.8, -36.0);
const SPECTER_RADIUS: f32 = 202.65;
const SPECTER_TIME: f32 = 122.0;
const HEAD_OFFSET: (f32, f32) = (-10.0, 196.0);
const HAND_Y: f32 = 221.0;
const PART_RADIUS: f32 = 100.0;
const ENGINE_OFFSET: (f32, f32) = (62.62, 133.1);

impl TrainState {
    /// Explosiones del jefe de la fase entre que cae y que se va.
    pub(super) fn step_falls(&mut self, state: &mut GameState, dt: f32) {
        match self.stage {
            SPECTER if self.between && !reached(self.specter.t, SPECTER_TIME) => {
                self.bursts[0].step(state, SPECTER_AT, SPECTER_RADIUS, dt);
            }
            SKELETON if self.skeleton.clip == skeleton::DYING => {
                let head = (self.skeleton.head_x() + HEAD_OFFSET.0, HEAD_OFFSET.1);
                let (left, right) = self.skeleton.hands_x();
                let parts = [(left - skeleton::HAND_DX, HAND_Y), head, (right + skeleton::HAND_DX, HAND_Y)];
                for (bursts, at) in self.bursts.iter_mut().zip(parts) {
                    bursts.step(state, at, PART_RADIUS, dt);
                }
            }
            _ => {}
        }
    }

    /// Un cuadro del K.O.: nada pelea ya, pero el vagon, los ghouls que se derriten y la locomotora se siguen moviendo.
    pub(super) fn step_knockout(&mut self, state: &mut GameState, dt: f32) {
        let p = self.props();
        self.clock += dt;
        self.since_hit += dt;
        self.fx.step(dt);
        self.cart.step(self.clock, dt);
        self.ghouls.step(&p.ghouls, dt);
        self.engine.step(&p.engine, &mut state.rng, &mut self.fx, dt);
        // lo que ya iba por el aire termina su vuelo (235541: fuego hasta f7128; en Experto tambien calabazas/ladrillos)
        let player = (state.x, state.y + PLAYER_CENTER);
        self.pumpkins.step(&p.pumpkins, false, false, &mut self.cart, &mut self.fx, dt);
        self.cannons.step_shots(&p.ghouls, player, &mut self.cart, &mut self.fx, dt);
        self.engine.step_shots(&p.engine, player, &self.cart, &mut self.fx, dt);
        let (x, y) =
            if self.engine.on { (self.engine.x + ENGINE_OFFSET.0, ENGINE_OFFSET.1) } else { (0.0, ghouls::ROOT.1) };
        self.life.tick(state, dt, x, y);
    }
}
