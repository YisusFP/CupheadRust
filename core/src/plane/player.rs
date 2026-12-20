//! Avion del jugador (PlanePlayerController + PlanePlayerMotor + PlanePlayerAnimationController).
//! Une las piezas ya portadas (motor/peashot/status) en un estado plano que el nivel guarda.
use super::motor::{self, INPUT_BUFFER_TIME, PlaneBounds, PlaneMotor, PlaneMove};
use super::peashot::PeashotShot;
use super::projectiles::Arsenal;
use super::status::PlaneStatus;
use super::super_bomb::SuperBomb;
use super::weapons::{ExStart, WeaponManager};
use crate::animctl::Animator;

#[path = "player_super.rs"]
mod player_super;

#[path = "player_damage.rs"]
mod damage;

/// Estados del Animator del avion que usa el render (animator_player_plane).
pub const ST_IDLE: u8 = 0;
pub const ST_UP: u8 = 1;
pub const ST_DOWN: u8 = 2;
pub const ST_UP_IDLE: u8 = 3;
pub const ST_DOWN_IDLE: u8 = 4;
pub const ST_UP_BACK: u8 = 5;
pub const ST_DOWN_BACK: u8 = 6;
pub const ST_PARRY: u8 = 7;
pub const ST_SHRINK_IN: u8 = 8;
pub const ST_SHRINK_OUT: u8 = 9;

/// AbstractParryEffect.lifetime_cr: el collider del parry vive 0.2 s (Cuphead/Mugman).
pub const PARRY_WINDOW: f32 = 0.2;
/// PlanePlayerParryController.COOLDOWN_DURATION: espera tras OnParryEnd o un parry acertado.
pub const PARRY_COOLDOWN: f32 = 0.3;
/// Plane_Parry_Effect.prefab: CircleCollider2D de radio 70 centrado en el jugador.
pub const PARRY_RADIUS: f32 = 70.0;

/// PlanePlayerParryController.ParryState (Init/Disabled no hacen falta aqui).
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum ParryState {
    Ready,
    Parrying,
    Cooldown,
}

/// PlanePlayerMotor.BufferedInput.
const BUF_JUMP: u8 = 0;
const BUF_SUPER: u8 = 1;

/// Botones del avion en un cuadro.
#[derive(Clone, Copy, Debug, Default)]
pub struct PlaneInput {
    pub mx: i8,
    pub my: i8,
    /// Encogerse (dash sostenido).
    pub shrink_held: bool,
    /// Parry (salto recien presionado).
    pub parry_pressed: bool,
    pub firing: bool,
    pub ex_pressed: bool,
    /// Boton 5 (cambiar de arma).
    pub switch_pressed: bool,
}

#[derive(Clone, Copy)]
pub struct PlanePlayer {
    pub motor: PlaneMotor,
    pub status: PlaneStatus,
    pub weapons: WeaponManager,
    /// PlayerData.IsUnlocked(plane_weapon_bomb).
    pub bomb_unlocked: bool,
    buffer_kind: u8,
    buffer_t: f32,
    /// PlanePlayerAnimationController.ex_cr esperando a que termine Ex_Up/Ex_Down.
    ex_anim: bool,
    /// Retraso de 1 cuadro antes de avanzar Ex_Up/Ex_Down (f4494 = frame 1 en Steam) y
    /// 1 cuadro tras salir de Ex_End (while IsName("Ex_End") yield return null).
    ex_wait: u8,
    /// El motor corre despues de HandleShrunk (desde LevelStart hasta la primera pausa del juego).
    pub motor_after_anim: bool,
    pub anim: Animator,
    shrink_prev: bool,
    was_shrunk: bool,
    motor_shrunk: bool,
    pub dead_anim: f32,
    pub active: bool,
    pub parry: ParryState,
    /// Vida que le queda al collider del parry (0 = apagado).
    pub parry_t: f32,
    /// timeSinceParry del enfriamiento.
    parry_cd: f32,
    /// PlaneSuperBomb en escena (ver super_bomb.rs y player_super.rs).
    pub sup: SuperBomb,
    /// PlanePlayerController.PauseAll: componentes del avion apagados (intro y explosion del super).
    pub paused: bool,
    /// GetButtonDown(Shoot) de este cuadro (super_cr lo mira al terminar).
    prev_fire: bool,
    shoot_down: bool,
    /// Smoke Bomb: true mientras dura el clip Shrink_In.
    pub shrinking: bool,
    /// Whetstone: ya uso el golpe de parry o parreo algo en este salto/cooldown.
    pub attack_parry_used: bool,
    /// Sonidos pendientes (bits `sfx::PSFX_*`); el nivel los toma con `take_sfx`.
    pub sfx: u32,
    /// PlanePlayerAnimationController.HandleRotation: angulo z (grados) del sprite del avion.
    pub rotation: f32,
}

