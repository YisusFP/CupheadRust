//! El arte de un cuadro de un nivel de datos: viste con titeres (`rig::Art`) lo que hay en la simulacion.
//!
//! `scene` no cambia nada de la partida: junta el fondo, el jefe, los esbirros, los proyectiles, los haces, las
//! plataformas y los interruptores en una lista ordenada de sprites ya colocados. Lo que el archivo de arte no viste no
//! sale en la lista, y quien dibuja puede poner ahi sus formas de colores (`undressed`).
//!
//! Entre dos cuadros de la simulacion (`Between`) todo se dibuja donde toca a esa altura, tambien las curvas de cada
//! pieza: cada jefe del juego hacia esto por su cuenta en C++ (`smooth`).
use super::super::boss::HIT_FLASH_TIME;
use super::super::proj::angle_of;
use super::state::CustomState;
use super::timeline::in_phase;
use super::{game_ref, view::CustomView};
use crate::rig::art::{ANY, Bind, Face, Role};
use crate::rig::{self, Affine, Art, DrawList, Look, Play};
use crate::types::*;

/// Lo que se mueve mas que esto en un cuadro aparecio en otro lado: no se desliza hasta alla.
const JUMP: f32 = 240.0;
/// Media pantalla y un margen, para saber que copias de una capa se ven.
const HALF_SCREEN: f32 = 640.0;

/// El cuadro anterior de la simulacion y cuanto falta para el actual (`k` = 1: ya es el actual).
#[derive(Clone, Copy)]
pub struct Between<'a> {
    pub was: &'a GameState,
    pub k: f32,
}

/// El traje de `role` numero `index` en esa fase: el suyo o, si no tiene, el que vale para todos.
fn find(art: &Art, role: Role, index: u8, phase: u8) -> Option<Bind> {
    let fits = |b: &Bind, i: u8| b.role == role && b.index == i && in_phase(b.phase_mask, phase);
    art.binds().find(|b| fits(b, index)).or_else(|| art.binds().find(|b| fits(b, ANY)))
}

fn lerp(a: f32, b: f32, k: f32) -> f32 {
    if (b - a).abs() <= JUMP { a + (b - a) * k } else { b }
}

struct Scene<'a, 'b, 'c> {
    art: &'a Art<'a>,
    s: &'a GameState,
    g: &'a CustomState,
    was: Option<Between<'a>>,
    /// Segundos (negativos) que le faltan a este dibujo para el cuadro actual.
    behind: f32,
    out: &'b mut DrawList<'c>,
}

/// Dibuja en `out` el cuadro de `s`, de atras hacia delante.
pub fn scene(art: &Art, s: &GameState, was: Option<Between>, out: &mut DrawList) {
    let g = game_ref(s);
    let was = was.filter(|w| w.k < 0.999 && w.was.level_id == s.level_id);
    let step = was.map_or(0.0, |w| s.world_time - w.was.world_time);
    let was = was.filter(|_| step > 0.0 && step < 0.05);
    let behind = was.map_or(0.0, |w| -step * (1.0 - w.k));
    let mut c = Scene { art, s, g, was, behind, out };
    c.layers();
    if g.life.max_hp > 0.0 {
        c.platforms();
        c.boss();
        c.minions();
        c.beams();
        c.switches();
        c.shots();
    }
    c.out.sort();
}

