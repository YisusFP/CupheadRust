//! Animator de Cuphead y Mugman a pie: animator_player.controller (animator_table.rs, generado) movido por
//! LevelPlayerAnimationController.Update. Solo decide que se dibuja: el motor no lee nada de aqui.
//! Comparado cuadro a cuadro con el estado que Steam guarda en <traza>_ev.csv (tests/golden_pose.rs).

#[path = "animator_table.rs"]
pub(crate) mod table;
use table as st;

pub struct Clip {
    pub len: f32,
    pub go: &'static [Go],
}

pub struct Go {
    pub to: u8,
    /// Has Exit Time: tiempo normalizado en que sale; < 0 si no lo usa.
    pub exit: f32,
    /// Transition Offset: tiempo normalizado en que empieza el clip de destino.
    pub offset: f32,
    pub conds: &'static [Cond],
}

/// Condicion de una transicion. `Int`: parametro, modo de Unity (3 mayor, 4 menor, 6 igual, 7 distinto) y valor.
pub enum Cond {
    Bit(u16, bool),
    Int(usize, u8, i8),
}

// Clips del dibujo que no estan en CUPHEAD_ANIMS (shared/player_clips.h). 45..=50 son los *_hold de disparo.
const AIM: u8 = 51; // recto, arriba, diagonal arriba, abajo, diagonal abajo
const DUCK_OUT: u8 = 56;
const DUCK_TURN: u8 = 57;
const TURN_SHOOT_UP: u8 = 58;
const PARRY_AXE: u8 = 59;

/// STOP_SHOOTING_DELAY = 0.0833 s: al soltar el boton, la capa ShootRun sigue estos cuadros.
const RUN_AIM_FRAMES: u8 = 6;
/// Dash.Air (dos dibujos) y Dash.Air_Loop se dibujan como un solo clip.
const DASH_PRE: f32 = 2.0 / 24.0;
/// anim_player_hit_air.anim: onHitAnimationComplete.
const HIT_FREE: f32 = 0.375;

/// `flags`: Animator.Play pendiente, ultimo TrueLookDirection.x negativo y OnParry de este cuadro.
const FRESH: u8 = 1;
const LAST_LEFT: u8 = 2;
const PARRY: u8 = 4;

/// Lo que LevelPlayerAnimationController lee del motor y del WeaponManager en su Update.
#[derive(Clone, Copy, Default)]
pub(crate) struct Motor {
    /// LookDirection.
    pub look: (i8, i8),
    pub facing: i8,
    /// Lo que se movio en y este cuadro.
    pub dy: f32,
    pub grounded: bool,
    pub locked: bool,
    pub ducking: bool,
    pub dashing: bool,
    /// IsUsingSuperOrEx.
    pub acting: bool,
    pub shooting: bool,
    pub fired: bool,
}

#[repr(C)] // va dentro de IntroPlayer (shared/house_tutorial.h)
#[derive(Clone, Copy)]
pub struct PlayerAnimator {
    state: u8,
    /// Parametros del Update anterior: una transicion por condicion se ve un cuadro despues.
    ints: u8,
    bits: [u8; 2],
    /// Cuadros que le quedan a la capa ShootRun.
    run_aim: u8,
    flags: u8,
    _pad: u8,
}

fn trit(v: i32) -> u8 {
    (v.signum() + 1) as u8
}

impl PlayerAnimator {
    pub(crate) const NEW: PlayerAnimator = PlayerAnimator {
        state: st::IDLE,
        ints: 0b01_01_01_01,
        bits: st::P_GROUNDED.to_le_bytes(),
        run_aim: 0,
        flags: 0,
        _pad: 0,
    };

    fn set(&mut self, bit: u16, on: bool) {
        let v = u16::from_le_bytes(self.bits);
        self.bits = (if on { v | bit } else { v & !bit }).to_le_bytes();
    }

    fn has(&self, bit: u16) -> bool {
        u16::from_le_bytes(self.bits) & bit != 0
    }

    fn int(&self, p: usize) -> i8 {
        (self.ints >> (2 * p) & 3) as i8 - 1
    }

    #[cfg(test)]
    pub(crate) fn state(&self) -> u8 {
        self.state
    }

    /// Replay: el tiro perdido en un cambio de clip que Steam si conservo.
    #[cfg(test)]
    pub(crate) fn keep_shot(&mut self) {
        self.set(st::P_ONFIRE, true);
    }

    /// Animator.Play: el clip se ve desde el siguiente `frame`.
    pub(crate) fn play(&mut self, state: u8) {
        self.state = state;
        self.flags |= FRESH;
    }

