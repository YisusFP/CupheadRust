// Generado por tools/gen_properties.py desde LevelProperties.Flower (modo Normal). NO editar a mano.
#![allow(dead_code)]

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum States {
    Main,
    Generic,
    PhaseTwo,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Pattern {
    Laser,
    PodHands,
    GattlingGun,
    VineHands,
    Nothing,
    Uninitialized,
}

#[derive(Clone, Copy, Debug)]
pub struct Laser {
    pub antic_hold: f32,
    pub attack_hold: f32,
    pub attack_type: &'static str,
    pub hesitate_after_attack: f32,
}

#[derive(Clone, Copy, Debug)]
pub struct PodHands {
    pub attack_delay: f32,
    pub attack_hold: f32,
    pub hesitate_after_attack: f32,
    pub attack_amount: &'static str,
    pub attacktype: &'static str,
}

#[derive(Clone, Copy, Debug)]
pub struct Boomerang {
    pub speed: i32,
    pub off_screen_delay: f32,
    pub hold_delay: f32,
    pub initial_movement_delay: f32,
}

#[derive(Clone, Copy, Debug)]
pub struct Bullets {
    pub delay_next_shot: f32,
    pub speed_min_max: (f32, f32),
    pub acceleration: f32,
    pub hold_delay: i32,
    pub number_of_projectiles: i32,
}

#[derive(Clone, Copy, Debug)]
pub struct PuffUp {
    pub speed: i32,
    pub delay_explosion: f32,
    pub hold_delay: i32,
}

#[derive(Clone, Copy, Debug)]
pub struct GattlingGun {
    pub loop_duration: f32,
    pub initial_seed_delay: f32,
    pub hesitate_after_attack: f32,
    pub falling_seed_delay: f32,
    pub seed_spawn_string: &'static [&'static str],
}

#[derive(Clone, Copy, Debug)]
pub struct EnemyPlants {
    pub chomper_plant_hp: i32,
    pub venus_plant_hp: i32,
    pub falling_seed_speed: i32,
    pub venus_turning_speed: i32,
    pub venus_turning_delay: f32,
    pub venus_movment_speed: i32,
    pub mini_flower_plant_hp: i32,
    pub mini_flower_movment_speed: i32,
    pub mini_flower_shoot_delay: (f32, f32),
    pub mini_flower_projectile_speed: i32,
    pub mini_flower_friend_hp: i32,
    pub mini_flower_projectile_damage: i32,
}

#[derive(Clone, Copy, Debug)]
pub struct VineHands {
    pub first_position_hold: f32,
    pub second_position_hold: f32,
    pub attack_delay: (f32, f32),
    pub hand_attack_string: &'static str,
}

#[derive(Clone, Copy, Debug)]
pub struct PollenSpit {
    pub pollen_attack_count: &'static str,
    pub consecutive_attack_hold: f32,
    pub pollen_type: &'static str,
    pub pollen_comma_delay: f32,
    pub pollen_speed: i32,
    pub pollen_up_down_strength: f32,
}

#[derive(Clone, Copy, Debug)]
pub struct State {
    pub health_trigger: f32,
    pub patterns: &'static [&'static [Pattern]],
    pub name: States,
    pub laser: Laser,
    pub pod_hands: PodHands,
    pub boomerang: Boomerang,
    pub bullets: Bullets,
    pub puff_up: PuffUp,
    pub gattling_gun: GattlingGun,
    pub enemy_plants: EnemyPlants,
    pub vine_hands: VineHands,
    pub pollen_spit: PollenSpit,
}

pub const HP: i32 = 1300;
pub const GOAL_TIMES: (f32, f32, f32) = (120f32, 120f32, 120f32);
pub const TIMELINE_HEALTH: f32 = 1300.0;
/// (nombre del estado, fraccion de vida en que se activa)
pub const TIMELINE_EVENTS: [(&str, f32); 3] = [("Generic", 0.89f32), ("Generic", 0.68f32), ("PhaseTwo", 0.46f32)];

