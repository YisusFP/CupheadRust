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
const SEAT_HALF_W: f32 = 73.5;
/// Tapa del asiento respecto de su punto.
const SEAT_TOP: f32 = 19.5;
/// Donde da la vuelta (`end2`), y donde se apaga su collider antes de llegar.
const SEAT_LAST_X: f32 = 1446.0;
const SEAT_OFF_X: f32 = 685.0;
/// En los lados cuelga a 100 px y en el centro baja a 0.
const SEAT_HIGH: f32 = 100.0;
const SEAT_CENTER: (f32, f32) = (-675.0, 450.0);

/// Desde que se va el tren hasta que cae el primer pinguino, su caida, y donde toca el suelo.
const FACE_INTRO: f32 = 1.47;
const LEAP: f32 = 0.65;
const PENGUIN_X: f32 = 42.2;
/// Altura exacta en que nace el pinguino en Steam (`trace_clown_20261204_001142_av.jsonl` f4110): su borde
/// superior queda bien debajo del columpio en `SEAT_TOP` (19.5), asi no golpea a quien pasa arriba.
const PENGUIN_SPAWN_Y: f32 = -75.89;
const PENGUIN_Y: f32 = -156.1;
pub(super) const PENGUIN_R: f32 = 45.6;
/// Lo que tarda la palmada desde que decide atacar hasta que aparece la pelota.
const CLAP: f32 = 2.3;
const BALL_WAIT: f32 = 0.3;
const BALL_Y: f32 = -8.7;
pub(super) const BALL_R: f32 = 26.98;
/// Punto del pinguino desde el que se mide el tiro (`transform.position`).
const AIM_Y: f32 = -85.0;

const EV_PENGUIN: u8 = 1; // a = `targetPosition`

pub(super) const PENGUIN_SPEC: MinionSpec = MinionSpec::circle(PENGUIN_R);

impl ClownState {
    pub(super) fn enter_swing(&mut self) {
        ((self.x, self.y), self.scale) = (START, 1.0);
        for (i, s) in self.seats.iter_mut().enumerate() {
            *s = MovingPlatform::new(-1021.0 + SEAT_GAP * i as f32, CEILING + SEAT_TOP, SEAT_HALF_W);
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
        for (i, goal) in script::nums(wave).enumerate() {
            self.script.push(FACE_INTRO + uwait(props::SWING_SPAWN_DELAY) * i as f32, EV_PENGUIN, goal, 0.0);
        }
    }

    pub(super) fn spawn_penguin(&mut self, goal: f32) {
        let (p, x, y) = (&self.props().swing, PENGUIN_X, PENGUIN_SPAWN_Y);
        let foe = Minion::spawn(&MinionSpec { x, y, hp: p.enemy_hp, ..PENGUIN_SPEC }, PENGUIN, (0.0, 0.0));
        let body = Proj { kind: 1, tag: PENGUIN, ..Proj::default() }; // no vuela: sigue `penguin_path`
        self.mobs.add(Mob { body, foe, goal: goal - 640.0 + PENGUIN_X, fuse: p.first_attack + CLAP });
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
        let speed = self.props().swing.speed;
        // al abrirse caen del techo tres veces mas rapido
        let fall = if self.t < OPEN_AT + CEILING / 150.0 { 150.0 } else { 50.0 };
        for s in &mut self.seats {
            if s.x >= SEAT_LAST_X {
                s.move_to(s.x - SEAT_GAP * N_SEATS as f32, SEAT_HIGH + SEAT_TOP, 0.0, Ease::Linear);
            }
            let low = s.x >= SEAT_CENTER.0 && s.x <= SEAT_CENTER.1;
            let end = SEAT_TOP + if low { 0.0 } else { SEAT_HIGH };
            let y = s.y + (end - s.y).clamp(-fall * dt, fall * dt);
            s.move_to(s.x + speed * dt, y, dt, Ease::Linear);
            s.step(dt);
        }
    }

    /// El asiento `i`, si se puede pisar.
    pub(super) fn seat(&self, i: usize) -> Option<MovingPlatform> {
        (self.swing_open() && self.seats[i].x <= SEAT_OFF_X).then_some(self.seats[i])
    }
}
