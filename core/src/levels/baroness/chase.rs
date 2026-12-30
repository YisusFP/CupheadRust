//! Regular y Expert: el castillo se levanta y persigue. El suelo arrastra, rueda el caramelo de menta y la Baronesa
//! lanza cabezas (`chase_intro_cr`, `handle_scroll_cr`, `peppermint_cr`, `final_shoot_cr`).
use super::anim::{CHASE_INTRO_SECS, CLIP_FRAME, MouthClip, TOSS_LEN};
use super::boxes::ball;
use super::shots::Head;
use super::*;

/// Transformacion del castillo (Steam: 358 cuadros desde `baroness_to_idle_1`).
pub const INTRO_SECS: f32 = CHASE_INTRO_SECS;
/// Si la Baronesa estaba asomada, primero se esconde y pasa 1 s.
const HIDE_SECS: f32 = 1.0;
/// Evento `CloseTeeth` y lo que dura `castle_teeth_close`.
const CLOSE_AT: f32 = 16.0 * CLIP_FRAME;
const CLOSE_LEN: f32 = 5.0 * CLIP_FRAME;
/// `castle_chase`: bucle, con los eventos `OpenTeeth` y (en el lanzamiento) `FireHead`.
const LOOP: f32 = 0.875;
const OPEN_AT: f32 = 0.458;
const FIRE_AT: f32 = 0.792;
/// `open_teeth_cr`: 1 s con la boca abierta antes de la menta y 0.5 s despues.
const TEETH_BEFORE: f32 = 1.0;
const TEETH_AFTER: f32 = 0.5;
/// `scrollForce` (suelo), cuando el jugador esta a menos de 200 px de -360. Se apaga con `PauseScroll`: el suelo da un
/// tiron con cada paso de los brazos (212544 f4255 -> f4264, parado).
const DRAG: f32 = 190.0;
const DRAG_BELOW: f32 = -160.0;
const PEPPERMINT_R: f32 = 105.0;
const PEPPERMINT_GONE: f32 = -860.0;
/// `parry coolDown` de la menta.
const PARRY_COOLDOWN: f32 = 0.4;

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub enum Teeth {
    Waiting,
    /// Espera al evento del bucle que abre la boca.
    Arming,
    /// Abierta: falta que salga la menta.
    Open,
    /// Ya salio; medio segundo despues se puede cerrar.
    Shutting,
}

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct Chase {
    pub t: f32,
    pub teeth: Teeth,
    teeth_t: f32,
    /// `peppermint_cr`: segundos para pedir la siguiente menta. Corre por su cuenta mientras la boca se abre y se cierra.
    mint_wait: f32,
    /// La menta rodando y su posicion.
    pub rolling: bool,
    pub mint_x: f32,
    pub mint_cooldown: f32,
    toss_wait: f32,
    /// Segundos para que salga la cabeza ya pedida (0 = ninguna).
    fire: f32,
    toss: Cue,
    /// Cuando empieza el ultimo `castle_head_toss` pedido.
    toss_at: f32,
    pub mouth: MouthClip,
    pub mouth_t: f32,
}

impl Chase {
    pub fn new() -> Self {
        Chase {
            t: 0.0,
            teeth: Teeth::Waiting,
            teeth_t: 0.0,
            mint_wait: 0.0,
            rolling: false,
            mint_x: 0.0,
            mint_cooldown: 0.0,
            toss_wait: 0.0,
            fire: 0.0,
            toss: Cue::default(),
            toss_at: -TOSS_LEN,
            mouth: MouthClip::None,
            mouth_t: 0.0,
        }
    }

    /// La menta sigue rodando aunque caiga la Baronesa (213136: vencida en f7397, la menta sale por la izquierda en f7488).
    pub fn roll(&mut self, speed: f32, dt: f32) {
        if self.rolling {
            self.mint_x -= speed * dt;
            self.rolling = self.mint_x > PEPPERMINT_GONE;
        }
    }

    /// Segundos del lanzamiento en curso.
    pub fn tossing(&self) -> Option<f32> {
        let u = self.t - self.toss_at;
        (0.0..TOSS_LEN).contains(&u).then_some(u)
    }

    pub fn mint(&self) -> Option<PlacedBox> {
        self.rolling.then(|| ball(self.mint_x - 3.68, EMERGE.1 + 6.1, PEPPERMINT_R, HitRole::Hazard))
    }
}

