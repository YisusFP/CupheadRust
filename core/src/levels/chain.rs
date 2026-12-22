//! Cuerpos articulados: segmentos que pasan por donde paso la cabeza, a separacion constante. Para el cuello y la cola
//! de Grim Matchstick, las columnas de Djimmi, un tren o cualquier ataque tipo serpiente.
//!
//! `Chain<N>` recuerda el rastro de la cabeza en un buffer circular de tamano fijo (sin `alloc`, `Copy`): guarda una
//! muestra cada `spacing / 4` px recorridos, no cada cuadro. Por eso el cuerpo tiene la misma forma con cualquier
//! velocidad o `dt`, y se queda quieto si la cabeza se detiene.
//!
//! La separacion se mide sobre el camino: en una curva los segmentos quedan un poco mas cerca en linea recta.
//!
//! ```text
//! let mut cola: Chain<12> = Chain::new(self.x, self.y, 40.0);
//! cola.move_to(self.x, self.y); // cada cuadro, despues de mover la cabeza
//! for (x, y) in cola.iter() { .. }
//! ```
#![allow(dead_code)] // biblioteca: no todos los jefes usan todas las piezas todavia
use super::proj::{angle_of, rotate};
use crate::math::{floorf, sqrtf};

/// Muestras del rastro por cada separacion entre segmentos: cuanto se ajusta el cuerpo a una curva cerrada.
const SUB: usize = 4;

/// Una cabeza y hasta `N` segmentos detras. Con todos los bytes en cero es valida y no tiene segmentos.
#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Chain<const N: usize> {
    head: [f32; 2],
    /// Muestras del rastro, cada `spacing / SUB` px de camino, en circulo: antes de `newest` van las mas viejas.
    trail: [[[f32; 2]; SUB]; N],
    /// La ultima que salio del buffer: el segmento `N` queda entre ella y la mas vieja.
    dropped: [f32; 2],
    spacing: f32,
    /// Camino recorrido desde la muestra mas reciente.
    ahead: f32,
    newest: u16,
    len: u16,
}

impl<const N: usize> Chain<N> {
    const CAP: usize = {
        assert!(N >= 1 && N * SUB <= u16::MAX as usize);
        N * SUB
    };

    /// Los `N` segmentos enrollados en la cabeza: salen uno por uno conforme avanza. Con `spacing` <= 0 van siempre
    /// pegados a ella.
    pub const fn new(x: f32, y: f32, spacing: f32) -> Self {
        let p = [x, y];
        let _ = Self::CAP; // comprueba `N` al compilar
        Chain { head: p, trail: [[p; SUB]; N], dropped: p, spacing, ahead: 0.0, newest: 0, len: N as u16 }
    }

    /// Ya extendida en linea recta desde la cabeza hacia `degrees` (0 = la cola queda a la derecha, 90 = arriba).
    pub fn stretched(x: f32, y: f32, degrees: f32, spacing: f32) -> Self {
        let mut c = Self::new(x, y, spacing);
        let (dx, dy) = rotate(c.step(), 0.0, degrees);
        let back = |i: usize| [x + dx * i as f32, y + dy * i as f32];
        for i in 0..Self::CAP {
            *c.slot(i) = back(i);
        }
        c.dropped = back(Self::CAP);
        c
    }

    /// Con menos segmentos (maximo `N`). El rastro se guarda igual, asi que puede volver a crecer.
    pub const fn with_len(mut self, len: usize) -> Self {
        self.set_len(len);
        self
    }

    pub const fn set_len(&mut self, len: usize) {
        self.len = if len < N { len } else { N } as u16;
    }

    pub const fn len(&self) -> usize {
        self.len as usize
    }

    pub const fn is_empty(&self) -> bool {
        self.len == 0
    }

    pub const fn head(&self) -> (f32, f32) {
        (self.head[0], self.head[1])
    }

    /// Px de camino entre dos muestras (0 = cadena sin separacion).
    fn step(&self) -> f32 {
        if self.spacing > 0.0 && self.spacing.is_finite() { self.spacing / SUB as f32 } else { 0.0 }
    }

