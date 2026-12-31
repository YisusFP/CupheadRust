//! Fase 1: el robot gigante. Tres partes destructibles (antena, escotilla del pecho y abdomen) y, al
//! romperlas todas, el corazon (`RobotLevelRobot{,Chest,Hatch,BodyPart}.cs`). La cabeza ataca en `head.rs`.
use super::head::Head;
use super::tables::{HEAD_BODY, HEAD_WALK, HEART_SPRING};
use super::*;

/// Todas las capas del robot giran con el mismo reloj de 24 cuadros a 24 por segundo: sus animaciones de abrir, cerrar
/// y transformarse solo empiezan cuando ese reloj da la vuelta (`Has Exit Time` en los controladores).
pub const WALK: u32 = 60;
/// `porthole_open` suelta el orbe en su cuadro 22 (a 24 por segundo).
const ORB_EVENT: u32 = 55;
/// `hatch_open_1`: el primer Shotbot sale a los 0.29 s.
const HATCH_EVENT: u32 = 19;
/// `hatch_close`: a los 0.79 s desaparece la puerta.
const HATCH_SHUT: u32 = 48;
/// Ultima parte sin vida -> aparece el corazon, una vuelta de la cabeza despues (trazas: 1747 -> 1808, 2008 -> 2069).
pub const HEART_DELAY: u32 = 61;
/// `bombDelay` mas los cuadros de la corrutina (6.5 s: 392 en las tres trazas).
const BOMB_EXTRA: u32 = 2;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Giant {
    /// Desplazamiento de la raiz desde `ROOT_X` (camina 4 s entre los dos extremos).
    pub dx: f32,
    pub head_hp: f32,
    pub chest_hp: f32,
    pub hatch_hp: f32,
    pub heart_hp: f32,
    /// Laser y canon.
    pub head: Head,
    /// Cuenta atras del proximo orbe.
    orb_t: u32,
    /// Cuenta atras del proximo Shotbot o bomba del abdomen.
    hatch_t: u32,
    /// Lo que se adelanta la proxima tanda por las piezas rotas durante esta.
    hatch_cut: f32,
    /// `primaryAttackDelay` de la proxima tanda, desde que sale el ultimo Shotbot de esta.
    hatch_wait: f32,
    /// Cuadro en que se pidio la tanda (aun falta que el paso de la vuelta) y en que se acaba de cerrar la puerta.
    hatch_ask_at: u32,
    hatch_shut_at: u32,
    wave_left: u8,
    /// Cuadros desde que se rompio la ultima parte (0: aun quedan).
    pub heart_t: u32,
    /// Valor de `heart_t` con el que empieza `heart_intro`: tras `heart_cr`, espera a que el paso de la vuelta.
    heart_at: u32,
    /// Para el dibujo: cuadro en que se rompio el pecho.
    pub chest_dead_at: u32,
    /// Para el dibujo: cuadro en que se rompio la escotilla.
    pub hatch_dead_at: u32,
    /// Para el dibujo: cuadro en que la escotilla empezo a abrirse y en que empieza a cerrarse (0: nunca).
    pub hatch_opened_at: u32,
    pub hatch_closed_at: u32,
}

/// Cuadros desde `now` hasta el evento de una animacion pedida dentro de `wait`, que arranca con la vuelta siguiente.
fn on_beat(now: u32, wait: u32, event: u32) -> u32 {
    (now + wait).next_multiple_of(WALK) + event - now
}

impl Giant {
    pub fn new(p: &Props, rng: &mut u32) -> Self {
        let bot = frames_in(rng, p.shotbot_first);
        Giant {
            head_hp: p.hose.hp,
            chest_hp: p.chest_hp,
            hatch_hp: p.hatch_hp,
            heart_hp: p.heart_hp,
            head: Head::new(p, rng),
            orb_t: on_beat(INTRO_FRAMES, frames_in(rng, p.orb_first), ORB_EVENT),
            hatch_t: on_beat(INTRO_FRAMES, bot, HATCH_EVENT),
            hatch_ask_at: INTRO_FRAMES + bot,
            wave_left: p.shotbot_count,
            ..Giant::default()
        }
    }

    /// Primer orbe y primer Shotbot en esos cuadros de la pelea, en vez de los sorteados.
    #[cfg(test)]
    pub fn sync_for_test(&mut self, orb: u32, bot: u32) {
        (self.orb_t, self.hatch_t) = (orb - INTRO_FRAMES, bot - INTRO_FRAMES);
    }