impl PlanePlayer {
    pub fn new() -> Self {
        use super::anim_plane_gen as pl;
        let mut anim = Animator::new(&pl::TABLE);
        pl::init_params(&mut anim);
        // Steam 130144 f206: Up_Back -> Idle sin pasar a Down en la misma actualizacion.
        anim.one_transition = true;
        PlanePlayer {
            motor: PlaneMotor::default(),
            status: PlaneStatus::new(),
            weapons: WeaponManager::new(),
            bomb_unlocked: false,
            buffer_kind: BUF_JUMP,
            buffer_t: INPUT_BUFFER_TIME,
            ex_anim: false,
            ex_wait: 0,
            motor_after_anim: true,
            anim,
            shrink_prev: false,
            was_shrunk: false,
            motor_shrunk: false,
            dead_anim: 0.0,
            active: true,
            parry: ParryState::Ready,
            parry_t: 0.0,
            parry_cd: 0.0,
            sup: SuperBomb::new(),
            paused: false,
            prev_fire: false,
            shoot_down: false,
            shrinking: false,
            attack_parry_used: false,
            sfx: 0,
            rotation: 0.0,
        }
    }

    pub fn spawn(&mut self, x: f32, y: f32) {
        *self = PlanePlayer::new();
        motor::spawn(&mut self.motor, x, y);
    }

    pub fn shrunk(&self) -> bool {
        self.status.shrunk()
    }

    /// Sincroniza el flanco de encogerse durante hitstop (GetButtonDown en Unity solo salta al pulsar).
    pub fn sync_shrink_prev(&mut self, shrink_held: bool) {
        self.shrink_prev = shrink_held;
    }

    /// Valor de `Shrunk` justo al terminar `PlanePlayerMotor.FixedUpdate` (puede preceder a HandleShrunk tras un parry).
    pub fn shrunk_at_motor(&self) -> bool {
        self.motor_shrunk
    }

    pub fn invulnerable(&self) -> bool {
        self.status.invulnerable()
    }

    pub fn dead(&self) -> bool {
        self.status.dead()
    }

    /// El collider del parry esta activo (toca objetos rosas para parrearlos).
    pub fn parrying(&self) -> bool {
        self.parry == ParryState::Parrying && self.parry_t > 0.0
    }

    /// Sonidos del avion y de sus armas desde la ultima llamada.
    pub fn take_sfx(&mut self) -> u32 {
        let s = self.sfx | self.weapons.sfx;
        self.sfx = 0;
        self.weapons.sfx = 0;
        s
    }

    /// PlanePlayerController.WeaponBusy (EX o super en curso).
    pub fn weapon_busy(&self) -> bool {
        self.weapons.busy()
    }

    fn has_buffered(&self, kind: u8) -> bool {
        self.buffer_kind == kind && self.buffer_t < INPUT_BUFFER_TIME
    }

