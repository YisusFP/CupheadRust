//! La cabeza del robot gigante: la antena con su laser y, al romperla, el canon (`RobotLevelRobotHead.cs`).
//! Tiempos de los sonidos de `trace_robot_20261221_{232745,232817,233027}_av.jsonl`, sin contar las pausas de los parrys.
use super::giant::WALK;
use super::*;

/// `transform` de la cabeza respecto al centro de su caja: de ahi nace el haz y desde ahi se apunta.
const LASER_OFF: (f32, f32) = (-56.4, -13.1);
/// `aimAngle` 90..170 medido desde arriba: el haz baja entre 0 y 80 grados.
const LASER_MAX_DEG: f32 = 80.0;
/// `robot_raygun_shoot` -> el poligono del haz empieza a lastimar.
pub const LASER_LIVE: u32 = 8;
/// Cuadros entre que se apaga un laser y arranca la espera del siguiente (ciclo medido: 305 o 306).
const LASER_GAP: u32 = 2;
/// La antena se desprende -> primer disparo pedido (1.5 s) y primera vuelta de la cabeza que puede soltarlo.
const CANNON_FIRST: u32 = 91;
const CANNON_FIRST_BEAT: u32 = 117;
/// La salva sale al acabar una vuelta de `Stage Two Idle`; `Shoot` retrasa la siguiente vuelta.
const CANNON_BEAT: u32 = 30;
const CANNON_SHOOT: u32 = 35;
/// Boca del canon respecto a la raiz.
pub const CANNON: (f32, f32) = (-92.0, 145.0);

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Head {
    /// Cuadros del ciclo actual del laser.
    t: u32,
    /// Espera de este ciclo, y la que tendra el siguiente (en segundos: baja con cada otra pieza rota).
    lead: u32,
    delay: f32,
    pub laser_on: bool,
    pub laser_warn: bool,
    pub laser_deg: f32,
    /// Cuadro en que se desprende la antena: al acabar la vuelta de `walk_head` en que se rompio.
    pub off_at: u32,
    group: u8,
    index: u8,
    /// Salva pedida, a la espera de que la cabeza acabe su vuelta (0: ninguna).
    pick: u8,
    /// Cuadro del proximo disparo pedido, de la salva pendiente y de la ultima vuelta conocida.
    next_at: u32,
    shot_at: u32,
    beat_at: u32,
    /// Para el dibujo: cuadro de la ultima salva.
    pub cannon_at: u32,
}

impl Head {
    pub fn new(p: &Props, rng: &mut u32) -> Self {
        let delay = rand_range(rng, p.hose.delay.0, p.hose.delay.1);
        let group = rand_int(rng, 0, p.strings.len() as i32) as u8;
        let index = rand_int(rng, 0, p.strings[group as usize].len() as i32) as u8;
        Head { delay, lead: frames(delay), group, index, ..Head::default() }
    }

    /// `OnPrimaryDeath`: se rompio otra pieza y la antena sigue entera.
    pub fn hurry(&mut self, p: &Props) {
        self.delay -= p.hose.minus;
    }

    /// Cuadros desde que empezo el aviso del laser, o desde que se encendio el haz.
    pub fn laser_age(&self, p: &Props) -> u32 {
        let warn = frames(p.hose.warning);
        let start = self.lead + if self.laser_on { 2 * warn } else { warn };
        // `t` ya se adelanto un cuadro al que describen `laser_on` / `laser_warn`
        self.t.saturating_sub(start + 1)
    }

    /// El haz ya lastima (y se come las balas).
    pub fn laser_live(&self, p: &Props) -> bool {
        self.laser_on && self.laser_age(p) >= LASER_LIVE
    }

    pub fn laser_off(&mut self) {
        self.laser_on = false;
        self.laser_warn = false;
    }

    #[cfg(test)]
    pub fn string_for_test(&mut self, group: u8, index: u8) {
        (self.group, self.index) = (group, index);
    }

    pub(super) fn aim(&mut self, (hx, hy): (f32, f32), center: (f32, f32)) {
        // angulo sin signo entre "arriba" y la direccion al avion, como `Vector3.Angle`
        let (dx, dy) = (center.0 - hx - LASER_OFF.0, center.1 - hy - LASER_OFF.1);
        let from_up = super::super::proj::angle_of(dy, dx.abs());
        self.laser_deg = (from_up - 90.0).clamp(0.0, LASER_MAX_DEG);
    }

