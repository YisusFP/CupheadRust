//! Reproductor de clips por cuadros. Reemplaza el `anim_timer` + `fired_this_anim` (o el `prev_t < 0.9583 && t >= 0.9583`)
//! que cada jefe de la Isla 1 repite para soltar un ataque o un sonido en el cuadro exacto del sprite.
//!
//! ```text
//! const ESCUPE: AnimClip = AnimClip::hold(24.0, 31);
//! let prev = self.anim.step(dt);
//! if self.anim.crossed_frame(prev, 23) { self.disparar(); } // una sola vez, cuando aparece el cuadro 23
//! if self.anim.done() { self.anim.play(REPOSO); }
//! ```
//! El reloj es el tiempo desde que empezo el clip y no se reinicia en cada vuelta: `crossed_frame` no pierde ni repite
//! un cuadro al dar la vuelta, ni con un `dt` tan largo que se salte varios. Para un `AnimatorController` completo, con
//! transiciones y parametros, esta `crate::animctl`.
#![allow(dead_code)] // biblioteca: no todos los jefes usan todas las piezas todavia
use crate::math::floorf;

/// Una animacion de `frames` cuadros.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct AnimClip {
    /// Cuadros por segundo (Cuphead usa 24; 0 = quieto en el primero).
    pub fps: f32,
    pub frames: u16,
    /// Al terminar vuelve a empezar.
    pub looping: bool,
    /// Si no se repite: al terminar se queda en el ultimo cuadro (si no, desaparece).
    pub hold_last: bool,
}

impl AnimClip {
    /// Se repite siempre.
    pub const fn looped(fps: f32, frames: u16) -> Self {
        AnimClip { fps, frames, looping: true, hold_last: false }
    }

    /// Una vez, y se queda en el ultimo cuadro.
    pub const fn hold(fps: f32, frames: u16) -> Self {
        AnimClip { fps, frames, looping: false, hold_last: true }
    }

    /// Una vez, y desaparece (explosiones, polvo).
    pub const fn once(fps: f32, frames: u16) -> Self {
        AnimClip { fps, frames, looping: false, hold_last: false }
    }

    /// Segundo en el que aparece el cuadro `frame`.
    pub fn time_of(&self, frame: u16) -> f32 {
        if self.fps > 0.0 {
            frame as f32 / self.fps
        } else if frame == 0 {
            0.0
        } else {
            f32::INFINITY
        }
    }

    /// Segundos de una pasada.
    pub fn duration(&self) -> f32 {
        self.time_of(self.frames)
    }

    /// Cuadros que han empezado en el segundo `t` sin contar el primero, y sin dar la vuelta.
    fn count(&self, t: f32) -> u32 {
        if !(self.fps > 0.0 && t > 0.0) {
            return 0;
        }
        // `t * fps` redondea distinto que `n / fps`: manda la segunda, que es con la que se compara a mano
        let n = floorf(t * self.fps);
        let n = if (n + 1.0) / self.fps <= t { n + 1.0 } else { n };
        (if n / self.fps > t { n - 1.0 } else { n }) as u32
    }

    /// Cuadro que se ve en el segundo `t`. `None` = nada: ya termino y no se queda, o el clip no tiene cuadros.
    pub fn frame_at(&self, t: f32) -> Option<u16> {
        let (n, last) = (self.count(t), self.frames.checked_sub(1)?);
        if n <= last as u32 {
            Some(n as u16)
        } else if self.looping {
            Some((n % self.frames as u32) as u16)
        } else {
            self.hold_last.then_some(last)
        }
    }

    /// El cuadro `frame` aparecio al pasar de `prev_t` a `t`. El primero cuenta en el paso que arranca el clip.
    pub fn crossed(&self, prev_t: f32, t: f32, frame: u16) -> bool {
        if frame >= self.frames || prev_t >= t {
            return false;
        }
        let (from, to, frame) = (self.count(prev_t), self.count(t), frame as u32);
        if frame == 0 && prev_t <= 0.0 && t > 0.0 {
            return true;
        }
        if !self.looping {
            return from < frame && frame <= to;
        }
        // cuantas veces habia salido hasta cada instante: vuelta 0 en `frame`, vuelta 1 en `frame + frames`...
        let times = |n: u32| if n < frame { 0 } else { (n - frame) / self.frames as u32 + 1 };
        times(to) > times(from)
    }
}

/// Un clip en marcha. Para que espere antes de empezar basta con un `t` negativo. Con todos los bytes en cero es valido: un clip sin cuadros, que no dibuja nada y ya termino.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct AnimState {
    pub clip: AnimClip,
    /// Segundos desde que empezo (no vuelve a 0 en cada vuelta).
    pub t: f32,
}

impl AnimState {
    pub const fn new(clip: AnimClip) -> Self {
        AnimState { clip, t: 0.0 }
    }

    /// Empieza `clip` desde el principio, aunque ya fuera el que estaba.
    pub fn play(&mut self, clip: AnimClip) {
        *self = Self::new(clip);
    }

