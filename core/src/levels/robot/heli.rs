//! Fase 2: la cabeza sale volando por detras del robot que cae y despues cruza la pantalla de lado a lado, con una bomba
//! en cada vuelta (`RobotLevelHelihead.horizontalMovement_cr` y `attack_cr`; posiciones de la traza 232817).
use super::props::HELI_HEIGHTS;
use super::*;

/// Borde en el que se da la vuelta, y lo que se adelanta hacia la pantalla al volver (`Vector3.right * 50`).
const TURN_X: f32 = 940.0;
const STEP_IN: f32 = 50.0;
/// La caja va desplazada del `transform`, que gira con el rumbo.
const BOX_OFF: (f32, f32) = (21.2, 233.3);
pub const HELI_HALF: (f32, f32) = (104.25, 72.9);
/// La cabeza pequena: cuadro de la caida en que asoma, su `transform` y su caja.
pub const SMALL_AT: u32 = 163;
const SMALL_FROM: (f32, f32) = (35.2, -40.0);
const SMALL_BOX: (f32, f32, f32, f32) = (23.9, 201.6, 97.5, 65.95);
/// Cuadros fuera de pantalla antes de soltar la bomba, y su desplazamiento.
const BOMB_AT: u32 = 6;
const BOMB_DX: f32 = 93.0;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Heli {
    /// `transform`.
    pub x: f32,
    pub y: f32,
    /// +1 hacia la derecha.
    pub dir: f32,
    /// Cuadros parado fuera de pantalla.
    wait: u32,
    idle: u32,
    pub height: u8,
    /// Aun es la pequena que sale volando del robot: cambia de clip y de caja al acabar su primera pasada.
    pub small: bool,
    /// Vida que le queda antes de que llegue el Dr. Kahl (0.1 del total).
    pub hp: f32,
}

impl Heli {
    pub fn on(&self) -> bool {
        self.wait == 0
    }

    pub fn box_(&self) -> (f32, f32, f32, f32) {
        self.box_at(self.x, self.y)
    }

    pub fn box_at(&self, x: f32, y: f32) -> (f32, f32, f32, f32) {
        if self.small {
            return (x + SMALL_BOX.0, y + SMALL_BOX.1, SMALL_BOX.2, SMALL_BOX.3);
        }
        (x - self.dir * BOX_OFF.0, y - self.dir * BOX_OFF.1, HELI_HALF.0, HELI_HALF.1)
    }

    /// Ya derecha, mientras sube.
    pub fn upright_box(&self, x: f32, y: f32) -> (f32, f32, f32, f32) {
        let (ox, oy, hw, hh) = if self.small { SMALL_BOX } else { (BOX_OFF.0, BOX_OFF.1, HELI_HALF.0, HELI_HALF.1) };
        (x + oy, y - ox, hh, hw)
    }
}

impl RobotState {
    /// Caja de la cabeza en vuelo: la pequena de la caida, la de la fase 2 o la que se zambulle al empezar la 3.
    pub(super) fn heli_box(&self) -> Option<(f32, f32, f32, f32)> {
        match self.stage {
            FALLING => (self.t >= SMALL_AT).then(|| self.heli.box_()),
            HELI => self.heli.on().then(|| self.heli.box_()),
            INVENTOR => self.inv.head_box(&self.heli),
            _ => None,
        }
    }

    /// Cae el robot: la cabeza ya tiene la vida de la fase 2, porque se la puede danar mientras escapa.
    pub(super) fn drop_head(&mut self) {
        let (x, y) = SMALL_FROM;
        self.heli = Heli { x, y, dir: -1.0, small: true, hp: 0.1 * self.props().total, ..Heli::default() };
    }

    /// `death_dance` (+11), `death_fall`, y la cabeza pequena que cruza hacia la izquierda.
    pub(super) fn step_fall(&mut self, state: &mut GameState) {
        if self.t > SMALL_AT {
            self.heli.x -= self.props().heli_speed / 60.0;
            if self.heli.x <= -TURN_X {
                self.start_heli(state);
            }
        }
    }

    fn start_heli(&mut self, state: &mut GameState) {
        self.enter(HELI);
        self.heli.small = false;
        self.heli.height = rand_int(&mut state.rng, 0, HELI_HEIGHTS.len() as i32) as u8;
        self.leave_screen();
    }

    /// Fuera de la pantalla: cambia de rumbo y de altura, y espera.
    fn leave_screen(&mut self) {
        let wait = frames(self.props().heli_wait);
        let h = &mut self.heli;
        h.dir = -h.dir;
        if h.dir < 0.0 {
            h.x -= STEP_IN; // por la derecha se adelanta al llegar; por la izquierda, al salir
        }
        h.y = LEVEL_GROUND + HELI_HEIGHTS[h.height as usize];
        h.height = (h.height + 1) % HELI_HEIGHTS.len() as u8;
        h.wait = wait;
        h.idle = 0;
    }

    pub(super) fn step_heli(&mut self) {
        let p = self.props();
        let h = &mut self.heli;
        if h.wait > 0 {
            h.wait -= 1;
            h.idle += 1;
            if h.wait == 0 && h.dir > 0.0 {
                h.x += STEP_IN;
            }
            if h.idle == BOMB_AT.min(frames(p.heli_wait)) {
                // `Create` sin `timeBeforeHoming`: empieza a perseguir en cuanto nace
                let (x, y, dir) = (h.x - h.dir * BOMB_DX, h.y + h.dir * 12.0, h.dir);
                self.spawn_bomb(x, y, dir, 0);
            }
            return;
        }
        h.x += h.dir * p.heli_speed / 60.0;
        if h.x * h.dir >= TURN_X {
            self.leave_screen();
        }
    }
}
