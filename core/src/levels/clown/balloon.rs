//! Fase 2 (`ClownLevelClownHelium`, `ClownLevelDogBalloon`): la cabeza inflada se mece y de los tubos salen perros globo.
use super::super::common::Orbit;
use super::super::seq::{UNITY_DT, uwait};
use super::*;
use core::f32::consts::TAU;

/// Pivote de la cabeza (`heliumStopPos`).
pub(super) const REST: (f32, f32) = (-10.02, 163.0);
/// `PathMovement`: circulo de 10 px a 1.8 rad/s que empieza arriba.
const SWAY: Orbit = Orbit::circle(REST.0, REST.1, 10.0, TAU / 1.8).with_phase(90.0);
/// Punta de cada tubo, `HeliumPosition1` a `6` (3 a la izquierda y 3 a la derecha), con el tanque ya arriba.
const PIPES: [(f32, f32); 6] =
    [(-621.4, 12.8), (-589.0, 287.2), (-366.0, 279.0), (344.0, 273.0), (563.0, 279.0), (596.0, 11.3)];
/// Entre que aparece la cabeza y salen los primeros perros (Steam: 1400 -> 1407).
const FIRST_DOGS: f32 = 7.0 / 60.0;
/// Lo que tarda en inflarse, quieto en el tubo, antes de salir (`Intro`, 0.5417 s).
const DOG_INTRO: f32 = 33.0 / 60.0;
pub(super) const DOG_R: f32 = 55.0;
/// `m_Offset` de su collider: va por delante del punto con el que apunta. El rosa lo tiene en otro lugar.
const DOG_NOSE: [(f32, f32); 2] = [(54.2, -12.4), (57.7, -16.62)];

/// `move_cr` suma a la recta `normal * sin(10 t) * 2` px por cuadro: una onda de 12 px que arranca en un extremo.
const DOG_WAVE: f32 = 12.0;
const DOG_FREQ: f32 = 10.0 / TAU;

pub(super) const DOG_SPEC: MinionSpec = MinionSpec { death_sfx: SFX_WORM_EXPLODE, ..MinionSpec::circle(DOG_R) };

/// `CalculateSin` elige el lado que apunta a la derecha, vaya el perro hacia arriba o hacia abajo.
pub(super) fn dog_motion(p: &Proj) -> Motion {
    Motion::Wave { amplitude: if p.vy < 0.0 { DOG_WAVE } else { -DOG_WAVE }, freq: DOG_FREQ }
}

impl ClownState {
    pub(super) fn enter_balloon(&mut self, rng: &mut u32) {
        let p = &self.props().balloon;
        ((self.x, self.y), self.scale) = (SWAY.at(0.0), 1.0);
        self.spawn_in = FIRST_DOGS;
        self.order = Cue::start(p.order, rng);
        self.kinds = Cue::start(p.kinds, rng);
        self.delays = Cue::start(p.delay, rng);
    }

    pub(super) fn step_balloon(&mut self, player: (f32, f32), dt: f32) {
        (self.x, self.y) = SWAY.at(self.t);
        self.spawn_in -= dt;
        if self.spawn_in > TICK_EPS {
            return;
        }
        let p = &self.props().balloon;
        self.spawn_in += uwait(self.delays.next_num(p.delay)) + UNITY_DT;
        for pipe in script::nums(self.order.next(p.order)) {
            let pink = self.kinds.next(p.kinds) == "P";
            self.spawn_dog(pipe as usize, pink, player);
        }
    }

    /// Apunta a donde esta el jugador ahora y ya no corrige. Los de la derecha van de cabeza (`localScale.y` = -1): asi se
    /// ven al derecho volando a la izquierda.
    pub(super) fn spawn_dog(&mut self, pipe: usize, pink: bool, player: (f32, f32)) {
        let p = &self.props().balloon;
        let (px, py) = PIPES[(pipe - 1).min(5)];
        let (ux, uy) = super::super::proj::unit_to(px, py, player.0, player.1);
        let (nose, flipped) = (DOG_NOSE[pink as usize], pipe > 3);
        let ny = if flipped { -nose.1 } else { nose.1 };
        let (x, y) = (px + ux * nose.0 - uy * ny, py + uy * nose.0 + ux * ny);
        let body = Proj {
            kind: 1 + pink as u8,
            tag: DOG,
            bounces: flipped as u8,
            x,
            y,
            vx: ux * p.dog_speed,
            vy: uy * p.dog_speed,
            r: DOG_R,
            t: -0.25 / DOG_FREQ, // la onda arranca en su extremo
            ..Proj::default()
        };
        let foe = Minion::spawn(&MinionSpec { x, y, hp: p.dog_hp, ..DOG_SPEC }, DOG, (0.0, 0.0));
        self.mobs.add(Mob { body, foe, ..Mob::default() });
    }

    /// Perros y pinguinos.
    pub(super) fn step_mobs(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        for i in 0..self.mobs.used() {
            let mut m = self.mobs[i];
            if m.is_free() {
                continue;
            }
            m.foe.flash = fade_flash(m.foe.flash, dt);
            if m.foe.tag == PENGUIN {
                self.step_penguin(&mut m, player, &mut state.rng, dt);
            } else if m.foe.t < DOG_INTRO - TICK_EPS {
                m.foe.t += dt; // todavia se esta inflando
            } else {
                let motion = dog_motion(&m.body);
                m.foe.t += dt;
                m.body.step(&motion, player, FLOOR, dt);
                (m.foe.x, m.foe.y) = (m.body.x, m.body.y);
                if m.foe.y <= FLOOR + DOG_R {
                    self.kill_mob(&mut m, state); // `dogDieOnGround`
                } else if m.foe.x.abs() > 900.0 || m.foe.y > 560.0 {
                    m.foe.alive = false;
                }
            }
            self.mobs[i] = m;
        }
        self.mobs.trim();
    }

    pub(super) fn kill_mob(&self, m: &mut Mob, state: &mut GameState) {
        m.foe.alive = false;
        state.sfx_flags |= DOG_SPEC.death_sfx;
    }
}
