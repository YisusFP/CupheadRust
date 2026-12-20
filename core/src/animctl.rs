// Motor generico de AnimatorController de Unity (sin asignaciones; sin_std). Consume las tablas que genera
// tools/gen_animator.py: estados con clip, transiciones por parametros (triggers, bools e ints), Has Exit Time,
// Any State y eventos de animacion. Un nivel nuevo solo escribe su logica; las transiciones salen del .controller.

/// Condicion de una transicion: modos de Unity 1 If (bool/trigger activo), 2 IfNot, 3 Greater, 4 Less (ints), 6 Equals, 7 NotEqual.
#[derive(Clone, Copy)]
pub struct Cond {
    pub p: u8,
    pub mode: u8,
    pub v: f32,
}

#[derive(Clone, Copy)]
pub struct Tr {
    pub to: u8,
    pub has_exit: bool,
    /// tiempo normalizado del clip en que se puede salir (1.0 = al terminar)
    pub exit: f32,
    pub self_ok: bool,
    pub conds: &'static [Cond],
}

#[derive(Clone, Copy)]
pub struct Ev {
    pub t: f32,
    pub id: u8,
}

#[derive(Clone, Copy)]
pub struct State {
    pub len: f32,
    pub looped: bool,
    pub speed: f32,
    pub trans: &'static [Tr],
    pub events: &'static [Ev],
}

pub struct AnimTable {
    pub default: u8,
    pub any: &'static [Tr],
    pub states: &'static [State],
}

fn start_events(table: &AnimTable, state: u8) -> u64 {
    let mut m = 0u64;
    for e in table.states[state as usize].events {
        if e.t <= 0.0 {
            m |= 1 << e.id;
        }
    }
    m
}

/// Estado de un Animator: estado actual, tiempo en el estado, parametros y contador de cambios.
#[derive(Clone, Copy, Debug)]
pub struct Animator {
    pub state: u8,
    pub t: f32,
    /// bits de parametros bool
    pub bools: u32,
    /// triggers pendientes (se consumen al usarse en una transicion)
    pub triggers: u32,
    /// parametros int (indice de parametro < 8)
    pub ints: [i16; 8],
    /// sube en cada cambio de estado (para detectar reinicios del mismo estado)
    pub seq: u8,
    /// recien entro al estado: sus eventos de t = 0 aun no se dispararon
    fresh: bool,
    /// Una sola transicion por `step`, como el Animator de Unity (el estado nuevo evalua sus transiciones
    /// en la siguiente actualizacion). Apagado por defecto: los jefes ya validados encadenan.
    pub one_transition: bool,
    /// Has Exit Time con exitTime < 1 en un clip con bucle: Unity solo sale al cruzar `n + exitTime` en este paso (no
    /// en cualquier punto posterior de la vuelta). Woodpecker Attack -> Moving_Up (exit 0): isAttacking baja en la
    /// vuelta 2.4 y el cambio llega al pasar por 3.0 (Steam 144823 f909 -> f920). Apagado por defecto: los jefes ya
    /// validados usan la regla anterior.
    pub exit_cross: bool,
}

impl Animator {
    pub const fn new(table: &AnimTable) -> Self {
        Animator {
            state: table.default,
            t: 0.0,
            bools: 0,
            triggers: 0,
            ints: [0; 8],
            seq: 0,
            fresh: true,
            one_transition: false,
            exit_cross: false,
        }
    }

    /// Animator.Play("Estado"): salta al estado desde el inicio.
    pub fn play(&mut self, s: u8) {
        self.state = s;
        self.t = 0.0;
        self.seq = self.seq.wrapping_add(1);
        self.fresh = true;
    }

    pub fn set_trigger(&mut self, p: u8) {
        self.triggers |= 1 << p;
    }

    pub fn reset_trigger(&mut self, p: u8) {
        self.triggers &= !(1 << p);
    }

    pub fn set_bool(&mut self, p: u8, v: bool) {
        if v {
            self.bools |= 1 << p;
        } else {
            self.bools &= !(1 << p);
        }
    }

    pub fn set_int(&mut self, p: u8, v: i16) {
        if (p as usize) < self.ints.len() {
            self.ints[p as usize] = v;
        }
    }