    /// Casilla de la muestra `i`, contando hacia atras desde la mas reciente.
    fn index(&self, i: usize) -> (usize, usize) {
        let k = (self.newest as usize + Self::CAP - i) % Self::CAP;
        (k / SUB, k % SUB)
    }

    fn slot(&mut self, i: usize) -> &mut [f32; 2] {
        let (a, b) = self.index(i);
        &mut self.trail[a][b]
    }

    fn sample(&self, i: usize) -> [f32; 2] {
        let (a, b) = self.index(i);
        if i < Self::CAP { self.trail[a][b] } else { self.dropped }
    }

    /// Lleva la cabeza a (`x`, `y`) en linea recta; el cuerpo la sigue. Un punto que no es finito se ignora.
    pub fn move_to(&mut self, x: f32, y: f32) {
        let (dx, dy) = (x - self.head[0], y - self.head[1]);
        let (dist, step) = (sqrtf(dx * dx + dy * dy), self.step());
        if !dist.is_finite() {
            return;
        }
        self.head = [x, y];
        if step <= 0.0 || dist <= 0.0 {
            return;
        }
        let walked = self.ahead + dist;
        let n = floorf(walked / step);
        self.ahead = (walked - n * step).clamp(0.0, step);
        // en un salto muy largo solo importan las ultimas que caben; se miden desde la cabeza para no perder precision
        for i in (0..(n as usize).min(Self::CAP + 1)).rev() {
            let k = ((self.ahead + i as f32 * step) / dist).min(1.0);
            self.dropped = self.sample(Self::CAP - 1);
            self.newest = ((self.newest as usize + 1) % Self::CAP) as u16;
            *self.slot(0) = [x - dx * k, y - dy * k];
        }
    }

    /// Mueve todo el cuerpo a la vez, sin que avance por su rastro (scroll, sacudida, un jefe que carga la cadena).
    pub fn shift(&mut self, dx: f32, dy: f32) {
        let ends = [&mut self.head, &mut self.dropped];
        for p in self.trail.as_flattened_mut().iter_mut().chain(ends) {
            *p = [p[0] + dx, p[1] + dy];
        }
    }

    /// Centro del segmento `i` (0 = el que va detras de la cabeza). Uno que no existe da el ultimo.
    pub fn segment(&self, i: usize) -> (f32, f32) {
        let step = self.step();
        if step <= 0.0 || self.is_empty() {
            return self.head();
        }
        // esta a (i + 1) * SUB muestras de la cabeza, que ya va `ahead` delante de la mas reciente
        let back = (i.min(self.len() - 1) + 1) * SUB;
        let (a, b, k) = (self.sample(back), self.sample(back - 1), self.ahead / step);
        (a[0] + (b[0] - a[0]) * k, a[1] + (b[1] - a[1]) * k)
    }

    /// Grados hacia donde mira el segmento `i`: al que lleva delante (0 = derecha, contra reloj; 0 si estan juntos).
    pub fn angle(&self, i: usize) -> f32 {
        let i = i.min(self.len().saturating_sub(1));
        let (x, y) = self.segment(i);
        let (fx, fy) = if i == 0 { self.head() } else { self.segment(i - 1) };
        angle_of(fx - x, fy - y)
    }

    /// Los centros de los segmentos, del mas cercano a la cabeza al de la punta.
    pub fn iter(&self) -> impl Iterator<Item = (f32, f32)> + '_ {
        (0..self.len()).map(|i| self.segment(i))
    }
}

#[cfg(test)]
mod tests {
    use super::super::path::{Figure8, Orbit, Path};
    use super::*;
    use std::vec::Vec;

    fn dist(a: (f32, f32), b: (f32, f32)) -> f32 {
        (a.0 - b.0).hypot(a.1 - b.1)
    }