    /// OnEx: la direccion sale del LookDirection del FixedUpdate anterior, tambien agachado (Steam 155411 f3653: el EX
    /// agachado dispara recto pero se dibuja con Ex.Down_Ground). Mismo orden que ANIM_EX_*.
    pub(crate) fn ex(&mut self, grounded: bool) {
        let dir = match (self.int(st::P_LOOKY), self.int(st::P_LOOKX) == 0) {
            (1, true) => 1,
            (1, false) => 2,
            (-1, true) => 3,
            (-1, false) => 4,
            _ => 0,
        };
        self.play(dir + if grounded { st::EX_FORWARD_GROUND } else { st::EX_FORWARD_AIR });
    }

    /// OnParryStart.
    pub(crate) fn parry(&mut self, charm: bool, axe: bool) {
        self.set(st::P_HASPARRYCHARM, charm);
        self.set(st::P_HASPARRYATTACK, axe);
        self.flags |= PARRY;
    }

    /// OnParrySuccess.
    pub(crate) fn parry_success(&mut self) {
        self.set(st::P_HASPARRYCHARM | st::P_HASPARRYATTACK, false);
    }

    fn ok(&self, c: &Cond) -> bool {
        match *c {
            Cond::Bit(p, on) => self.has(p) == on,
            Cond::Int(p, 3, v) => self.int(p) > v,
            Cond::Int(p, 4, v) => self.int(p) < v,
            Cond::Int(p, 6, v) => self.int(p) == v,
            Cond::Int(p, _, v) => self.int(p) != v,
        }
    }

    /// Animator.Update: a lo mas una transicion por cuadro. Devuelve el tiempo en el estado que queda.
    fn advance(&mut self, t0: f32, dt: f32) -> (f32, bool) {
        let clip = &st::STATES[self.state as usize];
        let t = t0 + dt;
        for go in clip.go {
            let mut carry = 0.0;
            if go.exit >= 0.0 {
                // Todos los clips del jugador van en bucle: sale al cruzar `vuelta + exit`.
                let lap = crate::math::floorf(t / clip.len - go.exit);
                let point = (lap + go.exit) * clip.len;
                if point <= t0 || point <= 0.0 {
                    continue;
                }
                carry = t - point;
            }
            if !go.conds.iter().all(|c| self.ok(c)) {
                continue;
            }
            for c in go.conds {
                if let Cond::Bit(p @ (st::P_ONPARRY | st::P_ONFIRE), true) = *c {
                    self.set(p, false);
                }
            }
            self.state = go.to;
            return (go.offset * st::STATES[go.to as usize].len + carry, true);
        }
        (t, false)
    }

    /// Un cuadro. `now`: (anim_id, anim_time) del cuadro anterior; devuelve los nuevos.
    pub(crate) fn frame(&mut self, now: (u8, f32), m: &Motor, dt: f32) -> (u8, f32) {
        self.adopt(now.0);
        let shot = m.fired && m.grounded && (m.look.0 == 0 || m.locked || m.look.1 < 0);
        if shot {
            self.set(st::P_ONFIRE, true);
        } else if !self.has(st::P_SHOOTING) {
            self.set(st::P_ONFIRE, false);
        }
        self.run_aim = if self.has(st::P_SHOOTING) { RUN_AIM_FRAMES } else { self.run_aim.saturating_sub(1) };
        let t = if self.flags & FRESH != 0 {
            self.flags &= !FRESH;
            0.0
        } else {
            let base = if self.state == st::DASH_AIR_LOOP { DASH_PRE } else { 0.0 };
            let (t, moved) = self.advance(now.1 - base, dt);
            if moved && shot {
                // Un tiro que cae en un cambio de clip se pierde (Steam veggies 215735).
                self.set(st::P_ONFIRE, false);
            }
            t
        };
        let dashes = m.dashing && !self.has(st::P_DASHING);
        self.read(m, t);
        let shown = self.state;
        if dashes {
            self.play(st::DASH_AIR);
        }
        match shown {
            st::LOCKED_START => now, // sin clip: conserva el dibujo
            st::DASH_AIR_LOOP => (4, t + DASH_PRE),
            s => (self.id(s, m.look.1 > 0), t),
        }
    }