    /// Cambia a `clip` solo si es otro: se puede llamar cada cuadro sin reiniciarlo. True si cambio.
    pub fn switch_to(&mut self, clip: AnimClip) -> bool {
        let other = self.clip != clip;
        if other {
            self.play(clip);
        }
        other
    }

    /// Avanza el reloj (un `dt` negativo no hace nada) y devuelve el `prev_t` que pide `crossed_frame`.
    pub fn step(&mut self, dt: f32) -> f32 {
        let prev_t = self.t;
        self.t += dt.max(0.0);
        prev_t
    }

    /// El cuadro `frame` aparecio en el ultimo `step`, que devolvio `prev_t`: true una sola vez por vuelta.
    pub fn crossed_frame(&self, prev_t: f32, frame: u16) -> bool {
        self.clip.crossed(prev_t, self.t, frame)
    }

    /// Cuadro que se dibuja (`None` = nada).
    pub fn frame(&self) -> Option<u16> {
        self.clip.frame_at(self.t)
    }

    /// Ya paso el ultimo cuadro. Uno que se repite nunca termina.
    pub fn done(&self) -> bool {
        !self.clip.looping && self.t >= self.clip.duration()
    }

    /// Vueltas completas.
    pub fn loops(&self) -> u32 {
        self.clip.count(self.t).checked_div(self.clip.frames as u32).unwrap_or(0)
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::vec::Vec;

    const DT: f32 = 1.0 / 60.0;

    /// Pasos en los que aparece `frame` en `n` pasos de `dt`.
    fn crossings(clip: AnimClip, frame: u16, dt: f32, n: u32) -> Vec<u32> {
        let mut a = AnimState::new(clip);
        (0..n)
            .filter(|_| {
                let prev = a.step(dt);
                a.crossed_frame(prev, frame)
            })
            .collect()
    }

    #[test]
    fn frames_follow_the_clock_in_each_mode() {
        let (cycle, stay, gone) = (AnimClip::looped(10.0, 4), AnimClip::hold(10.0, 4), AnimClip::once(10.0, 4));
        for (t, frame) in [(0.0, 0), (0.05, 0), (0.1, 1), (0.25, 2), (0.39, 3)] {
            for c in [cycle, stay, gone] {
                assert_eq!(c.frame_at(t), Some(frame), "{c:?} en {t}");
            }
        }
        assert_eq!((cycle.frame_at(0.4), stay.frame_at(0.4), gone.frame_at(0.4)), (Some(0), Some(3), None));
        assert_eq!((cycle.frame_at(10.75), stay.frame_at(99.0), gone.frame_at(99.0)), (Some(3), Some(3), None));
        assert_eq!((cycle.duration(), cycle.time_of(3)), (0.4, 0.3));
        let at = |clip, t| AnimState { clip, t };
        assert!(!at(stay, 0.39).done() && at(stay, 0.4).done() && at(gone, 0.4).done() && !at(cycle, 99.0).done());
        assert_eq!((at(cycle, 0.39).loops(), at(cycle, 1.25).loops()), (0, 3));
    }

    #[test]
    fn a_frame_is_crossed_exactly_when_it_shows_up() {
        for clip in
            [AnimClip::looped(24.0, 7), AnimClip::hold(24.0, 7), AnimClip::looped(12.0, 5), AnimClip::once(30.0, 9)]
        {
            for dt in [DT, 1.0 / 30.0, 1.0 / 144.0, crate::levels::seq::UNITY_DT] {
                let mut a = AnimState::new(clip);
                let mut shown = None;
                for k in 0..1500 {
                    let prev = a.step(dt);
                    let crossed: Vec<u16> = (0..clip.frames).filter(|f| a.crossed_frame(prev, *f)).collect();
                    let now = a.frame();
                    if now != shown && now.is_some() {
                        assert_eq!(crossed.last(), now.as_ref(), "{clip:?} dt={dt} paso {k}");
                    } else {
                        assert!(crossed.is_empty(), "{clip:?} dt={dt} paso {k}: {crossed:?}");
                    }
                    shown = now;
                }
            }
        }
    }

    #[test]
    fn a_frame_starts_at_its_exact_instant() {
        for fps in [12.0f32, 15.0, 23.976, 24.0, 30.0, 59.94] {
            let clip = AnimClip::looped(fps, u16::MAX);
            for frame in 1..5000 {
                let t = clip.time_of(frame);
                assert_eq!(clip.frame_at(t), Some(frame), "{fps} fps");
                assert_eq!(clip.frame_at(t.next_down()), Some(frame - 1), "{fps} fps");
            }
        }
    }

    #[test]
    fn it_replaces_the_comparison_written_by_hand() {
        // lo que hacen la papa, el rabano y el Diablo: `prev_t < X && t >= X`, con X = cuadro / fps
        for fps in [12.0f32, 24.0, 30.0] {
            let clip = AnimClip::hold(fps, 60);
            for frame in 1..60 {
                let (x, mut t) = (frame as f32 / fps, 0.0f32);
                let by_hand: Vec<u32> = (0..400)
                    .filter(|_| {
                        let prev_t = t;
                        t += DT;
                        prev_t < x && t >= x
                    })
                    .collect();
                assert_eq!(by_hand.len(), 1);
                assert_eq!(crossings(clip, frame, DT, 400), by_hand, "{fps} fps, cuadro {frame}");
            }
        }
    }

    #[test]
    fn a_loop_fires_once_per_lap_and_a_single_clip_once() {
        // 8 cuadros a 24 fps: una vuelta cada 20 pasos
        let laps = crossings(AnimClip::looped(24.0, 8), 6, DT, 200);
        assert_eq!(laps.len(), 10);
        assert!(laps.windows(2).all(|w| (19..=21).contains(&(w[1] - w[0]))), "{laps:?}");
        assert_eq!(crossings(AnimClip::looped(24.0, 8), 0, DT, 200)[0], 0, "el primero, al arrancar");
        for clip in [AnimClip::hold(24.0, 8), AnimClip::once(24.0, 8)] {
            assert_eq!(crossings(clip, 0, DT, 500), [0]);
            assert_eq!(crossings(clip, 7, DT, 500).len(), 1);
            assert!(crossings(clip, 8, DT, 500).is_empty(), "no existe");
        }
        assert!(crossings(AnimClip::looped(24.0, 8), 8, DT, 500).is_empty());
    }

    #[test]
    fn a_long_step_skips_no_frame() {
        let mut a = AnimState::new(AnimClip::looped(24.0, 8));
        a.t = 0.2; // cuadro 4
        let prev = a.step(0.25); // hasta el 2 de la vuelta siguiente
        let seen: Vec<u16> = (0..8).filter(|f| a.crossed_frame(prev, *f)).collect();
        assert_eq!((seen, a.frame()), (std::vec![0, 1, 2, 5, 6, 7], Some(2)));
        let prev = a.step(100.0);
        assert!((0..8).all(|f| a.crossed_frame(prev, f)));
        let mut b = AnimState::new(AnimClip::once(24.0, 8));
        let prev = b.step(9.0);
        assert!((0..8).all(|f| b.crossed_frame(prev, f)) && b.done() && b.frame().is_none());
    }

    #[test]
    fn play_restarts_and_switch_does_not() {
        let (idle, spit) = (AnimClip::looped(24.0, 10), AnimClip::hold(24.0, 5));
        let mut a = AnimState::new(idle);
        a.step(0.3);
        assert!(!a.switch_to(idle) && a.t == 0.3);
        assert!(a.switch_to(spit) && a.t == 0.0 && a.clip == spit);
        a.step(0.1);
        a.play(spit);
        assert_eq!(a, AnimState::new(spit));
    }

    #[test]
    fn a_paused_or_delayed_clip_fires_nothing_early() {
        let mut a = AnimState::new(AnimClip::hold(24.0, 5));
        for dt in [0.0, -1.0, f32::NAN] {
            let prev = a.step(dt);
            assert!(a.t == 0.0 && !(0..5).any(|f| a.crossed_frame(prev, f)), "{dt}");
        }
        a.t = -0.1; // espera 0.1 s
        let mut first = 0;
        for k in 1..=20 {
            let prev = a.step(DT);
            if a.crossed_frame(prev, 0) {
                assert_eq!(first, 0, "una sola vez");
                first = k;
            }
        }
        assert!((6..=7).contains(&first), "{first}");
    }

    #[test]
    fn odd_clips_are_harmless() {
        let zero: AnimState = unsafe { core::mem::zeroed() };
        assert!(zero.frame().is_none() && zero.done() && zero.loops() == 0 && !zero.clip.crossed(0.0, 1.0, 0));
        for fps in [0.0, -24.0, f32::NAN] {
            let mut a = AnimState::new(AnimClip::hold(fps, 3));
            let prev = a.step(5.0);
            assert!(a.frame() == Some(0) && !a.done(), "quieto en el primero");
            assert!(a.crossed_frame(prev, 0) && !a.crossed_frame(prev, 1));
        }
        let c = AnimClip::looped(24.0, 3);
        for t in [f32::NAN, f32::INFINITY, f32::MAX, -5.0] {
            let _ = (c.frame_at(t), c.crossed(0.0, t, 2), c.crossed(t, 1.0, 2));
        }
        assert_eq!(crossings(AnimClip::looped(24.0, 1), 0, DT, 120).len(), 48, "un solo cuadro: uno por vuelta");
        assert_eq!((size_of::<AnimClip>(), size_of::<AnimState>()), (8, 12));
    }

    #[test]
    fn same_steps_same_frames() {
        let run = || {
            let (mut a, mut rng) = (AnimState::new(AnimClip::looped(24.0, 13)), 5u32);
            let mut out = Vec::new();
            for _ in 0..3000 {
                let prev = a.step((crate::rng::next_rand(&mut rng) % 30) as f32 / 1000.0);
                out.push((a.t.to_bits(), a.frame(), a.crossed_frame(prev, 4)));
            }
            out
        };
        assert_eq!(run(), run());
    }
}
