//! `open_cr`: parar, apuntar, disparar y recargar mientras el mono esta abierto.
//!
//! Cada pareja arranca otra corrutina y ninguna detiene a las anteriores. La que se cerro mientras recargaba sigue
//! viva si ya habia pedido `OnAttack`: al abrirse otra vez, el trigger pendiente dispara antes de tiempo y desde ahi
//! atacan las dos, cada 115 cuadros. Es un descuido del original y Steam lo hace (001724 f4037 a f4383 y f5313 a
//! f5660).
use super::props::{HALT, Props};
use super::toy::Toy;
use super::*;

pub const N_VOLLEYS: usize = 6;

#[derive(Clone, Copy, Default, PartialEq, Debug)]
pub enum Step {
    #[default]
    Off,
    /// Espera a `Open_Attack_A`.
    Open,
    /// ..a despegarse del borde,
    Clear,
    /// ..`directionChangeDelay`
    Halt,
    /// ..y `attackAnti`.
    Brace,
    Fired,
    Reload,
    /// Pidio atacar: espera a `Open_Attack_B`.
    Asked,
    Stop,
}

#[derive(Clone, Copy, Default)]
pub struct Volley {
    pub step: Step,
    pub left: u16,
}

impl Volley {
    fn wait(&mut self, step: Step, secs: f32) {
        (self.step, self.left) = (step, wait_frames(secs));
    }
}

impl Toy {
    pub(super) fn start_volley(&mut self) {
        if let Some(v) = self.volleys.iter_mut().find(|v| v.step == Step::Off) {
            v.step = Step::Open;
        }
    }

    /// Un cuadro de la corrutina `i`. Devuelve `true` si dispara.
    pub fn step_volley(&mut self, i: usize, p: &Props, rng: &mut u32) -> bool {
        let mut v = self.volleys[i];
        v.left = v.left.saturating_sub(1);
        let ready = v.left == 0;
        let mut fires = false;
        match v.step {
            Step::Open if self.clip == anim::ATTACK_A => {
                (self.moving, self.hurts, v.step) = (false, true, Step::Clear);
            }
            Step::Halt if ready => v.wait(Step::Brace, p.brace),
            Step::Brace if ready => {
                (self.moving, self.go, fires) = (true, true, self.open);
                v.step = if self.open { Step::Fired } else { Step::Off };
            }
            Step::Fired => v.wait(Step::Reload, rand_range(rng, p.reload.0, p.reload.1)),
            Step::Reload if ready => {
                self.attack |= self.open;
                v.step = if self.open { Step::Asked } else { Step::Off };
            }
            Step::Asked if self.clip == anim::ATTACK_B => (self.moving, v.step) = (false, Step::Stop),
            Step::Stop => v.wait(Step::Brace, p.brace),
            _ => {}
        }
        if v.step == Step::Clear && !self.touching {
            v.wait(Step::Halt, HALT);
        }
        self.volleys[i] = v;
        fires
    }
}
