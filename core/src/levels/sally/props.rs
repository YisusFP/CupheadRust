//! `LevelProperties.SallyStagePlay` (C#) por dificultad: Simple, Regular y Experto.

#[derive(Clone, Copy)]
pub struct Props {
    pub hp: f32,
    /// Fracciones de vida: casa, angel y (salvo Simple) final.
    pub thresholds: &'static [f32],
    pub main: &'static [u8],
    pub house: &'static [u8],
    pub jumps_main: (&'static [u8], &'static [u8]),
    pub jumps_house: (&'static [u8], &'static [u8]),
    pub dive_speed: f32,
    pub dive_height: (f32, f32),
    pub roll_height_main: (f32, f32),
    pub fan_speed: f32,
    pub fan_stick: (f32, f32),
    pub umb_delay: f32,
    pub umb_speed: f32,
    pub umb_drop: f32,
    pub umb_count: u8,
    pub umb_volley: f32,
    pub umb_hesitate: f32,
    pub umb_home_max: f32,
    pub umb_home_accel: f32,
    pub umb_bounce: f32,
    pub kiss_speed: f32,
    pub kiss_freq: f32,
    pub kiss_amp: f32,
    pub kiss_hesitate: f32,
    pub tp_offsets: &'static [f32],
    pub fall: (f32, f32),
    pub fall_accel: f32,
    pub bottle_speed: f32,
    pub baby_reappear: (f32, f32),
    pub ruler_speed: f32,
    pub nun_reappear: (f32, f32),
    /// Ruta secreta: velocidad de bajada de los querubines (0 = no se puede en Simple).
    pub cupid_speed: f32,
    pub angel_attacks: [&'static [u8]; 2],
    pub attack_delay: (f32, f32),
    pub deity_hp: f32,
    pub deity_delay: (f32, f32),
    pub cherub_speed: f32,
    pub bolt_speed: f32,
    pub bolt_counts: &'static [u8],
    pub bolt_delay: (f32, f32),
    pub bolt_spawns: &'static [f32],
    pub meteor_speed: f32,
    pub meteor_hp: f32,
    pub meteor_spawns: &'static [f32],
    pub tidal_speed: f32,
    pub rose_accel: f32,
    pub rose_ground: f32,
    pub rose_delay: (f32, f32),
}

/// `nun.pinkString` (E | N y H).
pub const NUN_PINK: [&[u8]; 2] = [b"PRRRP", b"PRRPR"];
/// `ApplauseHandler.pinkString` de la escena.
pub const ROSE_PINK: &[u8] = b"RRRPRRRRP";
pub const ROSE_SPAWNS: [f32; 13] =
    [100.0, 500.0, 200.0, 1100.0, 800.0, 600.0, 400.0, 1000.0, 700.0, 100.0, 900.0, 300.0, 600.0];
pub const BABY_SPOTS: [&[u8]; 4] =
    [b"154629378174629358", b"397142586327149586", b"569317428569387421", b"135782469157832469"];
pub const NUN_SPOTS_EASY: [&[u8]; 4] = [b"1542314235", b"3142532145", b"5314253421", b"1352415324"];
pub const NUN_SPOTS: [&[u8]; 4] = [b"15429381746235", b"37142532149586", b"56931742853421", b"135782469157832"];

const ATTACKS: [&[u8]; 2] = [b"LLMLTLMTLLMT", b"LMTLMLTLMTLLMLT"];
const OFFSETS: &[f32] = &[0.0, 100.0, -100.0, 0.0, 200.0, -200.0, 50.0, -200.0, 0.0, 150.0];
const COUNTS_A: &[u8] = b"1323123223";
const COUNTS_B: &[u8] = b"132312231232";
const TYPES_B: &[u8] = b"1121121112";
const METEORS: &[f32] =
    &[1000.0, 750.0, 950.0, 800.0, 1100.0, 850.0, 750.0, 900.0, 1200.0, 950.0, 750.0, 900.0, 1150.0];
const SPAWNS_EN: &[f32] = &[
    1000.0, 560.0, 320.0, 450.0, 605.0, 877.0, 344.0, 966.0, 606.0, 1050.0, 1200.0, 350.0, 750.0, 1100.0, 400.0, 844.0,
    590.0,
];
const SPAWNS_H: &[f32] = &[
    1100.0, 540.0, 320.0, 1170.0, 655.0, 827.0, 344.0, 916.0, 626.0, 1050.0, 1200.0, 360.0, 710.0, 1100.0, 440.0,
    844.0, 570.0, 1150.0, 377.0, 687.0, 954.0, 515.0, 905.0,
];

const NORMAL: Props = Props {
    hp: 1400.0,
    thresholds: &[0.72, 0.43, 0.14],
    main: b"JKTJKJT",
    house: b"UJ",
    jumps_main: (b"112121112", COUNTS_A),
    jumps_house: (TYPES_B, COUNTS_B),
    dive_speed: 600.0,
    dive_height: (360.0, 440.0),
    roll_height_main: (200.0, 300.0),
    fan_speed: 750.0,
    fan_stick: (6.0, 6.0),
    umb_delay: 0.5,
    umb_speed: 430.0,
    umb_drop: 265.0,
    umb_count: 2,
    umb_volley: 1.35,
    umb_hesitate: 2.0,
    umb_home_max: 685.0,
    umb_home_accel: 1200.0,
    umb_bounce: 0.6,
    kiss_speed: 150.0,
    kiss_freq: 5.0,
    kiss_amp: 175.0,
    kiss_hesitate: 1.0,
    tp_offsets: OFFSETS,
    fall: (300.0, 600.0),
    fall_accel: 5.0,
    bottle_speed: 380.0,
    baby_reappear: (2.0, 3.0),
    ruler_speed: 380.0,
    nun_reappear: (3.0, 4.0),
    cupid_speed: 80.0,
    angel_attacks: ATTACKS,
    attack_delay: (1.3, 2.0),
    deity_hp: 350.0,
    deity_delay: (3.5, 5.0),
    cherub_speed: 435.0,
    bolt_speed: 650.0,
    bolt_counts: b"32423423433443",
    bolt_delay: (0.5, 0.9),
    bolt_spawns: SPAWNS_EN,
    meteor_speed: 405.0,
    meteor_hp: 35.0,
    meteor_spawns: METEORS,
    tidal_speed: 400.0,
    rose_accel: 2.0,
    rose_ground: 0.0,
    rose_delay: (3.0, 4.5),
};

const EASY: Props = Props {
    hp: 1100.0,
    thresholds: &[0.65, 0.3],
    main: b"JKTJKJTKJT",
    house: b"UJUT",
    jumps_main: (b"1121112", b"132312322"),
    jumps_house: (b"11", b"32212231232"),
    dive_speed: 500.0,
    dive_height: (375.0, 415.0),
    roll_height_main: (250.0, 300.0),
    fan_speed: 650.0,
    fan_stick: (5.0, 5.0),
    umb_speed: 400.0,
    umb_drop: 450.0,
    umb_count: 1,
    umb_volley: 1.0,
    umb_hesitate: 1.0,
    umb_home_max: 775.0,
    umb_home_accel: 1400.0,
    umb_bounce: 0.55,
    kiss_freq: 4.8,
    kiss_amp: 150.0,
    tp_offsets: &[0.0, 100.0, -100.0, 0.0, 50.0, 0.0, -50.0],
    fall: (200.0, 500.0),
    fall_accel: 3.0,
    baby_reappear: (2.3, 3.2),
    nun_reappear: (2.3, 3.2),
    cupid_speed: 0.0,
    angel_attacks: [b"MTMT", b"MTMT"],
    attack_delay: (1.0, 1.5),
    deity_hp: 290.0,
    deity_delay: (3.0, 5.0),
    cherub_speed: 450.0,
    bolt_speed: 550.0,
    bolt_counts: b"32223323233323",
    bolt_delay: (0.7, 1.1),
    meteor_speed: 455.0,
    meteor_hp: 26.0,
    meteor_spawns: &[1000.0, 750.0, 950.0, 800.0, 1100.0, 850.0, 900.0, 1200.0, 950.0, 1150.0],
    tidal_speed: 500.0,
    rose_accel: 3.0,
    rose_ground: 7.0,
    rose_delay: (2.5, 4.0),
    ..NORMAL
};

const HARD: Props = Props {
    hp: 1700.0,
    dive_speed: 700.0,
    dive_height: (350.0, 430.0),
    fan_stick: (7.0, 6.0),
    umb_volley: 1.0,
    umb_home_max: 745.0,
    umb_home_accel: 1300.0,
    umb_bounce: 0.5,
    kiss_speed: 170.0,
    kiss_freq: 5.6,
    kiss_hesitate: 0.5,
    fall: (300.0, 650.0),
    fall_accel: 6.5,
    bottle_speed: 410.0,
    baby_reappear: (1.3, 2.1),
    ruler_speed: 410.0,
    nun_reappear: (2.5, 3.5),
    attack_delay: (0.5, 1.2),
    deity_hp: 400.0,
    deity_delay: (3.0, 4.5),
    cherub_speed: 490.0,
    bolt_spawns: SPAWNS_H,
    meteor_speed: 455.0,
    tidal_speed: 450.0,
    rose_delay: (2.5, 3.5),
    ..NORMAL
};

pub const PROPS: [Props; 3] = [EASY, NORMAL, HARD];