    /// Punto a `back` px del final de una linea quebrada, medidos sobre ella (la respuesta exacta, en f64).
    fn along(path: &[(f32, f32)], mut back: f64) -> (f32, f32) {
        for w in path.windows(2).rev() {
            let (a, b) = ((w[0].0 as f64, w[0].1 as f64), (w[1].0 as f64, w[1].1 as f64));
            let d = (b.0 - a.0).hypot(b.1 - a.1);
            if back <= d && d > 0.0 {
                let k = back / d;
                return ((b.0 + (a.0 - b.0) * k) as f32, (b.1 + (a.1 - b.1) * k) as f32);
            }
            back -= d;
        }
        path[0]
    }

    #[test]
    fn a_straight_run_leaves_one_segment_every_spacing() {
        let mut c: Chain<4> = Chain::new(0.0, 0.0, 10.0);
        assert!(c.iter().all(|p| p == (0.0, 0.0)), "enrollada");
        for k in 1..=25 {
            c.move_to(k as f32, 0.0);
        }
        // recorrio 25 px: salieron dos y los demas siguen en el origen
        let xs: Vec<_> = c.iter().map(|p| p.0).collect();
        assert!((xs[0] - 15.0).abs() < 1e-3 && (xs[1] - 5.0).abs() < 1e-3, "{xs:?}");
        assert_eq!((xs[2], xs[3]), (0.0, 0.0));
        for k in 26..=200 {
            c.move_to(k as f32, 0.0);
            for (i, p) in c.iter().enumerate() {
                assert!((p.0 - (k as f32 - 10.0 * (i + 1) as f32).max(0.0)).abs() < 1e-3 && p.1 == 0.0);
            }
        }
        assert_eq!((c.head(), c.angle(0), c.angle(3)), ((200.0, 0.0), 0.0, 0.0));
    }

    #[test]
    fn segments_walk_the_exact_path_of_the_head() {
        let f = Figure8::new(0.0, 0.0, 400.0, 150.0, 7.0);
        let mut path = std::vec![f.at(0.0)];
        let mut c: Chain<12> = Chain::new(path[0].0, path[0].1, 40.0);
        for k in 1..900 {
            let p = f.at(k as f32 / 60.0);
            path.push(p);
            c.move_to(p.0, p.1);
            for (i, s) in c.iter().enumerate() {
                let want = along(&path, 40.0 * (i + 1) as f64);
                assert!(dist(s, want) < 0.6, "cuadro {k}, segmento {i}: {s:?} != {want:?}");
            }
        }
    }

    #[test]
    fn the_shape_does_not_depend_on_speed_or_dt() {
        let o = Orbit::circle(0.0, 0.0, 200.0, 5.0);
        let run = |steps: u32| {
            let mut c: Chain<8> = Chain::new(200.0, 0.0, 30.0);
            for k in 1..=steps {
                let (x, y) = o.at(4.0 * k as f32 / steps as f32);
                c.move_to(x, y);
            }
            c
        };
        let (slow, fast) = (run(960), run(120));
        for i in 0..8 {
            assert!(dist(slow.segment(i), fast.segment(i)) < 0.5, "{:?} {:?}", slow.segment(i), fast.segment(i));
            // todos sobre el circulo y a 30 px de arco del anterior
            let (x, y) = slow.segment(i);
            assert!((x.hypot(y) - 200.0).abs() < 0.3);
            let front = if i == 0 { slow.head() } else { slow.segment(i - 1) };
            assert!((dist(front, (x, y)) - 2.0 * 200.0 * (30.0f32 / 400.0).sin()).abs() < 0.3);
            // miran hacia delante, casi por la tangente
            let tangent = y.atan2(x).to_degrees() + 90.0;
            let off = (slow.angle(i) - tangent + 540.0).rem_euclid(360.0) - 180.0;
            assert!((off - 4.3).abs() < 0.5, "{off}");
        }
    }

