//! Constantes de Hilda Berg. Todas salen de `scene_level_flying_blimp.unity` y de los prefabs
//! `FlyingBlimp_*` (tools/dump_blimp_scene.py, dump_blimp_prefabs.py, dump_blimp_fields.py).
use super::props;

#[allow(unused_imports)]
pub use super::props::{Pattern, States};

pub const HP: f32 = props::HP as f32; // LevelProperties.FlyingBlimp (Normal): 2600

// --- BlimpLady (FlyingBlimpLevelBlimpLady) ---
/// Transform de BlimpLady en la escena. El pivote del vuelo y `startPos` nacen de aqui.
pub const LADY_START: (f32, f32) = (244.0, -71.0);
/// loopSize del recorrido circular (FlyingBlimpLevelBlimpLady.loopSize = 80).
pub const LADY_LOOP_SIZE: f32 = 80.0;
/// Segundos entre FlyingBlimpLevel.Start (blimpLady.LevelInit -> intro_cr) y Level.Started:
/// startBattle_cr espera 0.4 + EndTransitionDelay (0.6) + 0.25 + 0.25 + LevelIntroTime (1.0) y el
/// evento StartLevel de anim_level_intro_play (0.9166667 s). Las trazas de Steam empiezan en Started.
/// Esas esperas suman 205 cuadros, pero en Steam cada WaitForSeconds/yield termina en el primer cuadro
/// que la supera: el b_box de Hilda en las trazas 093928 y 095737 va 208 cuadros por delante (094109: 209,
/// por el deltaTime real). Se usan los 3 cuadros medidos.
pub const LADY_LEAD: f32 = 0.4 + 0.6 + 0.25 + 0.25 + 1.0 + 0.916_666_7 + 3.0 / 60.0;
/// CircleCollider2D del cuerpo: offset (81.9, 24.91) r = 130.
pub const LADY_CIRCLE: (f32, f32, f32) = (81.9, 24.91, 130.0);
/// Hijo TaurusCollider de BlimpLady (escena: Transform local (-344.54486, 167.41931), BoxCollider2D
/// m_Enabled 0, offset (0, 0), size (1, 1); CollisionChild + DamageReceiverChild). Solo
/// anim_level_flying_blimp_blimp_taurus_attack lo enciende y anima offset.x / size (target 1 de las curvas).
pub const TAURUS_COLLIDER_POS: (f32, f32) = (-344.54486, 167.41931);
pub const TAURUS_COLLIDER_DEFAULT: (bool, f32, f32, f32, f32) = (false, 0.0, 0.0, 1.0, 1.0);
/// Hijos usados como punto de disparo (posicion de escena - BlimpLady).
pub const PROJECTILE_ROOT: (f32, f32) = (-29.0, 1.8);
pub const ARROW_ROOT: (f32, f32) = (-5.2, 97.4);
/// `Cloud::kind` del destello de las flechas (1, explosion del dash; 2 a 4, nubecitas).
pub const CLOUD_ARROW_FX: u8 = 5;
pub const ARROW_STAR_ROOT: (f32, f32) = (-85.0, 90.8);
pub const ARROW_SPAWN: (f32, f32) = (164.2, 1.5);
/// TransformationPoint.x: al volver del dash, las nubes empiezan en este x.
pub const TRANSFORMATION_X: f32 = -251.0;
/// explosionRadius del inspector (nubes y explosiones del dash).
pub const DASH_EXPL_RADIUS: f32 = 122.38;

// --- Constelaciones ---
/// GeminiSpawnRadius (hijo de Misc): centro del orbe de Geminis y su radio.
pub const GEMINI_SPAWN: (f32, f32) = (-284.0, -2.0);
pub const GEMINI_SPAWN_RADIUS: f32 = 124.6;
pub const GEMINI_SPHERE_R: f32 = 50.0;
pub const GEMINI_SPHERE_OFF: (f32, f32) = (-4.6, 10.0);
pub const GEMINI_AIM_UP: (f32, f32) = (0.0, 30.0);
pub const GEMINI_AIM_DOWN: (f32, f32) = (0.0, -10.0);
pub const GEMINI_BULLET_HALF: (f32, f32) = (20.0, 10.375);
pub const GEMINI_BULLET_OFF: (f32, f32) = (15.9, -0.96);
/// Fin visible de la bala de Geminis (m_Sprite = null y m_Enabled = 0 en su clip).
pub const GEMINI_BULLET_LIFE: f32 = 0.375;
/// CircleCollider2D de FlyingBlimp_GeminiShoot (sin DamageDealer: solo se ve en el debug).
pub const GEMINI_ORB_R: f32 = 50.0;

