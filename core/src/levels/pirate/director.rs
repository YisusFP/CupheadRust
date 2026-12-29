//! `PirateLevel.piratePattern_cr`: elige el patron y espera a que termine, como maquina de estados.
//!
//! `wait` son cuadros hasta el proximo paso. Los tiempos salen de Steam (223312/223119): primer disparo en f281
//! (espera 60 + startDelay 120 + "D:1" 61 + shotDelay 40) y 40 cuadros entre tiros con shotDelay 0.65.
use super::*;

pub(super) const PICK: u8 = 0;
pub(super) const GUN_TOKEN: u8 = 1;
pub(super) const GUN_FIRE: u8 = 2;
pub(super) const SQUID_SPAWN: u8 = 3;
pub(super) const SQUID_WATCH: u8 = 4;
pub(super) const SHARK_SPAWN: u8 = 5;
pub(super) const SHARK_WATCH: u8 = 6;
pub(super) const SCOPE_IN: u8 = 7;
pub(super) const DOG_SPAWN: u8 = 8;
pub(super) const DOG_END: u8 = 9;
pub(super) const STOPPED: u8 = 10;

/// `WHISTLE_ANIM_TIME`.
const WHISTLE: f32 = 1.5;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub(super) struct Director {
    pub step: u8,
    pub wait: u16,
    /// Indice del estado de vida (`Props::states`).
    pub state: u8,
    pub(super) list: u8,
    pub(super) at: u8,
    /// Estado cuyas propiedades capturo el patron en curso.
    pub held: u8,
    pub(super) pattern: u8,
    token: u8,
    left: u8,
}

/// `KeyValue.ListFromString`: los trozos que no son "clave:numero" se descartan ("P3" o "D:1. P:2").
pub(super) fn token(pattern: &str, i: usize) -> Option<(bool, f32)> {
    pattern
        .split(',')
        .filter_map(|t| {
            let (key, value) = t.split_once(':')?;
            Some((key.trim() == "P", value.trim().parse::<f32>().ok()?))
        })
        .nth(i)
}

impl Director {
    pub fn new(props: &Props, rng: &mut u32) -> Self {
        let mut d = Director { step: PICK, wait: frames(1.0), ..Director::default() };
        d.enter_state(props, 0, rng);
        d
    }

    /// Constructor de `AbstractLevelState`: lista al azar y lugar al azar (`NextPattern` avanza antes de leer).
    pub fn enter_state(&mut self, props: &Props, state: u8, rng: &mut u32) {
        let lists = props.states[state as usize].lists;
        self.state = state;
        self.list = rand_int(rng, 0, lists.len() as i32) as u8;
        let len = lists.get(self.list as usize).map_or(0, |l| l.len());
        self.at = rand_int(rng, 0, len as i32) as u8;
    }

    fn next_pattern(&mut self, props: &Props) -> u8 {
        let Some(list) = props.states[self.state as usize].lists.get(self.list as usize) else { return 0 };
        self.at = if (self.at as usize + 1) < list.len() { self.at + 1 } else { 0 };
        list.get(self.at as usize).copied().unwrap_or(0)
    }

    /// Lo que sigue despues de la pistola, para cargarlo a tiempo: b'Q' pulpo, b'H' tiburon, b'D' perros, b'B' barco,
    /// 0 si no se sabe. Durante el silbido y la visita es la criatura en curso.
    pub fn coming(&self, props: &Props) -> u8 {
        match self.step {
            SQUID_SPAWN | SQUID_WATCH => return b'Q',
            SHARK_SPAWN | SHARK_WATCH => return b'H',
            SCOPE_IN | DOG_SPAWN | DOG_END => return b'D',
            STOPPED => return 0,
            _ => {}
        }
        let Some(list) = props.states[self.state as usize].lists.get(self.list as usize) else { return 0 };
        let next = (1..=list.len()).map(|i| list[(self.at as usize + i) % list.len()]);
        next.into_iter().find(|&p| p != b'P').unwrap_or(0)
    }

    fn then(&mut self, step: u8, wait: u16) {
        (self.step, self.wait) = (step, wait);
    }
}

