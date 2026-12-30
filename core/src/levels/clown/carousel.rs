//! Fase 4 (`ClownLevelClownSwing`, `ClownLevelSwings`, `ClownLevelEnemy`): el carrusel sube desde el foso, abre su
//! sombrilla de columpios y, cada vez que termina de pasar el tren, suelta una tanda de pinguinos (`face.rs`, `penguin.rs`).
use super::horse::CEILING;
use super::*;

/// Reposo del carrusel, y cuanto sube (`swingStopPosition`).
const REST: (f32, f32) = (-11.8, 1.88);
const START: (f32, f32) = (-4.8, -1407.2);
/// Subida, y medio segundo mas para abrir la sombrilla: hasta entonces es `State.Intro` (Steam: 3197 -> 3528).
const OPEN_AT: f32 = RISE_SECS + 0.5 + super::super::seq::UNITY_DT;

/// Seis columpios a 381 px (`spacing`): se ven tres o cuatro a la vez.
const SEAT_GAP: f32 = 381.0;
const FRONT_FIRST_X: f32 = -1021.0;
const SEAT_HALF_W: f32 = 73.5;
/// Tapa del asiento respecto de su punto.
const SEAT_TOP: f32 = 19.5;
/// Donde da la vuelta (`end2`), y donde se apaga su collider antes de llegar.
const SEAT_LAST_X: f32 = 1446.0;
const SEAT_OFF_X: f32 = 685.0;
/// En los lados cuelga a 100 px y en el centro baja a 0.
const SEAT_HIGH: f32 = 100.0;
const SEAT_CENTER: (f32, f32) = (-675.0, 450.0);

/// La fila de atras: va al reves, a 352 px, y tambien da la vuelta fuera de la pantalla.
const BACK_GAP: f32 = 352.0;
const BACK_FIRST_X: f32 = 992.0;
const BACK_CENTER: (f32, f32) = (-450.0, 675.0);

/// Eventos de `script`: nace un pinguino (`a` = `targetPosition`), y la cara cierra la boca.
pub(super) const EV_PENGUIN: u8 = 1;
pub(super) const EV_SHUT: u8 = 2;

/// `rotation_cr`: la varilla parte de 40 grados (`enterAngle` menos al abrirse la sombrilla) y se endereza 0.001 mas en
/// cada cuadro, hasta 10. `StopCoroutine` no para la anterior: si al dar la vuelta iba a medias (`old`), empujan las dos.
fn rod_angle(enter: f32, secs: f32, old: f32) -> f32 {
    let turned = |secs: f32| {
        let k = secs.max(0.0) * 60.0;
        0.0005 * k * (k - 1.0).max(0.0)
    };
    let both = if old > 0.0 { turned(old + secs) - turned(old) } else { 0.0 };
    (40.0 - enter - turned(secs) - both).max(10.0)
}

/// `move_swing_y_cr`: baja al pasar por el centro y sube en los lados.
fn hang(x: f32, y: f32, center: (f32, f32), step: f32) -> f32 {
    let end = if x >= center.0 && x <= center.1 { 0.0 } else { SEAT_HIGH };
    y + (end - y).clamp(-step, step)
}

impl ClownState {
    pub(super) fn enter_swing(&mut self) {
        ((self.x, self.y), self.scale) = (START, 1.0);
        for (i, s) in self.seats.iter_mut().enumerate() {
            *s = MovingPlatform::new(FRONT_FIRST_X + SEAT_GAP * i as f32, CEILING + SEAT_TOP, SEAT_HALF_W);
        }
        for (i, s) in self.back_seats.iter_mut().enumerate() {
            *s = (BACK_FIRST_X - BACK_GAP * i as f32, CEILING);
        }
    }

    pub(super) fn swing_open(&self) -> bool {
        self.stage == SWING && self.t >= OPEN_AT - TICK_EPS
    }

    pub(super) fn step_swing(&mut self, rng: &mut u32, dt: f32) {
        let k = Ease::InOutSine.apply((self.t / RISE_SECS).min(1.0));
        (self.x, self.y) = (START.0 + (REST.0 - START.0) * k, START.1 + (REST.1 - START.1) * k);
        self.script.advance(dt);
        self.open_mouth();
        self.step_face(rng, dt);
        self.open_mouth(); // al abrirse sale el primero
    }

