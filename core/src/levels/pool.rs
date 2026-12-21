//! Pool de objetos de tamano fijo con indices estables, para proyectiles y esbirros de un jefe.
//! Sin `Vec` (el core corre en PSP sin `alloc`) y `Copy`, asi cabe en `GameState.level_data`.
//!
//! Reglas que otros sistemas ya suponen (objetivos de dano diferidos, `target` = indice + 1):
//! - un objeto vivo nunca cambia de indice: no hay `swap_remove`;
//! - `add` reutiliza el primer hueco libre y, si no hay, el siguiente indice nuevo;
//! - `active()` llega hasta el ultimo indice usado, asi que puede contener huecos (`is_free`).
#![allow(dead_code)] // biblioteca: no todos los jefes usan todas las piezas todavia
use core::ops::{Index, IndexMut};

/// Un elemento del pool sabe decir si su casilla esta libre (en Beppi: `kind == 0`).
pub trait Slot: Copy + Default {
    fn is_free(&self) -> bool;
}

#[derive(Clone, Copy)]
pub struct Pool<T: Slot, const N: usize> {
    items: [T; N],
    used: u8,
}

impl<T: Slot, const N: usize> Default for Pool<T, N> {
    fn default() -> Self {
        const { assert!(N <= u8::MAX as usize) };
        Pool { items: [T::default(); N], used: 0 }
    }
}

impl<T: Slot, const N: usize> Pool<T, N> {
    pub const fn capacity(&self) -> usize {
        N
    }

    /// Cuantas casillas, contando huecos, hay hasta el ultimo objeto vivo (marca de agua).
    pub fn used(&self) -> usize {
        self.used as usize
    }

    /// Casillas hasta la marca de agua. Pueden incluir huecos libres.
    pub fn active(&self) -> &[T] {
        &self.items[..self.used as usize]
    }

    pub fn active_mut(&mut self) -> &mut [T] {
        &mut self.items[..self.used as usize]
    }

    /// Todas las casillas, usadas o no.
    pub fn all(&self) -> &[T; N] {
        &self.items
    }

    /// Guarda `o` en el primer hueco libre (o al final) y devuelve su indice; `None` si esta lleno.
    pub fn add(&mut self, o: T) -> Option<usize> {
        let used = self.used as usize;
        let i = self.items[..used].iter().position(T::is_free).unwrap_or(used);
        if i < N {
            self.items[i] = o;
            self.used = self.used.max((i + 1) as u8);
            Some(i)
        } else {
            None
        }
    }

    /// Hay un hueco libre antes de `slot`: un `add` hecho ahora ocuparia un indice que ya se recorrio.
    pub fn hole_before(&self, slot: usize) -> bool {
        self.items[..slot].iter().any(T::is_free)
    }

    /// Baja la marca de agua mientras la ultima casilla este libre. Llamar al terminar de recorrer.
    pub fn trim(&mut self) {
        while self.used > 0 && self.items[self.used as usize - 1].is_free() {
            self.used -= 1;
        }
    }

    pub fn clear(&mut self) {
        self.items = [T::default(); N];
        self.used = 0;
    }
}

impl<T: Slot, const N: usize> Index<usize> for Pool<T, N> {
    type Output = T;
    fn index(&self, i: usize) -> &T {
        &self.items[i]
    }
}

impl<T: Slot, const N: usize> IndexMut<usize> for Pool<T, N> {
    fn index_mut(&mut self, i: usize) -> &mut T {
        &mut self.items[i]
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[derive(Clone, Copy, Default, PartialEq, Debug)]
    struct P(u8);
    impl Slot for P {
        fn is_free(&self) -> bool {
            self.0 == 0
        }
    }

    #[test]
    fn indices_stay_put_and_holes_are_reused() {
        let mut p: Pool<P, 4> = Pool::default();
        assert_eq!((p.add(P(1)), p.add(P(2)), p.add(P(3))), (Some(0), Some(1), Some(2)));
        p[1] = P(0);
        assert_eq!(p.active().len(), 3);
        assert!(p.hole_before(2) && !p.hole_before(1));
        assert_eq!(p.add(P(9)), Some(1));
        assert_eq!((p[0], p[1], p[2]), (P(1), P(9), P(3)));
    }

    #[test]
    fn full_pool_rejects_and_trim_lowers_the_watermark() {
        let mut p: Pool<P, 3> = Pool::default();
        for v in 1..=3 {
            p.add(P(v));
        }
        assert_eq!(p.add(P(7)), None);
        p[2] = P(0);
        p[1] = P(0);
        assert_eq!(p.used(), 3);
        p.trim();
        assert_eq!(p.used(), 1);
        p.clear();
        assert_eq!((p.used(), p.all()[0]), (0, P(0)));
        assert_eq!(p.capacity(), 3);
    }
}
