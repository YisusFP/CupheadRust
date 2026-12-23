//! Actos 3 y 4 (`SallyStagePlayLevelAngel.cs` y `...FianceDeity.cs`): la diosa con meteoros, olas y rayos (mas el novio
//! titere si cayo el candelabro), y el angel final que cruza el cielo mientras el publico lanza rosas.
use super::props::{Props, ROSE_PINK, ROSE_SPAWNS};
use super::shots;
use super::*;
use crate::levels::platform::Ease;
use crate::math::cosf;

pub const OFF: u8 = 0;
pub const INTRO: u8 = 1;
pub const FIGHT: u8 = 2;
/// Acto 4: sube, baja y cruza de lado a lado.
pub const FINALE: u8 = 3;

const HOME: (f32, f32) = (-353.0, 147.0);
pub const HUSBAND: (f32, f32) = (-419.0, -45.0);

#[repr(C)]
#[derive(Clone, Copy)]
pub struct Angel {
    pub phase: u8,
    pub x: f32,
    pub y: f32,
    /// Segundos desde que empezo la fase.
    pub t: f32,
    /// Novio titere (`FianceDeity`): presente, posicion y vida extra.
    pub husband: bool,
    pub husband_x: f32,
    pub deity_hp: f32,
    /// Bajo cero el titere esta atacando.
    pub husband_wait: f32,
    /// Ataque en curso: 0 reposo, `L`, `M` o `T`.
    pub attack: u8,
    /// Segundos desde que empezo el ataque o, en reposo, desde que termino.
    pub attack_t: f32,
    /// Letrero del ataque que viene, cuanto ha bajado y lo que le falta para subir.
    pub sign: u8,
    pub sign_drop: f32,
    sign_hold: f32,
    idle_t: f32,
    wait: f32,
    string: u8,
    letter: u8,
    count_i: u8,
    bolts: u8,
    bolt_i: u8,
    meteor_i: u8,
    step: f32,
    rose_wait: f32,
    rose_i: u8,
    roses: u8,
    pink: u8,
    rise_from: f32,
    brolly: bool,
    attacked: bool,
}

fn in_out_bounce(t: f32) -> f32 {
    if t < 0.5 {
        (1.0 - Ease::OutBounce.apply(1.0 - 2.0 * t)) * 0.5
    } else {
        Ease::OutBounce.apply(2.0 * t - 1.0) * 0.5 + 0.5
    }
}

impl Angel {
    pub fn new(props: &Props, rng: &mut u32) -> Self {
        let mut pick = |n: usize| rand_int(rng, 0, n as i32) as u8;
        let string = pick(2);
        let list = props.angel_attacks[string as usize];
        // empieza en la primera `M` de la cadena
        let mut at = pick(list.len()) as usize;
        while list[at % list.len()] != b'M' {
            at += 1;
        }
        Angel {
            phase: OFF,
            x: HOME.0,
            y: 824.0,
            t: 0.0,
            husband: false,
            husband_x: -1035.0,
            deity_hp: props.deity_hp,
            husband_wait: 0.0,
            attack: 0,
            attack_t: 1.0,
            sign: 0,
            sign_drop: 0.0,
            sign_hold: 0.0,
            idle_t: 0.0,
            wait: 0.0,
            string,
            letter: ((at + list.len() - 1) % list.len()) as u8,
            count_i: pick(props.bolt_counts.len()),
            bolts: 0,
            bolt_i: pick(props.bolt_spawns.len()),
            meteor_i: pick(props.meteor_spawns.len()),
            step: 0.0,
            rose_wait: 0.0,
            rose_i: pick(ROSE_SPAWNS.len()),
            roses: 0,
            pink: pick(ROSE_PINK.len()),
            rise_from: HOME.1,
            brolly: false,
            attacked: false,
        }
    }

    pub fn start(&mut self, secret: bool) {
        (self.phase, self.t, self.husband) = (INTRO, 0.0, secret);
    }

    /// El cuerpo se puede golpear desde que entra hasta el final.
    pub fn present(&self) -> bool {
        self.phase != OFF
    }

    /// `sign_slide_cr`: baja 100 en 0.1 s, espera 1 s y sube igual.
    fn step_sign(&mut self, dt: f32) {
        let goal = if self.sign_hold > 0.0 { 100.0 } else { 0.0 };
        self.sign_hold -= dt;
        self.sign_drop += (goal - self.sign_drop).clamp(-1000.0 * dt, 1000.0 * dt);
    }