// --- Canoneros (FlyingBlimp_EnemyA/B) ---
pub const ENEMY_SPAWN_X: f32 = 740.0;
pub const ENEMY_OFF: (f32, f32) = (-7.12, -2.8);
pub const ENEMY_HALF: (f32, f32) = (62.4, 26.315);
pub const ENEMY_PROJ_ROOT: (f32, f32) = (-62.0, -10.0);
pub const ENEMY_BULLET_R: f32 = 12.0;
/// FlyingBlimp_EnemyProjectile: CircleCollider2D offset (-1.76, -2.06) con la raiz en escala x -1, y la bala
/// rota con su angulo (BasicProjectile.Create): centro = posicion + R(angulo) * (1.76, -2.06).
pub const ENEMY_BULLET_OFF: (f32, f32) = (1.76, -2.06);
/// FlyingBlimp_ParryableProjectile (bala rosa): CircleCollider2D offset (-1.6, 1) r 13, tambien con escala x -1.
pub const PINK_BULLET_R: f32 = 13.0;
pub const PINK_BULLET_OFF: (f32, f32) = (1.6, 1.0);

// --- Proyectiles ---
pub const SHOOT_OFF: (f32, f32) = (0.0, 3.5);
pub const SHOOT_HALF: (f32, f32) = (65.0, 27.5);
pub const TORNADO_OFF: (f32, f32) = (4.6, 46.89);
pub const TORNADO_HALF: (f32, f32) = (95.0, 127.5);
/// Desplazamiento del hitbox de las estrellas respecto a su raiz (r de cada tipo en STAR_R): -45.3 en
/// FlyingBlimp_Star_A/B/Pink y -44.5 en FlyingBlimp_Star_C.
pub const STAR_OFF_X: [f32; 4] = [-45.3, -45.3, -44.5, -45.3]; // A, B, C, Pink
pub const STAR_R: [f32; 4] = [20.0, 25.0, 22.5, 20.0]; // A, B, C, Pink
pub const ARROW_R: f32 = 19.4;
/// FlyingBlimp_Sagittarius_Main_Arrow: BoxCollider2D offset (-7.8, 0.3) con escala x -1 y creada a 180 grados
/// (sagittariusArrowPrefab.Create(arrowRoot, 180f, ...)): en el mundo queda en (-7.8, -0.3).
pub const MAIN_ARROW_OFF: (f32, f32) = (-7.8, -0.3);
pub const MAIN_ARROW_HALF: (f32, f32) = (154.06, 5.25);

// --- Luna (FlyingBlimpLevelMoonLady) ---
/// MoonLadySpawnPoint (transformSpawnPoint) es hijo de BlimpLady en (72, 109): la luna nace donde esta la
/// jefa al llamar StartIntro (Steam 095737 frame 4014: jefa en angulo 0.075 -> luna en (310.0, 117.78)).
pub const MOON_SPAWN_OFFSET: (f32, f32) = (72.0, 109.0);
pub const MOON_MORPH_END: (f32, f32) = (227.0, -2.0);
pub const MOON_MORPH_SPEED: f32 = 300.0;
pub const MOON_CIRCLE: (f32, f32, f32) = (341.75, -14.1, 188.92);
/// (x, y, half_w, half_h, angulo en rad) de ColliderTop / ColliderBottom / ColliderTopSmall /
/// ColliderBottomSmall (hijos de MoonLady en scene_level_flying_blimp.unity): BoxCollider2D 348.87 x 131.7
/// (46.6 el BottomSmall) girados por su m_LocalRotation (-28.2, 25.3, 23.5 y -28.2 grados); TopSmall ademas
/// con escala (0.7847, 0.4206). Steam: AABB (184.8, 140.5), (185.9, 134.1), (136.6, 80.0), (164.7, 103.0).
pub const MOON_BOXES: [(f32, f32, f32, f32, f32); 4] = [
    (89.0, 289.0, 174.435, 65.85, -0.49238658),
    (101.0, -330.0, 174.435, 65.85, 0.44156836),
    (-155.0, 240.0, 136.8864, 27.696587, 0.41014285),
    (-55.0, -342.0, 174.435, 23.3, -0.49238658),
];
/// Al salir de la luna el nivel recorta el limite derecho en 250 px (Level.SetBounds).
pub const PLAYER_RIGHT_LOCK: f32 = 390.0;