    fn int(&self, p: u8) -> i16 {
        self.ints.get(p as usize).copied().unwrap_or(0)
    }

    fn active(&self, p: u8) -> bool {
        (self.bools | self.triggers) & (1 << p) != 0
    }

    fn conds_ok(&self, tr: &Tr) -> bool {
        tr.conds.iter().all(|c| match c.mode {
            1 => self.active(c.p),
            2 => !self.active(c.p),
            3 => (self.int(c.p) as f32) > c.v,
            4 => (self.int(c.p) as f32) < c.v,
            6 => (self.int(c.p) as f32) == c.v,
            7 => (self.int(c.p) as f32) != c.v,
            _ => false, // float: ningun controller del juego lo usa
        })
    }

    fn take(&mut self, tr: &Tr, overshoot: f32) {
        for c in tr.conds {
            if c.mode == 1 {
                self.triggers &= !(1 << c.p); // solo los triggers se consumen; los bools/ints quedan
            }
        }
        self.state = tr.to;
        self.t = overshoot;
        self.seq = self.seq.wrapping_add(1);
    }

    /// Avanza `dt`. Devuelve los eventos de animacion disparados (bit = id de evento, maximo 64).
    pub fn step(&mut self, table: &AnimTable, dt: f32) -> u64 {
        let mut fired = 0u64;
        let mut dt = dt;
        if self.fresh {
            fired |= start_events(table, self.state);
            self.fresh = false;
        }
        for _ in 0..8 {
            let st = &table.states[self.state as usize];
            // Un estado sin clip (Motion None) dura 1 s en Unity y se repite: Has Exit Time espera el final de
            // esa vuelta (Flower Main_Vine Off -> Main_Vine_Intro: el polen de la fase 2 sale 15-55 cuadros tarde).
            let (len, looped) = if st.len > 0.0 { (st.len, st.looped) } else { (1.0, true) };
            let (t0, t1) = (self.t, self.t + dt * st.speed);
            let looping = looped;
            let (k0, k1) = if looping { ((t0 / len) as i32, (t1 / len) as i32) } else { (0, 0) };
            let norm = if len > 0.0 { t1 / len } else { 1.0 };
            // Has Exit Time: en clips con bucle se cumple en cada vuelta (fraccion >= exit o al cruzar el final)
            let crossed = looping && k1 > k0;
            let exit_ok = |exit: f32| -> bool {
                if norm < exit {
                    return false;
                }
                if !looping || norm < 1.0 {
                    return true;
                }
                let frac = norm - (norm as i32) as f32;
                frac >= exit || (crossed && exit >= 1.0)
            };
            // Any State primero, luego las del estado (prioridad de Unity)
            let mut chosen: Option<(Tr, f32)> = None;
            for tr in table.any {
                if !tr.conds.is_empty()
                    && self.conds_ok(tr)
                    && (tr.self_ok || tr.to != self.state)
                    && (!tr.has_exit || exit_ok(tr.exit))
                {
                    chosen = Some((*tr, 0.0));
                    break;
                }
            }
            // Unity mira si el punto de salida `n + exit` quedo entre el tiempo anterior y el actual. Con un paso
            // mayor que la ventana [exit, 1) (Dash_Hold: 5 cuadros por vuelta, exit 0.9) la fraccion salta de 0.85
            // a 0.05 y `frac >= exit` nunca se cumple: devuelve el tiempo arrastrado desde ese punto.
            let skipped_exit = |exit: f32| -> Option<f32> {
                if !looping || exit >= 1.0 || t1 <= t0 {
                    return None;
                }
                let n = crate::math::floorf(t1 / len - exit);
                let point = (n + exit) * len;
                (point > t0 && point <= t1).then_some(t1 - point)
            };
            if chosen.is_none() {
                for tr in st.trans {
                    if !self.conds_ok(tr) {
                        continue;
                    }
                    if self.exit_cross && tr.has_exit && looping && tr.exit < 1.0 {
                        let n = crate::math::floorf(t1 / len - tr.exit);
                        let point = (n + tr.exit) * len;
                        if point > t0 && point <= t1 {
                            chosen = Some((*tr, t1 - point));
                            break;
                        }
                        continue;
                    }
                    let skipped = if tr.has_exit && !exit_ok(tr.exit) { skipped_exit(tr.exit) } else { None };
                    if tr.has_exit && !exit_ok(tr.exit) && skipped.is_none() {
                        continue;
                    }
                    let carry = if let Some(c) = skipped {
                        c
                    } else if tr.has_exit {
                        if looping && tr.exit >= 1.0 {
                            // Union sale al terminar la vuelta: el tiempo arrastrado es solo el
                            // sobrepaso del limite (t puede llevar varias vueltas acumuladas).
                            let lap = (t1 / len) as i32 as f32;
                            (t1 - lap * len).max(0.0)
                        } else {
                            (t1 - tr.exit * len).max(0.0)
                        }
                    } else {
                        0.0
                    };
                    chosen = Some((*tr, carry));
                    break;
                }
            }
            // Si sale por Exit Time antes de volver a t=0 del bucle, los eventos en el punto de salida
            // (o de la vuelta siguiente) ya pertenecen al nuevo estado y no deben re-dispararse.
            let ev_end = match chosen {
                Some((tr, carry)) if tr.has_exit => (t1 - carry).max(t0),
                _ => t1,
            };
            for e in st.events {
                // en clips con bucle el evento vuelve a dispararse en cada vuelta
                for k in k0..=k1 {
                    let te = e.t + k as f32 * len;
                    if te > 0.0 && te >= t0 && te < ev_end {
                        fired |= 1 << e.id;
                    }
                }
            }
            self.t = t1;
            dt = 0.0;
            let Some((tr, carry)) = chosen else { break };
            self.take(&tr, carry);
            fired |= start_events(table, self.state);
            self.fresh = false;
            if self.one_transition {
                break;
            }
        }
        fired
    }