impl Scene<'_, '_, '_> {
    /// Donde se dibuja algo que esta en `now` y estaba en `then`.
    fn between(&self, now: (f32, f32), then: impl Fn(&CustomState) -> Option<(f32, f32)>) -> (f32, f32) {
        let Some(w) = self.was else { return now };
        let Some(p) = then(game_ref(w.was)) else { return now };
        (lerp(p.0, now.0, w.k), lerp(p.1, now.1, w.k))
    }

    /// Un traje puesto en (`x`, `y`), que mide `size` (para los que se estiran) y va hacia `v`.
    fn wear(&mut self, b: &Bind, (x, y): (f32, f32), size: (f32, f32), v: (f32, f32), t: f32, flash: bool) {
        let t = (t + self.behind).max(0.0);
        let fit = |have: f32, drawn: f32| if drawn > 0.0 { have / drawn } else { 1.0 };
        let (mut sx, sy) = (fit(size.0, b.w) * b.scale, fit(size.1, if b.h > 0.0 { b.h } else { 0.0 }) * b.scale);
        let mut deg = b.blend * t;
        match b.face {
            Face::Flip if v.0 > 1.0 => sx = -sx,
            Face::Heading if v != (0.0, 0.0) => deg += angle_of(v.0, v.1) - 180.0,
            _ => {}
        }
        let look = Look { at: Affine::trs(x, y, deg, sx, sy), z: b.z, alpha: 1.0, flash };
        rig::draw(self.art, b.rig, Play { clip: b.clip, t }, None, look, self.out);
    }

    /// Fondo y frente. Al cambiar de fase, las capas que ya no van se desvanecen y las nuevas aparecen.
    fn layers(&mut self) {
        let clock = self.s.world_time + self.behind;
        let cam = self.s.cam_x;
        let (ph, changing) = (self.g.life.phase, self.g.changing());
        for l in self.art.layers() {
            let alpha = match changing {
                Some((old, t)) => {
                    let k = (t / (t + self.g.transition)).clamp(0.0, 1.0);
                    let (a, b) = (in_phase(l.phase_mask, old) as u8 as f32, in_phase(l.phase_mask, ph) as u8 as f32);
                    a + (b - a) * k
                }
                None => in_phase(l.phase_mask, ph) as u8 as f32,
            };
            if alpha <= 0.0 {
                continue;
            }
            let x = l.x + l.vx * clock + cam * (1.0 - l.parallax);
            let y = l.y + l.vy * clock;
            let (first, copies) = if l.every > 1.0 {
                let reach = HALF_SCREEN + l.every;
                let n = crate::math::floorf((cam - reach - x) / l.every) + 1.0;
                (x + n * l.every, (2.0 * reach / l.every) as usize + 1)
            } else {
                (x, 1)
            };
            for i in 0..copies {
                let at = Affine::trs(first + i as f32 * l.every, y, 0.0, 1.0, 1.0);
                let look = Look { at, z: l.z, alpha, flash: false };
                rig::draw(self.art, l.rig, Play { clip: l.clip, t: clock }, None, look, self.out);
            }
        }
    }

    /// El reloj del jefe: el de la fase (el mismo de sus cajas animadas). En las tarjetas cuenta hacia el 0, para que el
    /// clip no salte al empezar la pelea.
    fn boss_clock(&self) -> f32 {
        let s = self.s;
        match s.intro_state {
            INTRO_STATE_BATTLE => s.intro_timer - INTRO_CARD_START - INTRO_READY_LEN - INTRO_SPAWN_DELAY,
            INTRO_STATE_SPAWN => s.intro_timer - INTRO_SPAWN_DELAY,
            _ => self.g.phase_t,
        }
    }

    /// El ataque en curso: el traje del que empezo mas tarde, y cuanto lleva.
    fn attack(&self) -> Option<(Bind, f32)> {
        let (g, now) = (self.g, self.g.phase_t);
        if g.life.dead || g.transition > 0.0 || self.s.intro_state != INTRO_STATE_FIGHT {
            return None;
        }
        let mut best: Option<(Bind, f32)> = None;
        for b in self.art.binds().filter(|b| in_phase(b.phase_mask, g.life.phase)) {
            let i = b.index as usize;
            let (since, until) = match b.role {
                Role::OnTrigger => (g.shot_at.get(i).map_or(f32::INFINITY, |t| now - t), g.next_fire.until(i, now)),
                Role::OnGroup => (g.next_group.since(i, now), g.next_group.until(i, now)),
                Role::OnBeam => (g.next_beam.since(i, now), g.next_beam.until(i, now)),
                Role::OnMove => (g.next_move.since(i, now), g.next_move.until(i, now)),
                Role::OnRide => (g.next_ride.since(i, now), g.next_ride.until(i, now)),
                _ => continue,
            };
            // ya viene el siguiente, o todavia dura el anterior
            let t = if until <= b.lead { b.lead - until } else { since + b.lead } + self.behind;
            let Some(r) = self.art.rig(b.rig) else { continue };
            if t >= 0.0 && t < self.art.clip(&r, b.clip).secs && best.is_none_or(|(_, u)| t < u) {
                best = Some((b, t));
            }
        }
        best
    }

    fn boss(&mut self) {
        let g = self.g;
        let (x, y) = self.between(g.boss_pos(), |w| Some(w.boss_pos()));
        let flash = self.s.enemy.hit_flash > HIT_FLASH_TIME * 2.0 / 3.0;
        let base = find(self.art, Role::Boss, ANY, g.life.phase);
        let base = base.map(|b| (b, self.boss_clock() + self.behind));
        let special = if g.life.dead {
            find(self.art, Role::BossDead, ANY, g.life.phase).map(|b| (b, (g.dead_t + self.behind).max(0.0)))
        } else if let Some((old, t)) = g.changing() {
            find(self.art, Role::BossChange, old, old).map(|b| (b, (t + self.behind).max(0.0)))
        } else {
            self.attack()
        };
        let Some((b, t)) = special.or(base) else { return };
        let at = |b: &Bind| Affine::trs(x, y, 0.0, b.scale, b.scale);
        let look = Look { at: at(&b), z: b.z, alpha: 1.0, flash };
        let play = Play { clip: b.clip, t };
        // el ataque sale de la pose de reposo y vuelve a ella, si son el mismo titere
        let rest = base.filter(|(r, _)| special.is_some() && !g.life.dead && r.rig == b.rig && b.blend > 0.0);
        let mix = rest.and_then(|(r, rt)| {
            let secs = self.art.rig(b.rig).map_or(0.0, |rig| self.art.clip(&rig, b.clip).secs);
            let k = (t.min(secs - t) / b.blend).clamp(0.0, 1.0);
            (k < 1.0).then_some((Play { clip: r.clip, t: rt }, 1.0 - k * k * (3.0 - 2.0 * k)))
        });
        rig::draw(self.art, b.rig, play, mix, look, self.out);
    }

    fn minions(&mut self) {
        let g = self.g;
        for (i, m, s) in g.live_minions() {
            let Some(b) = find(self.art, Role::Minion, m.tag, g.life.phase) else { continue };
            let same = |w: &CustomState| {
                let p = w.minions.all()[i];
                (p.alive && p.tag == m.tag && p.t < m.t).then_some((p.x, p.y))
            };
            let at = self.between((m.x, m.y), same);
            let h = if s.shape == super::super::hitbox::ShapeKind::Circle { s.half_w } else { s.half_h };
            let f = g.flyers[i];
            let flash = m.flash > HIT_FLASH_TIME * 2.0 / 3.0;
            self.wear(&b, at, (2.0 * s.half_w, 2.0 * h), (f.vx, f.vy), m.t, flash);
        }
    }

    fn shots(&mut self) {
        let g = self.g;
        for (i, p) in g.projs.active().iter().enumerate().filter(|(_, p)| p.kind != 0) {
            let Some(b) = find(self.art, Role::Shot, p.tag, g.life.phase) else { continue };
            let same = |w: &CustomState| {
                let q = w.projs.all()[i];
                (q.kind != 0 && q.tag == p.tag && q.t < p.t).then_some((q.x, q.y))
            };
            let at = self.between((p.x, p.y), same);
            self.wear(&b, at, (2.0 * p.r, 2.0 * p.r), (p.vx, p.vy), p.t, false);
        }
    }

    /// Un haz se dibuja hacia la derecha desde su origen y se estira a su largo y su grosor.
    fn beams(&mut self) {
        let g = self.g;
        for (i, p) in g.beam_poses() {
            let role = if p.active { Role::Beam } else { Role::BeamWarn };
            let Some(b) = find(self.art, role, i as u8, g.life.phase) else { continue };
            let (x, y) = self.between((p.x, p.y), |w| w.beam_poses().find(|(j, _)| *j == i).map(|(_, q)| (q.x, q.y)));
            let t = g.beams[i].t - if p.active { g.spec().beams[i].telegraph_secs } else { 0.0 };
            let fit = |have: f32, drawn: f32| if drawn > 0.0 { have / drawn } else { 1.0 };
            let at = Affine::trs(x, y, p.angle, fit(p.length, b.w) * b.scale, fit(p.width, b.h) * b.scale);
            let look = Look { at, z: b.z, alpha: 1.0, flash: false };
            rig::draw(self.art, b.rig, Play { clip: b.clip, t: (t + self.behind).max(0.0) }, None, look, self.out);
        }
    }

    fn platforms(&mut self) {
        let g = self.g;
        for i in (0..g.plats.len()).filter(|&i| g.plat_on(i)) {
            let Some(b) = find(self.art, Role::Platform, i as u8, g.life.phase) else { continue };
            let p = &g.plats[i];
            let at = self.between((p.x, p.top_y()), |w| Some((w.plats[i].x, w.plats[i].top_y())));
            self.wear(&b, at, (2.0 * p.half_w, b.h), (0.0, 0.0), g.time, false);
        }
    }

    fn switches(&mut self) {
        let g = self.g;
        for (i, x, y, ready) in g.switch_poses() {
            let role = if ready { Role::Switch } else { Role::SwitchIdle };
            let Some(b) = find(self.art, role, i as u8, g.life.phase) else { continue };
            let at = self.between((x, y), |w| w.switch_poses().find(|s| s.0 == i).map(|s| (s.1, s.2)));
            let r = 2.0 * g.spec().switches[i].radius;
            self.wear(&b, at, (r, r), (0.0, 0.0), g.time, false);
        }
    }
}

/// Quita de la vista de formas lo que ya tiene dibujo, para que solo se pinte lo que falta vestir.
pub fn undressed(art: &Art, s: &GameState, v: &mut CustomView) {
    let g = game_ref(s);
    let ph = g.life.phase;
    let has = |role: Role, i: u8| find(art, role, i, ph).is_some();
    v.plats.retain(|p| !has(Role::Platform, p.index));
    v.projs.retain(|p| !has(Role::Shot, p.index));
    v.beams.retain(|b| !has(if b.active { Role::Beam } else { Role::BeamWarn }, b.index));
    v.minions.retain(|m| !has(Role::Minion, m.index));
    v.switches.retain(|w| !has(if w.ready { Role::Switch } else { Role::SwitchIdle }, w.index));
    if has(Role::Boss, ANY) {
        v.boxes.n = 0;
        (v.boss.half_w, v.boss.half_h) = (0.0, 0.0);
    }
}
