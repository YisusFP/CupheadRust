//! Super del avion: `PlaneSuperBomb` (AbstractPlaneSuper.cs + PlaneSuperBomb.cs), constantes de
//! `WeaponProperties.PlaneSuperBomb` y el prefab `Plane_Super_Bomb` con `animator_super_bomb`
//! (Start -> Idle; trigger Explode -> Explode).
//!
//! Corrutinas convertidas en estados:
//! - Intro: `StartSuper` pausa el juego (PauseManager.Pause) y al avion (PauseAll). El Animator del
//!   super ignora la pausa (AnimationHelper.IgnoreGlobal) y en `EndIntroAnimation` (1.125 s del clip
//!   anim_super_bomb_start) llama a `StartCountdown`: Unpause + UnpauseAll y arranca `super_cr`.
//! - Countdown: `super_cr` suma CupheadTime.Delta hasta 3 s o hasta `earlyExplosion` (un golpe al
//!   avion u OnStoned). Entonces `Fire`: State = Ending, PauseAll y trigger Explode.
//! - Explode: anim_super_bomb_explode anima el CircleCollider2D de la raiz (radio 120 -> 200 -> 300,
//!   offset (-10, 10), apagado a 0.7917 s) y dispara StartBoomScale (0.4167), PlayerReappear (0.5417,
//!   UnpauseAll) y Die (1.125). El DamageDealer (38 de daño cada 0.25 s) avanza en Update.
//!
//! Orden de un cuadro (igual que Unity): fisica (colisiones del collider ya evaluado) -> Update
//! (DamageDealer.Update, corrutinas) -> Animator (curvas y eventos).
use super::projectiles::HitTimers;

pub const DAMAGE: f32 = 38.0;
pub const DAMAGE_RATE: f32 = 0.25;
pub const COUNTDOWN_TIME: f32 = 3.0;
/// anim_super_bomb_start (24 fps, 1.4167 s): evento EndIntroAnimation.
pub const INTRO_EVENT_T: f32 = 1.125;
/// anim_super_bomb_explode (24 fps, 1.4583 s): eventos StartBoomScale, PlayerReappear y Die.
pub const BOOM_EVENT_T: f32 = 0.416_666_66;
pub const REAPPEAR_EVENT_T: f32 = 0.541_666_7;
pub const DIE_EVENT_T: f32 = 1.125;
/// Curva m_Enabled del CircleCollider2D: 1 desde 0 s (escalon) y 0 desde 0.7917 s.
pub const COLLIDER_OFF_T: f32 = 0.791_666_7;
/// Curvas m_Offset.x / m_Offset.y (constantes en todo el clip).
pub const COLLIDER_OFFSET: (f32, f32) = (-10.0, 10.0);
/// boomScale_cr: escala x1.15 cada 1/24 s. Los hijos Boom/BoomMM estan en (-7.1, 33.8).
pub const BOOM_FRAME: f32 = 1.0 / 24.0;
pub const BOOM_GROWTH: f32 = 1.15;
pub const BOOM_POS: (f32, f32) = (-7.1, 33.8);
/// PlanePlayerAnimationController.bomb_cr: escalas del temblor del avion durante la cuenta.
pub const SLOW_SHAKE: [f32; 3] = [1.0, 1.184, 1.09];
pub const FAST_SHAKE: [f32; 6] = [1.0, 1.184, 1.09, 1.34, 1.09, 1.184];

/// Eventos que devuelve un cuadro del super (bits).
pub const EV_COUNTDOWN: u8 = 1;
pub const EV_FIRE: u8 = 2;
pub const EV_REAPPEAR: u8 = 4;
pub const EV_DIE: u8 = 8;

/// PlanePlayerWeaponManager.States.Super (+ Off cuando no hay super en escena).
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum SuperPhase {
    Off,
    Intro,
    Countdown,
    Explode,
}

