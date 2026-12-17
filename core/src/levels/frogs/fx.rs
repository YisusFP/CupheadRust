// Efectos de un solo uso de las ranas (prefabs Effect: solo se ven, no chocan). Viven en la simulacion porque
// nacen en sus eventos: Short.Shoot (chispa de la bola de fuego), Short.ShootClap (destello del aplauso) y
// ShortClapBullet.go_cr (rebote contra techo y suelo). Cada uno dura lo que su clip hasta OnEffectComplete.

pub const MAX_FX: usize = 8;

pub const FX_SPARK_A: u8 = 0; // anim_level_frogs_short_fireball_spark_a (0.2917 s)
pub const FX_SPARK_B: u8 = 1; // _spark_b (0.25 s)
pub const FX_SPARK_C: u8 = 2; // _spark_c (0.25 s)
pub const FX_CLAP: u8 = 3; // anim_level_frogs_clap_effect_a (0.1667 s)
pub const FX_BOUNCE: u8 = 4; // anim_level_frogs_short_clap_bounce_a (0.2917 s)

const LEN: [f32; 5] = [0.291_666_66, 0.25, 0.25, 0.166_666_67, 0.291_666_66];

#[derive(Clone, Copy, Default, Debug)]
pub struct Fx {
    pub alive: bool,
    pub kind: u8,
    pub flip_x: bool, // escala x -1
    pub flip_y: bool, // escala y -1
    pub x: f32,
    pub y: f32,
    pub age: f32,
}

/// Crea un efecto en el primer hueco libre (si no hay, se pierde: solo es visual).
pub fn spawn(list: &mut [Fx; MAX_FX], kind: u8, x: f32, y: f32, flip_x: bool, flip_y: bool) {
    if let Some(f) = list.iter_mut().find(|f| !f.alive) {
        *f = Fx { alive: true, kind, flip_x, flip_y, x, y, age: 0.0 };
    }
}

/// Avanza los clips y borra los que llegaron a OnEffectComplete.
pub fn step(list: &mut [Fx; MAX_FX], dt: f32) {
    for f in list.iter_mut().filter(|f| f.alive) {
        f.age += dt;
        if f.age >= LEN[f.kind as usize] {
            f.alive = false;
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn effects_end_with_their_clip() {
        let mut l = [Fx::default(); MAX_FX];
        spawn(&mut l, FX_CLAP, 1.0, 2.0, false, false);
        spawn(&mut l, FX_BOUNCE, 3.0, 360.0, false, true);
        for _ in 0..11 {
            step(&mut l, 1.0 / 60.0);
        }
        assert!(!l[0].alive, "el destello dura 0.1667 s");
        assert!(l[1].alive && l[1].flip_y, "el rebote del techo dura 0.2917 s y va invertido");
    }
}