    /// La antena sigue puesta, aunque ya este rota, hasta que acaba la vuelta.
    pub fn antenna_on(&self, frame: u32) -> bool {
        self.head_hp > 0.0 || frame < self.head.off_at
    }

    /// Caja solida de la cabeza (`Body/Head`), relativa a la raiz: mas ancha y baja cuando ya es el canon, y nada
    /// mientras dispara.
    pub fn head_body(&self, frame: u32) -> Option<(f32, f32, f32, f32)> {
        if self.antenna_on(frame) {
            let (x, y, hh) = HEAD_BODY[(frame % WALK / 6) as usize];
            return Some((x, y, 89.4, hh));
        }
        if self.head.cannon_at > 0 && frame - self.head.cannon_at < 17 {
            return None;
        }
        // `head_angry` dura 84 cuadros
        let angry = frame - self.head.off_at < 84;
        Some(if angry { (-47.0, 124.0, 97.5, 143.1) } else { (-26.3, 115.5, 132.2, 126.7) })
    }

    /// Caja de la cabeza (antena).
    pub fn head_box(&self, frame: u32) -> (f32, f32, f32, f32) {
        let (x, y) = HEAD_WALK[(frame.saturating_sub(INTRO_FRAMES + 1) % 60) as usize];
        (ROOT_X + self.dx + x, y, 28.86, 32.08)
    }

    pub fn chest_box(&self) -> (f32, f32, f32, f32) {
        (ROOT_X + self.dx - 30.61, -82.8, 33.02, 38.32)
    }

    /// Cuadros que lleva `heart_intro` (`None`: el corazon aun no asoma, aunque su collider ya este puesto).
    pub fn heart_age(&self) -> Option<u32> {
        if self.heart_at == 0 { None } else { self.heart_t.checked_sub(self.heart_at) }
    }

    /// El corazon sale por la escotilla, baja y queda rebotando en su resorte.
    pub fn heart_box(&self) -> (f32, f32, f32, f32) {
        let (x, y) = match self.heart_age() {
            None => (-30.61, -82.8),
            Some(0..20) => (-119.0, -121.0),
            Some(n) => HEART_SPRING[((n - 20) % 60) as usize],
        };
        (ROOT_X + self.dx + x, y, 33.02, 38.32)
    }

    pub fn hatch_box(&self, frame: u32) -> (f32, f32, f32, f32) {
        let open = self.hatch_open(frame);
        (ROOT_X + self.dx + if open { 18.64 } else { -1.87 }, -238.2, 33.02, 38.32)
    }

    /// La puerta del abdomen esta abierta (`Open` y `Close` de sus clips).
    pub fn hatch_open(&self, frame: u32) -> bool {
        self.hatch_opened_at > 0
            && frame >= self.hatch_opened_at + 3
            && (self.hatch_closed_at < self.hatch_opened_at || frame < self.hatch_closed_at + HATCH_SHUT)
    }

    pub fn wave_left(&self) -> u8 {
        self.wave_left
    }

    pub fn heart_out(&self) -> bool {
        self.heart_t >= HEART_DELAY && self.heart_hp > 0.0
    }

    pub fn parts_broken(&self) -> bool {
        self.head_hp <= 0.0 && self.chest_hp <= 0.0 && self.hatch_hp <= 0.0
    }

    /// Cuadros que faltan para el proximo orbe y para el proximo evento de la escotilla.
    pub fn countdowns(&self) -> (u32, u32) {
        (self.orb_t, self.hatch_t)
    }
}

impl RobotState {
    pub(super) fn step_giant(&mut self, state: &mut GameState, held: bool, center: (f32, f32)) {
        if self.frame <= INTRO_FRAMES {
            return;
        }
        // `move_cr`: retrocede si el avion pasa a la derecha del robot.
        let goal = if center.0 > ROOT_X + self.giant.dx { ROOT_BACK_X - ROOT_X } else { 0.0 };
        let step = (ROOT_BACK_X - ROOT_X) / 240.0;
        self.giant.dx += (goal - self.giant.dx).clamp(-step, step);
        self.step_head(state, held, center);
        if held {
            return; // pecho, escotilla y corazon esperan a sus animaciones
        }
        self.step_chest();
        self.step_hatch(state);
        if self.giant.parts_broken() {
            if self.giant.heart_t == 0 {
                // trazas: asoma en 1822 y 2076, 14 y 7 cuadros despues de encenderse el collider; en la vuelta en las dos
                self.giant.heart_at = on_beat(self.frame, HEART_DELAY - 1, 1);
            }
            self.giant.heart_t += 1;
        }
    }