    pub fn husband_boxes(&self) -> [Option<Part>; 3] {
        let at = |dx: f32, dy: f32, hw, hh| {
            self.husband.then(|| Part::boxed(HitRole::Both, self.husband_x + dx, HUSBAND.1 + dy, hw, hh))
        };
        // triangulo del `PolygonCollider2D` en tres franjas
        [at(-27.5, -112.0, 218.5, 51.0), at(-75.5, -10.0, 130.5, 51.0), at(-123.5, 91.5, 43.5, 50.5)]
    }

    pub fn body(&self) -> Option<Part> {
        let (dx, dy, hw, hh) =
            if self.phase == FINALE { (18.4, -57.0, 64.3, 87.8) } else { (16.9, -19.6, 54.7, 181.65) };
        self.present().then(|| Part::boxed(HitRole::Both, self.x + dx, self.y + dy, hw, hh))
    }
}

impl SallyState {
    /// `OnPhase4`: el novio cae, el angel sube y los meteoros se van.
    pub(super) fn start_finale(&mut self) {
        let a = &mut self.angel;
        if a.phase == OFF {
            a.start(self.secret);
        }
        (a.phase, a.t, a.attack, a.rise_from, a.husband) = (FINALE, 0.0, 0, a.y, false);
        a.sign_hold = 0.0;
    }

    pub(super) fn step_angel(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        let p = self.props();
        self.angel.step_sign(dt);
        match self.angel.phase {
            INTRO => {
                let a = &mut self.angel;
                a.t += dt;
                a.y = 824.0 + (HOME.1 - 824.0) * in_out_bounce((a.t / 3.0).min(1.0));
                if a.husband {
                    a.husband_x = -1035.0 + (HUSBAND.0 + 1035.0) * in_out_bounce((a.t / 3.5).min(1.0));
                }
                if a.t >= 3.0 && (!a.husband || a.t >= 3.5) {
                    (a.phase, a.y) = (FIGHT, HOME.1);
                    // el primer ataque sale 284 cuadros despues de aparecer
                    a.wait = 284.0 / 60.0 - a.t;
                    a.idle_t = 0.0;
                    // el primer letrero sale al llegar y aguanta hasta que se vuelve a pedir
                    (a.sign, a.sign_hold) = (b'M', 2.1);
                    a.husband_wait = rand_range(&mut state.rng, p.deity_delay.0, p.deity_delay.1);
                }
            }
            FIGHT => {
                self.step_husband(state, p, dt);
                self.step_attack(state, player, p, dt);
            }
            FINALE => self.step_finale(state, player, p, dt),
            _ => {}
        }
    }

    /// Espera, levanta el titere (30 cuadros), suelta al querubin y vuelve.
    fn step_husband(&mut self, state: &mut GameState, p: &Props, dt: f32) {
        let a = &mut self.angel;
        if !a.husband {
            return;
        }
        let before = a.husband_wait;
        a.husband_wait -= dt;
        if before > -0.5 && a.husband_wait <= -0.5 {
            shots::cherub(&mut self.shots, p);
        }
        if a.husband_wait <= -1.25 {
            a.husband_wait = rand_range(&mut state.rng, p.deity_delay.0, p.deity_delay.1);
        }
    }

