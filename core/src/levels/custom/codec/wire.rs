//! Como se escribe y se lee cada pieza de un `.chlvl`: el orden de los campos y el numero de cada variante.
use super::super::super::beam::{BeamAnchor, BeamSpec};
use super::super::super::hitbox::{HitKey, HitRole, Hitbox, Interp, Shape, ShapeKind};
use super::super::super::minion::{MinionMove, MinionSpec};
use super::super::super::path::PathMode;
use super::super::super::pattern::DeckMode;
use super::super::super::platform::Ease;
use super::super::super::proj::Motion;
use super::super::routes::RouteShape;
use super::super::spec::*;
use super::CodecError;

pub type Res<T> = Result<T, CodecError>;

pub struct Writer<'a> {
    pub out: &'a mut [u8],
    pub len: usize,
}

impl Writer<'_> {
    pub fn bytes(&mut self, b: &[u8]) -> Res<()> {
        let end = self.len + b.len();
        self.out.get_mut(self.len..end).ok_or(CodecError::BufferTooSmall)?.copy_from_slice(b);
        self.len = end;
        Ok(())
    }

    pub fn table<T: Wire>(&mut self, items: &[T]) -> Res<()> {
        (items.len() as u8).put(self)?;
        items.iter().try_for_each(|i| i.put(self))
    }
}

pub struct Reader<'a> {
    pub left: &'a [u8],
}

impl Reader<'_> {
    pub fn bytes<const N: usize>(&mut self) -> Res<[u8; N]> {
        let (b, rest) = self.left.split_first_chunk::<N>().ok_or(CodecError::Truncated)?;
        self.left = rest;
        Ok(*b)
    }

    /// Una tabla sobre `items` (que llega con sus casillas vacias). Devuelve cuantas trae.
    pub fn table<T: Wire, const N: usize>(&mut self, items: &mut [T; N]) -> Res<u8> {
        let n = u8::get(self)?;
        for i in items.get_mut(..n as usize).ok_or(CodecError::TooMany(n))? {
            *i = T::get(self)?;
        }
        Ok(n)
    }
}

/// Un valor que sabe escribirse y leerse.
pub trait Wire: Sized {
    fn put(&self, w: &mut Writer) -> Res<()>;
    fn get(r: &mut Reader) -> Res<Self>;
}

impl Wire for u8 {
    fn put(&self, w: &mut Writer) -> Res<()> {
        w.bytes(&[*self])
    }
    fn get(r: &mut Reader) -> Res<Self> {
        Ok(r.bytes::<1>()?[0])
    }
}

impl Wire for u32 {
    fn put(&self, w: &mut Writer) -> Res<()> {
        w.bytes(&self.to_le_bytes())
    }
    fn get(r: &mut Reader) -> Res<Self> {
        Ok(u32::from_le_bytes(r.bytes()?))
    }
}

impl Wire for f32 {
    fn put(&self, w: &mut Writer) -> Res<()> {
        if self.is_finite() { self.to_bits().put(w) } else { Err(CodecError::NotFinite) }
    }
    fn get(r: &mut Reader) -> Res<Self> {
        let v = f32::from_bits(u32::get(r)?);
        if v.is_finite() { Ok(v) } else { Err(CodecError::NotFinite) }
    }
}

impl Wire for bool {
    fn put(&self, w: &mut Writer) -> Res<()> {
        (*self as u8).put(w)
    }
    fn get(r: &mut Reader) -> Res<Self> {
        match u8::get(r)? {
            0 => Ok(false),
            1 => Ok(true),
            b => Err(CodecError::BadValue(b)),
        }
    }
}

impl Wire for [f32; 3] {
    fn put(&self, w: &mut Writer) -> Res<()> {
        self.iter().try_for_each(|v| v.put(w))
    }
    fn get(r: &mut Reader) -> Res<Self> {
        Ok([f32::get(r)?, f32::get(r)?, f32::get(r)?])
    }
}

/// Structs: sus campos en este orden. Olvidar uno no compila.
macro_rules! wire_struct {
    ($($t:ident { $($f:ident),+ $(,)? })+) => {$(
        impl Wire for $t {
            fn put(&self, w: &mut Writer) -> Res<()> {
                let $t { $($f),+ } = self;
                $($f.put(w)?;)+
                Ok(())
            }
            fn get(r: &mut Reader) -> Res<Self> {
                $(let $f = Wire::get(r)?;)+
                Ok($t { $($f),+ })
            }
        }
    )+};
}