    /// Ciclo: espera, aviso, se crea el haz mirando al avion, aviso, haz.
    fn step_laser(&mut self, p: &Props, rng: &mut u32, head: (f32, f32), center: (f32, f32)) {
        let t = self.t;
        self.t += 1;
        let warn = frames(p.hose.warning);
        let aim_at = self.lead + warn;
        let on_at = aim_at + warn;
        let off_at = on_at + frames(p.hose.beam) + 2;
        if t + 2 == aim_at {
            self.aim(head, center);
        }
        self.laser_warn = t >= aim_at && t < on_at;
        self.laser_on = t >= on_at && t < off_at;
        if t >= off_at + LASER_GAP {
            self.lead = frames(self.delay);
            self.t = rand_int(rng, 0, 2) as u32;
        }
    }

    /// `OnSecondaryAttack`: pide la siguiente salva. Solo descansa de mas al dar la vuelta a todos los grupos.
    fn ask_shot(&mut self, p: &Props, rng: &mut u32, now: u32) {
        let string = p.strings[self.group as usize];
        self.pick = string[self.index as usize];
        self.next_at = now + frames(p.cannon_delay) + 1;
        self.index += 1;
        if self.index as usize + 1 >= string.len() {
            self.index = 0;
            self.group += 1;
            if self.group as usize + 1 >= p.strings.len() {
                self.group = 0;
                self.next_at = now + frames_in(rng, p.cannon_group_delay) + 1;
            }
        }
        self.shot_at = self.beat_at + now.saturating_sub(self.beat_at).next_multiple_of(CANNON_BEAT);
    }
}

impl RobotState {
    pub(super) fn step_head(&mut self, state: &mut GameState, held: bool, center: (f32, f32)) {
        let p = self.props();
        let now = self.frame;
        let (hx, hy, ..) = self.giant.head_box(now);
        let h = &mut self.giant.head;
        if self.giant.head_hp > 0.0 {
            h.step_laser(p, &mut state.rng, (hx, hy), center);
            return;
        }
        h.t += 1; // el laser que ya salio sigue, y su zumbido hasta despues de caer la antena
        if held || now < h.off_at {
            return;
        }
        if now == h.off_at {
            // `endLasers_cr`
            h.laser_off();
            h.next_at = now + CANNON_FIRST;
            h.beat_at = now + CANNON_FIRST_BEAT;
        }
        if now == h.next_at {
            h.ask_shot(p, &mut state.rng, now);
        }
        if h.pick != 0 && now >= h.shot_at {
            let pick = core::mem::take(&mut h.pick);
            h.cannon_at = now;
            h.beat_at = now + CANNON_SHOOT;
            self.fire_cannon(pick);
        }
    }

    /// `cannonSpreadShot`: N balas entre los dos angulos, alternando tornillo (par) y tuerca.
    fn fire_cannon(&mut self, pick: u8) {
        let (n, min, max, speed) = self.props().spreads[pick as usize - 1];
        let (x, y) = (ROOT_X + self.giant.dx + CANNON.0, CANNON.1);
        for j in 0..n {
            let deg = min + (max - min) * j as f32 / (n - 1) as f32;
            let tag = if j % 2 == 0 { foes::BOLT } else { foes::NUT };
            self.spawn_shot(tag, x, y, deg, speed);
        }
    }

    pub(super) fn head_broke(&mut self) {
        self.giant.head.off_at = (self.frame + 1).next_multiple_of(WALK);
    }

    /// Triangulo del haz del laser (`Robot_Hose_Laser.prefab`, `PolygonCollider2D`).
    pub(super) fn laser_triangle(&self) -> [(f32, f32); 3] {
        let (hx, hy, ..) = self.giant.head_box(self.frame);
        let rad = self.giant.head.laser_deg * (core::f32::consts::PI / 180.0);
        let (s, c) = (crate::math::sinf(rad), crate::math::cosf(rad));
        [(-1136.57, 184.62), (179.78, 6.55), (-1286.31, -240.26)]
            .map(|(x, y): (f32, f32)| (hx + LASER_OFF.0 + x * c - y * s, hy + LASER_OFF.1 + x * s + y * c))
    }
}