pub static STATES: [State; 4] = [
    State {
        health_trigger: 10.0f32,
        patterns: &[&[Pattern::Laser, Pattern::GattlingGun]],
        name: States::Main,
        laser: Laser { antic_hold: 1.0f32, attack_hold: 1.0f32, attack_type: "T,B,B,T,B,B,T,B,B", hesitate_after_attack: 2.0f32 },
        pod_hands: PodHands { attack_delay: 1.0f32, attack_hold: 1.0f32, hesitate_after_attack: 3.0f32, attack_amount: "3,2,3,2,2,2,3,3,2,3,2,2,2,2,3,3,3,2", attacktype: "B,S,S,B,S,B,S,S,S,B,S,B,S" },
        boomerang: Boomerang { speed: 720, off_screen_delay: 0.7f32, hold_delay: 1.5f32, initial_movement_delay: 0.4f32 },
        bullets: Bullets { delay_next_shot: 0.4f32, speed_min_max: (100.0f32, 680.0f32), acceleration: 2.0f32, hold_delay: 0, number_of_projectiles: 3 },
        puff_up: PuffUp { speed: 400, delay_explosion: 1.0f32, hold_delay: 5 },
        gattling_gun: GattlingGun { loop_duration: 4.5f32, initial_seed_delay: 0.5f32, hesitate_after_attack: 3.0f32, falling_seed_delay: 0.9f32, seed_spawn_string: &["A0,B300,A500,C400,A700", "B50,C650,A450,A150,A550", "A700,A300,C600,B400,A0", "B700,A0,A600,C350,B500", "A550,A150,C650,B100,A0", "A0,B250,A400,A650,C100", "B350,B650,A0,C200,A700", "A100,A200,C700,B200,A350", "A500,A200,A700,B600,C0", "A550,B150,A0,C300,A700"] },
        enemy_plants: EnemyPlants { chomper_plant_hp: 5, venus_plant_hp: 4, falling_seed_speed: 320, venus_turning_speed: 4, venus_turning_delay: 0.9f32, venus_movment_speed: 120, mini_flower_plant_hp: 4, mini_flower_movment_speed: 4, mini_flower_shoot_delay: (5.0f32, 7.0f32), mini_flower_projectile_speed: 400, mini_flower_friend_hp: 1, mini_flower_projectile_damage: 25 },
        vine_hands: VineHands { first_position_hold: 0.75f32, second_position_hold: 0.2f32, attack_delay: (3.9f32, 6.3f32), hand_attack_string: "1,2,3,2,1,3" },
        pollen_spit: PollenSpit { pollen_attack_count: "1,2,D0.5,1,1", consecutive_attack_hold: 2.1f32, pollen_type: "R,R,P,R,P", pollen_comma_delay: 3.3f32, pollen_speed: 360, pollen_up_down_strength: 40.0f32 },
    },
    State {
        health_trigger: 0.89f32,
        patterns: &[&[Pattern::Laser, Pattern::PodHands]],
        name: States::Generic,
        laser: Laser { antic_hold: 1.0f32, attack_hold: 1.0f32, attack_type: "T,B,B,T,B,B,T,B,B", hesitate_after_attack: 2.0f32 },
        pod_hands: PodHands { attack_delay: 1.0f32, attack_hold: 1.0f32, hesitate_after_attack: 3.0f32, attack_amount: "3,2,3,2,2,2,3,3,2,3,2,2,2,2,3,3,3,2", attacktype: "B,S,S,B,S,B,S,S,S,B,S,B,S" },
        boomerang: Boomerang { speed: 720, off_screen_delay: 0.7f32, hold_delay: 1.5f32, initial_movement_delay: 0.4f32 },
        bullets: Bullets { delay_next_shot: 0.4f32, speed_min_max: (100.0f32, 680.0f32), acceleration: 2.0f32, hold_delay: 0, number_of_projectiles: 3 },
        puff_up: PuffUp { speed: 400, delay_explosion: 1.0f32, hold_delay: 5 },
        gattling_gun: GattlingGun { loop_duration: 4.5f32, initial_seed_delay: 0.5f32, hesitate_after_attack: 3.0f32, falling_seed_delay: 0.9f32, seed_spawn_string: &["A0,B300,A500,C400,A700", "B50,C650,A450,A150,A550", "A700,A300,C600,B400,A0", "B700,A0,A600,C350,B500", "A550,A150,C650,B100,A0", "A0,B250,A400,A650,C100", "B350,B650,A0,C200,A700", "A100,A200,C700,B200,A350", "A500,A200,A700,B600,C0", "A550,B150,A0,C300,A700"] },
        enemy_plants: EnemyPlants { chomper_plant_hp: 5, venus_plant_hp: 4, falling_seed_speed: 320, venus_turning_speed: 4, venus_turning_delay: 0.9f32, venus_movment_speed: 120, mini_flower_plant_hp: 4, mini_flower_movment_speed: 4, mini_flower_shoot_delay: (5.0f32, 7.0f32), mini_flower_projectile_speed: 400, mini_flower_friend_hp: 1, mini_flower_projectile_damage: 25 },
        vine_hands: VineHands { first_position_hold: 0.75f32, second_position_hold: 0.2f32, attack_delay: (3.9f32, 6.3f32), hand_attack_string: "1,2,3,2,1,3" },
        pollen_spit: PollenSpit { pollen_attack_count: "1,2,D0.5,1,1", consecutive_attack_hold: 2.1f32, pollen_type: "R,R,P,R,P", pollen_comma_delay: 3.3f32, pollen_speed: 360, pollen_up_down_strength: 40.0f32 },
    },
    State {
        health_trigger: 0.68f32,
        patterns: &[&[Pattern::PodHands, Pattern::GattlingGun]],
        name: States::Generic,
        laser: Laser { antic_hold: 1.0f32, attack_hold: 1.0f32, attack_type: "T,B,B,T,B,B,T,B,B", hesitate_after_attack: 2.0f32 },
        pod_hands: PodHands { attack_delay: 1.0f32, attack_hold: 1.0f32, hesitate_after_attack: 3.0f32, attack_amount: "3,2,3,2,2,2,3,2,3,2,2,2,3,3,2", attacktype: "B,S,S,B,B,S,B,S,S,B,B,S,B,S" },
        boomerang: Boomerang { speed: 720, off_screen_delay: 0.7f32, hold_delay: 1.5f32, initial_movement_delay: 0.4f32 },
        bullets: Bullets { delay_next_shot: 0.4f32, speed_min_max: (100.0f32, 680.0f32), acceleration: 2.0f32, hold_delay: 0, number_of_projectiles: 3 },
        puff_up: PuffUp { speed: 400, delay_explosion: 1.0f32, hold_delay: 5 },
        gattling_gun: GattlingGun { loop_duration: 4.5f32, initial_seed_delay: 0.5f32, hesitate_after_attack: 3.0f32, falling_seed_delay: 0.9f32, seed_spawn_string: &["A0,B300,A500,C400,A700", "B50,C650,A450,A150,A550", "A700,A300,C600,B400,A0", "B700,A0,A600,C350,B500", "A550,A150,C650,B100,A0", "A0,B250,A400,A650,C100", "B350,B650,A0,C200,A700", "A100,A200,C700,B200,A350", "A500,A200,A700,B600,C0", "A550,B150,A0,C300,A700"] },
        enemy_plants: EnemyPlants { chomper_plant_hp: 5, venus_plant_hp: 4, falling_seed_speed: 320, venus_turning_speed: 4, venus_turning_delay: 0.9f32, venus_movment_speed: 120, mini_flower_plant_hp: 4, mini_flower_movment_speed: 4, mini_flower_shoot_delay: (5.0f32, 7.0f32), mini_flower_projectile_speed: 400, mini_flower_friend_hp: 1, mini_flower_projectile_damage: 25 },
        vine_hands: VineHands { first_position_hold: 0.75f32, second_position_hold: 0.2f32, attack_delay: (3.9f32, 6.3f32), hand_attack_string: "1,2,3,2,1,3" },
        pollen_spit: PollenSpit { pollen_attack_count: "1,2,D0.5,1,1", consecutive_attack_hold: 2.1f32, pollen_type: "R,R,P,R,P", pollen_comma_delay: 3.3f32, pollen_speed: 360, pollen_up_down_strength: 40.0f32 },
    },
    State {
        health_trigger: 0.46f32,
        patterns: &[&[Pattern::VineHands]],
        name: States::PhaseTwo,
        laser: Laser { antic_hold: 1.0f32, attack_hold: 1.0f32, attack_type: "T,B,B,T,B,B,T,B,B", hesitate_after_attack: 2.0f32 },
        pod_hands: PodHands { attack_delay: 1.0f32, attack_hold: 1.0f32, hesitate_after_attack: 3.0f32, attack_amount: "3,2,3,2,2,2,3,2,3,2,2,2,3,3,2", attacktype: "B,S,S,B,B,S,B,S,S,B,B,S,B,S" },
        boomerang: Boomerang { speed: 720, off_screen_delay: 0.7f32, hold_delay: 1.5f32, initial_movement_delay: 0.4f32 },
        bullets: Bullets { delay_next_shot: 0.4f32, speed_min_max: (100.0f32, 680.0f32), acceleration: 2.0f32, hold_delay: 0, number_of_projectiles: 3 },
        puff_up: PuffUp { speed: 400, delay_explosion: 1.0f32, hold_delay: 5 },
        gattling_gun: GattlingGun { loop_duration: 4.5f32, initial_seed_delay: 0.5f32, hesitate_after_attack: 3.0f32, falling_seed_delay: 0.9f32, seed_spawn_string: &["A0,B300,A500,C400,A700", "B50,C650,A450,A150,A550", "A700,A300,C600,B400,A0", "B700,A0,A600,C350,B500", "A550,A150,C650,B100,A0", "A0,B250,A400,A650,C100", "B350,B650,A0,C200,A700", "A100,A200,C700,B200,A350", "A500,A200,A700,B600,C0", "A550,B150,A0,C300,A700"] },
        enemy_plants: EnemyPlants { chomper_plant_hp: 5, venus_plant_hp: 4, falling_seed_speed: 320, venus_turning_speed: 4, venus_turning_delay: 0.9f32, venus_movment_speed: 120, mini_flower_plant_hp: 4, mini_flower_movment_speed: 4, mini_flower_shoot_delay: (5.0f32, 7.0f32), mini_flower_projectile_speed: 400, mini_flower_friend_hp: 1, mini_flower_projectile_damage: 25 },
        vine_hands: VineHands { first_position_hold: 0.75f32, second_position_hold: 0.2f32, attack_delay: (3.9f32, 6.3f32), hand_attack_string: "1,2,3,2,1,3" },
        pollen_spit: PollenSpit { pollen_attack_count: "1,2,D0.5,1,1", consecutive_attack_hold: 2.1f32, pollen_type: "R,R,P,R,P", pollen_comma_delay: 3.3f32, pollen_speed: 360, pollen_up_down_strength: 40.0f32 },
    },
];

pub fn pattern_by_id(id: &str) -> Option<Pattern> {
    if id.eq_ignore_ascii_case("L") {
        Some(Pattern::Laser)
    } else if id.eq_ignore_ascii_case("H") {
        Some(Pattern::PodHands)
    } else if id.eq_ignore_ascii_case("S") {
        Some(Pattern::GattlingGun)
    } else if id.eq_ignore_ascii_case("V") {
        Some(Pattern::VineHands)
    } else if id.eq_ignore_ascii_case("D") {
        Some(Pattern::Nothing)
    } else {
        None
    }
}
