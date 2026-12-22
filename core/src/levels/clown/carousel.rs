//! Fase 4 (`ClownLevelClownSwing`, `ClownLevelSwings`, `ClownLevelEnemy`): el carrusel sube desde el foso, abre su
//! sombrilla de columpios y, cada vez que termina de pasar el tren, suelta una tanda de pinguinos.
use super::super::seq::uwait;
use super::horse::CEILING;
use super::*;

/// Reposo del carrusel, y cuanto sube (`swingStopPosition`).
const REST: (f32, f32) = (-11.8, 1.88);
const START: (f32, f32) = (-4.8, -1407.2);
/// Subida, y medio segundo mas para abrir la sombrilla: hasta entonces es `State.Intro`.
const OPEN_AT: f32 = RISE_SECS + 0.5;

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

/// Desde que se va el tren: la cara reacciona, abre la boca y ahi nace el pinguino. A la vista del jugador (y con su
/// collider) queda en el cuadro 11 de su salto (`SwitchLayer`), y rueda (`StartMoving`) 0.4583 s despues.
const FACE_INTRO: f32 = 0.22 + 1.0;
pub(super) const IN_MOUTH: f32 = 11.0 / 24.0;
const LEAP: f32 = 11.0 / 24.0;
/// Lo que le queda al clip del salto cuando ya se ve; despues sigue el de rodar por el suelo.
const LEAP_CLIP: f32 = 8.0 / 24.0;
const PENGUIN_X: f32 = 42.2;
/// Altura exacta en que nace el pinguino en Steam (`trace_clown_20261204_001142_av.jsonl` f4110): su borde
/// superior queda bien debajo del columpio en `SEAT_TOP` (19.5), asi no golpea a quien pasa arriba.
const PENGUIN_SPAWN_Y: f32 = -75.89;
const PENGUIN_Y: f32 = -156.1;
pub(super) const PENGUIN_AT: (f32, f32) = (PENGUIN_X, PENGUIN_SPAWN_Y);
pub(super) const PENGUIN_R: f32 = 45.6;
/// Lo que tarda desde que decide atacar hasta que aparece la pelota (`ShootBullet`, cuadro 18 de 31 de su palmada). En
/// Steam la palmada entra ya por el cuadro 9.
const CLAP: f32 = 2.3;
const CLAP_FROM: f32 = 9.0 / 24.0;
const CLAP_BALL: f32 = 18.0 / 24.0;
const CLAP_CLIP: f32 = 31.0 / 24.0;
const BALL_WAIT: f32 = 0.3;
const BALL_Y: f32 = -8.7;
pub(super) const BALL_R: f32 = 26.98;
/// Punto del pinguino desde el que se mide el tiro (`transform.position`).
const AIM_Y: f32 = -85.0;

const EV_PENGUIN: u8 = 1; // a = `targetPosition`

pub(super) const PENGUIN_SPEC: MinionSpec = MinionSpec::circle(PENGUIN_R);

/// Que esta haciendo un pinguino (`ClownPiece::act`), con el reloj de esa animacion.
pub(super) const ACT_LEAP: u8 = 0;
pub(super) const ACT_ROLL: u8 = 1;
pub(super) const ACT_IDLE: u8 = 2;
pub(super) const ACT_CLAP: u8 = 3;