impl PirateState {
    pub(super) fn step_director(&mut self, rng: &mut u32) {
        if self.dir.step == STOPPED {
            return;
        }
        if self.dir.wait > 0 {
            self.dir.wait -= 1;
            if self.dir.wait > 0 {
                return;
            }
        }
        let props = self.props();
        match self.dir.step {
            PICK => self.pick(rng),
            GUN_TOKEN => {
                let gun = &props.states[self.dir.held as usize].gun;
                let tok = token(gun.patterns[self.dir.pattern as usize], self.dir.token as usize);
                match tok {
                    None => {
                        self.gunner.end_gun();
                        self.dir.then(PICK, frames(gun.end_delay) + 1);
                    }
                    Some((true, n)) if n > 0.0 => {
                        self.dir.left = n as u8;
                        self.dir.then(GUN_FIRE, frames(gun.shot_delay) + 1);
                    }
                    Some((is_p, v)) => {
                        self.dir.token += 1;
                        self.dir.then(GUN_TOKEN, if is_p { 1 } else { frames(v) + 1 });
                    }
                }
            }
            GUN_FIRE => {
                self.gunner.fire_gun();
                self.dir.left = self.dir.left.saturating_sub(1);
                if self.dir.left > 0 {
                    self.dir.then(GUN_FIRE, frames(props.states[self.dir.held as usize].gun.shot_delay) + 1);
                } else {
                    self.dir.token += 1;
                    self.dir.then(GUN_TOKEN, 1);
                }
            }
            SQUID_SPAWN => {
                self.squid = Squid::spawn(&props.squid, rng);
                self.dir.then(SQUID_WATCH, 1);
            }
            SQUID_WATCH if !self.squid.attacking_or_entering() => {
                self.dir.then(PICK, frames(props.squid.end_delay) + 1);
            }
            SHARK_SPAWN => {
                self.shark = Shark::spawn(&props.shark);
                self.dir.then(SHARK_WATCH, 1);
            }
            SHARK_WATCH if self.shark.gone() => self.dir.then(PICK, frames(props.shark.end_delay) + 1),
            SCOPE_IN => {
                self.scope_t = 1;
                self.dir.left = props.dog.count;
                self.dir.then(DOG_SPAWN, frames(props.dog.start_delay) + 1);
            }
            DOG_SPAWN => {
                self.spawn_dog();
                self.dir.left = self.dir.left.saturating_sub(1);
                let delay = frames(rand_range(rng, props.dog.delay.0, props.dog.delay.1)) + 1;
                self.dir.then(if self.dir.left > 0 { DOG_SPAWN } else { DOG_END }, delay);
            }
            DOG_END => self.dir.then(PICK, frames(props.dog.end_delay) + 1),
            _ => {}
        }
    }

    fn pick(&mut self, rng: &mut u32) {
        let props = self.props();
        match self.dir.next_pattern(props) {
            b'P' => {
                let gun = &props.states[self.dir.state as usize].gun;
                self.dir.held = self.dir.state;
                self.dir.pattern = rand_int(rng, 0, gun.patterns.len() as i32) as u8;
                self.dir.token = 0;
                self.gunner.start_gun(rand_int(rng, 0, gun.shots.len() as i32) as u8);
                self.dir.then(GUN_TOKEN, frames(gun.start_delay));
            }
            b'Q' => {
                self.gunner.whistle(1);
                self.dir.then(SQUID_SPAWN, frames(WHISTLE) + frames(props.squid.start_delay));
            }
            b'H' => {
                self.gunner.whistle(3);
                self.dir.then(SHARK_SPAWN, frames(WHISTLE) + frames(props.shark.start_delay));
            }
            b'D' => {
                self.gunner.whistle(2);
                self.dir.then(SCOPE_IN, frames(WHISTLE));
            }
            b'B' => {
                self.start_boat();
                self.dir.then(STOPPED, 0);
            }
            // Simple al empezar: estados sin patrones; la corrutina vuelve a probar en el cuadro siguiente.
            _ => self.dir.then(PICK, 1),
        }
    }
}