impl BaronessState {
    pub(super) fn start_chase_intro(&mut self) {
        self.stage = Stage::ChaseIntro;
        self.chase = Chase::new();
        self.baroness.active = false;
        if self.baroness.out {
            self.chase.t = -HIDE_SECS;
            self.baroness.leave();
        } else {
            self.baroness.hide();
        }
        self.beans_spawner.on = false;
    }

    fn start_chase(&mut self, rng: &mut u32) {
        let p = self.props();
        self.stage = Stage::Chase;
        let c = &mut self.chase;
        c.t = 0.0;
        c.mint_wait = rand_range(rng, p.peppermint_wait.0, p.peppermint_wait.1);
        c.toss = Cue::start(p.head.head_toss, rng);
        c.toss_wait = p.head.final_initial_delay;
    }

    /// `aim`: los pies del jugador.
    pub(super) fn step_chase(&mut self, state: &mut GameState, aim: (f32, f32), dt: f32) {
        let p = self.props();
        if self.stage == Stage::ChaseIntro {
            let before = self.chase.t;
            self.chase.t += dt;
            if before < 0.0 && self.chase.t >= 0.0 {
                self.baroness.hide(); // `Play("Baroness_To_Idle_1")`
            }
            if self.chase.t >= INTRO_SECS {
                self.start_chase(&mut state.rng);
            }
            return;
        }
        let c = &mut self.chase;
        let t0 = c.t;
        c.t += dt;
        if state.grounded && state.y < DRAG_BELOW && !anim::scroll_paused(c.t) {
            state.x = (state.x + DRAG * dt).min(X_BOUNDS.1);
        }
        c.mint_cooldown = (c.mint_cooldown - dt).max(0.0);
        c.mouth_t += dt;
        if c.mouth == MouthClip::Close && c.mouth_t >= CLOSE_LEN {
            c.mouth = MouthClip::None;
        }
        c.roll(p.peppermint_speed, dt);
        c.teeth_t -= dt;
        c.mint_wait -= dt;
        // `castle_head_toss` dura dos vueltas y solo trae los eventos de la boca en la primera
        let second_lap = c.tossing().is_some_and(|u| u >= LOOP);
        let crossed = |at: f32| !second_lap && floorf((c.t - at) / LOOP) > floorf((t0 - at) / LOOP);
        // `CloseTeeth` del bucle la cierra cuando ya salio la menta
        if c.mouth == MouthClip::Open && matches!(c.teeth, Teeth::Waiting | Teeth::Arming) && crossed(CLOSE_AT) {
            (c.mouth, c.mouth_t) = (MouthClip::Close, 0.0);
        }
        if c.mint_wait <= 0.0 {
            c.teeth = Teeth::Arming;
            c.mint_wait = rand_range(&mut state.rng, p.peppermint_wait.0, p.peppermint_wait.1);
        }
        match c.teeth {
            Teeth::Arming if crossed(OPEN_AT) => {
                (c.teeth, c.teeth_t) = (Teeth::Open, TEETH_BEFORE);
                (c.mouth, c.mouth_t) = (MouthClip::Open, 0.0);
            }
            Teeth::Open if c.teeth_t <= 0.0 => {
                (c.rolling, c.mint_x) = (true, EMERGE.0);
                (c.teeth, c.teeth_t) = (Teeth::Shutting, TEETH_AFTER);
            }
            Teeth::Shutting if c.teeth_t <= 0.0 => c.teeth = Teeth::Waiting,
            _ => {}
        }
        if c.fire > 0.0 {
            c.fire -= dt;
            if c.fire <= 0.0 {
                c.fire = 0.0;
                self.heads.add(Head::toss(aim));
            }
        }
        c.toss_wait -= dt;
        if c.toss_wait <= 0.0 {
            let token = c.toss.next(p.head.head_toss);
            c.toss_wait = match token.strip_prefix("D:") {
                Some(secs) => script::num(secs),
                None => {
                    // el lanzamiento empieza al terminar la vuelta del bucle en curso
                    c.toss_at = LOOP * (floorf(c.t / LOOP) + 1.0);
                    c.fire = c.toss_at - c.t + FIRE_AT;
                    rand_range(&mut state.rng, p.head.final_attack_delay.0, p.head.final_attack_delay.1)
                }
            };
        }
    }

    /// Parry de la menta: solo un cuarto de carta, y la menta sigue rodando.
    pub(super) fn parry_mint(&mut self) {
        self.chase.mint_cooldown = PARRY_COOLDOWN;
    }
}