/// Enums: el numero de cada variante y, detras, sus campos.
macro_rules! wire_enum {
    ($($t:ident { $($n:literal = $v:ident $({ $($f:ident),+ })?),+ $(,)? })+) => {$(
        impl Wire for $t {
            fn put(&self, w: &mut Writer) -> Res<()> {
                match self {
                    $($t::$v $({ $($f),+ })? => { ($n as u8).put(w)?; $($($f.put(w)?;)+)? })+
                }
                Ok(())
            }
            fn get(r: &mut Reader) -> Res<Self> {
                Ok(match u8::get(r)? {
                    $($n => { $($(let $f = Wire::get(r)?;)+)? $t::$v $({ $($f),+ })? })+
                    b => return Err(CodecError::BadValue(b)),
                })
            }
        }
    )+};
}

wire_enum! {
    EmitterKind { 0 = Aimed, 1 = Fan, 2 = Spiral, 3 = Rain }
    HitRole { 1 = Hurt, 2 = Hazard, 3 = Both }
    BeamAnchor { 0 = Boss, 1 = Arena }
    PlatDir { 0 = Start, 1 = End }
    DeckMode { 0 = Sequential, 1 = NoRepeat, 2 = Bag }
    Shape { 0 = Box { hw, hh }, 1 = Circle { r } }
    Motion {
        0 = Linear,
        1 = Gravity { gravity, restitution, bounces },
        2 = Homing { turn_deg_s, homing_secs },
        3 = Wave { amplitude, freq },
    }
    MinionMove { 0 = Patrol { dx, dy, secs }, 1 = Chase { speed, fly }, 2 = Fall { gravity, vx } }
    RouteShape { 0 = Line, 1 = Curve, 2 = Orbit, 3 = Eight }
    PathMode { 0 = Clamp, 1 = Loop, 2 = PingPong }
    SwitchAction { 0 = MovePlatform { plat_idx, dir }, 1 = OpenHurtbox { box_idx, secs } }
}

/// `.chlvl` v2 solo admite `Linear`, `InOutSine` y `OutSine`.
impl Wire for Ease {
    fn put(&self, w: &mut Writer) -> Res<()> {
        let n: u8 = match self {
            Ease::Linear => 0,
            Ease::InOutSine => 1,
            Ease::OutSine => 2,
            other => return Err(CodecError::BadValue(*other as u8)),
        };
        n.put(w)
    }
    fn get(r: &mut Reader) -> Res<Self> {
        Ok(match u8::get(r)? {
            0 => Ease::Linear,
            1 => Ease::InOutSine,
            2 => Ease::OutSine,
            b => return Err(CodecError::BadValue(b)),
        })
    }
}

/// 0 = `Step`; las curvas van corridas una casilla.
impl Wire for Interp {
    fn put(&self, w: &mut Writer) -> Res<()> {
        let n: u8 = match self {
            Interp::Step => 0,
            Interp::Ease(Ease::Linear) => 1,
            Interp::Ease(Ease::InOutSine) => 2,
            Interp::Ease(Ease::OutSine) => 3,
            Interp::Ease(other) => return Err(CodecError::BadValue(*other as u8)),
        };
        n.put(w)
    }
    fn get(r: &mut Reader) -> Res<Self> {
        Ok(match u8::get(r)? {
            0 => Interp::Step,
            1 => Interp::Ease(Ease::Linear),
            2 => Interp::Ease(Ease::InOutSine),
            3 => Interp::Ease(Ease::OutSine),
            b => return Err(CodecError::BadValue(b)),
        })
    }
}

impl Wire for SwitchAnchor {
    fn put(&self, w: &mut Writer) -> Res<()> {
        match self {
            SwitchAnchor::Arena => 0u8.put(w),
            SwitchAnchor::Boss => 1u8.put(w),
            SwitchAnchor::Plat(i) => w.bytes(&[2, *i]),
        }
    }
    fn get(r: &mut Reader) -> Res<Self> {
        Ok(match u8::get(r)? {
            0 => SwitchAnchor::Arena,
            1 => SwitchAnchor::Boss,
            2 => SwitchAnchor::Plat(u8::get(r)?),
            b => return Err(CodecError::BadValue(b)),
        })
    }
}

