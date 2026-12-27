//! La partida: `game_update` real cuadro a cuadro, y lo que se cuenta de ella.
use std::cell::RefCell;
use std::fmt::Write as _;

use crate::bot::Bot;
use crate::levels::custom::{self, CustomView, Difficulty, LevelSpec, MAX_MINIONS, MAX_PROJS, game_ref};
use crate::levels::{LEVEL_CUSTOM, set_custom};
use crate::types::*;

pub const FPS: usize = 60;
/// Vida del jugador en el juego. Aqui se le devuelve tras cada golpe, para ver el nivel completo.
pub const PLAYER_HP: i32 = 3;
/// Cuadros que se dejan correr despues del ultimo estallido del K.O.
const AFTER_KO: usize = 30;

/// Un cuadro: la vista del nivel, el jugador (centro y semiejes) y sus balas.
pub struct Frame {
    pub view: CustomView,
    pub player: (f32, f32, f32, f32),
    pub hit: bool,
    pub bullets: Vec<(f32, f32)>,
}

/// Lo que se cuenta dentro de `step`, antes de que el combate del mismo cuadro consuma nada.
#[derive(Clone, Debug, Default, PartialEq)]
pub struct Counts {
    pub fired: u32,
    /// Tiros que no salieron porque el pool estaba lleno.
    pub lost: u32,
    pub full_frames: u32,
    pub peak: usize,
    pub peak_frame: usize,
    pub peak_minions: usize,
    pub pink_shots: u32,
    pub pink_minions: u32,
    /// Veces que un interruptor quedo listo.
    pub switches: u32,
    ready: u32,
    frame: usize,
}

#[derive(Clone, Debug, PartialEq)]
pub struct Report {
    pub difficulty: Difficulty,
    pub bot: Bot,
    pub frames: usize,
    pub counts: Counts,
    /// Cuadro en el que empezo cada fase alcanzada, y cuantas tiene la pelea en esta dificultad.
    pub phases: Vec<usize>,
    pub n_phases: usize,
    pub ko: Option<usize>,
    pub boss_hp: f32,
    pub boss_max_hp: f32,
    /// Cuadros en los que el jugador recibio un golpe.
    pub hits: Vec<usize>,
    pub parries: u32,
}

pub struct Run {
    pub report: Report,
    pub frames: Vec<Frame>,
}

thread_local! {
    static COUNTS: RefCell<Counts> = RefCell::default();
}

/// `LevelHooks::update` del nivel custom: el `step` real y las cuentas de ese cuadro.
fn step(state: &mut GameState, dt: f32) {
    // el mismo cuadro con el pool vacio dice cuantos tiros tocaban: la diferencia son los que no cupieron
    // SAFETY: `GameState` es de numeros y bool, sin nada que liberar; una copia de sus bytes es otra partida.
    let mut free: Box<GameState> = Box::new(unsafe { std::ptr::read(state) });
    custom::game(&mut free).projs.clear();
    let before = game_ref(state).fired;
    custom::step(&mut free, dt);
    custom::step(state, dt);
    let (g, wanted) = (game_ref(state), game_ref(&free).fired - before);
    COUNTS.with_borrow_mut(|c| {
        let live = g.projs.active().iter().filter(|p| p.kind != 0).count();
        c.fired += g.fired - before;
        c.lost += wanted.saturating_sub(g.fired - before);
        c.full_frames += (live == MAX_PROJS) as u32;
        if live > c.peak {
            (c.peak, c.peak_frame) = (live, c.frame);
        }
        c.pink_shots += g.projs.active().iter().filter(|p| p.kind == 2 && p.t == 0.0).count() as u32;
        let (mut minions, mut ready) = (0, 0);
        for (_, m, s) in g.live_minions() {
            minions += 1;
            c.pink_minions += (s.parryable && m.t == 0.0) as u32;
        }
        c.peak_minions = c.peak_minions.max(minions);
        for (i, _, _, _) in g.switch_poses().filter(|w| w.3) {
            ready |= 1 << i;
        }
        c.switches += (ready & !c.ready).count_ones();
        c.ready = ready;
    });
}

fn start(spec: &'static LevelSpec, difficulty: Difficulty, seed: u32) -> Box<GameState> {
    // SAFETY: `GameState` es `#[repr(C)]` de numeros y bool; en ceros es valido y `game_init` lo llena.
    let mut s: Box<GameState> = Box::new(unsafe { std::mem::zeroed() });
    crate::game_init(&mut *s, seed);
    (s.level_id, s.difficulty) = (LEVEL_CUSTOM, difficulty as u8);
    (s.intro_state, s.intro_timer) = (INTRO_STATE_FIGHT, 0.0); // sin tarjetas: el cuadro 1 ya es de pelea
    let a = &spec.arena;
    (s.x, s.y, s.ground_y) = (s.x.clamp(a.min_x, a.max_x), a.ground_y, a.ground_y);
    crate::game_set_plane_bomb(&mut *s, spec.flight.bombs as u8);
    custom::init_with_difficulty(&mut s, spec, difficulty);
    s
}

