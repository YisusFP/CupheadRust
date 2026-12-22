//! Los `Animator` de Wally (`animator_level_flying_bird_bird`) y de sus enfermeras (`..._nurse`). Deciden cuando salen
//! huevos, laseres, basura, corazon y pildoras, donde estan los colliders y que dibujo toca.
//!
//! En Unity una peticion no corta el clip en curso: espera a que termine. Por eso los ataques de la camilla no caen en
//! intervalos parejos aunque sus esperas si lo sean.
use super::*;

/// Un cuadro de los clips, a 24 por segundo.
const FRAME: f32 = 1.0 / 24.0;

/// Clip del cuco en curso. El orden es el de `WallyClip` en `ffi_core.h`.
#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum Clip {
    #[default]
    IntroLoop,
    Intro,
    Idle,
    Blink,
    Spit,
    Lasers,
    Whistle,
    FeathersIn,
    Feathers,
    FeathersOut,
    Pant,
    PantOut,
    Death,
    BedIdle,
    BedNine,
    BedMiddle,
    BedEnd,
    DumpIn,
    Dump,
    DumpPost,
    DumpOut,
    HeartIn,
    HeartLoop,
    HeartOut,
    BedDeath,
}

/// Cuadros de cada clip, en el orden de [`Clip`].
const FRAMES: [u8; 25] = [18, 34, 17, 17, 17, 51, 51, 10, 9, 3, 17, 16, 57, 8, 1, 2, 5, 8, 8, 8, 7, 18, 8, 9, 16];

/// Parametros del `Animator`: lo que el cuco tiene pedido.
pub const ASK_CONTINUE: u8 = 1;
pub const ASK_LASERS: u8 = 2;
pub const ASK_GARBAGE: u8 = 4;
pub const ASK_HEART: u8 = 8;

#[derive(Clone, Copy)]
pub struct BirdAnim {
    pub clip: Clip,
    /// Segundos dentro del clip, ahora y antes de este cuadro.
    pub t: f32,
    before: f32,
    /// Clip que termino en este cuadro.
    pub ended: Option<Clip>,
    asked: u8,
    /// `IdleNoBlink`: vueltas quieto que faltan para parpadear.
    idles: u8,
}

impl Default for BirdAnim {
    fn default() -> Self {
        BirdAnim { clip: Clip::IntroLoop, t: 0.0, before: 0.0, ended: None, asked: 0, idles: 6 }
    }
}

impl BirdAnim {
    /// `Animator.Play`: corta lo que haya; si ya corre ese clip, no lo reinicia.
    pub fn play(&mut self, clip: Clip) {
        if self.clip != clip {
            (self.clip, self.t, self.before) = (clip, 0.0, 0.0);
        }
    }

    /// `SetBool` / `SetTrigger`.
    pub fn ask(&mut self, what: u8, on: bool) {
        self.asked = if on { self.asked | what } else { self.asked & !what };
    }

    fn take(&mut self, what: u8) -> bool {
        let on = self.asked & what != 0;
        self.asked &= !what;
        on
    }

    /// ¿El evento de `clip` en el segundo `at` cayo en este cuadro?
    pub fn event(&self, clip: Clip, at: f32) -> bool {
        self.clip == clip && self.before < at && self.t >= at
    }

    /// Antes del combate: el clip da vueltas sin cambiar.
    pub fn idle_in_place(&mut self, dt: f32) {
        self.t = (self.t + dt) % (f32::from(FRAMES[self.clip as usize]) * FRAME);
    }

    pub fn step(&mut self, rng: &mut u32, dt: f32) {
        self.ended = None;
        // Idle_Blink suelta el laser sin esperar al final
        if self.clip == Clip::Blink && self.take(ASK_LASERS) {
            self.play(Clip::Lasers);
        }
        self.before = self.t;
        self.t += dt;
        let len = f32::from(FRAMES[self.clip as usize]) * FRAME;
        if self.t < len {
            return;
        }
        self.ended = Some(self.clip);
        self.clip = self.after(rng);
        (self.t, self.before) = (self.t - len, 0.0);
    }

    /// Las transiciones con `exitTime` 1.
    fn after(&mut self, rng: &mut u32) -> Clip {
        use Clip::*;
        let from = self.clip;
        match from {
            IntroLoop if self.take(ASK_CONTINUE) => Intro,
            Idle if self.take(ASK_LASERS) => Lasers,
            Idle => {
                self.idles = self.idles.saturating_sub(1);
                if self.idles > 0 {
                    return Idle;
                }
                self.idles = rand_int(rng, 2, 5) as u8;
                Blink
            }
            Intro | Blink | Spit | Lasers | Whistle | PantOut => Idle,
            FeathersIn => Feathers,
            FeathersOut => Pant,
            BedIdle | DumpOut => BedNine,
            BedNine if self.asked & ASK_HEART != 0 => HeartIn,
            BedNine => BedMiddle,
            BedMiddle if self.asked & ASK_GARBAGE != 0 => DumpIn,
            BedMiddle => BedEnd,
            BedEnd | HeartOut => BedIdle,
            DumpIn => Dump,
            Dump => DumpPost,
            DumpPost if self.take(ASK_CONTINUE) => DumpOut,
            DumpPost => Dump,
            HeartIn => HeartLoop,
            HeartLoop if self.asked & ASK_HEART == 0 => HeartOut,
            looping => looping,
        }
    }

    /// Cuanto suben las enfermeras (`NursesHeartHeight`, `NursesGarbageHeight`, `NursesReset`).
    pub fn nurse_lift(&self) -> f32 {
        use Clip::*;
        match self.clip {
            HeartIn if self.t >= FRAME => 8.0,
            HeartLoop => 8.0,
            HeartOut if self.t < 0.25 => 8.0,
            DumpIn | Dump | DumpPost => 6.0,
            DumpOut if self.t < 0.25 => 6.0,
            _ => 0.0,
        }
    }
}

/// Evento `ShootLeft`/`ShootRight` del ataque, su duracion, y la vuelta de reposo con el punto donde lo deja empezar.
const THROW: f32 = 13.0 * FRAME;
const ATTACK: f32 = 22.0 * FRAME;
const REST: f32 = 16.0 * FRAME;
const READY: f32 = 8.0 * FRAME;

/// Una enfermera: aletea 16 cuadros y, si le toca, lanza al llegar a la mitad.
#[derive(Clone, Copy, Default)]
pub struct NurseAnim {
    pub attacking: bool,
    pub t: f32,
    /// `ANurseATK` / `BNurseATK`.
    pub armed: bool,
}

impl NurseAnim {
    /// Avanza; true en el cuadro en que suelta la pildora.
    pub fn step(&mut self, dt: f32) -> bool {
        let before = self.t;
        self.t += dt;
        if self.attacking {
            let threw = before < THROW && self.t >= THROW;
            self.armed &= !threw;
            if self.t >= ATTACK {
                (self.attacking, self.t) = (false, self.t - ATTACK + READY);
            }
            return threw;
        }
        if self.armed && before < READY && self.t >= READY {
            (self.attacking, self.t) = (true, self.t - READY);
        } else if self.t >= REST {
            self.t -= REST;
        }
        false
    }
}