    fn step_chest(&mut self) {
        let p = self.props();
        if self.giant.chest_hp <= 0.0 {
            return;
        }
        self.giant.orb_t = self.giant.orb_t.saturating_sub(1);
        if self.giant.orb_t == 0 {
            self.giant.orb_t = on_beat(self.frame, frames(p.orb_delay), ORB_EVENT);
            self.spawn_orb(ROOT_X + self.giant.dx + 4.0, -82.0);
        }
    }

    /// Abdomen: tandas de Shotbots; roto, suelta bombas perseguidoras (`OnSecondaryAttack`).
    fn step_hatch(&mut self, state: &mut GameState) {
        let p = self.props();
        self.giant.hatch_t = self.giant.hatch_t.saturating_sub(1);
        let resting = self.giant.wave_left == 0 || self.giant.wave_left == p.shotbot_count;
        if self.giant.hatch_hp > 0.0 && resting && self.giant.hatch_t == HATCH_EVENT {
            self.giant.hatch_opened_at = self.frame;
        }
        if self.giant.hatch_t != 0 {
            return;
        }
        let x = ROOT_X + self.giant.dx;
        if self.giant.hatch_hp <= 0.0 {
            self.giant.hatch_t = frames(p.bomb_delay) + BOMB_EXTRA;
            let secs = rand_range(&mut state.rng, p.bomb_straight.0, p.bomb_straight.1);
            self.spawn_bomb(x - 14.2, -226.0, 180.0, frames(secs));
            return;
        }
        if self.giant.wave_left == 0 {
            self.giant.wave_left = p.shotbot_count;
        }
        self.spawn_shotbot(self.giant.dx);
        self.giant.wave_left -= 1;
        if self.giant.wave_left == 0 {
            // `spawnShotbotWave_cr`: tambien espera tras el ultimo, y 0.4 s mas
            self.giant.hatch_closed_at = self.frame + on_beat(self.frame, frames(p.shotbot_delay) + 24, 0);
        }
        if self.giant.wave_left > 0 {
            self.giant.hatch_t = frames(p.shotbot_delay);
        } else {
            let cut = core::mem::take(&mut self.giant.hatch_cut);
            self.giant.hatch_wait = rand_range(&mut state.rng, p.shotbot_wave.0, p.shotbot_wave.1) - cut;
            self.giant.hatch_shut_at = self.giant.hatch_closed_at + WALK;
            self.plan_wave();
        }
    }

    /// La espera entre tandas corre desde que se cierra la puerta.
    fn plan_wave(&mut self) {
        let g = &mut self.giant;
        let wait = frames(g.hatch_wait);
        g.hatch_ask_at = g.hatch_shut_at + wait;
        g.hatch_t = g.hatch_shut_at - self.frame + on_beat(g.hatch_shut_at, wait, HATCH_EVENT);
    }

    /// El abdomen se acaba de romper: la primera bomba sale 91 cuadros despues.
    pub(super) fn hatch_broke(&mut self) {
        self.giant.hatch_t = 91;
        self.giant.hatch_dead_at = self.frame;
    }

    /// `OnPrimaryDeath` en las piezas que siguen enteras: su siguiente ataque se adelanta.
    pub(super) fn part_broke(&mut self) {
        let p = self.props();
        if self.giant.head_hp > 0.0 {
            self.giant.head.hurry(p);
        }
        // `primaryAttackDelay` se sortea al pedir la tanda y se lee al cerrarse la puerta: cuentan las piezas rotas entre
        // los dos momentos
        if self.giant.hatch_hp <= 0.0 {
            return;
        }
        if self.giant.wave_left == 0 && self.frame < self.giant.hatch_shut_at {
            self.giant.hatch_wait -= p.shotbot_minus;
            self.plan_wave();
        } else if self.frame >= self.giant.hatch_ask_at {
            self.giant.hatch_cut += p.shotbot_minus;
        }
    }
}