pub fn play(spec: LevelSpec, difficulty: Difficulty, bot: Bot, frames: usize, seed: u32) -> Run {
    let spec: &'static LevelSpec = Box::leak(Box::new(spec));
    set_custom(step, (spec.arena.min_x, spec.arena.max_x));
    COUNTS.set(Counts::default());
    let mut s = start(spec, difficulty, seed);
    let mut out = Vec::with_capacity(frames);
    let (mut phases, mut hits, mut ko, mut end) = (vec![0], Vec::new(), None, frames);
    for f in 0..frames {
        if f >= end {
            break;
        }
        COUNTS.with_borrow_mut(|c| c.frame = f);
        let input = bot.input(&s, &CustomView::of(&s));
        crate::game_update(&mut *s, &input, 1.0 / FPS as f32);
        let hit = s.hp < PLAYER_HP;
        if hit {
            s.hp = PLAYER_HP;
            if custom::flying(&s) {
                custom::set_plane_health(&mut s, PLAYER_HP);
            }
            hits.push(f);
        }
        let life = &game_ref(&s).life;
        while phases.len() <= life.phase as usize {
            phases.push(f); // un golpe fuerte puede saltarse alguna
        }
        if life.dead && ko.is_none() {
            ko = Some(f);
        }
        if life.ko_finished() && end == frames {
            end = f + AFTER_KO;
        }
        let player = if custom::flying(&s) {
            game_ref(&s).rig.plane.hurtbox()
        } else {
            let (cy, hw, hh) = player_hurtbox(s.y, s.grounded, s.ducking, s.dash_timer > 0.0);
            (s.x, cy, hw, hh)
        };
        let bullets = s.bullets.iter().filter(|b| b.active).map(|b| (b.x, b.y)).collect();
        out.push(Frame { view: CustomView::of(&s), player, hit, bullets });
    }
    let life = &game_ref(&s).life;
    let report = Report {
        difficulty,
        bot,
        frames: out.len(),
        counts: COUNTS.take(),
        phases,
        n_phases: life.n_phases as usize,
        ko,
        boss_hp: life.hp,
        boss_max_hp: life.max_hp,
        hits,
        parries: s.parries_count as u32,
    };
    Run { report, frames: out }
}

fn secs(frame: usize) -> f32 {
    frame as f32 / FPS as f32
}

impl Report {
    pub fn parries_offered(&self) -> u32 {
        self.counts.pink_shots + self.counts.pink_minions + self.counts.switches
    }

    /// El resumen para leer en la consola.
    pub fn text(&self) -> String {
        let (c, mut t) = (&self.counts, String::new());
        let _ = writeln!(t, "Simulado: {:.1} s en {:?}, bot {}", secs(self.frames), self.difficulty, self.bot.name());
        let _ = writeln!(
            t,
            "Proyectiles: pico {} de {MAX_PROJS} (a los {:.1} s), {} disparados",
            c.peak,
            secs(c.peak_frame),
            c.fired
        );
        if c.lost > 0 {
            let _ = writeln!(t, "ALERTA: el pool se lleno y {} tiros no salieron", c.lost);
        } else if c.full_frames > 0 {
            let _ = writeln!(t, "Ojo: el pool llego a su tope, aunque no se perdio ningun tiro");
        }
        let _ = writeln!(t, "Esbirros: pico {} de {MAX_MINIONS}", c.peak_minions);
        let _ = writeln!(
            t,
            "Parrys: {} disponibles ({} tiros, {} esbirros, {} interruptores), {} hechos",
            self.parries_offered(),
            c.pink_shots,
            c.pink_minions,
            c.switches,
            self.parries
        );
        let starts: Vec<_> =
            self.phases.iter().enumerate().map(|(i, f)| format!("{i} a los {:.1} s", secs(*f))).collect();
        let _ = writeln!(t, "Fases: {} de {} ({})", self.phases.len(), self.n_phases, starts.join(", "));
        let _ = match self.ko {
            Some(f) => writeln!(t, "K.O.: a los {:.1} s", secs(f)),
            None => writeln!(t, "K.O.: no; al jefe le quedan {:.0} de {:.0}", self.boss_hp, self.boss_max_hp),
        };
        let died = self
            .hits
            .get(PLAYER_HP as usize - 1)
            .map(|f| format!("; con {PLAYER_HP} de vida cae a los {:.1} s", secs(*f)));
        let _ = writeln!(t, "Golpes al jugador: {}{}", self.hits.len(), died.unwrap_or_default());
        t
    }
}