    /// Parametros que LevelPlayerAnimationController.Update deja puestos para el cuadro siguiente.
    fn read(&mut self, m: &Motor, t: f32) {
        let left = m.facing < 0;
        let turned = left != (self.flags & LAST_LEFT != 0);
        self.flags = if left { self.flags | LAST_LEFT } else { self.flags & !LAST_LEFT };
        let hit = self.state == st::HIT_HIT_AIR && t < HIT_FREE;
        if self.flags & PARRY != 0 {
            self.flags &= !PARRY;
            self.set(st::P_ONPARRY, true);
        }
        self.set(st::P_TURNING, turned && m.look.0 != 0 && !hit);
        self.set(st::P_GROUNDED, m.grounded);
        self.set(st::P_LOCKED, m.locked);
        self.set(st::P_DASHING, m.dashing);
        self.set(st::P_SHOOTING, m.shooting);
        let move_x = if m.locked { 0 } else { m.look.0 };
        let move_y = if m.ducking || m.acting { 0 } else { m.dy as i32 };
        self.ints = trit(move_x as i32) | trit(move_y) << 2 | trit(m.look.0 as i32) << 4 | trit(m.look.1 as i32) << 6;
    }

    /// El resto del juego tambien pone `anim_id` (entradas, transiciones, fantasma): sigue desde ese clip.
    fn adopt(&mut self, id: u8) {
        let same = match self.state {
            st::LOCKED_START => true,
            st::RUNNING_RUN => matches!(id, 1 | 11 | 12),
            st::RUNNING_TURN_RUN => matches!(id, 32 | 33 | TURN_SHOOT_UP),
            s => self.id(s, false) == id,
        };
        if !same && self.flags & FRESH == 0 {
            self.state = match id {
                1 => st::RUNNING_RUN,
                2 => st::JUMP,
                _ => st::IDLE,
            };
        }
    }

    /// Clip del dibujo (ANIM_* de shared/cuphead_atlas.h y shared/player_clips.h).
    fn id(&self, state: u8, up: bool) -> u8 {
        let aim = self.run_aim > 0;
        match state {
            st::JUMP => 2,
            st::PARRY => 8,
            st::PARRYATTACK => PARRY_AXE,
            st::RUNNING_RUN if aim => 11 + up as u8,
            st::RUNNING_RUN => 1,
            st::RUNNING_TURN_RUN if aim && up => TURN_SHOOT_UP,
            st::RUNNING_TURN_RUN => 32 + aim as u8,
            st::SHOOT_FIRE | st::LOCKED_SHOOT_FORWARD_FIRE => 5,
            st::SHOOT_UP_FIRE | st::LOCKED_SHOOT_UP_FIRE => 6,
            st::LOCKED_SHOOT_D_UP_FIRE => 7,
            st::DUCK_DUCK_SHOOT_FIRE => 13,
            st::LOCKED_SHOOT_DOWN_FIRE => 14,
            st::LOCKED_SHOOT_D_DOWN_FIRE => 15,
            st::SHOOT_HOLD | st::LOCKED_SHOOT_FORWARD_HOLD => 45,
            st::SHOOT_UP_HOLD | st::LOCKED_SHOOT_UP_HOLD => 46,
            st::LOCKED_SHOOT_D_UP_HOLD => 47,
            st::LOCKED_SHOOT_DOWN_HOLD => 48,
            st::LOCKED_SHOOT_D_DOWN_HOLD => 49,
            st::DUCK_DUCK_SHOOT_HOLD => 50,
            st::LOCKED_LOCKED_FORWARD => AIM,
            st::LOOK_UP | st::LOCKED_LOCKED_UP => AIM + 1,
            st::LOCKED_LOCKED_D_UP => AIM + 2,
            st::LOCKED_LOCKED_DOWN => AIM + 3,
            st::LOCKED_LOCKED_D_DOWN => AIM + 4,
            st::DUCK_DUCK_IDLE => 3,
            st::DUCK_DUCK_IN => 31,
            st::DUCK_DUCK_OUT => DUCK_OUT,
            st::DUCK_DUCK_TURN => DUCK_TURN,
            st::DASH_AIR | st::DASH_AIR_LOOP => 4,
            st::HIT_HIT_AIR => 9,
            st::EX_FORWARD_GROUND..=st::EX_DIAGONAL_DOWN_AIR => 18 + state - st::EX_FORWARD_GROUND,
            _ => 0,
        }
    }
}

/// anim_player_run.anim y las de ShootRun: OnRunDust a 0.25 s y 0.5 s de cada vuelta de 16 dibujos a 24.
pub(crate) fn run_dust(prev: (u8, f32), now: (u8, f32), dt: f32) -> bool {
    const CYCLE: f32 = 16.0 / 24.0;
    let running = |id: u8| matches!(id, 1 | 11 | 12);
    let a = prev.1 % CYCLE;
    running(prev.0) && running(now.0) && now.1 > prev.1 && [0.25, 0.5].iter().any(|&e| a < e && a + dt >= e)
}
