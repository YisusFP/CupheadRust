//! CircusPlatformingLevelCannon: tres bocas que disparan por turno contra los blancos de las tablas del pozo.
use super::*;

const X: f32 = 15185.0;
const Y: f32 = 259.0;
/// `health`: muere al bajar de 0. No es un AbstractPlatformingLevelEnemy: no quita el rango pacifista.
const HP: f32 = 65.0;
const SPEED: f32 = 805.0;
/// mainDelay 2.65 = 159 cuadros justos: con el deltaTime real de Steam el tiro siguiente llega a 160.8 filas de media
/// (160 a 162); se redondea a 161.
const DELAY: f32 = 2.655;
const START_X: f32 = 10877.0;
const END_X: f32 = 16354.0;
/// shootRoots, de arriba abajo.
const ROOTS: [(f32, f32); 3] = [(14981.0, 503.0), (14983.717, 263.115_5), (14980.67, 8.015_5)];
/// pinkString: 0 rosa, 1 verde, 2 naranja.
const COLORS: [u8; 8] = [2, 1, 0, 2, 0, 1, 0, 0];
/// Cajas de Cannon y Cannon1..3 (BasicDamageDealingObject y DamageReceiver), relativas al transform.
const BOXES: [(f32, f32, f32, f32); 4] = [
    (-1.038_085_9, -5.241_638, 43.225_586, 473.603_2),
    (-117.0, 242.0, 82.6, 34.865),
    (-117.0, 3.1, 82.6, 34.865),
    (-117.0, -252.0, 82.6, 34.865),
];
/// slide_off_cr.
const SLIDE_SPEED: f32 = 500.0;
const SLIDE_END: f32 = 1220.0;
const SHOOT_LEN: f32 = 0.25;
const EV_SHOOT: f32 = 0.083_33;

/// shoot_cr: WaitForSeconds(0.2), vuelta del while, espera entre tiros y espera a que el jugador vuelva.
const P_START: u8 = 0;
const P_LOOP: u8 = 1;
const P_DELAY: u8 = 2;
const P_FAR: u8 = 3;
const P_NEXT: u8 = 4;
const P_DEAD: u8 = 5;

/// Animator: Idle y Cannon<n>Shoot (Droop cuando muere).
pub const A_IDLE: u8 = 0;
pub const A_DROOP: u8 = 4;

#[derive(Clone, Copy)]
pub struct Cannon {
    pub y: f32,
    pub hp: f32,
    wait: UWait,
    phase: u8,
    idx: u8,
    back: bool,
    pink: u8,
    /// Parametro entero "Cannon" (0 = ninguno).
    param: u8,
    pub anim: u8,
    pub t: f32,
}

pub fn init(rng: &mut u32) -> Cannon {
    Cannon {
        y: Y,
        hp: HP,
        wait: UWait { t: 0.0, time: 0.2 },
        phase: P_START,
        back: util::rnd_bool(rng),
        idx: util::rnd_int(rng, 0, 3) as u8,
        pink: util::rnd_int(rng, 0, COLORS.len() as i32) as u8,
        param: 0,
        anim: A_IDLE,
        t: 0.0,
    }
}

impl Cannon {
    pub fn pos(&self) -> (f32, f32) {
        (X, self.y)
    }
    pub fn dead(&self) -> bool {
        self.phase == P_DEAD
    }
    /// slide_off_cr termino.
    pub fn gone(&self) -> bool {
        self.y >= SLIDE_END
    }
    pub fn boxes(&self) -> [(f32, f32, f32, f32); 4] {
        BOXES.map(|b| (X + b.0, self.y + b.1, b.2, b.3))
    }
}

/// OnDamageTaken. slide_off_cr da su primer paso ahi mismo y el segundo en el WaitForFixedUpdate de ese cuadro. Las
/// balas de Rust pegan al empezar el tick, que es el final del cuadro anterior de Steam: van los dos aqui.
/// Devuelve si acaba de morir.
pub fn damage(c: &mut Cannon, dmg: f32, sfx: &mut u32) -> bool {
    c.hp -= dmg;
    let dies = c.hp < 0.0 && !c.dead();
    if dies {
        c.phase = P_DEAD;
        c.y += 2.0 * SLIDE_SPEED / 60.0;
        c.anim = A_DROOP;
        c.t = 0.0;
        *sfx |= SFX_CANNON_DROOP;
    }
    dies
}

pub fn fixed(c: &mut Cannon, dt: f32) {
    if c.dead() && c.y < SLIDE_END {
        c.y += SLIDE_SPEED * dt;
    }
}

pub fn update(c: &mut Cannon, shots: &mut [Shot; shots::MAX], rng: &mut u32, sfx: &mut u32, px: f32, dt: f32) {
    if c.dead() {
        c.t += dt;
        return;
    }
    match c.phase {
        P_START if c.wait.poll(dt) => c.phase = P_LOOP,
        P_DELAY if c.wait.poll(dt) => c.phase = if px > END_X { P_FAR } else { P_NEXT },
        P_FAR if px <= END_X => c.phase = P_NEXT,
        P_NEXT => c.phase = P_LOOP, // yield return null
        _ => {}
    }
    if c.phase == P_LOOP && px >= START_X {
        c.param = c.idx + 1;
        c.wait = UWait::start(DELAY, dt);
        c.phase = P_DELAY;
    }
    // Animator
    if c.anim == A_IDLE {
        c.t += dt;
        if c.param != 0 {
            c.anim = c.param;
            c.t = 0.0;
            *sfx |= SFX_CANNON_SHOOT;
        }
        return;
    }
    let t0 = c.t;
    c.t += dt;
    if crossed(t0, c.t, EV_SHOOT) {
        shoot(c, shots, rng);
    }
    if c.t >= SHOOT_LEN - EPS {
        c.anim = A_IDLE;
        c.t = 0.0;
    }
}

fn shoot(c: &mut Cannon, shots: &mut [Shot; shots::MAX], rng: &mut u32) {
    let color = COLORS[c.pink as usize];
    // SetColor: Random.Range(0, 2) elige el dibujo A o B
    let var = color | (util::rnd_int(rng, 0, 2) as u8) << 4;
    shots::spawn(shots, shots::K_CANNON, var, color == 0, ROOTS[c.idx as usize], (-SPEED, 0.0));
    c.pink = (c.pink + 1) % COLORS.len() as u8;
    c.idx = if c.back { (c.idx + 2) % 3 } else { (c.idx + 1) % 3 };
    c.param = 0;
}