    /// Tiempo (s) a mostrar en el clip actual; los clips sin bucle se quedan en el ultimo fotograma.
    pub fn clip_time(&self, table: &AnimTable) -> f32 {
        let st = &table.states[self.state as usize];
        if st.looped || st.len <= 0.0 { self.t } else { self.t.min(st.len) }
    }
}

/// Animator compacto para estados que tienen que caber en GameState.level_data: estado, bools y triggers de los
/// parametros 0..8, el primer paso pendiente, `exit_cross` y el tiempo en el estado (8 bytes en vez de 36).
#[derive(Clone, Copy, Debug, Default)]
pub struct MiniAnimator {
    pub state: u8,
    pub bools: u8,
    pub triggers: u8,
    flags: u8,
    pub t: f32,
}

const MINI_FRESH: u8 = 1;
const MINI_EXIT_CROSS: u8 = 2;

impl MiniAnimator {
    pub const fn new(table: &AnimTable, exit_cross: bool) -> Self {
        MiniAnimator {
            state: table.default,
            bools: 0,
            triggers: 0,
            flags: MINI_FRESH | if exit_cross { MINI_EXIT_CROSS } else { 0 },
            t: 0.0,
        }
    }

    fn full(&self) -> Animator {
        Animator {
            state: self.state,
            t: self.t,
            bools: self.bools as u32,
            triggers: self.triggers as u32,
            ints: [0; 8],
            seq: 0,
            fresh: self.flags & MINI_FRESH != 0,
            one_transition: false,
            exit_cross: self.flags & MINI_EXIT_CROSS != 0,
        }
    }

    /// Animator::step con el estado completo reconstruido.
    pub fn step(&mut self, table: &AnimTable, dt: f32) -> u64 {
        let mut a = self.full();
        let ev = a.step(table, dt);
        self.state = a.state;
        self.t = a.t;
        self.bools = a.bools as u8;
        self.triggers = a.triggers as u8;
        self.flags = (self.flags & !MINI_FRESH) | if a.fresh { MINI_FRESH } else { 0 };
        ev
    }

    pub fn play(&mut self, s: u8) {
        self.state = s;
        self.t = 0.0;
        self.flags |= MINI_FRESH;
    }

    pub fn set_trigger(&mut self, p: u8) {
        self.triggers |= 1 << p;
    }

    pub fn set_bool(&mut self, p: u8, v: bool) {
        if v {
            self.bools |= 1 << p;
        } else {
            self.bools &= !(1 << p);
        }
    }
}

#[cfg(test)]
mod tests;