    /// Un cuadro del avion, en el orden de Unity: FixedUpdate (motor.HandleInput, armas, parry,
    /// encogerse, motor), corrutinas de disparo, Animator y corrutinas ex_cr.
    /// `meter` es la barra de super (PlayerStatsManager.SuperMeter); `ars` guarda los proyectiles.
    /// Devuelve el peashot basico disparado en este cuadro, si hay.
    pub fn step(
        &mut self,
        inp: &PlaneInput,
        bounds: &PlaneBounds,
        rng: &mut u32,
        meter: &mut f32,
        ars: &mut Arsenal,
        dt: f32,
    ) -> Option<PeashotShot> {
        if !self.active {
            return None;
        }
        if self.status.dead() {
            self.dead_anim += dt;
            return None;
        }
        // Sincronizacion de transforms con la fisica: la caja usa la escala del ultimo Update (bomb_cr).
        self.sup.box_scale = self.sup.player_scale;
        // GetButtonDown son flancos del input real: se siguen aunque PauseAll apague los componentes.
        self.shoot_down = inp.firing && !self.prev_fire;
        self.prev_fire = inp.firing;
        let pressed = inp.shrink_held && !self.shrink_prev;
        self.shrink_prev = inp.shrink_held;
        if self.paused {
            self.paused_step(dt);
            return None;
        }
        use super::anim_plane_gen as pa;
        // PlanePlayerMotor.HandleInput: con el arma ocupada se guardan salto o EX durante 0.134 s.
        self.buffer_t += dt;
        if self.weapons.busy() {
            if inp.parry_pressed {
                (self.buffer_kind, self.buffer_t) = (BUF_JUMP, 0.0);
            } else if inp.ex_pressed {
                (self.buffer_kind, self.buffer_t) = (BUF_SUPER, 0.0);
            }
        }
        // Orden de FixedUpdate tras PauseManager.Unpause (parry acertado o StartCountdown del super):
        // los componentes se reactivan en el orden del prefab y el motor corre antes que el
        // WeaponManager. Si ahi se pulsa el super, el motor ya se movio cuando StartSuper hace PauseAll
        // (Steam 130144: la fila 2296 tiene ex=1 y el avion avanzo; tras LevelStart la fila no existe).
        let mv = PlaneMove { x: inp.mx, y: inp.my };
        if !self.motor_after_anim {
            self.motor_shrunk = self.status.shrunk();
            motor::step(&mut self.motor, mv, self.motor_shrunk, bounds, dt);
        }
        // PlanePlayerWeaponManager.FixedUpdate
        let buffered_super = self.has_buffered(BUF_SUPER);
        let started = self.weapons.check(
            inp.firing,
            inp.ex_pressed,
            buffered_super,
            inp.switch_pressed,
            self.bomb_unlocked,
            self.status.shrunk(),
            self.parry == ParryState::Parrying,
            meter,
        );
        if started != ExStart::None {
            self.buffer_t = INPUT_BUFFER_TIME; // ClearBufferedInput
        }
        if started == ExStart::Super {
            // StartSuper: PauseManager.Pause + PauseAll en este mismo FixedUpdate (el motor ya no corre).
            self.begin_super();
            return None;
        }
        let mut just_started_ex = false;
        if started == ExStart::Ex {
            // PlanePlayerAnimationController.ex_cr: Ex_Up si motor.MoveDirection.y > 0, si no Ex_Down (el del
            // ultimo HandleInput: el de este cuadro solo si el motor ya corrio).
            let up = self.motor.dir_y > 0;
            self.anim.play(if up { pa::S_EX_UP } else { pa::S_EX_DOWN });
            self.ex_anim = true;
            self.ex_wait = 0;
            just_started_ex = true;
            if up {
                self.sfx |= super::sfx::PSFX_UP_EX;
            }
        }
        // PlanePlayerParryController.FixedUpdate: Ready -> boton de salto; Cooldown -> 0.3 s.
        match self.parry {
            ParryState::Ready => {
                let want = inp.parry_pressed || self.has_buffered(BUF_JUMP);
                if want && !self.status.shrunk() && !self.weapons.busy() {
                    self.parry = ParryState::Parrying;
                    self.parry_t = PARRY_WINDOW;
                    self.anim.set_bool(pa::P_PARRYSUCCESS, false);
                    self.anim.play(pa::S_PARRY);
                    self.sfx |= super::sfx::PSFX_PLANE_PARRY; // evento SoundPlaneParry en t = 0
                }
            }
            ParryState::Cooldown => {
                self.parry_cd += dt;
                if self.parry_cd > PARRY_COOLDOWN {
                    self.parry = ParryState::Ready;
                    self.attack_parry_used = false;
                }
            }
            ParryState::Parrying => {}
        }
        if self.parry_t > 0.0 {
            self.parry_t -= dt;
        }
        // Orden de FixedUpdate entre el motor y PlanePlayerAnimationController.HandleShrunk (mismo
        // executionOrder): Start apaga el motor y LevelStart lo enciende, asi que pasa al final de la
        // lista y corre despues de HandleShrunk. PauseManager.Unpause (parry acertado) reactiva los
        // componentes en orden del prefab (Motor antes que AnimationController) y lo invierte.
        let busy = self.parry == ParryState::Parrying || self.weapons.busy();
        // PlanePlayerAnimationController.FixedUpdate: HandleShrunk y SetInteger("Y", motor.MoveDirection.y).
        // Tras LevelStart corre antes que el motor (ve la direccion del cuadro anterior); tras un Unpause, despues.
        let y_param = self.motor.dir_y;
        // HandleRotation (antes de HandleShrunk): +-9 grados segun MoveDirection.x, +5 * -x encogido, Lerp 7 * dt.
        let mx = self.motor.dir_x;
        let mut target = if mx < 0 {
            9.0
        } else if mx > 0 {
            -9.0
        } else {
            0.0
        };
        if self.status.shrunk() {
            target += 5.0 * -(mx as f32);
        }
        self.rotation += (target - self.rotation) * (7.0 * dt).clamp(0.0, 1.0);
        if self.status.step(pressed, inp.shrink_held, busy, dt) {
            self.shrinking = self.status.shrunk();
            self.anim.play(if self.status.shrunk() { pa::S_SHRINK_IN } else { pa::S_SHRINK_OUT });
        }
        self.was_shrunk = self.status.shrunk();
        if self.motor_after_anim {
            self.motor_shrunk = self.was_shrunk;
            motor::step(&mut self.motor, mv, self.was_shrunk, bounds, dt);
        }
        // fireWeapon_cr (tras WaitForFixedUpdate)
        let (px, py, vx) = (self.motor.x, self.motor.y, self.motor.vel_x);
        let shot = self.weapons.fire(px, py, vx, self.was_shrunk, rng, ars, dt);
        self.anim.set_int(0, y_param as i16);
        // PlanePlayerAnimationController.ex_cr arranca Ex_Up en el Update siguiente y Ex_Down_0001
        // aparece 2 cuadros tras el input ex=1 (Steam 20261219: 29f Ex_Up + 26f Ex_End = 55f exactos).
        let skip_ex_step = just_started_ex || if self.ex_anim && self.ex_wait > 0 {
            self.ex_wait -= 1;
            true
        } else {
            false
        };
        let ev = if skip_ex_step { 0 } else { self.anim.step(&pa::TABLE, dt) };
        if self.anim.state != pa::S_SHRINK_IN {
            self.shrinking = false;
        }
        // Evento OnParryEnd del clip Parry (o el clip ya termino): pasa a enfriamiento.
        if self.parry == ParryState::Parrying && (ev & (1 << pa::EV_ONPARRYEND) != 0 || self.anim.state != pa::S_PARRY)
        {
            self.parry = ParryState::Cooldown;
            self.parry_cd = 0.0;
            self.parry_t = 0.0;
        }
        // ex_cr del Animator (WaitForAnimationToEnd -> OnExFireAnimEvent) y luego el del arma.
        let fire_event = self.ex_anim && self.anim.state != pa::S_EX_UP && self.anim.state != pa::S_EX_DOWN;
        if fire_event {
            self.ex_anim = false;
            self.anim.t = 0.0; // Ex_End inicia sin carry (Steam 20261219: siempre 26f exactos).
            self.ex_wait = 1; // 1 cuadro extra de WeaponManager.ex_cr (while IsName("Ex_End")).
        }
        let in_ex_end = self.anim.state == pa::S_EX_END || if self.weapons.ex == super::weapons::ExState::Ending && self.ex_wait > 0 {
            self.ex_wait -= 1;
            true
        } else {
            false
        };
        self.weapons.update_ex(fire_event, in_ex_end);
        motor::late_update(&mut self.motor, bounds);
        shot
    }
}

#[cfg(test)]
#[path = "player_tests.rs"]
mod tests;