    fn open_mouth(&mut self) {
        while let Some(e) = self.script.pop_due() {
            if e.kind == EV_PENGUIN {
                self.spawn_penguin(e.a);
            }
        }
    }

    pub(super) fn spawn_penguin(&mut self, goal: f32) {
        let foe =
            Minion::spawn(&MinionSpec { hp: self.props().swing.enemy_hp, ..MinionSpec::NONE }, PENGUIN, (0.0, 0.0));
        self.mobs.add(Mob { foe, penguin: Penguin::bound_for(goal), ..Mob::default() });
    }

    /// Un cuadro de un pinguino, con la pelota que suelte.
    pub(super) fn step_penguin(&mut self, m: &mut Mob, player: (f32, f32), rng: &mut u32, dt: f32) {
        m.foe.t += dt;
        if m.penguin.step(&self.props().swing, rng, dt) {
            self.shots.add(m.penguin.ball(player));
        }
        if let Some(b) = m.penguin.body() {
            (m.foe.x, m.foe.y) = (b.x, b.y);
        }
        if m.penguin.hit_by(&self.train) {
            m.foe.alive = false; // el tren lo atropella
        }
    }

    /// `ClownLevelSwings`: avanzan sin parar y bajan al acercarse al centro.
    pub(super) fn step_seats(&mut self, dt: f32) {
        if !self.swing_open() {
            return;
        }
        // `StartDeath` los pone a girar al doble
        let speed = self.props().swing.speed * if self.life.dead { 2.0 } else { 1.0 };
        // al abrirse caen del techo tres veces mas rapido
        let fall = if self.t < OPEN_AT + CEILING / 150.0 { 150.0 } else { 50.0 };
        for s in &mut self.seats {
            if s.x >= SEAT_LAST_X {
                s.move_to(s.x - SEAT_GAP * N_SEATS as f32, SEAT_HIGH + SEAT_TOP, 0.0, Ease::Linear);
            }
            let y = SEAT_TOP + hang(s.x, s.y - SEAT_TOP, SEAT_CENTER, fall * dt);
            s.move_to(s.x + speed * dt, y, dt, Ease::Linear);
            s.step(dt);
        }
        for (x, y) in &mut self.back_seats {
            if *x <= BACK_FIRST_X - BACK_GAP * N_SEATS as f32 {
                (*x, *y) = (*x + BACK_GAP * N_SEATS as f32, SEAT_HIGH);
            }
            (*x, *y) = (*x - speed * dt, hang(*x, *y, BACK_CENTER, fall * dt));
        }
    }

    /// Todos los asientos para dibujarlos: (x, y de su punto, grados de su varilla, si es de la fila de atras).
    pub(super) fn all_seats(&self) -> impl Iterator<Item = (f32, f32, f32, bool)> {
        let (open, speed) = (self.t - OPEN_AT, self.props().swing.speed);
        // `run` es lo que ha andado el asiento `i` desde que salio, y `turn`, donde lo deja su primera vuelta: ahi la
        // varilla vuelve a empezar
        let rod = move |i: usize, run: f32, turn: f32, gap: f32| {
            let short = open * speed - run; // una fila entera por cada vuelta que ha dado
            if short < 1.0 {
                return rod_angle(i as f32, open, 0.0);
            }
            let since = (run - turn) / speed;
            let half_way = short < 1.5 * gap * N_SEATS as f32 && rod_angle(i as f32, open - since, 0.0) > 10.0;
            rod_angle(0.0, since, if half_way { open - since } else { 0.0 })
        };
        let front = self.seats.iter().enumerate().map(move |(i, s)| {
            let (from, turn) = (FRONT_FIRST_X + SEAT_GAP * i as f32, SEAT_LAST_X - SEAT_GAP * N_SEATS as f32);
            (s.x, s.y - SEAT_TOP, rod(i, s.x - from, turn - from, SEAT_GAP), false)
        });
        let back = self.back_seats.iter().enumerate().map(move |(i, &(x, y))| {
            let from = BACK_FIRST_X - BACK_GAP * i as f32;
            (x, y, rod(i, from - x, from - BACK_FIRST_X, BACK_GAP), true)
        });
        front.chain(back).filter(|_| self.swing_open())
    }

    /// El asiento `i`, si se puede pisar.
    pub(super) fn seat(&self, i: usize) -> Option<MovingPlatform> {
        (self.swing_open() && self.seats[i].x <= SEAT_OFF_X).then_some(self.seats[i])
    }
}
