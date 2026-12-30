//! La cara del carrusel (capa `Face` de `animator_level_clown_swing`). De ella depende cuando nace cada pinguino: solo
//! abre la boca al terminar una vuelta de su reposo, asi que tarda entre 0 y 0.67 s en hacerle caso al tren.
use super::super::seq::uwait;
use super::*;

/// Duracion de `Face_Idle`, `Face_Attack_Intro` y `Face_Attack_Outro`.
const IDLE: f32 = 16.0 / 24.0;
const INTRO: f32 = 1.0;
const OUTRO: f32 = 10.0 / 24.0;
/// El reposo corre desde que se cargo la escena: al empezar la pelea ya lleva 10 cuadros (Steam: la vuelta acaba en el 29,
/// el 69... y la boca se abre en el 3971).
const HEAD_START: f32 = 10.0 / 60.0;

#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
enum Pose {
    #[default]
    Idle,
    Intro,
    /// Con la boca abierta, hasta que sale el ultimo.
    Attack,
    Outro,
}

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub(super) struct Face {
    pose: Pose,
    /// `IsAttacking`.
    called: bool,
    t: f32,
}

impl Face {
    pub(super) const NEW: Face = Face { pose: Pose::Idle, called: false, t: HEAD_START };

    /// Segundos atacando; negativo, desde que empezo a cerrar la boca, sin contar vueltas enteras del reposo (para la
    /// vista).
    pub(super) fn attack_t(&self) -> f32 {
        match self.pose {
            Pose::Idle => -OUTRO - self.t,
            Pose::Intro => self.t,
            Pose::Attack => INTRO + self.t,
            Pose::Outro => -self.t.max(1e-3),
        }
    }
}

impl ClownState {
    /// `OnCoasterLeave`: le toca a la tanda que sigue.
    pub(super) fn call_penguins(&mut self) {
        self.face.called = true;
    }

    /// Un cuadro de la cara. En cada salida de la boca nace un pinguino.
    pub(super) fn step_face(&mut self, rng: &mut u32, dt: f32) {
        let f = &mut self.face;
        f.t += dt;
        match f.pose {
            Pose::Idle if f.t >= IDLE - TICK_EPS => {
                f.t -= IDLE;
                if f.called {
                    (f.pose, f.t) = (Pose::Intro, 0.0);
                }
            }
            Pose::Intro if f.t >= INTRO - TICK_EPS => {
                (f.pose, f.t, f.called) = (Pose::Attack, 0.0, false);
                self.write_wave_of_penguins(rng);
            }
            Pose::Attack if !self.script.running() => (f.pose, f.t) = (Pose::Outro, 0.0),
            Pose::Outro if f.t >= OUTRO - TICK_EPS => (f.pose, f.t) = (Pose::Idle, 0.0),
            _ => {}
        }
    }

    /// `enemies_cr`: un pinguino cada 0.8 s, y tras el ultimo otra espera antes de cerrar la boca.
    fn write_wave_of_penguins(&mut self, rng: &mut u32) {
        let waves = self.props().swing.waves;
        let wave = waves[self.waves.next(rng) as usize];
        self.script.clear();
        let mut t = 0.0;
        for goal in script::nums(wave) {
            self.script.push(t, carousel::EV_PENGUIN, goal, 0.0);
            t += uwait(props::SWING_SPAWN_DELAY) - TICK_EPS;
        }
        self.script.push(t, carousel::EV_SHUT, 0.0, 0.0);
    }
}
