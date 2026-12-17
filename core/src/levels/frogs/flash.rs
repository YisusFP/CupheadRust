// HitFlash.cs (Frog_Short, Frog_Tall, Frog_Morphed y Frogs_Tall_Firefly): DamageReceiver.OnDamageTaken -> Flash(0.1).
// flash_cr: mientras time > 0, color de dano WaitForSeconds(0.0416) (3 cuadros) y normal WaitForSeconds(0.0832)
// (5 cuadros); Update resta CupheadTime.Delta a time. Un golpe dentro del ciclo solo recarga time.
use super::sim::MAX_FIREFLIES;

pub const FL_SHORT: usize = 0;
pub const FL_TALL: usize = 1;
pub const FL_MORPHED: usize = 2;
pub const FL_FIREFLY: usize = 3; // + indice de la luciernaga
pub const N_FLASH: usize = FL_FIREFLY + MAX_FIREFLIES;

// En cuadros de 60 Hz (cabe en FrogsGame): Flash(0.1) deja time > 0 durante 5 restas de Delta; la sexta lo apaga.
const TIME: u8 = 6;
const ON: u8 = 3;
const CYCLE: u8 = 8;
const OFF: u8 = u8::MAX; // sin flash_cr corriendo

#[derive(Clone, Copy, Debug)]
pub struct HitFlash {
    time: u8,
    cyc: u8,
}

impl HitFlash {
    pub const fn new() -> Self {
        HitFlash { time: 0, cyc: OFF }
    }

    pub fn hit(&mut self) {
        self.time = TIME;
        if self.cyc == OFF {
            self.cyc = 0;
        }
    }

    /// Un cuadro de Update (CupheadTime.Delta) y del WaitForSeconds de flash_cr.
    pub fn step(&mut self) {
        self.time = self.time.saturating_sub(1);
        if self.cyc == OFF {
            return;
        }
        self.cyc += 1;
        if self.cyc >= CYCLE {
            self.cyc = if self.time > 0 { 0 } else { OFF };
        }
    }

    /// Color de dano puesto (SetColor(1)).
    pub fn on(&self) -> bool {
        self.cyc < ON
    }
}

#[derive(Clone, Copy, Debug)]
pub struct Flashes(pub [HitFlash; N_FLASH]);

impl Flashes {
    pub const fn new() -> Self {
        Flashes([HitFlash::new(); N_FLASH])
    }

    pub fn hit(&mut self, i: usize) {
        self.0[i].hit();
    }

    pub fn step(&mut self) {
        for f in self.0.iter_mut() {
            f.step();
        }
    }

    /// Bit i = el objetivo i (FL_*) tiene el color de dano en este cuadro.
    pub fn mask(&self) -> u32 {
        self.0.iter().enumerate().fold(0, |m, (i, f)| m | ((f.on() as u32) << i))
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn one_hit_flashes_three_frames_then_clears() {
        let mut f = HitFlash::new();
        f.hit();
        let seq: Vec<bool> = (0..10)
            .map(|_| {
                let on = f.on();
                f.step();
                on
            })
            .collect();
        assert_eq!(seq, [true, true, true, false, false, false, false, false, false, false]);
        assert_eq!(f.cyc, OFF);
    }

    #[test]
    fn hits_inside_the_cycle_keep_blinking_on_the_8_frame_grid() {
        let mut f = HitFlash::new();
        f.hit();
        let mut on = Vec::new();
        for i in 0..20 {
            if i == 4 {
                f.hit(); // golpe durante el color normal: no reinicia el ciclo
            }
            on.push(f.on());
            f.step();
        }
        let frames: Vec<usize> = on.iter().enumerate().filter(|(_, o)| **o).map(|(i, _)| i).collect();
        assert_eq!(frames, [0, 1, 2, 8, 9, 10]);
    }

    #[test]
    fn frogs_flash_only_where_the_damage_receiver_is_live() {
        use super::super::consts::FROGS_HP;
        use super::super::sim::FrogsSim;
        let mut sim = FrogsSim::new(1);
        sim.damage_tall(10.0); // Main: la alta no pierde vida pero su HitFlash destella
        assert_eq!(sim.hp, FROGS_HP);
        assert_eq!(sim.flash.mask(), 1 << FL_TALL);
        sim.damage_morphed(10.0); // maquina cerrada: DamageReceiver apagado
        assert_eq!(sim.flash.mask() & (1 << FL_MORPHED), 0);
        sim.damage_short(10.0);
        assert_eq!(sim.flash.mask(), (1 << FL_TALL) | (1 << FL_SHORT));
        sim.morphed.damageable = true;
        sim.damage_morphed(1.0);
        assert_ne!(sim.flash.mask() & (1 << FL_MORPHED), 0);
        sim.damage_firefly(0, 1.0); // luciernaga muerta: sin collider, sin destello
        assert_eq!(sim.flash.mask() >> FL_FIREFLY, 0);
        for _ in 0..3 {
            sim.flash.step();
        }
        assert_eq!(sim.flash.mask(), 0);
    }
}
