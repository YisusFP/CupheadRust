//! Lo que hace falta para dibujar un cuadro de un nivel de datos, sin tocar la simulacion.
//!
//! `CustomView::of` copia todo a listas de tamano fijo en coordenadas del mundo: quien dibuja (PC, PSP o el editor) no
//! necesita conocer `LevelSpec` ni `CustomState`. Es `#[repr(C)]` y sin punteros, listo para cruzar el FFI algun dia.
//! Los `index` son la casilla de la tabla del nivel, para elegir el sprite.
use super::super::hitbox::{Shape, ShapeKind};
use super::super::minion::MinionSpec;
use super::difficulty::Difficulty;
use super::{MAX_BEAMS, MAX_CUSTOM_PLATS, MAX_HITBOXES, MAX_MINIONS, MAX_PROJS, MAX_SWITCHES, game_ref};
use crate::types::GameState;

/// `BoxView::index` del cuerpo simple del jefe (`BossSpec::half_w`, `half_h`), que no esta en la tabla de cajas.
pub const BODY_BOX: u8 = u8::MAX;

/// Lista de tamano fijo: solo cuentan los primeros `n`.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct ViewList<T, const N: usize> {
    pub items: [T; N],
    pub n: u32,
}

impl<T: Copy + Default, const N: usize> ViewList<T, N> {
    fn collect(from: impl Iterator<Item = T>) -> Self {
        let mut l = ViewList { items: [T::default(); N], n: 0 };
        for (slot, v) in l.items.iter_mut().zip(from) {
            *slot = v;
            l.n += 1;
        }
        l
    }

    /// Deja solo los que cumplen `keep`, en su orden.
    pub fn retain(&mut self, keep: impl Fn(&T) -> bool) {
        let mut n = 0;
        for i in 0..self.as_slice().len() {
            if keep(&self.items[i]) {
                self.items[n] = self.items[i];
                n += 1;
            }
        }
        self.n = n as u32;
    }

    pub fn as_slice(&self) -> &[T] {
        &self.items[..(self.n as usize).min(N)]
    }
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct BossView {
    pub x: f32,
    pub y: f32,
    pub half_w: f32,
    pub half_h: f32,
    pub hp: f32,
    pub max_hp: f32,
    /// Segundos que le quedan al destello de golpe.
    pub hit_flash: f32,
    /// Segundos que le quedan a la pausa de cambio de fase (0 = esta peleando).
    pub transition: f32,
    /// Reloj local de la fase, para sincronizar animaciones.
    pub phase_t: f32,
    pub phase: u8,
    /// Una bala que lo toque le quita vida (no caido ni en una pausa invulnerable).
    pub vulnerable: bool,
    pub dead: bool,
}

/// Plataforma que existe en este momento.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct PlatView {
    pub x: f32,
    /// Altura de la tapa, con su hundimiento.
    pub top_y: f32,
    pub half_w: f32,
    pub index: u8,
    /// El jugador va encima.
    pub ridden: bool,
}