    #[test]
    fn a_still_head_keeps_the_body_still() {
        let mut c: Chain<5> = Chain::stretched(0.0, 0.0, 180.0, 20.0);
        c.move_to(7.0, 3.0);
        let before = c;
        for _ in 0..100 {
            c.move_to(7.0, 3.0);
        }
        assert_eq!(c, before);
        for bad in [f32::NAN, f32::INFINITY] {
            c.move_to(bad, 0.0);
            assert_eq!(c, before, "un punto danado se ignora");
        }
    }

    #[test]
    fn stretched_shift_and_length() {
        let mut c: Chain<6> = Chain::stretched(100.0, 50.0, 90.0, 25.0);
        for (i, p) in c.iter().enumerate() {
            assert!(dist(p, (100.0, 50.0 + 25.0 * (i + 1) as f32)) < 1e-3, "{p:?}");
        }
        assert!((c.angle(2) + 90.0).abs() < 1e-3, "la cola queda arriba y mira hacia abajo");
        let before: Vec<_> = c.iter().collect();
        c.shift(-10.0, 4.0);
        assert_eq!(c.head(), (90.0, 54.0));
        assert!(c.iter().zip(&before).all(|(a, b)| dist(a, (b.0 - 10.0, b.1 + 4.0)) < 1e-3));
        // pierde segmentos y los recupera donde irian
        c.set_len(2);
        assert_eq!((c.len(), c.iter().count(), c.segment(5)), (2, 2, c.segment(1)));
        c.set_len(99);
        assert_eq!(c.len(), 6);
        assert!(dist(c.segment(5), (90.0, 204.0)) < 1e-3);
        c.set_len(0);
        assert!(c.is_empty() && c.iter().next().is_none());
        assert_eq!((c.segment(0), c.angle(0)), (c.head(), 0.0));
        assert_eq!(Chain::<6>::new(0.0, 0.0, 5.0).with_len(3).len(), 3);
    }

    #[test]
    fn a_huge_jump_lays_the_body_along_it() {
        for far in [1000.0f32, 1.0e6, 1.0e12] {
            let mut c: Chain<3> = Chain::new(0.0, 0.0, 12.0);
            c.move_to(far, 0.0);
            for (i, p) in c.iter().enumerate() {
                let slack = 1e-3 + far * 1e-6; // lo que redondea un f32 de ese tamano
                assert!((p.0 - (far - 12.0 * (i + 1) as f32)).abs() <= slack && p.1 == 0.0, "{far}: {p:?}");
            }
        }
        let mut c: Chain<3> = Chain::new(0.0, 0.0, 1.0e-30);
        c.move_to(1.0e30, 1.0);
        assert!(c.iter().all(|p| p.0.is_finite() && p.1.is_finite()));
    }

    #[test]
    fn without_spacing_it_rides_on_the_head() {
        for spacing in [0.0, -5.0, f32::NAN, f32::INFINITY] {
            let mut c: Chain<3> = Chain::new(1.0, 1.0, spacing);
            c.move_to(9.0, 9.0);
            assert!(c.iter().all(|p| p == (9.0, 9.0)));
        }
        // en ceros, como `level_data` antes de iniciar el nivel
        let mut z: Chain<3> = unsafe { core::mem::zeroed() };
        z.move_to(5.0, 5.0);
        assert!(z.is_empty() && z.head() == (5.0, 5.0));
    }

    #[test]
    fn same_moves_same_body() {
        let run = || {
            let (mut c, mut h): (Chain<10>, u64) = (Chain::new(0.0, 0.0, 17.0), 0xcbf2_9ce4_8422_2325);
            let mut rng = 7u32;
            for _ in 0..2000 {
                let mut r = || (crate::rng::next_rand(&mut rng) % 41) as f32 - 20.0;
                let (x, y) = c.head();
                c.move_to(x + r(), y + r());
                for (x, y) in c.iter() {
                    h = (h ^ x.to_bits() as u64 ^ ((y.to_bits() as u64) << 32)).wrapping_mul(0x0100_0000_01b3);
                }
            }
            h
        };
        assert_eq!(run(), run());
    }
}
