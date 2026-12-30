//! Estado de Hilda Berg: Lady, Moon y BlimpGame. Los objetos (canoneros, balas, estrellas, flechas,
//! OVNIs, orbe de Geminis, tornado, nubes y Spawner) estan en objects.rs.
use super::consts::*;
use super::props;
use crate::animctl::Animator;
use crate::plane::PlanePlayer;
use crate::plane::projectiles::Arsenal;

pub use super::objects::*;

/// BlimpLady. State y sub pasos siguen `FlyingBlimpLevelBlimpLady.State` y sus corrutinas.
pub struct Lady {
    pub anim: Animator,
    pub l1: Animator,
    pub l2: Animator,
    pub l3: Animator,
    pub cst: Animator,
    /// Orden de dibujo de Geminis (SwitchCloneTopLayer / SwitchCloneBottomLayer): true = GeminiTop (clon, orden 3)
    /// delante del cuerpo (orden 1); false = clon 1, cuerpo 3. Escena: clon 3, cuerpo 1.
    pub clone_top: bool,
    /// sortingOrder de GeminiSphere (SwitchSphereLayer): 0 en la escena, 2 desde el primer evento.
    pub sphere_order: u8,
    pub x: f32,
    pub y: f32,
    pub angle: f32,
    pub speed: f32,
    pub pivot_x: f32,
    pub pivot_y: f32,
    pub state: u8,
    pub sub: u8,
    pub timer: f32,
    pub timer2: f32,
    pub constellation: u8,
    pub moving: bool,
    pub summon: bool,
    pub small_clouds: bool,
    pub dash_explosions: bool,
    pub fading: bool,
    pub looping: bool,
    pub wait_loop: f32,
    pub invert: bool,
    pub cloud_t: f32,
    pub expl_t: f32,
    pub repeat: bool,
    pub pattern_ready: bool,
    pub started_clouds: bool,
    pub end_x: f32,
    pub const_alpha: f32,
    pub dim: f32,
    pub dim_target: f32,
    /// fade_constellation_cr / final_fade_cr en curso: 0 nada, 1 entra, 2 sale, 3 final.
    pub cst_mode: u8,
    pub cst_fade_t: f32,
    /// Lo que se ve durante una mezcla del Animator: (estado, su reloj, segundos que le quedan). Ver `lady::crossfade`.
    pub fade: [(u8, f32, f32); 2],
}

/// CupheadLevelCamera.UpdateModeRelative en y: donde quiere estar con el avion en `y` (transform.position).
pub fn camera_goal(y: f32) -> f32 {
    let at = ((y + PLANE_HITBOX.1 + LEVEL_BOTTOM) / (LEVEL_TOP + LEVEL_BOTTOM)).clamp(0.0, 1.0);
    CAM_Y.0 + (CAM_Y.1 - CAM_Y.0) * at
}

impl Lady {
    /// Animator.SetTrigger: en Unity los parametros son del Animator entero, asi que el trigger lo ven todas
    /// las capas (p. ej. GeminiATK saca a la capa 3 de Sphere_Idle y ToOff apaga el humo de la capa 1).
    pub fn trigger(&mut self, p: u8) {
        self.anim.set_trigger(p);
        self.l1.set_trigger(p);
        self.l2.set_trigger(p);
        self.l3.set_trigger(p);
    }
}

/// Luna (FlyingBlimpLevelMoonLady). state: 0 sin aparecer, 1 morph, 2 idle, 3 ataque, 4 muerte.
pub struct Moon {
    pub anim: Animator,
    pub l1: Animator,
    pub x: f32,
    pub y: f32,
    pub timer: f32,
    pub timer2: f32,
    pub atk_time: f32,
    pub next_ufo: f32,
    pub star_wait: f32,
    pub state: u8,
    pub sub: u8,
    pub type_row: u8,
    pub type_idx: u8,
    pub ufo_row: u8,
    pub ufo_idx: u8,
    pub star_row: u8,
    pub star_pos: u8,
    pub star_type: u8,
    pub stars_on: bool,
}

/// Estado completo de la pelea (vive en `GameState.level_data`).
pub struct BlimpGame {
    pub lady: Lady,
    pub moon: Moon,
    pub plane: PlanePlayer,
    /// Proyectiles del avion (EX, bombas, explosiones) y datos extra de cada peashot.
    pub arsenal: Arsenal,
    pub enemies: [Enemy; MAX_ENEMIES],
    pub shots: [Shot; MAX_SHOTS],
    pub stars: [Star; MAX_STARS],
    pub arrows: [Arrow; MAX_ARROWS],
    pub ufos: [Ufo; MAX_UFO],
    pub clouds: [Cloud; MAX_CLOUDS],
    pub gemini: Option<GeminiSphere>,
    pub tornado: Tornado,
    pub spawner: Spawner,
    pub hp: f32,
    pub difficulty: u8,
    pub state_index: u8,
    pub pat_row: [u8; 6],
    pub pat_idx: [u8; 6],
    pub timer: f32,
    pub state_timer: f32,
    pub intro_clock: f32,
    pub ko_t: f32,
    /// Segundos desde el K.O. (LevelEnd.win_cr: los AbstractProjectile mueren a BossDeathTime + 0.3).
    pub ko_clock: f32,
    /// CupheadLevelCamera.moveY: sigue al avion entre CAM_Y.0 y CAM_Y.1
    pub cam_y: f32,
    /// hit_pause.rs: Animator de Hilda (o de la luna) apagado por la bomba
    pub held: u8,
    /// Solo el arnes Golden Master (`check_boss=0`): la vida del jefe la dicta la traza de Steam y los
    /// impactos de Rust no la cambian (si siguen sumando barra y dañando esbirros).
    pub hp_from_trace: bool,
    /// Segundos desde que empezo el Morph de la luna (cambio a noche del fondo).
    pub night_t: f32,
    pub ko_burst: u8,
    pub started: bool,
    /// blimpLady.LevelInit ya corrio (la intro de la jefa empieza antes que el combate).
    pub lady_started: bool,
    pub moon_started: bool,
    pub loops: u32,
    pub last_target: u8,
    pub last_idx: u8,
    pub pending: u8,
    pub pattern_ready: bool,
    pub rng: u32,
    /// Azar solo visual (nubes y explosiones del dash, Effect.Instantiate): no desplaza el de la pelea.
    pub vfx_rng: u32,
    pub sfx: u32,
    /// Sonidos del jugador de este game_update (bits `plane::sfx::PSFX_*`, ver `game::end_frame`).
    pub psfx: u32,
    /// Cartas llenas de la barra del HUD (LevelHUDPlayerSuper, 5 de 10 puntos) en el ultimo cuadro.
    pub meter_cards: u8,
    /// Tiempo que le queda sonando a player_parry_power_increment_cuphead.
    pub incr_playing: f32,
    /// Level.startBattle_cr ya llamo a PlayIntro del avion (plane_intro.rs).
    pub plane_intro: bool,
    /// HitFlash de BlimpLady y de MoonLady (flash.rs).
    pub lady_flash: super::flash::HitFlash,
    pub moon_flash: super::flash::HitFlash,
}