/// Caja de golpe del jefe que existe en esta fase y en este punto de su animacion.
#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct BoxView {
    pub x: f32,
    pub y: f32,
    /// Semiejes; en un circulo los dos son el radio.
    pub half_w: f32,
    pub half_h: f32,
    pub index: u8,
    pub circle: bool,
    pub hurt: bool,
    pub hazard: bool,
    /// Cuenta para los golpes. Solo es false en una caja `gated` que ningun interruptor tiene abierta.
    pub open: bool,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct ProjView {
    pub x: f32,
    pub y: f32,
    /// Velocidad, para girar el sprite.
    pub vx: f32,
    pub vy: f32,
    pub r: f32,
    /// Segundos desde que salio.
    pub t: f32,
    /// 1 = normal, 2 = rosa (se parrea).
    pub kind: u8,
    /// Disparador que lo lanzo.
    pub index: u8,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct BeamView {
    /// Extremo de donde sale.
    pub x: f32,
    pub y: f32,
    /// Grados, 0 = derecha, contra reloj.
    pub angle: f32,
    pub length: f32,
    pub width: f32,
    /// Avance (0..=1) de la etapa en la que esta.
    pub progress: f32,
    pub index: u8,
    /// Ya dana (false = es solo el aviso).
    pub active: bool,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct MinionView {
    pub x: f32,
    pub y: f32,
    pub half_w: f32,
    pub half_h: f32,
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// Segundos desde que aparecio.
    pub t: f32,
    /// Ficha de la que salio.
    pub index: u8,
    /// Rosa: un parry lo destruye.
    pub parryable: bool,
    /// Es redondo: los dos semiejes son su radio.
    pub circle: bool,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct SwitchView {
    pub x: f32,
    pub y: f32,
    pub r: f32,
    /// Segundos que le faltan para volver a servir.
    pub cooldown: f32,
    pub index: u8,
    /// Se puede parrear.
    pub ready: bool,
}

/// Un cuadro completo.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct CustomView {
    pub boss: BossView,
    pub difficulty: Difficulty,
    pub plats: ViewList<PlatView, MAX_CUSTOM_PLATS>,
    /// Las de la tabla y, si el jefe es simple, su cuerpo (`BODY_BOX`).
    pub boxes: ViewList<BoxView, { MAX_HITBOXES + 1 }>,
    pub projs: ViewList<ProjView, MAX_PROJS>,
    pub beams: ViewList<BeamView, MAX_BEAMS>,
    pub minions: ViewList<MinionView, MAX_MINIONS>,
    pub switches: ViewList<SwitchView, MAX_SWITCHES>,
}

impl CustomView {
    /// La vista de lo que hay ahora en `state` (vacia si no se ha llamado a `init`).
    pub fn of(state: &GameState) -> Self {
        let g = game_ref(state);
        let (spec, (x, y)) = (g.spec(), g.boss_pos());
        let (half_w, half_h) = (spec.boss.half_w, spec.boss.half_h);
        let boss = BossView {
            x,
            y,
            half_w,
            half_h,
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            transition: g.transition,
            phase_t: g.phase_t,
            phase: g.life.phase,
            vulnerable: g.active() && !g.invulnerable(),
            dead: g.life.dead,
        };
        let plats = (0..MAX_CUSTOM_PLATS).filter(|&i| g.plat_on(i)).map(|i| {
            let p = &g.plats[i];
            PlatView { x: p.x, top_y: p.top_y(), half_w: p.half_w, index: i as u8, ridden: g.rider.ride == i as i8 }
        });
        let body = BoxView { x, y, half_w, half_h, index: BODY_BOX, hurt: true, open: true, ..Default::default() };
        let body = (g.active() && g.uses_simple_body()).then_some(body);
        let open = g.open_mask();
        // caido no tiene cajas; con todas "abiertas" se ven tambien las `gated` cerradas
        let boxes = g.active().then(|| g.hit_pose().with_open(u32::MAX).iter()).into_iter().flatten().map(|(i, b)| {
            let (half_w, half_h, circle) = match b.shape {
                Shape::Box { hw, hh } => (hw, hh, false),
                Shape::Circle { r } => (r, r, true),
            };
            BoxView {
                x: b.x,
                y: b.y,
                half_w,
                half_h,
                index: i as u8,
                circle,
                hurt: b.role.is_hurt(),
                hazard: b.role.is_hazard(),
                open: !spec.hit.boxes[i].gated || (open >> i) & 1 == 1,
            }
        });
        let projs = g.projs.active().iter().filter(|p| p.kind != 0).map(|p| ProjView {
            x: p.x,
            y: p.y,
            vx: p.vx,
            vy: p.vy,
            r: p.r,
            t: p.t,
            kind: p.kind,
            index: p.tag,
        });
        let beams = g.beam_poses().map(|(i, b)| {
            let (s, t) = (&spec.beams[i], g.beams[i].t);
            let (from, len) = if b.active { (s.telegraph_secs, s.active_secs) } else { (0.0, s.telegraph_secs) };
            let progress = if len > 0.0 { ((t - from) / len).clamp(0.0, 1.0) } else { 1.0 };
            let (x, y, angle, length, width, active) = (b.x, b.y, b.angle, b.length, b.width, b.active);
            BeamView { x, y, angle, length, width, progress, index: i as u8, active }
        });
        let circle = |s: &MinionSpec| s.shape == ShapeKind::Circle;
        let minions = g.live_minions().map(|(_, m, s)| MinionView {
            x: m.x,
            y: m.y,
            half_w: s.half_w,
            half_h: if circle(s) { s.half_w } else { s.half_h },
            hp: m.hp,
            max_hp: s.hp,
            hit_flash: m.flash,
            t: m.t,
            index: m.tag,
            parryable: s.parryable,
            circle: circle(s),
        });
        let switches = g.switch_poses().map(|(i, x, y, ready)| {
            let (r, cooldown) = (spec.switches[i].radius, g.cooldown[i]);
            SwitchView { x, y, r, cooldown, index: i as u8, ready }
        });
        CustomView {
            boss,
            difficulty: g.difficulty,
            plats: ViewList::collect(plats),
            boxes: ViewList::collect(body.into_iter().chain(boxes)),
            projs: ViewList::collect(projs),
            beams: ViewList::collect(beams),
            minions: ViewList::collect(minions),
            switches: ViewList::collect(switches),
        }
    }
}