/// La forma de un esbirro no viaja en la version 2 del formato, que solo conoce cajas: no ocupa bytes, y un circulo no se
/// puede guardar (perderlo en silencio cambiaria el nivel).
impl Wire for ShapeKind {
    fn put(&self, _: &mut Writer) -> Res<()> {
        if *self == ShapeKind::Box { Ok(()) } else { Err(CodecError::BadValue(*self as u8)) }
    }
    fn get(_: &mut Reader) -> Res<Self> {
        Ok(ShapeKind::Box)
    }
}

impl Wire for [f32; 2] {
    fn put(&self, w: &mut Writer) -> Res<()> {
        self.iter().try_for_each(|v| v.put(w))
    }
    fn get(r: &mut Reader) -> Res<Self> {
        Ok([f32::get(r)?, f32::get(r)?])
    }
}

/// Sus puntos van como una tabla: su cuenta y solo los que hay.
impl Wire for RouteSpec {
    fn put(&self, w: &mut Writer) -> Res<()> {
        w.table(self.active_points())?;
        self.secs.put(w)?;
        self.start.put(w)?;
        self.shape.put(w)?;
        self.mode.put(w)?;
        self.relative.put(w)
    }
    fn get(r: &mut Reader) -> Res<Self> {
        let mut s = RouteSpec::NONE;
        s.n_points = r.table(&mut s.points)?;
        (s.secs, s.start) = (Wire::get(r)?, Wire::get(r)?);
        (s.shape, s.mode, s.relative) = (Wire::get(r)?, Wire::get(r)?, Wire::get(r)?);
        Ok(s)
    }
}

/// Los miembros van como una tabla: su cuenta y solo los que hay.
impl Wire for GroupSpec {
    fn put(&self, w: &mut Writer) -> Res<()> {
        self.at_time.put(w)?;
        self.repeat_every.put(w)?;
        w.table(self.active_members())?;
        self.mode.put(w)?;
        self.phase_mask.put(w)
    }
    fn get(r: &mut Reader) -> Res<Self> {
        let mut g = GroupSpec { at_time: Wire::get(r)?, repeat_every: Wire::get(r)?, ..GroupSpec::NONE };
        g.n_members = r.table(&mut g.members)?;
        (g.mode, g.phase_mask) = (Wire::get(r)?, Wire::get(r)?);
        Ok(g)
    }
}

wire_struct! {
    DifficultySpec { hp_scale, speed_scale, max_phase }
    ArenaSpec { min_x, max_x, ground_y, ceiling_y, hazard_floor }
    BossSpec {
        x, y, half_w, half_h, max_hp, thresholds, transition_secs, n_phases, transition_invuln_mask,
    }
    TriggerSpec {
        at_time, repeat_every, speed, angle, spread, spin, radius, spawn_dx, spawn_dy, motion, kind, count, phase_mask,
        parryable, aim, manual,
    }
    PlatSpec { x0, y0, x1, y1, half_w, secs, sag_depth, ease, phase_mask, manual }
    MoveSpec { at_time, repeat_every, x, y, secs, ease, phase_mask }
    Hitbox { ox, oy, shape, length, role, phase_mask, first_key, n_keys, looping, gated }
    HitKey { t, ox, oy, hw_or_r, hh, enabled, interp }
    BeamSpec {
        at_time, repeat_every, ox, oy, angle, length, width, telegraph_secs, active_secs, phase_mask, anchor, aim,
    }
    MinionSpec {
        at_time, repeat_every, x, y, half_w, half_h, hp, ttl, motion, death_sfx, phase_mask, max_alive, from_boss,
        contact, parryable, shares_boss_hp, shape,
    }
    SwitchSpec { x, y, radius, cooldown, action, anchor, phase_mask }
    CueSpec { at_time, repeat_every, shake, shake_secs, sfx, phase_mask }
    FlightSpec { start_x, start_y, on, bombs }
    WaveSpec { at_time, repeat_every, gap, dx, dy, minion, count, route, phase_mask }
    RideSpec { at_time, repeat_every, enter_secs, route, phase_mask }
    GunSpec { at_time, repeat_every, minion, trigger }
}
