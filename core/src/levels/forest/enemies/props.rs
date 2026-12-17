//! EnemyProperties de Forest Follies (Resources/enemydatabase/data_enemies.asset, EnemyDatabase.GetProperties) y
//! colliders de los prefabs/escena. Solo los campos que lee cada script.

// blob_runner
pub const BLOB_HP: f32 = 1.0;
pub const BLOB_SPEED: f32 = 500.0;
pub const BLOB_GRAVITY: f32 = 2000.0;
pub const BLOB_MELT_DELAY: (f32, f32) = (2.0, 3.0);
pub const BLOB_UNMELT_LOOP: f32 = 0.5;
/// CircleCollider2D r 28, offset (0, 50); turnaroundDistance 28.
pub const BLOB_R: f32 = 28.0;
pub const BLOB_OFF_Y: f32 = 50.0;
pub const BLOB_TURN_DIST: f32 = 28.0;

// flower_grunt
pub const GRUNT_HP: f32 = 4.0;
pub const GRUNT_SPEED: f32 = 600.0;
pub const GRUNT_GRAVITY: f32 = 2000.0;
pub const GRUNT_FLOAT_SPEED: f32 = 400.0;
pub const GRUNT_JUMP_HEIGHT: f32 = 200.0;
pub const GRUNT_JUMP_LENGTH: f32 = 350.0;
/// BoxCollider2D 50x140, offset (0, 90); turnaroundDistance 60.
pub const GRUNT_HW: f32 = 25.0;
pub const GRUNT_HH: f32 = 70.0;
pub const GRUNT_OFF_Y: f32 = 90.0;
pub const GRUNT_TURN_DIST: f32 = 60.0;

// chomper (hp 500: no se puede matar en la practica). CircleCollider2D r 80.
pub const CHOMPER_HP: f32 = 500.0;
pub const CHOMPER_R: f32 = 80.0;

// acorn: hp 7, AcornFlySpeed 750, AcornDropSpeed 800, AcornPropellerSpeed 400. Acorn.prefab: circulo r 45, (-5, -15).
pub const ACORN_HP: f32 = 7.0;
pub const ACORN_FLY: f32 = 750.0;
pub const ACORN_DROP: f32 = 800.0;
pub const ACORN_PROPELLER: f32 = 400.0;
pub const ACORN_R: f32 = 45.0;
pub const ACORN_OFF: (f32, f32) = (-5.0, -15.0);

// acornmaker: hp 125, ProjectileDelay 1.8-2.3. BoxCollider2D 239.61x360, offset (0, -20).
pub const MAKER_HP: f32 = 125.0;
pub const MAKER_DELAY: (f32, f32) = (1.8, 2.3);
pub const MAKER_HW: f32 = 239.61 * 0.5;
pub const MAKER_HH: f32 = 180.0;
pub const MAKER_OFF_Y: f32 = -20.0;

// lobber: hp 13, ArcAimedAtPlayer, speed 900 (min 900), angle 90 (min 45), gravity 1200, delay 1-1.2.
// CircleCollider2D r 45, offset (5, -70). Lobber_Projectile: circulo r 20. Lobber_Projectile_Explosion: caja 50x160,
// offset (0, 45), Collider2D.enabled hasta 0.3333 s y OnEffectComplete a 0.9583 s.
pub const LOBBER_HP: f32 = 13.0;
pub const LOBBER_SPEED: (f32, f32) = (900.0, 900.0);
pub const LOBBER_ANGLE: (f32, f32) = (45.0, 90.0);
pub const LOBBER_GRAVITY: f32 = 1200.0;
pub const LOBBER_DELAY: (f32, f32) = (1.0, 1.2);
pub const LOBBER_R: f32 = 45.0;
pub const LOBBER_OFF: (f32, f32) = (5.0, -70.0);
pub const LOBBER_SHOT_R: f32 = 20.0;
pub const LOBBER_EXP_HW: f32 = 25.0;
pub const LOBBER_EXP_HH: f32 = 80.0;
pub const LOBBER_EXP_OFF_Y: f32 = 45.0;
pub const LOBBER_EXP_HURT: f32 = 0.333_333_34;
pub const LOBBER_EXP_LIFE: f32 = 0.958_333_3;

// mushroom: hp 5, ArcAimedAtPlayer sin gravedad, speed 400 (min 400), angle -13 (min 70), delay 4-6,
// MushroomPinkNumber 1-3 (RandomInt: 1 o 2). CircleCollider2D r 40 (offset animado). Mushroom_Projectile: r 30.
pub const MUSH_HP: f32 = 5.0;
pub const MUSH_SPEED: (f32, f32) = (400.0, 400.0);
pub const MUSH_ANGLE: (f32, f32) = (70.0, -13.0);
pub const MUSH_DELAY: (f32, f32) = (4.0, 6.0);
pub const MUSH_PINK: (i32, i32) = (1, 3);
pub const MUSH_R: f32 = 40.0;
pub const MUSH_SHOT_R: f32 = 30.0;

// spiker: hp 1, parryable, MoveSpeed 500, LoopMode PingPong. CircleCollider2D r 28; sprite 48x48.
pub const SPIKER_HP: f32 = 1.0;
pub const SPIKER_SPEED: f32 = 500.0;
pub const SPIKER_R: f32 = 28.0;
pub const SPIKER_SPRITE_HALF: f32 = 24.0;

// SmallButterfly/Pink: BoxCollider2D 21.49x33.8, offset (3.6, 0) (ParrySwitch, coolDown 0.4).
pub const BUTTERFLY_HW: f32 = 21.49 * 0.5;
pub const BUTTERFLY_HH: f32 = 16.9;
pub const BUTTERFLY_OFF_X: f32 = 3.6;