#[derive(Clone, Copy, Debug)]
pub struct SuperBomb {
    pub phase: SuperPhase,
    /// Tiempo del clip actual del Animator del super (Start o Explode).
    pub clip_t: f32,
    /// `t` de super_cr (cuenta regresiva).
    pub t: f32,
    pub early: bool,
    /// State == Ending (Fire ya corrio).
    pub ending: bool,
    /// transform.position del super (el del avion en StartSuper y en Fire).
    pub x: f32,
    pub y: f32,
    pub boom: bool,
    boom_t: f32,
    pub boom_scale: f32,
    /// DamageDealer.timers por receptor.
    pub timers: HitTimers,
    /// Golpes de la explosion a la jefa (auditoria y HUD).
    pub boss_hits: u16,
    /// Cuadros desde StartCountdown (bomb_cr ve el cambio un cuadro despues, via states.super).
    cd_frames: u32,
    shake_t: f32,
    /// 0 = esperando t >= 1.2 s; 1 = temblor lento; 2 = rapido.
    shake_mode: u8,
    shake_i: u8,
    shake_acc: f32,
    /// Escala del transform del avion (bomb_cr); afecta a su BoxCollider2D.
    pub player_scale: f32,
    /// Escala con la que la fisica ve la caja del avion: la que dejo el ultimo Update (bomb_cr corre en
    /// Update), copiada al empezar cada FixedUpdate. La fila de Steam se graba en FixedUpdate, por eso
    /// el temblor aparece en `p_box` un cuadro despues de cambiar el transform (130144: fila 2377).
    pub box_scale: f32,
}

/// AnimationCurve.Evaluate (Hermite) del m_Radius de anim_super_bomb_explode:
/// (0, 120, out 0) -> (1/6, 200, in/out 360) -> (0.5, 300, in -6.5e-5); constante fuera.
pub fn radius_at(t: f32) -> f32 {
    const K: [(f32, f32, f32, f32); 3] =
        [(0.0, 120.0, 0.0, 0.0), (0.166_666_67, 200.0, 360.000_12, 360.0), (0.5, 300.0, -6.528_695e-5, 0.0)];
    if t <= K[0].0 {
        return K[0].1;
    }
    if t >= K[2].0 {
        return K[2].1;
    }
    let (a, b) = if t < K[1].0 { (K[0], K[1]) } else { (K[1], K[2]) };
    let dt = b.0 - a.0;
    let s = (t - a.0) / dt;
    let (s2, s3) = (s * s, s * s * s);
    (2.0 * s3 - 3.0 * s2 + 1.0) * a.1
        + (s3 - 2.0 * s2 + s) * dt * a.3
        + (-2.0 * s3 + 3.0 * s2) * b.1
        + (s3 - s2) * dt * b.2
}

/// Un evento del clip cae en este cuadro si su tiempo esta en (prev, cur].
fn crossed(prev: f32, cur: f32, at: f32) -> bool {
    prev < at && at <= cur
}

impl SuperBomb {
    pub fn new() -> Self {
        SuperBomb {
            phase: SuperPhase::Off,
            clip_t: 0.0,
            t: 0.0,
            early: false,
            ending: false,
            x: 0.0,
            y: 0.0,
            boom: false,
            boom_t: 0.0,
            boom_scale: 1.0,
            timers: HitTimers::default(),
            boss_hits: 0,
            cd_frames: 0,
            shake_t: 0.0,
            shake_mode: 0,
            shake_i: 0,
            shake_acc: 0.0,
            player_scale: 1.0,
            box_scale: 1.0,
        }
    }

    /// AbstractPlaneSuper.Create -> StartSuper (Start clip en t = 0, en la posicion del avion).
    pub fn start(&mut self, x: f32, y: f32) {
        *self = SuperBomb::new();
        self.phase = SuperPhase::Intro;
        self.x = x;
        self.y = y;
    }

    /// El juego sigue pausado por el super (de StartSuper a StartCountdown).
    pub fn intro(&self) -> bool {
        self.phase == SuperPhase::Intro
    }

    /// OnDamageTaken / OnStoned (suscritos de StartSuper a OnDestroy): earlyExplosion.
    pub fn on_damage_taken(&mut self) {
        if self.phase != SuperPhase::Off {
            self.early = true;
        }
    }

    /// Animator del super durante la pausa (IgnoreGlobal). En EndIntroAnimation: StartCountdown y
    /// primera vuelta de super_cr (ya con CupheadTime.GlobalSpeed restaurado).
    pub fn intro_step(&mut self, dt: f32) -> u8 {
        if self.phase != SuperPhase::Intro {
            return 0;
        }
        let prev = self.clip_t;
        self.clip_t += dt;
        if !crossed(prev, self.clip_t, INTRO_EVENT_T) {
            return 0;
        }
        self.phase = SuperPhase::Countdown;
        if self.t < COUNTDOWN_TIME && !self.early {
            self.t += dt;
        }
        EV_COUNTDOWN
    }

    /// CircleCollider2D del super tal como lo dejo el ultimo Animator: (cx, cy, radio).
    pub fn collider(&self) -> Option<(f32, f32, f32)> {
        if self.phase != SuperPhase::Explode || self.clip_t >= COLLIDER_OFF_T {
            return None;
        }
        Some((self.x + COLLIDER_OFFSET.0, self.y + COLLIDER_OFFSET.1, radius_at(self.clip_t)))
    }

