//! Fase 2: la Medusacabeza (`FlyingMermaidLevelMerdusa.cs`), su rayo petrificante (`FlyingMermaidLevelLaser.cs`) y
//! las 8 anguilas (`FlyingMermaidLevelEel.cs`), que van por su cuenta.
use super::props::EEL_PINK;
use super::util::{count, snap, token};
use super::*;
use crate::math::floorf;

pub const OFF: u8 = 0;
pub const INTRO: u8 = 1;
pub const IDLE: u8 = 2;
pub const ZAP_START: u8 = 3;
pub const ZAP: u8 = 4;
pub const ZAP_END: u8 = 5;
/// Muerta en Simple (`DieEasyMode`).
pub const DEAD: u8 = 6;

const IDLE_LOOP: f32 = 5.0 / 6.0;
/// Vuelta de `eel_idle`: ataca o se va solo al terminar una (80, 120, 160 o 200 cuadros en las trazas).
const EEL_LOOP: f32 = 2.0 / 3.0;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Merdusa {
    pub x: f32,
    pub y: f32,
    pub act: u8,
    pub want: bool,
    pub x0: f32,
    /// Reloj de la animacion en curso y de la retirada.
    pub clock: f32,
    pub moved: f32,
}

/// Posiciones en la escena respecto de `Merdusa` (281, -825).
pub const EEL_AT: [(f32, f32); 8] = [
    (-260.0, -155.0),
    (-247.0, -264.0),
    (-404.0, -283.0),
    (-124.0, -406.0),
    (-304.0, -485.0),
    (50.0, -349.0),
    (180.0, -253.0),
    (105.0, -166.0),
];
/// `BoxCollider2D` de la anguila: desplazamiento y semiejes.
pub const EEL_BOX: (f32, f32, f32, f32) = (59.0, -60.0, 25.0, 235.0);
/// `ProjectileRoot` de cada anguila.
const EEL_ROOT: (f32, f32) = (-58.0, 152.0);

pub const E_WAIT: u8 = 0;
pub const E_RISE: u8 = 1;
/// Clip `eel_intro` (2/3 s) antes del reposo.
pub const E_SETTLE: u8 = 2;
pub const E_IDLE: u8 = 3;
pub const E_ATTACK: u8 = 4;
pub const E_RECOVER: u8 = 5;
pub const E_LEAVE: u8 = 6;
pub const E_SINK: u8 = 7;

#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct Eel {
    pub st: u8,
    /// Ataques que faltan.
    pub left: u8,
    pub pink_i: u8,
    pub hp: f32,
    pub t: f32,
    pub flash: f32,
}

impl Eel {
    /// El collider esta activo desde que sale hasta que se hunde.
    pub fn up(&self) -> bool {
        self.st != E_WAIT
    }

    /// Cuanto le falta por subir (`riseDistance` 500).
    pub fn drop(&self) -> f32 {
        match self.st {
            E_RISE => 500.0 * (1.0 - self.t).max(0.0),
            E_SINK => 500.0 * self.t.min(1.0),
            E_WAIT => 500.0,
            _ => 0.0,
        }
    }
}

impl MermaidState {
    pub(super) fn merdusa_started(&self) -> bool {
        self.queen.act == queen::TRANSFORM || self.queen.act == queen::GONE
    }

    /// `StartIntro` desde el evento `SpawnMerdusa`.
    pub(super) fn start_merdusa(&mut self, x: f32, y: f32) {
        self.med = Merdusa { x, y, act: INTRO, want: false, x0: x, clock: 0.0, moved: 0.0 };
    }

    /// Transform de la anguila `i` (esquina de su sprite).
    pub(super) fn eel_at(&self, i: usize) -> (f32, f32) {
        (self.med.x + EEL_AT[i].0, self.med.y + EEL_AT[i].1 - self.eels[i].drop())
    }

    pub(super) fn step_merdusa(&mut self, state: &mut GameState, dt: f32) {
        let p = self.props();
        if self.med.act == OFF || self.med.act == DEAD {
            return;
        }
        let m = &mut self.med;
        m.clock += dt;
        // `moveBack_cr`: 70 px en `introMoveTime` 4 s
        m.moved = (m.moved + dt).min(4.0);
        m.x = m.x0 + 70.0 * m.moved / 4.0;
        match m.act {
            INTRO => {
                if m.clock == dt {
                    for e in &mut self.eels {
                        *e = Eel::default();
                        e.t = rand_range(&mut state.rng, p.eel_appear.0, p.eel_appear.1);
                        e.pink_i = rand_int(&mut state.rng, 0, count(EEL_PINK) as i32) as u8;
                    }
                }
                // clip de entrada .75 s; `state = Idle` a 1 s
                if self.med.clock >= 0.75 {
                    (self.med.act, self.med.clock) = (IDLE, 0.0);
                }
            }
            IDLE => {
                let turn = floorf(m.clock / IDLE_LOOP + 0.01) != floorf((m.clock - dt) / IDLE_LOOP + 0.01);
                if m.want && turn {
                    (m.act, m.want, m.clock) = (ZAP_START, false, 0.0);
                }
            }
            ZAP_START => {
                if m.clock >= 0.625 {
                    (m.act, m.clock) = (ZAP, 0.0);
                }
            }
            ZAP => {
                // `Lightning_Start` y los dos cuadros que tarda en volver: 52 o 53 en las siete de Steam
                if m.clock >= 0.875 {
                    (m.act, m.clock) = (ZAP_END, 0.0);
                }
            }
            // la espera `hesitate` corre antes de que el nivel pida otro patron
            ZAP_END if m.clock >= 0.9167 => {
                (m.act, m.clock) = (IDLE, 0.0);
                self.seq.wait = rand_range(&mut state.rng, p.zap_wait.0, p.zap_wait.1);
            }
            _ => {}
        }
        for i in 0..self.eels.len() {
            self.step_eel(state, i, dt);
        }
    }