    fn step_attack(&mut self, state: &mut GameState, player: (f32, f32), p: &Props, dt: f32) {
        let a = &mut self.angel;
        a.step -= dt;
        a.attack_t += dt;
        match a.attack {
            0 => {
                if a.attacked && a.wait >= 0.0 && a.wait < dt {
                    let list = p.angel_attacks[a.string as usize];
                    (a.sign, a.sign_hold) = (list[(a.letter as usize + 1) % list.len()], 1.1);
                }
                a.wait -= dt;
                a.idle_t += dt;
                // arranca en el limite del reposo (80 cuadros) una vez cumplida la pausa
                let frame = (a.idle_t * 60.0 + 0.5) as u32;
                if a.wait <= 0.0 && (!a.attacked || frame % 80 == 0) {
                    a.attacked = true;
                    let list = p.angel_attacks[a.string as usize];
                    a.letter = (a.letter + 1) % list.len() as u8;
                    a.attack = list[a.letter as usize];
                    a.step = 0.0;
                    a.attack_t = 0.0;
                    match a.attack {
                        b'L' => a.bolts = p.bolt_counts[a.count_i as usize] - b'0',
                        b'M' => self.spawn_meteor(p),
                        _ => shots::wave(&mut self.shots, p),
                    }
                    if self.angel.attack == b'M' {
                        self.angel.step = 20.0 / 60.0;
                    }
                }
            }
            b'L' if a.step <= 0.0 => {
                if a.bolts > 0 {
                    a.bolts -= 1;
                    let x = -640.0 + p.bolt_spawns[a.bolt_i as usize % p.bolt_spawns.len()];
                    a.bolt_i = (a.bolt_i + 1) % p.bolt_spawns.len() as u8;
                    a.step = rand_range(&mut state.rng, p.bolt_delay.0, p.bolt_delay.1);
                    shots::bolt(&mut self.shots, x, player, p);
                } else {
                    a.count_i = (a.count_i + 1) % p.bolt_counts.len() as u8;
                    let pause = rand_range(&mut state.rng, p.attack_delay.0, p.attack_delay.1);
                    self.rest(pause);
                }
            }
            b'M' if a.step <= 0.0 => {
                let pause = rand_range(&mut state.rng, p.attack_delay.0, p.attack_delay.1);
                self.rest(pause);
            }
            b'T' => {
                if self.has(shots::WAVE) {
                    self.angel.step = 26.0 / 60.0;
                } else if self.angel.step <= 0.0 {
                    self.rest(0.0);
                }
            }
            _ => {}
        }
    }

    fn rest(&mut self, pause: f32) {
        let a = &mut self.angel;
        (a.attack, a.attack_t, a.wait, a.idle_t) = (0, 0.0, pause, 0.0);
    }

    fn spawn_meteor(&mut self, p: &Props) {
        let n = p.meteor_spawns.len() as u8;
        for _ in 0..n {
            let spawn = p.meteor_spawns[(self.angel.meteor_i % n) as usize];
            let taken = |o: &Proj| o.kind != 0 && o.tag == shots::METEOR && o.bounces < 2 && o.r == spawn;
            self.angel.meteor_i = (self.angel.meteor_i + 1) % n;
            if !self.shots.active().iter().any(taken) {
                shots::meteor(&mut self.shots, spawn, p);
                return;
            }
        }
    }

    fn step_finale(&mut self, state: &mut GameState, player: (f32, f32), p: &Props, dt: f32) {
        let a = &mut self.angel;
        a.t += dt;
        // .5 s quieto, 2.5 s de subida, 1 s fuera, 1 s de bajada y a cruzar
        if a.t < 4.0 {
            a.y = a.rise_from + (860.0 - a.rise_from) * ((a.t - 0.5) / 2.5).clamp(0.0, 1.0);
            return;
        }
        if a.t < 5.0 {
            (a.x, a.y) = (-503.0, 860.0 - 571.0 * (a.t - 4.0));
            return;
        }
        a.y = 289.0;
        let legs = (a.t - 5.0) / 3.5;
        let leg = legs as u32;
        let k = 0.5 - 0.5 * cosf(core::f32::consts::PI * (legs - leg as f32));
        a.x = if leg % 2 == 0 { -503.0 + 1006.0 * k } else { 503.0 - 1006.0 * k };
        if !a.brolly {
            a.brolly = true;
            let side = if rand_int(&mut state.rng, 0, 2) == 0 { -140.0 } else { 140.0 };
            shots::brolly(&mut self.shots, side);
        }
        a.rose_wait -= dt;
        if a.rose_wait <= 0.0 {
            a.rose_wait = rand_range(&mut state.rng, p.rose_delay.0, p.rose_delay.1);
            if a.roses == 0 {
                a.roses = rand_int(&mut state.rng, 4, 7) as u8 + 1;
            }
            a.roses -= 1;
            // la ultima de cada tanda apunta al jugador (el C# suma -640 tambien a su x)
            let x = if a.roses == 0 { player.0 } else { ROSE_SPAWNS[a.rose_i as usize % ROSE_SPAWNS.len()] };
            a.rose_i = (a.rose_i + 1) % ROSE_SPAWNS.len() as u8;
            a.pink = (a.pink + 1) % ROSE_PINK.len() as u8;
            let side = if rand_int(&mut state.rng, 0, 2) == 0 { -1.0 } else { 1.0 };
            shots::rose(&mut self.shots, x, side, a.pink as usize);
        }
    }
}
