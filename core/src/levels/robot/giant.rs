//! Fase 1: el robot gigante. Tres partes destructibles (antena, escotilla del pecho y abdomen) y, al
//! romperlas todas, el corazon (`RobotLevelRobot{,Head,Chest,Hatch,BodyPart}.cs`).
use super::tables::{HEAD_WALK, HEART_SPRING};
use super::*;

/// Todas las capas del robot giran con el mismo reloj de 24 cuadros a 24 por segundo: sus animaciones de abrir, cerrar
/// y transformarse solo empiezan cuando ese reloj da la vuelta (`Has Exit Time` en los controladores).
pub const WALK: u32 = 60;
/// El laser nace en la cabeza, corrido desde el centro de su caja (ajuste exacto del poligono en la traza).
const LASER_OFF: (f32, f32) = (-56.4, -13.1);
/// `aimAngle` 90..170 medido desde arriba: el haz baja entre 0 y 80 grados.
const LASER_MAX_DEG: f32 = 80.0;
/// Cuadros extra entre un laser y el siguiente (ciclo medido: 318 con 1.5 + 1.5 + 2 s).
const LASER_GAP: u32 = 18;
/// El primer ciclo arranca un poco despues de `IntroEnded` (haz activo entre los cuadros 229 y 234).
const LASER_FIRST: u32 = 7;
/// Boca del canon respecto a la raiz.
pub const CANNON: (f32, f32) = (-92.0, 145.0);
/// La antena se desprende -> primera salva (traza: 1762 -> 1879 y 2016 -> 2132).
const CANNON_FIRST: u32 = 117;
/// `porthole_open` suelta el orbe en su cuadro 22 (a 24 por segundo).
const ORB_EVENT: u32 = 55;
/// `hatch_open_1`: el primer Shotbot sale a los 0.29 s.
const HATCH_EVENT: u32 = 19;
/// `hatch_close`: a los 0.79 s desaparece la puerta.
const HATCH_SHUT: u32 = 48;
/// Ultima parte rota -> aparece el corazon (traza: 1762 -> 1808).
pub const HEART_DELAY: u32 = 46;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Giant {
    /// Desplazamiento de la raiz desde `ROOT_X` (camina 4 s entre los dos extremos).
    pub dx: f32,
    pub head_hp: f32,
    pub chest_hp: f32,
    pub hatch_hp: f32,
    pub heart_hp: f32,
    /// Antena: cuadros del ciclo actual; con la antena rota, cuenta atras del canon.
    head_t: u32,
    pub laser_on: bool,
    pub laser_warn: bool,
    pub laser_deg: f32,
    cannon_group: u8,
    cannon_index: u8,
    /// Cuenta atras del proximo orbe.
    orb_t: u32,
    /// Cuenta atras del proximo Shotbot o bomba del abdomen.
    hatch_t: u32,
    wave_left: u8,
    /// Cuadros desde que se rompio la ultima parte (0: aun quedan).
    pub heart_t: u32,
    /// Para el dibujo: cuadro en que se rompio el pecho.
    pub chest_dead_at: u32,
    /// Para el dibujo: cuadro en que se rompio la escotilla y ultima salva del canon.
    pub hatch_dead_at: u32,
    pub cannon_at: u32,
    /// Cuadro en que se desprende la antena: al acabar la vuelta de `walk_head` en que se rompio.
    head_off_at: u32,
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
        Giant {
            head_hp: p.hose.hp,
            chest_hp: p.chest_hp,
            hatch_hp: p.hatch_hp,
            heart_hp: p.heart_hp,
            cannon_group: rand_int(rng, 0, p.n_strings as i32) as u8,
            orb_t: on_beat(INTRO_FRAMES, frames_in(rng, p.orb_first), ORB_EVENT),
            hatch_t: on_beat(INTRO_FRAMES, frames_in(rng, p.shotbot_first), HATCH_EVENT),
            wave_left: p.shotbot_count,
            ..Giant::default()
        }
    }

    /// La antena sigue puesta, aunque ya este rota, hasta que acaba la vuelta.
    pub fn antenna_on(&self, frame: u32) -> bool {
        self.head_hp > 0.0 || frame < self.head_off_at
    }

    pub fn head_off_at(&self) -> u32 {
        self.head_off_at
    }

    /// Caja de la cabeza (antena).
    pub fn head_box(&self, frame: u32) -> (f32, f32, f32, f32) {
        let (x, y) = HEAD_WALK[(frame.saturating_sub(INTRO_FRAMES + 1) % 60) as usize];
        (ROOT_X + self.dx + x, y, 28.86, 32.08)
    }

    pub fn chest_box(&self) -> (f32, f32, f32, f32) {
        (ROOT_X + self.dx - 30.61, -82.8, 33.02, 38.32)
    }

    /// El corazon sale por la escotilla, baja y queda rebotando en su resorte.
    pub fn heart_box(&self) -> (f32, f32, f32, f32) {
        let n = self.heart_t.saturating_sub(HEART_DELAY);
        let (x, y) = match n {
            0..14 => (-30.61, -82.8),
            14..34 => (-119.0, -121.0),
            _ => HEART_SPRING[((n - 34) % 60) as usize],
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

    /// Cuadros desde que empezo el aviso del laser, o desde que se encendio el haz.
    pub fn laser_age(&self, p: &Props) -> u32 {
        let warn = frames(p.hose.warning);
        let aim_at = frames(p.hose.delay.0) + warn;
        let start = if self.laser_on { aim_at + warn } else { aim_at };
        // `head_t` ya se adelanto un cuadro al que describen `laser_on` / `laser_warn`
        self.head_t.saturating_sub(start + 1)
    }

    /// Cuadros que faltan para el proximo orbe y para el proximo evento de la escotilla.
    pub fn countdowns(&self) -> (u32, u32) {
        (self.orb_t, self.hatch_t)
    }

    /// Triangulo del haz del laser (`Robot_Hose_Laser.prefab`, `PolygonCollider2D`).
    pub fn laser_triangle(&self, frame: u32) -> [(f32, f32); 3] {
        let (hx, hy, ..) = self.head_box(frame);
        let (ox, oy) = (hx + LASER_OFF.0, hy + LASER_OFF.1);
        let turn = |(x, y): (f32, f32)| {
            let (rx, ry) = super::super::proj::rotate(x, y, self.laser_deg);
            (ox + rx, oy + ry)
        };
        [turn((-1136.57, 184.62)), turn((179.78, 6.55)), turn((-1286.31, -240.26))]
    }
}

impl RobotState {
    pub(super) fn step_giant(&mut self, state: &mut GameState, center: (f32, f32)) {
        if self.frame <= INTRO_FRAMES {
            return;
        }
        // `move_cr`: retrocede si el avion pasa a la derecha del robot.
        let goal = if center.0 > ROOT_X + self.giant.dx { ROOT_BACK_X - ROOT_X } else { 0.0 };
        let step = (ROOT_BACK_X - ROOT_X) / 240.0;
        self.giant.dx += (goal - self.giant.dx).clamp(-step, step);
        self.step_head(state, center);
        self.step_chest();
        self.step_hatch(state);
        if self.giant.parts_broken() {
            self.giant.heart_t += 1;
        }
    }

    fn step_head(&mut self, state: &mut GameState, center: (f32, f32)) {
        let p = self.props();
        let warn = frames(p.hose.warning);
        if self.giant.head_hp > 0.0 {
            if self.frame <= INTRO_FRAMES + LASER_FIRST {
                return;
            }
            // ciclo: espera, aviso, se crea el haz mirando al avion, aviso, haz
            let t = self.giant.head_t;
            self.giant.head_t += 1;
            let lead = frames(p.hose.delay.0);
            let aim_at = lead + warn;
            let on_at = aim_at + warn;
            let off_at = on_at + frames(p.hose.beam);
            if t == aim_at {
                let (hx, hy, ..) = self.giant.head_box(self.frame);
                // angulo sin signo entre "arriba" y la direccion al avion, como `Vector3.Angle`
                let (dx, dy) = (center.0 - hx, center.1 - hy);
                let from_up = super::super::proj::angle_of(dy, dx.abs());
                self.giant.laser_deg = (from_up - 90.0).clamp(0.0, LASER_MAX_DEG);
            }
            self.giant.laser_warn = t >= aim_at && t < on_at;
            self.giant.laser_on = t >= on_at && t < off_at;
            if t >= off_at + LASER_GAP {
                self.giant.head_t = rand_int(&mut state.rng, 0, 2) as u32;
            }
            return;
        }
        if self.frame < self.giant.head_off_at {
            self.giant.head_t += 1; // el laser que ya salio sigue
            return;
        }
        if self.frame == self.giant.head_off_at {
            // `endLasers_cr`
            self.giant.laser_on = false;
            self.giant.laser_warn = false;
            self.giant.head_t = CANNON_FIRST + 1;
        }
        self.giant.head_t = self.giant.head_t.saturating_sub(1);
        if self.giant.head_t == 0 {
            self.fire_cannon(state);
        }
    }

    /// `cannonSpreadShot`: N balas entre los dos angulos, alternando tornillo (par) y tuerca.
    fn fire_cannon(&mut self, state: &mut GameState) {
        let p = self.props();
        let g = &mut self.giant;
        let pick = p.strings[g.cannon_group as usize % p.n_strings as usize][g.cannon_index as usize % 3];
        let (n, min, max) = p.spreads[pick as usize - 1];
        g.head_t = frames(p.cannon_delay);
        g.cannon_index += 1;
        if g.cannon_index >= 2 {
            g.cannon_index = 0;
            g.cannon_group = (g.cannon_group + 1) % (p.n_strings - 1).max(1);
            g.head_t = frames_in(&mut state.rng, p.cannon_group_delay);
        }
        g.cannon_at = self.frame;
        let (x, y) = (ROOT_X + g.dx + CANNON.0, CANNON.1);
        for j in 0..n {
            let deg = min + (max - min) * j as f32 / (n - 1) as f32;
            let tag = if j % 2 == 0 { foes::BOLT } else { foes::NUT };
            self.spawn_shot(tag, x, y, deg, p.cannon_speed);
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
            self.giant.hatch_t = frames(p.bomb_delay);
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
        self.giant.hatch_t = if self.giant.wave_left > 0 {
            frames(p.shotbot_delay)
        } else {
            let shut = self.giant.hatch_closed_at + WALK;
            shut - self.frame + on_beat(shut, frames_in(&mut state.rng, p.shotbot_wave), HATCH_EVENT)
        };
    }

    /// El abdomen se acaba de romper: la primera bomba sale 91 cuadros despues.
    pub(super) fn hatch_broke(&mut self) {
        self.giant.hatch_t = 91;
        self.giant.hatch_dead_at = self.frame;
    }

    pub(super) fn head_broke(&mut self) {
        self.giant.head_off_at = self.frame + on_beat(self.frame, 1, 0);
    }
}