    /// Fire: State = Ending, el super se pone en el avion y el Animator pasa a Explode.
    fn fire(&mut self, px: f32, py: f32) {
        self.ending = true;
        self.phase = SuperPhase::Explode;
        self.x = px;
        self.y = py;
        self.clip_t = 0.0;
        self.player_scale = 1.0;
    }

    /// bomb_cr del PlanePlayerAnimationController durante la cuenta (temblor del avion).
    fn shake_step(&mut self, dt: f32) {
        self.cd_frames += 1;
        if self.cd_frames < 2 {
            return; // states.super todavia no vale Countdown
        }
        let total = COUNTDOWN_TIME;
        if self.shake_mode == 0 {
            if self.shake_t < 0.4 * total {
                self.shake_t += dt;
                return;
            }
            self.shake_mode = if self.shake_t < 0.7 * total { 1 } else { 2 };
            self.shake_i = 0;
            self.shake_acc = 0.0;
        }
        let (scales, wait): (&[f32], f32) =
            if self.shake_mode == 1 { (&SLOW_SHAKE, 1.0 / 12.0) } else { (&FAST_SHAKE, 1.0 / 24.0) };
        if self.shake_acc == 0.0 {
            self.player_scale = scales[self.shake_i as usize];
        }
        // CupheadTime.WaitForSeconds: suma Delta mientras t < tiempo.
        self.shake_acc += dt;
        if self.shake_acc >= wait {
            self.shake_acc = 0.0;
            self.shake_t += wait;
            self.shake_i += 1;
            if self.shake_i as usize == scales.len() {
                self.shake_mode = 0; // vuelve a mirar t (lento o rapido) en la siguiente vuelta
            }
        }
    }

    /// Un cuadro de Update + Animator con el juego en marcha (Countdown o Explode).
    /// `px, py`: posicion del avion (para Fire).
    pub fn update(&mut self, px: f32, py: f32, dt: f32) -> u8 {
        let mut ev = 0;
        match self.phase {
            SuperPhase::Countdown => {
                self.shake_step(dt);
                // super_cr: while (t < countdownTime && !earlyExplosion) { t += Delta; yield; } Fire();
                if self.t < COUNTDOWN_TIME && !self.early {
                    self.t += dt;
                } else {
                    self.fire(px, py);
                    ev |= EV_FIRE;
                    ev |= self.animate(dt);
                }
            }
            SuperPhase::Explode => {
                self.timers.step(dt); // AbstractPlaneSuper.Update -> DamageDealer.Update
                if self.boom {
                    self.boom_scale_step(dt);
                }
                ev |= self.animate(dt);
            }
            _ => {}
        }
        ev
    }

    /// Fire en el mismo cuadro de un golpe que llega despues del Update (lo usa el arnes Golden Master,
    /// que reproduce el golpe de Steam al terminar el cuadro). Devuelve EV_FIRE si exploto.
    pub fn fire_if_early(&mut self, px: f32, py: f32, dt: f32) -> u8 {
        if self.phase != SuperPhase::Countdown || !self.early {
            return 0;
        }
        self.fire(px, py);
        EV_FIRE | self.animate(dt)
    }

    /// boomScale_cr: una vuelta del while (t += Delta; mientras t > 1/24: escala x1.15).
    fn boom_scale_step(&mut self, dt: f32) {
        self.boom_t += dt;
        while self.boom_t > BOOM_FRAME {
            self.boom_t -= BOOM_FRAME;
            self.boom_scale *= BOOM_GROWTH;
        }
    }

    /// Animator del clip Explode: avanza y dispara sus eventos.
    fn animate(&mut self, dt: f32) -> u8 {
        let prev = self.clip_t;
        self.clip_t += dt;
        let mut ev = 0;
        if crossed(prev, self.clip_t, BOOM_EVENT_T) {
            // StartBoomScale: StartCoroutine corre la primera vuelta en el acto.
            self.boom = true;
            self.boom_scale_step(dt);
        }
        if crossed(prev, self.clip_t, REAPPEAR_EVENT_T) {
            ev |= EV_REAPPEAR;
        }
        if crossed(prev, self.clip_t, DIE_EVENT_T) {
            ev |= EV_DIE;
            self.phase = SuperPhase::Off;
            self.boom = false;
        }
        ev
    }
}

impl Default for SuperBomb {
    fn default() -> Self {
        Self::new()
    }
}