// --- OVNIs (FlyingBlimp_UFO_A/B) ---
pub const UFO_POS: [(f32, f32); 3] = [(790.66284, 62.40848), (385.66284, 62.40848), (185.66284, 325.40848)];
pub const UFO_BOX: [(f32, f32, f32, f32); 2] = [(0.0, 10.0, 81.3, 25.0), (-1.9, 10.0, 86.38, 25.0)];
/// (offset_x, offset_y, half_w, half_h) del rayo de cada OVNI.
/// Hijo Beam en (0, -360); sus clips (colliders_gen::UFO_A/UFO_B) lo encienden con size (42.75, 664.5) en los
/// dos tipos (el 32x32 del prefab B solo es el valor apagado).
pub const UFO_BEAM: [(f32, f32, f32, f32); 2] = [(0.0, -360.0, 21.375, 332.25), (0.0, -360.0, 21.375, 332.25)];
/// beam_end deja el rayo encendido hasta t = 0.0833 con size.y 676.7 (A) / 661.4 (B); size.x no lo anima,
/// asi que vuelve al prefab: 42.75 en A y 32 en B (Steam 130144: Beam B en beam_end mide 32 x 661.4).
pub const UFO_BEAM_END_TIME: f32 = 0.083333336;
/// Largo del clip beam_end (anim_level_flying_blimp_ufo_a/b_beam_end, 8 cuadros a 24 fps).
pub const UFO_BEAM_END_LEN: f32 = 0.3333333;
pub const UFO_BEAM_END_HALF_H: [f32; 2] = [338.35, 330.7];
pub const UFO_BEAM_END_HALF_W: [f32; 2] = [21.375, 16.0];
/// Tamaño del BoxCollider2D de Beam en el prefab (A: 42.75 x 664.5, B: 32 x 32).
pub const UFO_BEAM_PREFAB_HALF: [(f32, f32); 2] = [(21.375, 332.25), (16.0, 16.0)];
/// Warning -> Beam_Start (trigger Continue) mezcla 0.25 x 0.375 s (duracion normalizada del clip Warning,
/// animator_level_flying_blimp_UFO_A/B.controller). Warning no anima el collider: Write Defaults deja el
/// del prefab, asi que la caja crece del 32x32 del prefab B a 42.75 x 664.5 y m_Enabled (0 -> 1) pasa
/// de 0.5 a mitad de la mezcla (Steam 130144: Beam B de 37.7 x 368.5 con la mezcla al 53%).
pub const UFO_BEAM_BLEND: f32 = 0.25 * 0.375;

/// Limites horizontales del avion (LevelHooks::x_bounds).
pub const X_BOUNDS: (f32, f32) = (PLANE_BOUNDS.0 + 70.0, PLANE_BOUNDS.1 - 30.0);

// --- Avion del jugador ---
pub const PLANE_START: (f32, f32) = (-420.0, 0.0);
pub const PLANE_BOUNDS: (f32, f32, f32, f32) = (-640.0, 640.0, -374.0, 395.0);
/// PlanePlayerColliderManager (Player_Plane.prefab): caja 75x50 en (-10, 15); encogido 35x14 en (-11, 8).
/// Level.bounds.top y bottom de scene_level_flying_blimp.unity; los de la camara son los mismos y ella mide 720 de alto.
pub const LEVEL_TOP: f32 = 395.0;
pub const LEVEL_BOTTOM: f32 = 374.0;
pub const CAM_Y: (f32, f32) = (360.0 - LEVEL_BOTTOM, LEVEL_TOP - 360.0);
pub const PLANE_HITBOX: (f32, f32, f32, f32) = (-10.0, 15.0, 37.5, 25.0);
pub const PLANE_SHRUNK_HITBOX: (f32, f32, f32, f32) = (-11.0, 8.0, 17.5, 7.0);
pub const PLANE_MUZZLE: f32 = 40.0;

