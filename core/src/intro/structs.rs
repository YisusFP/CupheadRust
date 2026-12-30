// Extraido de intro/mod.rs (sin cambios de logica).
use super::*;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct IntroBullet {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub active: bool,
    pub _p0: u8,
    pub _p1: u8,
    pub _p2: u8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct IntroExBullet {
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub anim_time: f32,
    pub total_damage: f32,
    pub hit_cd: f32,
    pub freeze_timer: f32,
    pub active: bool,
    pub dead: bool,
    pub _p0: u8,
    pub _p1: u8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct IntroVfx {
    pub x: f32,
    pub y: f32,
    pub anim_time: f32,
    pub kind: u8,
    pub active: bool,
    pub facing: i8,
    /// Destello del arma que sigue al jugador (follow_sparks).
    pub follow: u8,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct IntroPlayer {
    pub x: f32,
    pub y: f32,
    pub y_norm: f32,
    pub jump_timer: f32,
    pub dash_timer: f32,
    pub dash_cooldown: f32,
    pub fire_timer: f32,
    pub anim_time: f32,
    pub turn_timer: f32,
    pub duck_trans_timer: f32,
    pub parry_timer: f32,
    pub ex_timer: f32,
    pub super_meter: f32,
    pub hitstop_timer: f32,
    pub drop_timer: f32,
    pub world_time: f32,
    pub facing: i8,
    pub dash_dir: i8,
    pub aim_x: i8,
    pub aim_y: i8,
    pub ex_aim_x: i8,
    pub ex_aim_y: i8,
    pub anim_id: u8,
    pub shot_wave_idx: u8,
    pub grounded: bool,
    pub jump_holding: bool,
    pub air_dash_used: bool,
    pub locked: bool,
    pub ducking: bool,
    pub is_shooting: bool,
    pub parry_ready: bool,
    pub ex_fired: bool,
    pub ex_air_able: bool,
    /// Cuadros que le quedan al salto guardado (LevelPlayerMotor.BufferInput).
    pub jump_buffer: u8,
    /// Acaba de aterrizar: los pies se asientan en el cuadro siguiente.
    pub landing: u8,
    /// Clip que se dibuja (player/animator.rs).
    pub animator: crate::player::PlayerAnimator,
    pub sfx_flags: u32,
    pub rng: u32,
}

#[repr(C)]
pub struct HouseState {
    pub player: IntroPlayer,
    pub bullets: [IntroBullet; MAX_INTRO_BULLETS],
    pub ex_bullets: [IntroExBullet; MAX_INTRO_EX],
    pub vfx: [IntroVfx; MAX_INTRO_VFX],
    pub ek_anim_time: f32,
    pub notes_anim_time: f32,
    pub exit_timer: f32,
    pub dialogue_active: bool,
    pub dialogue_page: u8,
    pub prompt: u8,
    pub action: u8,
    pub can_shoot: bool,
    pub house_sfx: u8,
    /// Conversacion que toca (HOUSE_TALK_*).
    pub _h0: u8,
    /// HOUSE_STAGE_*
    pub _h1: u8,
    /// CupheadLevelCamera (Relative).
    pub cam_x: f32,
    /// Tiempo dentro del clip de la tetera (HOUSE_EK_*).
    pub ek_t: f32,
    /// Falta para que el boton pase de pagina.
    pub page_lock: f32,
    /// Power_Up del jugador (< 0: no corre).
    pub power_t: f32,
    /// Cuenta atras del sonido de la botella (HOUSE_SFX_REVEAL / HOUSE_SFX_POTION en `cue`).
    pub cue_t: f32,
    pub cue: u8,
    pub ek_clip: u8,
    /// Vueltas de charla antes de cambiar de gesto (nbLoopsAnimator).
    pub ek_loops: u8,
    /// Triggers del Animator: bit 0 Continue, bit 1 Bottle, bit 2 IsTalking.
    pub ek_flags: u8,
    /// Voz de esta pagina (HOUSE_VOICE_*), valida con HOUSE_SFX_TALK.
    pub voice: u8,
    /// playFirstGroup*: que grupos ya sonaron con su primera version.
    pub voice_alt: u8,
    /// Sentido de la caminata hacia la tetera.
    pub walk: i8,
    pub _h2: u8,
}

#[repr(C)]
pub struct TutorialState {
    pub player: IntroPlayer,
    pub bullets: [IntroBullet; MAX_INTRO_BULLETS],
    pub ex_bullets: [IntroExBullet; MAX_INTRO_EX],
    pub vfx: [IntroVfx; MAX_INTRO_VFX],
    pub cam_x: f32,
    pub target_hp: f32,
    pub target_flash: f32,
    pub target_anim_time: f32,
    pub ghost_y: f32,
    pub ghost_anim_time: f32,
    pub ghost_revive_timer: f32,
    pub coin_anim_time: f32,
    pub pyramid_alive: bool,
    pub active_sphere: u8,
    pub ghost_reviving: bool,
    pub coin_collected: bool,
    pub prompt_exit: bool,
    pub action: u8,
    pub tut_sfx: u8,
    pub _t0: u8,
}

const _: () = {
    assert!(core::mem::size_of::<IntroBullet>() == 20);
    assert!(core::mem::size_of::<IntroExBullet>() == 36);
    assert!(core::mem::size_of::<IntroVfx>() == 16);
    assert!(core::mem::size_of::<IntroPlayer>() == 100);
    assert!(core::mem::size_of::<HouseState>() == 1156);
    assert!(core::mem::size_of::<TutorialState>() == 1148);
};

#[derive(Clone, Copy)]
pub(super) struct SolidBox {
    pub(super) x0: f32,
    pub(super) x1: f32,
    pub(super) y0: f32,
    pub(super) y1: f32,
}

#[derive(Clone, Copy)]
pub(super) struct OneWayPlat {
    pub(super) x0: f32,
    pub(super) x1: f32,
    pub(super) y: f32,
}
