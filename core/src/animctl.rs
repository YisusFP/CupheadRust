// Motor generico de AnimatorController de Unity (sin asignaciones; sin_std). Consume las tablas que genera
// tools/gen_animator.py: estados con clip, transiciones por parametros (triggers y bools), Has Exit Time,
// Any State y eventos de animacion. Un nivel nuevo solo escribe su logica; las transiciones salen del .controller.

/// Condicion de una transicion: modos de Unity 1 If (bool/trigger activo), 2 IfNot.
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
    /// sube en cada cambio de estado (para detectar reinicios del mismo estado)
    pub seq: u8,
    /// recien entro al estado: sus eventos de t = 0 aun no se dispararon
    fresh: bool,
}

impl Animator {
    pub const fn new(table: &AnimTable) -> Self {
        Animator { state: table.default, t: 0.0, bools: 0, triggers: 0, seq: 0, fresh: true }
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

    fn active(&self, p: u8) -> bool {
        (self.bools | self.triggers) & (1 << p) != 0
    }

    fn conds_ok(&self, tr: &Tr) -> bool {
        tr.conds.iter().all(|c| match c.mode {
            1 => self.active(c.p),
            2 => !self.active(c.p),
            _ => false, // float/int: ningun controller del juego los usa en estas transiciones
        })
    }

    fn take(&mut self, tr: &Tr, overshoot: f32) {
        for c in tr.conds {
            self.triggers &= !(1 << c.p); // solo los triggers se consumen; los bools quedan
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
            let (t0, t1) = (self.t, self.t + dt * st.speed);
            for e in st.events {
                if e.t > 0.0 && e.t >= t0 && e.t < t1 {
                    fired |= 1 << e.id;
                }
            }
            self.t = t1;
            dt = 0.0;
            let norm = if st.len > 0.0 { self.t / st.len } else { 1.0 };
            // Any State primero, luego las del estado (prioridad de Unity)
            let mut chosen: Option<(Tr, f32)> = None;
            for tr in table.any {
                if !tr.conds.is_empty() && self.conds_ok(tr) && (tr.self_ok || tr.to != self.state) && (!tr.has_exit || norm >= tr.exit) {
                    chosen = Some((*tr, 0.0));
                    break;
                }
            }
            if chosen.is_none() {
                for tr in st.trans {
                    if !self.conds_ok(tr) || (tr.has_exit && norm < tr.exit) {
                        continue;
                    }
                    let carry = if tr.has_exit { (self.t - tr.exit * st.len).max(0.0) } else { 0.0 };
                    chosen = Some((*tr, carry));
                    break;
                }
            }
            let Some((tr, carry)) = chosen else { break };
            self.take(&tr, carry);
            fired |= start_events(table, self.state);
            self.fresh = false;
        }
        fired
    }

    /// Tiempo (s) a mostrar en el clip actual; los clips sin bucle se quedan en el ultimo fotograma.
    pub fn clip_time(&self, table: &AnimTable) -> f32 {
        let st = &table.states[self.state as usize];
        if st.looped || st.len <= 0.0 {
            self.t
        } else {
            self.t.min(st.len)
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    const A: u8 = 0;
    const B: u8 = 1;
    const C: u8 = 2;
    const P_GO: u8 = 0;
    static T: AnimTable = AnimTable {
        default: A,
        any: &[],
        states: &[
            // A: espera el trigger P_GO
            State { len: 1.0, looped: true, speed: 1.0, trans: &[Tr { to: B, has_exit: false, exit: 1.0, self_ok: false, conds: &[Cond { p: P_GO, mode: 1, v: 0.0 }] }], events: &[] },
            // B: dura 0.5 s y pasa solo a C; evento a 0.25
            State { len: 0.5, looped: false, speed: 1.0, trans: &[Tr { to: C, has_exit: true, exit: 1.0, self_ok: false, conds: &[] }], events: &[Ev { t: 0.25, id: 3 }] },
            State { len: 2.0, looped: true, speed: 1.0, trans: &[], events: &[] },
        ],
    };

    #[test]
    fn trigger_moves_state_and_exit_time_chains_with_carry() {
        let mut a = Animator::new(&T);
        a.step(&T, 0.4);
        assert_eq!(a.state, A);
        a.set_trigger(P_GO);
        a.step(&T, 0.016);
        assert_eq!(a.state, B);
        assert_eq!(a.triggers, 0, "el trigger se consume");
        let ev = a.step(&T, 0.3);
        assert_eq!(ev & (1 << 3), 1 << 3, "evento a 0.25 s");
        a.step(&T, 0.3); // 0.6 s en B: termina a 0.5 y arrastra 0.1 s a C
        assert_eq!(a.state, C);
        assert!((a.t - 0.1).abs() < 0.02, "t = {}", a.t);
    }

    #[test]
    fn non_looped_clip_holds_last_frame() {
        let mut a = Animator::new(&T);
        a.play(B);
        a.t = 0.9;
        assert!((a.clip_time(&T) - 0.5).abs() < 1e-6);
    }
}