impl BlimpGame {
    pub fn new() -> Self {
        use super::anim_lady_gen as la;
        use super::anim_moon_gen as mo;
        let mut anim = Animator::new(&la::TABLE);
        la::init_params(&mut anim);
        BlimpGame {
            lady: Lady {
                anim,
                l1: Animator::new(&la::TABLE_L1),
                l2: Animator::new(&la::TABLE_L2),
                l3: Animator::new(&la::TABLE_L3),
                cst: Animator::new(&super::anim_const_gen::TABLE),
                x: LADY_START.0,
                y: LADY_START.1 + LADY_LOOP_SIZE,
                angle: 0.0,
                speed: 0.0,
                pivot_x: LADY_START.0,
                pivot_y: LADY_START.1,
                state: S_INTRO,
                sub: 0,
                timer: 0.0,
                timer2: 0.0,
                constellation: C_TAURUS,
                moving: true,
                summon: true,
                small_clouds: false,
                dash_explosions: false,
                clone_top: true,
                sphere_order: 0,
                fading: false,
                looping: false,
                wait_loop: 0.0,
                invert: false,
                cloud_t: 0.0,
                expl_t: 0.0,
                repeat: false,
                pattern_ready: false,
                started_clouds: false,
                end_x: LADY_START.0,
                const_alpha: 0.0,
                dim: 0.0,
                dim_target: 0.0,
                cst_mode: 0,
                cst_fade_t: 0.0,
                fade: [(0, 0.0, 0.0); 2],
            },
            moon: Moon {
                anim: Animator::new(&mo::TABLE),
                l1: Animator::new(&mo::TABLE_L1),
                x: 87.0,
                y: -947.0,
                timer: 0.0,
                timer2: 0.0,
                atk_time: 0.0,
                next_ufo: 0.0,
                star_wait: 0.0,
                state: 0,
                sub: 0,
                type_row: 0,
                type_idx: 0,
                ufo_row: 0,
                ufo_idx: 0,
                star_row: 0,
                star_pos: 0,
                star_type: 0,
                stars_on: false,
            },
            plane: PlanePlayer::new(),
            arsenal: Arsenal::new(),
            enemies: [Enemy::EMPTY; MAX_ENEMIES],
            shots: [Shot::EMPTY; MAX_SHOTS],
            stars: [Star::EMPTY; MAX_STARS],
            arrows: [Arrow::EMPTY; MAX_ARROWS],
            ufos: [Ufo::EMPTY; MAX_UFO],
            clouds: [Cloud::EMPTY; MAX_CLOUDS],
            gemini: None,
            tornado: Tornado::EMPTY,
            spawner: Spawner::EMPTY,
            hp: HP,
            difficulty: crate::types::DIFF_NORMAL,
            state_index: 0,
            pat_row: [0; 6],
            pat_idx: [0; 6],
            timer: 0.0,
            state_timer: 0.0,
            intro_clock: 0.0,
            ko_t: 0.0,
            ko_clock: 0.0,
            cam_y: camera_goal(PLANE_START.1),
            held: 0,
            hp_from_trace: false,
            night_t: 0.0,
            ko_burst: 0,
            started: false,
            lady_started: false,
            moon_started: false,
            loops: 0,
            last_target: 0,
            last_idx: 0,
            pending: 0,
            pattern_ready: false,
            rng: 0,
            vfx_rng: 0x9E37_79B9,
            sfx: 0,
            psfx: 0,
            meter_cards: 0,
            incr_playing: 0.0,
            plane_intro: false,
            lady_flash: super::flash::HitFlash::NEW,
            moon_flash: super::flash::HitFlash::NEW,
        }
    }

    pub fn states(&self) -> &'static [props::State] {
        props::states_for(self.difficulty)
    }

    pub fn cur_state(&self) -> &'static props::State {
        let s = self.states();
        &s[(self.state_index as usize).min(s.len() - 1)]
    }

    pub fn max_hp(&self) -> f32 {
        props::max_hp_for(self.difficulty)
    }

    pub fn original_speed(&self) -> f32 {
        self.states()[0].move_.path_speed
    }
}