    fn step_eel(&mut self, state: &mut GameState, i: usize, dt: f32) {
        let p = self.props();
        let e = &mut self.eels[i];
        e.flash = (e.flash - dt).max(0.0);
        if matches!(e.st, E_RISE | E_SINK) {
            e.t += dt;
        } else {
            e.t -= dt;
        }
        match e.st {
            E_WAIT if e.t <= 0.0 => (e.st, e.t, e.hp) = (E_RISE, 0.0, p.eel_hp),
            E_RISE if e.t >= 1.0 - 1e-3 => (e.st, e.t) = (E_SETTLE, 2.0 / 3.0),
            E_SETTLE if e.t <= 1e-4 => {
                e.left = rand_int(&mut state.rng, p.eel_attacks.0, p.eel_attacks.1) as u8 + 1;
                (e.st, e.t) = (E_IDLE, snap(rand_range(&mut state.rng, p.eel_idle.0, p.eel_idle.1), EEL_LOOP));
            }
            E_IDLE if e.t <= 1e-4 => {
                if e.left > 0 {
                    // `Attack_Start` .458 s
                    (e.st, e.t) = (E_ATTACK, 0.4583);
                } else {
                    (e.st, e.t) = (E_LEAVE, 0.625);
                }
            }
            E_ATTACK if e.t <= 1e-4 => {
                (e.st, e.t) = (E_RECOVER, 0.333);
                e.left -= 1;
                self.fire_eel(i);
            }
            E_RECOVER if e.t <= 1e-4 => {
                (e.st, e.t) = (E_IDLE, snap(rand_range(&mut state.rng, p.eel_idle.0, p.eel_idle.1), EEL_LOOP));
            }
            E_LEAVE if e.t <= 1e-4 => (e.st, e.t) = (E_SINK, 0.0),
            E_SINK if e.t >= 1.0 - 1e-3 => self.despawn_eel(state, i),
            _ => {}
        }
    }

    fn despawn_eel(&mut self, state: &mut GameState, i: usize) {
        let p = self.props();
        let e = &mut self.eels[i];
        (e.st, e.t) = (E_WAIT, rand_range(&mut state.rng, p.eel_appear.0, p.eel_appear.1));
    }

    pub(super) fn fire_eel(&mut self, i: usize) {
        let p = self.props();
        let (x, y) = self.eel_at(i);
        let at = (x + EEL_ROOT.0, y + EEL_ROOT.1);
        for k in 0..p.eel_bullets {
            let (a, b) = p.eel_spread;
            let deg = a + (b - a) * k as f32 / (p.eel_bullets as f32 - 1.0);
            let (ux, uy) = rotate(1.0, 0.0, deg);
            let pink = token(EEL_PINK, self.eels[i].pink_i as usize).starts_with('P');
            self.eels[i].pink_i = ((self.eels[i].pink_i as usize + 1) % count(EEL_PINK)) as u8;
            self.shoot(Kind::EelShot, pink, at, (ux * p.eel_speed, uy * p.eel_speed), 0.0);
        }
    }

    /// `OnDamageTaken` de la anguila: explota (los 12 trozos son solo dibujo) y vuelve a su ciclo.
    pub(super) fn hurt_eel(&mut self, state: &mut GameState, i: usize, dmg: f32) {
        let e = &mut self.eels[i];
        e.hp -= dmg;
        e.flash = flash_again(e.flash);
        if e.hp < 0.0 && e.up() {
            let (x, y) = self.eel_at(i);
            crate::vfx::spawn_vfx(state, VFX_BOSS_EXPLO, 0, x + EEL_BOX.0, y, 0.0, 0.0, 0.0, 0.0, 1);
            self.despawn_eel(state, i);
        }
    }

    /// El rayo tiene el collider activo. En Simple el K.O. puede llegar a mitad del rayo: ahi se apaga.
    pub(super) fn zapping(&self) -> bool {
        self.med.act == ZAP && !self.life.dead
    }

    /// `PolygonCollider2D` de `Merdusa_Eyebeam` (hijo en (-833, -30)): ancho a la izquierda, una franja junto al
    /// ojo. Devuelve si la caja del avion lo toca.
    pub(super) fn beam_hits(&self, px: f32, py: f32, hw: f32, hh: f32) -> bool {
        if !self.zapping() {
            return false;
        }
        // respecto del transform de la Medusacabeza
        let (x, y) = (px - self.med.x, py - self.med.y);
        let (l, r) = (x - hw, (x + hw).min(-70.0));
        if l > -64.0 {
            return false;
        }
        let lerp = |v: f32, a: f32, b: f32, ya: f32, yb: f32| ya + (yb - ya) * ((v - a) / (b - a)).clamp(0.0, 1.0);
        let lo = |v: f32| {
            if v < -232.0 { lerp(v, -492.0, -232.0, -566.0, -25.0) } else { lerp(v, -232.0, -70.0, -25.0, -59.0) }
        };
        let hi = |v: f32| {
            if v < -232.0 { lerp(v, -490.0, -232.0, 600.0, 100.0) } else { lerp(v, -232.0, -64.0, 100.0, 136.0) }
        };
        let (bottom, top) = (lo(l).min(lo(r.max(l))), hi(l).max(hi(r.max(l))));
        y + hh > bottom && y - hh < top
    }

    /// Segundos de piedra de la dificultad.
    pub(super) fn stone_time(&self) -> f32 {
        self.props().stone
    }
}