// --- Estados del jefe (FlyingBlimpLevelBlimpLady.State) ---
pub const S_INTRO: u8 = 0;
pub const S_IDLE: u8 = 1;
pub const S_DASH: u8 = 2;
pub const S_SHOOT: u8 = 3;
pub const S_TORNADO: u8 = 4;
pub const S_TAURUS: u8 = 5;
pub const S_SAGITTARIUS: u8 = 6;
pub const S_GEMINI: u8 = 7;
pub const S_DEATH: u8 = 8;
/// Estado auxiliar (no existe en el original): secuencia Appear -> Idle tras una constelacion.
pub const S_APPEAR: u8 = 9;
/// Estado auxiliar: la blimp ya desaparecio porque entro la luna.
pub const S_GONE: u8 = 10;

pub const C_TAURUS: u8 = 0;
pub const C_SAGITTARIUS: u8 = 1;
pub const C_GEMINI: u8 = 2;

// Corrutina pendiente que espera a que la jefa este Idle (StartTaurus/StartSagittarius/...).
pub const P_NONE: u8 = 0;
pub const P_TAURUS: u8 = 1;
pub const P_SAG: u8 = 2;
pub const P_GEMINI: u8 = 3;
pub const P_MOON: u8 = 4;

/// LevelEnd.win_cr: `WaitForSeconds(bossDeathTime + 0.3f)` y luego AbstractProjectile.OnLevelEnd -> Die()
/// (Level.BossDeathTime = 2, FlyingBlimpLevel no lo cambia). Cuenta desde que acaba la pausa del K.O.
pub const KO_PROJECTILE_CLEAR: f32 = 2.0 + 0.3;

// --- Limites de arrays (caben en GameState.level_data; ver state.rs) ---
pub const MAX_ENEMIES: usize = 10;
pub const MAX_SHOTS: usize = 20;
pub const MAX_STARS: usize = 14;
pub const MAX_ARROWS: usize = 6;
pub const MAX_UFO: usize = 6;
pub const MAX_CLOUDS: usize = 8;

// --- Bits de sonido (BlimpView.sfx); el orden coincide con BLIMP_SFX_NAMES del render ---
pub const SFX_INTRO: u32 = 1 << 0;
pub const SFX_PEDAL_LOOP: u32 = 1 << 1;
pub const SFX_INHALE: u32 = 1 << 2;
pub const SFX_EXHALE: u32 = 1 << 3;
pub const SFX_CONST_LOOP: u32 = 1 << 4;
pub const SFX_CONST_TRANSFORM: u32 = 1 << 5;
pub const SFX_CONST_END: u32 = 1 << 6;
pub const SFX_TORNADO: u32 = 1 << 7;
pub const SFX_FIRE: u32 = 1 << 8;
pub const SFX_ENEMY_FIRE: u32 = 1 << 9;
pub const SFX_ENEMY_DIE: u32 = 1 << 10;
pub const SFX_TAURUS_ATK: u32 = 1 << 11;
pub const SFX_TAURUS_IDLE: u32 = 1 << 12;
pub const SFX_SAG_ANTICIPATION: u32 = 1 << 13;
pub const SFX_SAG_ATTACK: u32 = 1 << 14;
pub const SFX_GEMINI_ATTACK: u32 = 1 << 15;
pub const SFX_GEMINI_REAPPEAR: u32 = 1 << 16;
pub const SFX_SPHERE_LEAVE: u32 = 1 << 17;
pub const SFX_WHEEL_START: u32 = 1 << 18;
pub const SFX_WHEEL_LOOP: u32 = 1 << 19;
pub const SFX_WHEEL_END: u32 = 1 << 20;
pub const SFX_MOON_TRANSFORM: u32 = 1 << 21;
pub const SFX_MOON_ANTICIPATION: u32 = 1 << 22;
pub const SFX_MOON_EXTEND: u32 = 1 << 23;
pub const SFX_MOON_GEARS: u32 = 1 << 24; // level_flying_blimp_moon_gears_idle (fin del ataque de OVNIs)
pub const SFX_MOON_GEARS_IDLE: u32 = 1 << 25;
pub const SFX_UFO_LASER: u32 = 1 << 26;
pub const SFX_PLAYER_HIT: u32 = 1 << 27;
pub const SFX_KNOCKOUT: u32 = 1 << 28;
pub const SFX_PARRY: u32 = 1 << 29;
pub const SFX_BOSS_HIT: u32 = 1 << 30;
pub const SFX_PLANE_SHOOT: u32 = 1 << 31;