/// `rotation_cr`: la varilla parte de 40 grados y se endereza 0.001 mas en cada cuadro, hasta 10.
fn rod_angle(secs: f32) -> f32 {
    let k = secs.max(0.0) * 60.0;
    (40.0 - 0.0005 * k * (k - 1.0).max(0.0)).max(10.0)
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
        self.stage == SWING && self.t >= OPEN_AT
    }

    pub(super) fn step_swing(&mut self, dt: f32) {
        let k = Ease::InOutSine.apply((self.t / RISE_SECS).min(1.0));
        (self.x, self.y) = (START.0 + (REST.0 - START.0) * k, START.1 + (REST.1 - START.1) * k);
        self.script.advance(dt);
        while let Some(e) = self.script.pop_due() {
            self.spawn_penguin(e.a);
        }
    }

    /// `OnCoasterLeave`: la tanda que sigue, un pinguino cada 0.8 s.
    pub(super) fn send_penguins(&mut self, rng: &mut u32) {
        let waves = self.props().swing.waves;
        let wave = waves[self.waves.next(rng) as usize];
        self.script.clear();
        let mut born = FACE_INTRO;
        for goal in script::nums(wave) {
            self.script.push(born + IN_MOUTH, EV_PENGUIN, goal, 0.0);
            born += uwait(props::SWING_SPAWN_DELAY);
        }
        self.attack.hold(born);
    }

    pub(super) fn spawn_penguin(&mut self, goal: f32) {
        let (p, x, y) = (&self.props().swing, PENGUIN_X, PENGUIN_SPAWN_Y);
        let foe = Minion::spawn(&MinionSpec { x, y, hp: p.enemy_hp, ..PENGUIN_SPEC }, PENGUIN, (0.0, 0.0));
        let body = Proj { kind: 1, tag: PENGUIN, ..Proj::default() }; // no vuela: sigue `penguin_path`
        self.mobs.add(Mob { body, foe, goal: goal - 640.0 + PENGUIN_X, fuse: p.first_attack + CLAP, clap: 0.0 });
    }

    /// Los que ya nacieron pero siguen dentro de la boca, sin collider: el reloj de su salto.
    pub(super) fn in_mouth(&self) -> impl Iterator<Item = f32> {
        let left = self.script.ev[self.script.i as usize..self.script.n as usize].iter().map(|e| e.t - self.script.t);
        left.take_while(|t| *t < IN_MOUTH).filter(|_| self.stage == SWING).map(|t| IN_MOUTH - t)
    }

    /// Que animacion le toca a un pinguino y su reloj.
    pub(super) fn penguin_act(&self, m: &Mob) -> (u8, f32) {
        let (t, landed) = (m.foe.t, m.foe.t - self.penguin_path(m).duration());
        match () {
            _ if t < LEAP_CLIP => (ACT_LEAP, t + IN_MOUTH),
            _ if landed < 0.0 => (ACT_ROLL, t - LEAP_CLIP),
            _ if m.clap > 0.0 => (ACT_CLAP, m.clap),
            _ => (ACT_IDLE, landed),
        }
    }

    /// Salta del carrusel y rueda hasta su lugar.
    pub(super) fn penguin_path(&self, m: &Mob) -> Waypoints<3> {
        let roll = (m.goal - PENGUIN_X).abs() / self.props().swing.enemy_speed;
        let points = [(PENGUIN_X, PENGUIN_SPAWN_Y), (PENGUIN_X, PENGUIN_Y), (m.goal, PENGUIN_Y)];
        Waypoints::timed(&points, &[LEAP, roll], PathMode::Clamp)
    }

    /// `damageReceiver.enabled`: rodando no se le puede danar.
    pub(super) fn penguin_ready(&self, m: &Mob) -> bool {
        self.penguin_path(m).done(m.foe.t)
    }

    pub(super) fn step_penguin(&mut self, m: &mut Mob, player: (f32, f32), rng: &mut u32, dt: f32) {
        let path = self.penguin_path(m);
        let arrived = m.foe.follow(&path, dt);
        if self.train.engine_touches(m.foe.x, m.foe.y, PENGUIN_R, PENGUIN_R) {
            m.foe.alive = false; // el tren lo atropella
            return;
        }
        if !arrived {
            return;
        }
        m.fuse -= dt;
        m.clap = match m.clap + dt {
            _ if m.fuse <= CLAP_BALL - CLAP_FROM => CLAP_BALL - m.fuse,
            t if m.clap > 0.0 && t < CLAP_CLIP => t,
            _ => 0.0,
        };
        if m.fuse <= 0.0 {
            let (min, max) = self.props().swing.attack;
            m.fuse += rand_range(rng, min, max);
            let x = m.foe.x;
            let (ux, uy) = super::super::proj::unit_to(x - PENGUIN_X, AIM_Y, player.0, player.1);
            let (vx, vy) = (ux * props::BALL_SPEED, uy * props::BALL_SPEED);
            self.shots.add(Proj {
                kind: 1,
                tag: BALL,
                x,
                y: BALL_Y,
                vx,
                vy,
                r: BALL_R,
                t: -BALL_WAIT,
                ..Proj::default()
            });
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
        // `run` es lo que ha andado desde que salio; la varilla vuelve a empezar cuando el asiento da la vuelta
        let rod = move |run: f32, turn: f32| {
            let lapped = run < open * speed - 1.0;
            rod_angle(if lapped { (run - turn) / speed } else { open })
        };
        let front = self.seats.iter().map(move |s| {
            let turn = SEAT_LAST_X - FRONT_FIRST_X - SEAT_GAP * N_SEATS as f32;
            (s.x, s.y - SEAT_TOP, rod(s.x - FRONT_FIRST_X, turn), false)
        });
        let back = self.back_seats.iter().map(move |&(x, y)| (x, y, rod(BACK_FIRST_X - x, 0.0), true));
        front.chain(back).filter(|_| self.swing_open())
    }

    /// El asiento `i`, si se puede pisar.
    pub(super) fn seat(&self, i: usize) -> Option<MovingPlatform> {
        (self.swing_open() && self.seats[i].x <= SEAT_OFF_X).then_some(self.seats[i])
    }
}
