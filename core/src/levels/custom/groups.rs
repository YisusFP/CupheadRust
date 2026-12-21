//! Grupos de ataques: cada vez que le toca, un grupo elige uno de sus disparadores con un `PatternDeck`, como los jefes
//! de Cuphead que alternan patrones, en vez de que todos disparen a reloj fijo.
use super::super::pattern::{DeckMode, PatternDeck};
use super::MIN_REPEAT;
use super::spec::LevelSpec;
use super::state::CustomState;
use super::timeline::in_phase;

/// Disparadores que caben en un grupo.
pub const MAX_GROUP_MEMBERS: usize = 6;

/// Un grupo en la linea de tiempo de una fase.
///
/// Sus miembros son indices de `LevelSpec::triggers`, normalmente marcados `manual` para que no disparen ademas por su
/// cuenta. Cada eleccion es una descarga completa del disparador; de un miembro `manual` no cuentan `at_time` ni
/// `repeat_every`. Repetir un indice lo hace salir mas (en `Bag`, exactamente esa proporcion).
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct GroupSpec {
    /// Primera eleccion, en segundos desde el inicio de la fase.
    pub at_time: f32,
    /// Cada cuantos segundos elige otro (0 = una sola vez).
    pub repeat_every: f32,
    pub members: [u8; MAX_GROUP_MEMBERS],
    pub n_members: u8,
    /// Como elige. Cada fase empieza con el mazo nuevo.
    pub mode: DeckMode,
    /// Bit `i` encendido = activo en la fase `i`.
    pub phase_mask: u8,
}

// Formato estable: forma parte del archivo de un `LevelSpec`.
const _: () = assert!(core::mem::size_of::<GroupSpec>() == 20);

impl GroupSpec {
    /// Casilla vacia (no se usa si `n_groups` no la cuenta).
    pub const NONE: GroupSpec = GroupSpec {
        at_time: 0.0,
        repeat_every: 0.0,
        members: [0; MAX_GROUP_MEMBERS],
        n_members: 0,
        mode: DeckMode::Sequential,
        phase_mask: 0,
    };

    /// Le pone sus disparadores (los que sobren de 6 se descartan).
    pub const fn with_members(mut self, triggers: &[u8]) -> Self {
        (self.members, self.n_members) = super::spec::fill([0; MAX_GROUP_MEMBERS], triggers);
        self
    }

    pub fn active_members(&self) -> &[u8] {
        &self.members[..(self.n_members as usize).min(MAX_GROUP_MEMBERS)]
    }

    /// Los miembros que existen y son de la fase `phase`: los unicos que entran al mazo.
    fn playable<'a>(&'a self, spec: &'a LevelSpec, phase: u8) -> impl Iterator<Item = usize> + 'a {
        let all = spec.active_triggers();
        let ok = move |i: &usize| all.get(*i).is_some_and(|t| in_phase(t.phase_mask, phase));
        self.active_members().iter().map(|i| *i as usize).filter(ok)
    }

    /// Deja valores seguros.
    pub fn sanitized(mut self) -> Self {
        self.n_members = self.n_members.min(MAX_GROUP_MEMBERS as u8);
        self.at_time = self.at_time.max(0.0);
        self.repeat_every = if self.repeat_every <= 0.0 { 0.0 } else { self.repeat_every.max(MIN_REPEAT) };
        self
    }
}

impl CustomState {
    /// Arma los grupos de la fase, cada uno con su mazo nuevo.
    pub(super) fn arm_groups(&mut self) {
        let (spec, ph) = (self.spec(), self.life.phase);
        self.next_group.arm(ph, spec.active_groups().iter().map(|g| (g.phase_mask, g.at_time)));
        for (deck, g) in self.group_decks.iter_mut().zip(spec.active_groups()) {
            *deck = PatternDeck::new(g.playable(spec, ph).count() as u8, g.mode);
        }
    }

    /// Los grupos a los que ya les toca eligen un disparador y lo descargan.
    pub(super) fn fire_groups(&mut self, px: f32, py: f32) {
        let spec = self.spec();
        for (i, g) in spec.active_groups().iter().enumerate() {
            if self.next_group.take(i, self.phase_t, g.repeat_every) {
                let k = self.group_decks[i].next(&mut self.rng) as usize;
                if let Some(t) = g.playable(spec, self.life.phase).nth(k) {
                    self.emit(t, &spec.triggers[t], px, py);
                }
            }
        }
    }
}
