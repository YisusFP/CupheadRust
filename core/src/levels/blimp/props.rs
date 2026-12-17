// Generado por tools/gen_properties.py desde LevelProperties.FlyingBlimp (modo Normal). NO editar a mano.
#![allow(dead_code)]

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum States {
    Main,
    Generic,
    Moon,
    Sagittarius,
    Taurus,
    Gemini,
    SagOrGem,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Pattern {
    Dash,
    Tornado,
    Shoot,
    Uninitialized,
}

#[derive(Clone, Copy, Debug)]
pub struct Move {
    pub path_speed: f32,
    pub inital_attack_delay_range: (f32, f32),
}

#[derive(Clone, Copy, Debug)]
pub struct DashSummon {
    pub pattern_string: &'static [&'static str],
    pub hold: f32,
    pub dash_speed: f32,
    pub reeentry_delay: f32,
    pub summon_speed: f32,
    pub summon_hesitate: f32,
}

#[derive(Clone, Copy, Debug)]
pub struct Enemy {
    pub active: bool,
    pub hp: i32,
    pub speed: f32,
    pub shot_delay: f32,
    pub stop_distance: (f32, f32),
    pub string_delay: f32,
    pub spawn_string: &'static [&'static str],
    pub type_string: &'static [&'static str],
    pub spread_angle: (f32, f32),
    pub num_bullets: i32,
    pub aspeed: f32,
    pub bspeed: f32,
    pub apink_occurance: (f32, f32),
}

#[derive(Clone, Copy, Debug)]
pub struct Tornado {
    pub move_speed: f32,
    pub homing_speed: f32,
    pub loop_duration: f32,
    pub hesitate_after_attack: f32,
}

#[derive(Clone, Copy, Debug)]
pub struct Shoot {
    pub speed_min: f32,
    pub speed_max: f32,
    pub acceleration_time: f32,
    pub hesitate_after_attack_range: (f32, f32),
}

#[derive(Clone, Copy, Debug)]
pub struct Morph {
    pub crazy_ahold: f32,
    pub crazy_bhold: f32,
}

#[derive(Clone, Copy, Debug)]
pub struct Stars {
    pub speed_x: (f32, f32),
    pub speed_y: f32,
    pub sine_size: f32,
    pub delay: f32,
    pub type_string: &'static [&'static str],
    pub position_string: &'static [&'static str],
}

#[derive(Clone, Copy, Debug)]
pub struct Sagittarius {
    pub arrow_hp: i32,
    pub movement_speed: i32,
    pub attack_delay_range: (f32, f32),
    pub arrow_initial_speed: f32,
    pub arrow_warning: f32,
    pub homing_spread_angle: (f32, f32),
    pub homing_delay: f32,
    pub homing_speed: f32,
    pub homing_rotation: f32,
    pub homing_duration_range: (f32, f32),
}

#[derive(Clone, Copy, Debug)]
pub struct Taurus {
    pub attack_delay_range: (f32, f32),
    pub movement_speed: f32,
}

#[derive(Clone, Copy, Debug)]
pub struct Gemini {
    pub spawner_delay: (f32, f32),
    pub spawner_speed: f32,
    pub bullet_delay: f32,
    pub rotation_speed: f32,
    pub bullet_speed: f32,
}

#[derive(Clone, Copy, Debug)]
pub struct UFO {
    pub ufohp: f32,
    pub ufospeed: f32,
    pub ufoproximity_a: f32,
    pub ufoproximity_b: f32,
    pub beam_duration: f32,
    pub ufodelay: f32,
    pub ufostring: &'static [&'static str],
    pub ufowarning_beam_duration: f32,
    pub ufoinitial_delay: f32,
    pub moon_atkanticipation: f32,
    pub moon_atkduration: f32,
    pub moon_wait_for_next_atk: f32,
    pub invincibility: bool,
}

#[derive(Clone, Copy, Debug)]
pub struct Gear {
    pub parry_count: i32,
    pub bounce_speed: f32,
    pub bounce_height: f32,
}

#[derive(Clone, Copy, Debug)]
pub struct State {
    pub health_trigger: f32,
    pub patterns: &'static [&'static [Pattern]],
    pub name: States,
    pub move_: Move,
    pub dash_summon: DashSummon,
    pub enemy: Enemy,
    pub tornado: Tornado,
    pub shoot: Shoot,
    pub morph: Morph,
    pub stars: Stars,
    pub sagittarius: Sagittarius,
    pub taurus: Taurus,
    pub gemini: Gemini,
    pub u_fo: UFO,
    pub gear: Gear,
}

pub const HP: i32 = 2600;
pub const HP_EASY: i32 = 2200;
pub const HP_NORMAL: i32 = 2600;
pub const HP_HARD: i32 = 3000;

pub fn max_hp_for(difficulty: u8) -> f32 {
    match difficulty {
        0 => HP_EASY as f32,
        2 => HP_HARD as f32,
        _ => HP_NORMAL as f32,
    }
}

pub fn states_for(difficulty: u8) -> &'static [State] {
    match difficulty {
        0 => &STATES_EASY,
        2 => &STATES_HARD,
        _ => &STATES,
    }
}
pub const GOAL_TIMES: (f32, f32, f32) = (120f32, 120f32, 120f32);
pub const TIMELINE_HEALTH: f32 = 2600.0;
/// (nombre del estado, fraccion de vida en que se activa)
pub const TIMELINE_EVENTS: [(&str, f32); 5] = [("Taurus", 0.95f32), ("Generic", 0.77f32), ("SagOrGem", 0.64f32), ("Generic", 0.46f32), ("Moon", 0.34f32)];

pub static STATES: [State; 6] = [
    State {
        health_trigger: 10.0f32,
        patterns: &[&[Pattern::Shoot]],
        name: States::Main,
        move_: Move { path_speed: 5.0f32, inital_attack_delay_range: (1.3f32, 3.0f32) },
        dash_summon: DashSummon { pattern_string: &["D0.5,1"], hold: 1.0f32, dash_speed: 2700.0f32, reeentry_delay: 0.1f32, summon_speed: 780.0f32, summon_hesitate: 3.0f32 },
        enemy: Enemy { active: true, hp: 10, speed: 750.0f32, shot_delay: 0.4f32, stop_distance: (10.0f32, 80.0f32), string_delay: 4.2f32, spawn_string: &["50,250,450,150,550,100,300,500,200,600"], type_string: &["A,A,B"], spread_angle: (0.0f32, 90.0f32), num_bullets: 4, aspeed: 525.0f32, bspeed: 475.0f32, apink_occurance: (1.0f32, 1.0f32) },
        tornado: Tornado { move_speed: 600.0f32, homing_speed: 0.9f32, loop_duration: 1.0f32, hesitate_after_attack: 3.3f32 },
        shoot: Shoot { speed_min: 400.0f32, speed_max: 1600.0f32, acceleration_time: 1300.0f32, hesitate_after_attack_range: (1.5f32, 1.8f32) },
        morph: Morph { crazy_ahold: 0.4f32, crazy_bhold: 2.3f32 },
        stars: Stars { speed_x: (300.0f32, 800.0f32), speed_y: 5.0f32, sine_size: 5.0f32, delay: 1.35f32, type_string: &["A,B,C,A,C,A,A,B,C,C,P,A,B,C,B,A,A", "C,B,A,C,A,A,B,C,A,B,A,P,C,C,B,A,A"], position_string: &["100,300,400,500,600,200,350,550,50,600", "200,400,600,50,300,550"] },
        sagittarius: Sagittarius { arrow_hp: 10, movement_speed: 3, attack_delay_range: (3.0f32, 6.0f32), arrow_initial_speed: 705.0f32, arrow_warning: 0.5f32, homing_spread_angle: (0.0f32, 90.0f32), homing_delay: 1.0f32, homing_speed: 447.0f32, homing_rotation: 2.3f32, homing_duration_range: (3.0f32, 5.0f32) },
        taurus: Taurus { attack_delay_range: (2.6f32, 5.5f32), movement_speed: 4.0f32 },
        gemini: Gemini { spawner_delay: (2.0f32, 3.5f32), spawner_speed: 1.0f32, bullet_delay: 5.0f32, rotation_speed: 0.22f32, bullet_speed: 300.0f32 },
        u_fo: UFO { ufohp: 9999.0f32, ufospeed: 330.0f32, ufoproximity_a: 115.0f32, ufoproximity_b: 385.0f32, beam_duration: 0.5f32, ufodelay: 2.0f32, ufostring: &["A,B,A,A,B,B,A", "A,A,B,A,A,B,A", "B,A,B,A,A,A,B", "A,B,B,A,A,B,A", "B,A,A,B,A,A,B"], ufowarning_beam_duration: 0.3f32, ufoinitial_delay: 0.5f32, moon_atkanticipation: 1.5f32, moon_atkduration: 9.0f32, moon_wait_for_next_atk: 2.0f32, invincibility: false },
        gear: Gear { parry_count: 2, bounce_speed: -255.0f32, bounce_height: 1100.0f32 },
    },
    State {
        health_trigger: 0.95f32,
        patterns: &[&[]],
        name: States::Taurus,
        move_: Move { path_speed: 5.0f32, inital_attack_delay_range: (1.3f32, 3.0f32) },
        dash_summon: DashSummon { pattern_string: &["D0.5,1"], hold: 1.0f32, dash_speed: 2700.0f32, reeentry_delay: 0.1f32, summon_speed: 780.0f32, summon_hesitate: 3.0f32 },
        enemy: Enemy { active: true, hp: 10, speed: 750.0f32, shot_delay: 0.4f32, stop_distance: (10.0f32, 70.0f32), string_delay: 4.0f32, spawn_string: &["50,250,450,150,550,100,300,500,200,600"], type_string: &["A,A,A,A,A,A,A,A,A,A,A,A,A,A,A,A,A,A,A,A,A,A,A,A"], spread_angle: (0.0f32, 90.0f32), num_bullets: 3, aspeed: 525.0f32, bspeed: 475.0f32, apink_occurance: (1.0f32, 2.0f32) },
        tornado: Tornado { move_speed: 600.0f32, homing_speed: 0.9f32, loop_duration: 1.0f32, hesitate_after_attack: 3.3f32 },
        shoot: Shoot { speed_min: 400.0f32, speed_max: 1600.0f32, acceleration_time: 1300.0f32, hesitate_after_attack_range: (1.5f32, 1.8f32) },
        morph: Morph { crazy_ahold: 0.4f32, crazy_bhold: 2.3f32 },
        stars: Stars { speed_x: (300.0f32, 800.0f32), speed_y: 5.0f32, sine_size: 5.0f32, delay: 1.35f32, type_string: &["A,B,C,A,C,A,A,B,C,C,P,A,B,C,B,A,A", "C,B,A,C,A,A,B,C,A,B,A,P,C,C,B,A,A"], position_string: &["100,300,400,500,600,200,350,550,50,600", "200,400,600,50,300,550"] },
        sagittarius: Sagittarius { arrow_hp: 10, movement_speed: 3, attack_delay_range: (3.0f32, 6.0f32), arrow_initial_speed: 705.0f32, arrow_warning: 0.5f32, homing_spread_angle: (0.0f32, 90.0f32), homing_delay: 1.0f32, homing_speed: 447.0f32, homing_rotation: 2.3f32, homing_duration_range: (3.0f32, 5.0f32) },
        taurus: Taurus { attack_delay_range: (2.6f32, 5.5f32), movement_speed: 4.0f32 },
        gemini: Gemini { spawner_delay: (2.0f32, 3.5f32), spawner_speed: 1.0f32, bullet_delay: 5.0f32, rotation_speed: 0.22f32, bullet_speed: 300.0f32 },
        u_fo: UFO { ufohp: 9999.0f32, ufospeed: 330.0f32, ufoproximity_a: 115.0f32, ufoproximity_b: 385.0f32, beam_duration: 0.5f32, ufodelay: 2.0f32, ufostring: &["A,B,A,A,B,B,A", "A,A,B,A,A,B,A", "B,A,B,A,A,A,B", "A,B,B,A,A,B,A", "B,A,A,B,A,A,B"], ufowarning_beam_duration: 0.3f32, ufoinitial_delay: 0.5f32, moon_atkanticipation: 1.5f32, moon_atkduration: 9.0f32, moon_wait_for_next_atk: 2.0f32, invincibility: false },
        gear: Gear { parry_count: 2, bounce_speed: -255.0f32, bounce_height: 1100.0f32 },
    },
    State {
        health_trigger: 0.77f32,
        patterns: &[&[Pattern::Tornado, Pattern::Shoot, Pattern::Shoot, Pattern::Shoot, Pattern::Tornado, Pattern::Shoot, Pattern::Shoot]],
        name: States::Generic,
        move_: Move { path_speed: 5.0f32, inital_attack_delay_range: (1.3f32, 3.0f32) },
        dash_summon: DashSummon { pattern_string: &["D0.5,1"], hold: 1.0f32, dash_speed: 2700.0f32, reeentry_delay: 0.1f32, summon_speed: 780.0f32, summon_hesitate: 3.0f32 },
        enemy: Enemy { active: true, hp: 10, speed: 750.0f32, shot_delay: 0.4f32, stop_distance: (10.0f32, 70.0f32), string_delay: 3.8f32, spawn_string: &["50,250,450,150,550,100,300,500,200,600"], type_string: &["A,B,A,A,B,B,A,A,A,B,A,A,B,A,B"], spread_angle: (0.0f32, 90.0f32), num_bullets: 4, aspeed: 525.0f32, bspeed: 475.0f32, apink_occurance: (1.0f32, 2.0f32) },
        tornado: Tornado { move_speed: 600.0f32, homing_speed: 0.9f32, loop_duration: 1.0f32, hesitate_after_attack: 3.3f32 },
        shoot: Shoot { speed_min: 400.0f32, speed_max: 1600.0f32, acceleration_time: 1300.0f32, hesitate_after_attack_range: (1.5f32, 1.8f32) },
        morph: Morph { crazy_ahold: 0.4f32, crazy_bhold: 2.3f32 },
        stars: Stars { speed_x: (300.0f32, 800.0f32), speed_y: 5.0f32, sine_size: 5.0f32, delay: 1.35f32, type_string: &["A,B,C,A,C,A,A,B,C,C,P,A,B,C,B,A,A", "C,B,A,C,A,A,B,C,A,B,A,P,C,C,B,A,A"], position_string: &["100,300,400,500,600,200,350,550,50,600", "200,400,600,50,300,550"] },
        sagittarius: Sagittarius { arrow_hp: 10, movement_speed: 3, attack_delay_range: (3.0f32, 6.0f32), arrow_initial_speed: 705.0f32, arrow_warning: 0.5f32, homing_spread_angle: (0.0f32, 90.0f32), homing_delay: 1.0f32, homing_speed: 447.0f32, homing_rotation: 2.3f32, homing_duration_range: (3.0f32, 5.0f32) },
        taurus: Taurus { attack_delay_range: (2.6f32, 5.5f32), movement_speed: 4.0f32 },
        gemini: Gemini { spawner_delay: (2.0f32, 3.5f32), spawner_speed: 1.0f32, bullet_delay: 5.0f32, rotation_speed: 0.22f32, bullet_speed: 300.0f32 },
        u_fo: UFO { ufohp: 9999.0f32, ufospeed: 330.0f32, ufoproximity_a: 115.0f32, ufoproximity_b: 385.0f32, beam_duration: 0.5f32, ufodelay: 2.0f32, ufostring: &["A,B,A,A,B,B,A", "A,A,B,A,A,B,A", "B,A,B,A,A,A,B", "A,B,B,A,A,B,A", "B,A,A,B,A,A,B"], ufowarning_beam_duration: 0.3f32, ufoinitial_delay: 0.5f32, moon_atkanticipation: 1.5f32, moon_atkduration: 9.0f32, moon_wait_for_next_atk: 2.0f32, invincibility: false },
        gear: Gear { parry_count: 2, bounce_speed: -255.0f32, bounce_height: 1100.0f32 },
    },
    State {
        health_trigger: 0.64f32,
        patterns: &[&[]],
        name: States::SagOrGem,
        move_: Move { path_speed: 5.0f32, inital_attack_delay_range: (1.3f32, 3.0f32) },
        dash_summon: DashSummon { pattern_string: &["D0.5,1"], hold: 1.0f32, dash_speed: 2700.0f32, reeentry_delay: 0.1f32, summon_speed: 780.0f32, summon_hesitate: 3.0f32 },
        enemy: Enemy { active: true, hp: 10, speed: 750.0f32, shot_delay: 0.4f32, stop_distance: (70.0f32, 100.0f32), string_delay: 4.0f32, spawn_string: &["50,250,450,150,550,100,300,500,200,600"], type_string: &["A,A"], spread_angle: (0.0f32, 90.0f32), num_bullets: 4, aspeed: 525.0f32, bspeed: 475.0f32, apink_occurance: (1.0f32, 2.0f32) },
        tornado: Tornado { move_speed: 600.0f32, homing_speed: 0.9f32, loop_duration: 1.0f32, hesitate_after_attack: 3.3f32 },
        shoot: Shoot { speed_min: 400.0f32, speed_max: 1600.0f32, acceleration_time: 1300.0f32, hesitate_after_attack_range: (1.5f32, 1.8f32) },
        morph: Morph { crazy_ahold: 0.4f32, crazy_bhold: 2.3f32 },
        stars: Stars { speed_x: (300.0f32, 800.0f32), speed_y: 5.0f32, sine_size: 5.0f32, delay: 1.35f32, type_string: &["A,B,C,A,C,A,A,B,C,C,P,A,B,C,B,A,A", "C,B,A,C,A,A,B,C,A,B,A,P,C,C,B,A,A"], position_string: &["100,300,400,500,600,200,350,550,50,600", "200,400,600,50,300,550"] },
        sagittarius: Sagittarius { arrow_hp: 10, movement_speed: 3, attack_delay_range: (3.0f32, 6.0f32), arrow_initial_speed: 705.0f32, arrow_warning: 0.5f32, homing_spread_angle: (0.0f32, 90.0f32), homing_delay: 1.0f32, homing_speed: 447.0f32, homing_rotation: 2.3f32, homing_duration_range: (3.0f32, 5.0f32) },
        taurus: Taurus { attack_delay_range: (2.6f32, 5.5f32), movement_speed: 4.0f32 },
        gemini: Gemini { spawner_delay: (2.0f32, 3.5f32), spawner_speed: 1.0f32, bullet_delay: 5.0f32, rotation_speed: 0.22f32, bullet_speed: 300.0f32 },
        u_fo: UFO { ufohp: 9999.0f32, ufospeed: 330.0f32, ufoproximity_a: 115.0f32, ufoproximity_b: 385.0f32, beam_duration: 0.5f32, ufodelay: 2.0f32, ufostring: &["A,B,A,A,B,B,A", "A,A,B,A,A,B,A", "B,A,B,A,A,A,B", "A,B,B,A,A,B,A", "B,A,A,B,A,A,B"], ufowarning_beam_duration: 0.3f32, ufoinitial_delay: 0.5f32, moon_atkanticipation: 1.5f32, moon_atkduration: 9.0f32, moon_wait_for_next_atk: 2.0f32, invincibility: false },
        gear: Gear { parry_count: 2, bounce_speed: -255.0f32, bounce_height: 1100.0f32 },
    },
    State {
        health_trigger: 0.46f32,
        patterns: &[&[Pattern::Shoot, Pattern::Tornado, Pattern::Shoot, Pattern::Shoot, Pattern::Tornado]],
        name: States::Generic,
        move_: Move { path_speed: 5.0f32, inital_attack_delay_range: (1.3f32, 3.0f32) },
        dash_summon: DashSummon { pattern_string: &["D0.5,1"], hold: 1.0f32, dash_speed: 2700.0f32, reeentry_delay: 0.1f32, summon_speed: 780.0f32, summon_hesitate: 3.0f32 },
        enemy: Enemy { active: true, hp: 10, speed: 750.0f32, shot_delay: 0.3f32, stop_distance: (10.0f32, 70.0f32), string_delay: 5.6f32, spawn_string: &["50-250,450-150,550-100,300-500,200-600,450"], type_string: &["A"], spread_angle: (0.0f32, 90.0f32), num_bullets: 4, aspeed: 525.0f32, bspeed: 475.0f32, apink_occurance: (1.0f32, 2.0f32) },
        tornado: Tornado { move_speed: 600.0f32, homing_speed: 0.9f32, loop_duration: 1.0f32, hesitate_after_attack: 3.3f32 },
        shoot: Shoot { speed_min: 400.0f32, speed_max: 1600.0f32, acceleration_time: 1300.0f32, hesitate_after_attack_range: (1.5f32, 1.8f32) },
        morph: Morph { crazy_ahold: 0.4f32, crazy_bhold: 2.3f32 },
        stars: Stars { speed_x: (300.0f32, 800.0f32), speed_y: 5.0f32, sine_size: 5.0f32, delay: 1.35f32, type_string: &["A,B,C,A,C,A,A,B,C,C,P,A,B,C,B,A,A", "C,B,A,C,A,A,B,C,A,B,A,P,C,C,B,A,A"], position_string: &["100,300,400,500,600,200,350,550,50,600", "200,400,600,50,300,550"] },
        sagittarius: Sagittarius { arrow_hp: 10, movement_speed: 3, attack_delay_range: (3.0f32, 6.0f32), arrow_initial_speed: 705.0f32, arrow_warning: 0.5f32, homing_spread_angle: (0.0f32, 90.0f32), homing_delay: 1.0f32, homing_speed: 447.0f32, homing_rotation: 2.3f32, homing_duration_range: (3.0f32, 5.0f32) },
        taurus: Taurus { attack_delay_range: (2.6f32, 5.5f32), movement_speed: 4.0f32 },
        gemini: Gemini { spawner_delay: (2.0f32, 3.5f32), spawner_speed: 1.0f32, bullet_delay: 5.0f32, rotation_speed: 0.22f32, bullet_speed: 300.0f32 },
        u_fo: UFO { ufohp: 9999.0f32, ufospeed: 330.0f32, ufoproximity_a: 115.0f32, ufoproximity_b: 385.0f32, beam_duration: 0.5f32, ufodelay: 2.0f32, ufostring: &["A,B,A,A,B,B,A", "A,A,B,A,A,B,A", "B,A,B,A,A,A,B", "A,B,B,A,A,B,A", "B,A,A,B,A,A,B"], ufowarning_beam_duration: 0.3f32, ufoinitial_delay: 0.5f32, moon_atkanticipation: 1.5f32, moon_atkduration: 9.0f32, moon_wait_for_next_atk: 2.0f32, invincibility: false },
        gear: Gear { parry_count: 2, bounce_speed: -255.0f32, bounce_height: 1100.0f32 },
    },
    State {
        health_trigger: 0.34f32,
        patterns: &[&[]],
        name: States::Moon,
        move_: Move { path_speed: 5.0f32, inital_attack_delay_range: (1.3f32, 3.0f32) },
        dash_summon: DashSummon { pattern_string: &["D0.5,1"], hold: 1.0f32, dash_speed: 2700.0f32, reeentry_delay: 0.1f32, summon_speed: 780.0f32, summon_hesitate: 3.0f32 },
        enemy: Enemy { active: true, hp: 10, speed: 750.0f32, shot_delay: 0.3f32, stop_distance: (10.0f32, 70.0f32), string_delay: 5.6f32, spawn_string: &["50-250,450-150,550-100,300-500,200-600,450"], type_string: &["A"], spread_angle: (0.0f32, 90.0f32), num_bullets: 4, aspeed: 525.0f32, bspeed: 475.0f32, apink_occurance: (1.0f32, 2.0f32) },
        tornado: Tornado { move_speed: 600.0f32, homing_speed: 0.9f32, loop_duration: 1.0f32, hesitate_after_attack: 3.3f32 },
        shoot: Shoot { speed_min: 400.0f32, speed_max: 1600.0f32, acceleration_time: 1300.0f32, hesitate_after_attack_range: (1.5f32, 1.8f32) },
        morph: Morph { crazy_ahold: 0.4f32, crazy_bhold: 2.3f32 },
        stars: Stars { speed_x: (300.0f32, 800.0f32), speed_y: 5.0f32, sine_size: 5.0f32, delay: 1.35f32, type_string: &["A,B,C,A,C,A,A,B,C,C,P,A,B,C,B,A,A", "C,B,A,C,A,A,B,C,A,B,A,P,C,C,B,A,A"], position_string: &["100,300,400,500,600,200,350,550,50,600", "200,400,600,50,300,550"] },
        sagittarius: Sagittarius { arrow_hp: 10, movement_speed: 3, attack_delay_range: (3.0f32, 6.0f32), arrow_initial_speed: 705.0f32, arrow_warning: 0.5f32, homing_spread_angle: (0.0f32, 90.0f32), homing_delay: 1.0f32, homing_speed: 447.0f32, homing_rotation: 2.3f32, homing_duration_range: (3.0f32, 5.0f32) },
        taurus: Taurus { attack_delay_range: (2.6f32, 5.5f32), movement_speed: 4.0f32 },
        gemini: Gemini { spawner_delay: (2.0f32, 3.5f32), spawner_speed: 1.0f32, bullet_delay: 5.0f32, rotation_speed: 0.22f32, bullet_speed: 300.0f32 },
        u_fo: UFO { ufohp: 9999.0f32, ufospeed: 330.0f32, ufoproximity_a: 115.0f32, ufoproximity_b: 385.0f32, beam_duration: 0.5f32, ufodelay: 2.0f32, ufostring: &["A,B,A,A,B,B,A", "A,A,B,A,A,B,A", "B,A,B,A,A,A,B", "A,B,B,A,A,B,A", "B,A,A,B,A,A,B"], ufowarning_beam_duration: 0.3f32, ufoinitial_delay: 0.5f32, moon_atkanticipation: 1.5f32, moon_atkduration: 9.0f32, moon_wait_for_next_atk: 2.0f32, invincibility: false },
        gear: Gear { parry_count: 2, bounce_speed: -255.0f32, bounce_height: 1100.0f32 },
    },
];

pub static STATES_EASY: [State; 5] = [
    State {
        health_trigger: 10.0f32,
        patterns: &[&[Pattern::Shoot]],
        name: States::Main,
        move_: Move { path_speed: 4.2f32, inital_attack_delay_range: (1.5f32, 4.0f32) },
        dash_summon: DashSummon { pattern_string: &["D0.5,1"], hold: 1.0f32, dash_speed: 2700.0f32, reeentry_delay: 0.1f32, summon_speed: 780.0f32, summon_hesitate: 3.0f32 },
        enemy: Enemy { active: true, hp: 10, speed: 700.0f32, shot_delay: 0.4f32, stop_distance: (10.0f32, 80.0f32), string_delay: 4.6f32, spawn_string: &["50,250,450,150,550,100,300,500,200,600"], type_string: &["A,A"], spread_angle: (0.0f32, 90.0f32), num_bullets: 3, aspeed: 425.0f32, bspeed: 475.0f32, apink_occurance: (1.0f32, 1.0f32) },
        tornado: Tornado { move_speed: 600.0f32, homing_speed: 0.75f32, loop_duration: 1.0f32, hesitate_after_attack: 3.4f32 },
        shoot: Shoot { speed_min: 400.0f32, speed_max: 1600.0f32, acceleration_time: 1300.0f32, hesitate_after_attack_range: (1.5f32, 2.0f32) },
        morph: Morph { crazy_ahold: 0.4f32, crazy_bhold: 2.3f32 },
        stars: Stars { speed_x: (1.0f32, 1.0f32), speed_y: 1.0f32, sine_size: 1.0f32, delay: 1.0f32, type_string: &["A,B,C"], position_string: &["1,100"] },
        sagittarius: Sagittarius { arrow_hp: 8, movement_speed: 3, attack_delay_range: (3.0f32, 6.0f32), arrow_initial_speed: 450.0f32, arrow_warning: 0.5f32, homing_spread_angle: (0.0f32, 90.0f32), homing_delay: 1.5f32, homing_speed: 470.0f32, homing_rotation: 2.3f32, homing_duration_range: (0.0f32, 1.0f32) },
        taurus: Taurus { attack_delay_range: (3.5f32, 6.0f32), movement_speed: 3.4f32 },
        gemini: Gemini { spawner_delay: (2.0f32, 4.0f32), spawner_speed: 1.0f32, bullet_delay: 5.0f32, rotation_speed: 0.18f32, bullet_speed: 300.0f32 },
        u_fo: UFO { ufohp: 1.0f32, ufospeed: 1.0f32, ufoproximity_a: 1.0f32, ufoproximity_b: 1.0f32, beam_duration: 11.0f32, ufodelay: 1.0f32, ufostring: &["A,B"], ufowarning_beam_duration: 1.0f32, ufoinitial_delay: 1.0f32, moon_atkanticipation: 1.0f32, moon_atkduration: 1.0f32, moon_wait_for_next_atk: 1.0f32, invincibility: false },
        gear: Gear { parry_count: 2, bounce_speed: -255.0f32, bounce_height: 1000.0f32 },
    },
    State {
        health_trigger: 0.9f32,
        patterns: &[&[]],
        name: States::Taurus,
        move_: Move { path_speed: 4.2f32, inital_attack_delay_range: (1.5f32, 4.0f32) },
        dash_summon: DashSummon { pattern_string: &["D0.5,1"], hold: 1.0f32, dash_speed: 2700.0f32, reeentry_delay: 0.1f32, summon_speed: 780.0f32, summon_hesitate: 3.0f32 },
        enemy: Enemy { active: true, hp: 10, speed: 700.0f32, shot_delay: 0.4f32, stop_distance: (10.0f32, 80.0f32), string_delay: 4.4f32, spawn_string: &["50,250,450,150,550,100,300,500,200,600"], type_string: &["A,A,B"], spread_angle: (0.0f32, 90.0f32), num_bullets: 3, aspeed: 425.0f32, bspeed: 475.0f32, apink_occurance: (1.0f32, 2.0f32) },
        tornado: Tornado { move_speed: 600.0f32, homing_speed: 0.75f32, loop_duration: 1.0f32, hesitate_after_attack: 3.4f32 },
        shoot: Shoot { speed_min: 400.0f32, speed_max: 1600.0f32, acceleration_time: 1300.0f32, hesitate_after_attack_range: (1.5f32, 2.0f32) },
        morph: Morph { crazy_ahold: 0.4f32, crazy_bhold: 2.3f32 },
        stars: Stars { speed_x: (1.0f32, 1.0f32), speed_y: 1.0f32, sine_size: 1.0f32, delay: 1.0f32, type_string: &["A,B,C"], position_string: &["1,100"] },
        sagittarius: Sagittarius { arrow_hp: 8, movement_speed: 3, attack_delay_range: (3.0f32, 6.0f32), arrow_initial_speed: 450.0f32, arrow_warning: 0.5f32, homing_spread_angle: (0.0f32, 90.0f32), homing_delay: 1.5f32, homing_speed: 470.0f32, homing_rotation: 2.3f32, homing_duration_range: (0.0f32, 1.0f32) },
        taurus: Taurus { attack_delay_range: (3.5f32, 6.0f32), movement_speed: 3.4f32 },
        gemini: Gemini { spawner_delay: (2.0f32, 4.0f32), spawner_speed: 1.0f32, bullet_delay: 5.0f32, rotation_speed: 0.18f32, bullet_speed: 300.0f32 },
        u_fo: UFO { ufohp: 1.0f32, ufospeed: 1.0f32, ufoproximity_a: 1.0f32, ufoproximity_b: 1.0f32, beam_duration: 11.0f32, ufodelay: 1.0f32, ufostring: &["A,B"], ufowarning_beam_duration: 1.0f32, ufoinitial_delay: 1.0f32, moon_atkanticipation: 1.0f32, moon_atkduration: 1.0f32, moon_wait_for_next_atk: 1.0f32, invincibility: false },
        gear: Gear { parry_count: 2, bounce_speed: -255.0f32, bounce_height: 1000.0f32 },
    },
    State {
        health_trigger: 0.65f32,
        patterns: &[&[Pattern::Tornado, Pattern::Shoot, Pattern::Shoot]],
        name: States::Generic,
        move_: Move { path_speed: 4.2f32, inital_attack_delay_range: (1.5f32, 4.0f32) },
        dash_summon: DashSummon { pattern_string: &["D0.5,1"], hold: 1.0f32, dash_speed: 2700.0f32, reeentry_delay: 0.1f32, summon_speed: 780.0f32, summon_hesitate: 3.0f32 },
        enemy: Enemy { active: true, hp: 10, speed: 700.0f32, shot_delay: 0.4f32, stop_distance: (10.0f32, 80.0f32), string_delay: 4.4f32, spawn_string: &["50,250,450,150,550,100,300,500,200,600"], type_string: &["A"], spread_angle: (0.0f32, 90.0f32), num_bullets: 3, aspeed: 425.0f32, bspeed: 475.0f32, apink_occurance: (1.0f32, 2.0f32) },
        tornado: Tornado { move_speed: 600.0f32, homing_speed: 0.75f32, loop_duration: 1.0f32, hesitate_after_attack: 3.4f32 },
        shoot: Shoot { speed_min: 400.0f32, speed_max: 1600.0f32, acceleration_time: 1300.0f32, hesitate_after_attack_range: (1.5f32, 2.0f32) },
        morph: Morph { crazy_ahold: 0.4f32, crazy_bhold: 2.3f32 },
        stars: Stars { speed_x: (1.0f32, 1.0f32), speed_y: 1.0f32, sine_size: 1.0f32, delay: 1.0f32, type_string: &["A,B,C"], position_string: &["1,100"] },
        sagittarius: Sagittarius { arrow_hp: 8, movement_speed: 3, attack_delay_range: (3.0f32, 6.0f32), arrow_initial_speed: 450.0f32, arrow_warning: 0.5f32, homing_spread_angle: (0.0f32, 90.0f32), homing_delay: 1.5f32, homing_speed: 470.0f32, homing_rotation: 2.3f32, homing_duration_range: (0.0f32, 1.0f32) },
        taurus: Taurus { attack_delay_range: (3.5f32, 6.0f32), movement_speed: 3.4f32 },
        gemini: Gemini { spawner_delay: (2.0f32, 4.0f32), spawner_speed: 1.0f32, bullet_delay: 5.0f32, rotation_speed: 0.18f32, bullet_speed: 300.0f32 },
        u_fo: UFO { ufohp: 1.0f32, ufospeed: 1.0f32, ufoproximity_a: 1.0f32, ufoproximity_b: 1.0f32, beam_duration: 11.0f32, ufodelay: 1.0f32, ufostring: &["A,B"], ufowarning_beam_duration: 1.0f32, ufoinitial_delay: 1.0f32, moon_atkanticipation: 1.0f32, moon_atkduration: 1.0f32, moon_wait_for_next_atk: 1.0f32, invincibility: false },
        gear: Gear { parry_count: 2, bounce_speed: -255.0f32, bounce_height: 1000.0f32 },
    },
    State {
        health_trigger: 0.45f32,
        patterns: &[&[]],
        name: States::Gemini,
        move_: Move { path_speed: 4.2f32, inital_attack_delay_range: (1.5f32, 4.0f32) },
        dash_summon: DashSummon { pattern_string: &["D0.5,1"], hold: 1.0f32, dash_speed: 2700.0f32, reeentry_delay: 0.1f32, summon_speed: 780.0f32, summon_hesitate: 3.0f32 },
        enemy: Enemy { active: true, hp: 10, speed: 700.0f32, shot_delay: 0.4f32, stop_distance: (0.0f32, -20.0f32), string_delay: 4.2f32, spawn_string: &["50,250,450,150,550,100,300,500,200,600"], type_string: &["A,A"], spread_angle: (0.0f32, 90.0f32), num_bullets: 3, aspeed: 425.0f32, bspeed: 475.0f32, apink_occurance: (1.0f32, 2.0f32) },
        tornado: Tornado { move_speed: 600.0f32, homing_speed: 0.75f32, loop_duration: 1.0f32, hesitate_after_attack: 3.4f32 },
        shoot: Shoot { speed_min: 400.0f32, speed_max: 1600.0f32, acceleration_time: 1300.0f32, hesitate_after_attack_range: (1.5f32, 2.0f32) },
        morph: Morph { crazy_ahold: 0.4f32, crazy_bhold: 2.3f32 },
        stars: Stars { speed_x: (1.0f32, 1.0f32), speed_y: 1.0f32, sine_size: 1.0f32, delay: 1.0f32, type_string: &["A,B,C"], position_string: &["1,100"] },
        sagittarius: Sagittarius { arrow_hp: 8, movement_speed: 3, attack_delay_range: (3.0f32, 6.0f32), arrow_initial_speed: 450.0f32, arrow_warning: 0.5f32, homing_spread_angle: (0.0f32, 90.0f32), homing_delay: 1.5f32, homing_speed: 470.0f32, homing_rotation: 2.3f32, homing_duration_range: (0.0f32, 1.0f32) },
        taurus: Taurus { attack_delay_range: (3.5f32, 6.0f32), movement_speed: 3.4f32 },
        gemini: Gemini { spawner_delay: (2.0f32, 4.0f32), spawner_speed: 1.0f32, bullet_delay: 5.0f32, rotation_speed: 0.18f32, bullet_speed: 300.0f32 },
        u_fo: UFO { ufohp: 1.0f32, ufospeed: 1.0f32, ufoproximity_a: 1.0f32, ufoproximity_b: 1.0f32, beam_duration: 11.0f32, ufodelay: 1.0f32, ufostring: &["A,B"], ufowarning_beam_duration: 1.0f32, ufoinitial_delay: 1.0f32, moon_atkanticipation: 1.0f32, moon_atkduration: 1.0f32, moon_wait_for_next_atk: 1.0f32, invincibility: false },
        gear: Gear { parry_count: 2, bounce_speed: -255.0f32, bounce_height: 1000.0f32 },
    },
    State {
        health_trigger: 0.2f32,
        patterns: &[&[Pattern::Shoot, Pattern::Shoot, Pattern::Tornado, Pattern::Shoot, Pattern::Shoot, Pattern::Shoot, Pattern::Tornado]],
        name: States::Generic,
        move_: Move { path_speed: 4.2f32, inital_attack_delay_range: (1.5f32, 4.0f32) },
        dash_summon: DashSummon { pattern_string: &["D0.5,1"], hold: 1.0f32, dash_speed: 2700.0f32, reeentry_delay: 0.1f32, summon_speed: 780.0f32, summon_hesitate: 3.0f32 },
        enemy: Enemy { active: true, hp: 10, speed: 900.0f32, shot_delay: 0.4f32, stop_distance: (10.0f32, 80.0f32), string_delay: 2.5f32, spawn_string: &["50,250,450,150,550,100,300,500,200,600"], type_string: &["A"], spread_angle: (0.0f32, 90.0f32), num_bullets: 3, aspeed: 425.0f32, bspeed: 475.0f32, apink_occurance: (2.0f32, 3.0f32) },
        tornado: Tornado { move_speed: 600.0f32, homing_speed: 0.75f32, loop_duration: 1.0f32, hesitate_after_attack: 3.4f32 },
        shoot: Shoot { speed_min: 400.0f32, speed_max: 1600.0f32, acceleration_time: 1300.0f32, hesitate_after_attack_range: (1.5f32, 2.0f32) },
        morph: Morph { crazy_ahold: 0.4f32, crazy_bhold: 2.3f32 },
        stars: Stars { speed_x: (1.0f32, 1.0f32), speed_y: 1.0f32, sine_size: 1.0f32, delay: 1.0f32, type_string: &["A,B,C"], position_string: &["1,100"] },
        sagittarius: Sagittarius { arrow_hp: 8, movement_speed: 3, attack_delay_range: (3.0f32, 6.0f32), arrow_initial_speed: 450.0f32, arrow_warning: 0.5f32, homing_spread_angle: (0.0f32, 90.0f32), homing_delay: 1.5f32, homing_speed: 470.0f32, homing_rotation: 2.3f32, homing_duration_range: (0.0f32, 1.0f32) },
        taurus: Taurus { attack_delay_range: (3.5f32, 6.0f32), movement_speed: 3.4f32 },
        gemini: Gemini { spawner_delay: (2.0f32, 4.0f32), spawner_speed: 1.0f32, bullet_delay: 5.0f32, rotation_speed: 0.18f32, bullet_speed: 300.0f32 },
        u_fo: UFO { ufohp: 1.0f32, ufospeed: 1.0f32, ufoproximity_a: 1.0f32, ufoproximity_b: 1.0f32, beam_duration: 11.0f32, ufodelay: 1.0f32, ufostring: &["A,B"], ufowarning_beam_duration: 1.0f32, ufoinitial_delay: 1.0f32, moon_atkanticipation: 1.0f32, moon_atkduration: 1.0f32, moon_wait_for_next_atk: 1.0f32, invincibility: false },
        gear: Gear { parry_count: 2, bounce_speed: -255.0f32, bounce_height: 1000.0f32 },
    },
];

pub static STATES_HARD: [State; 6] = [
    State {
        health_trigger: 10.0f32,
        patterns: &[&[Pattern::Shoot, Pattern::Shoot, Pattern::Shoot]],
        name: States::Main,
        move_: Move { path_speed: 5.1f32, inital_attack_delay_range: (1.3f32, 2.8f32) },
        dash_summon: DashSummon { pattern_string: &["D0.5,1"], hold: 1.0f32, dash_speed: 2700.0f32, reeentry_delay: 0.1f32, summon_speed: 780.0f32, summon_hesitate: 3.0f32 },
        enemy: Enemy { active: true, hp: 10, speed: 805.0f32, shot_delay: 0.4f32, stop_distance: (10.0f32, 80.0f32), string_delay: 3.6f32, spawn_string: &["600,200,500,300,100,550,150,450,250,50"], type_string: &["A,B,A"], spread_angle: (0.0f32, 90.0f32), num_bullets: 5, aspeed: 575.0f32, bspeed: 525.0f32, apink_occurance: (1.0f32, 1.0f32) },
        tornado: Tornado { move_speed: 600.0f32, homing_speed: 1.05f32, loop_duration: 1.0f32, hesitate_after_attack: 2.6f32 },
        shoot: Shoot { speed_min: 450.0f32, speed_max: 1800.0f32, acceleration_time: 1450.0f32, hesitate_after_attack_range: (1.2f32, 1.5f32) },
        morph: Morph { crazy_ahold: 0.4f32, crazy_bhold: 2.3f32 },
        stars: Stars { speed_x: (350.0f32, 800.0f32), speed_y: 5.0f32, sine_size: 5.0f32, delay: 0.9f32, type_string: &["A,B,C,A,C,A,A,B,C,C,A,B,C,B,A,A,P", "B,C,A,A,C,B,A,B,B,C,A,B,C,C,B,A,P"], position_string: &["100,300,400,500,600,200,350,550,50,600", "300,600,400,50,200,500,50,550,450,150"] },
        sagittarius: Sagittarius { arrow_hp: 10, movement_speed: 3, attack_delay_range: (3.0f32, 5.1f32), arrow_initial_speed: 755.0f32, arrow_warning: 0.5f32, homing_spread_angle: (0.0f32, 90.0f32), homing_delay: 1.45f32, homing_speed: 495.0f32, homing_rotation: 2.5f32, homing_duration_range: (5.0f32, 8.0f32) },
        taurus: Taurus { attack_delay_range: (1.7f32, 3.9f32), movement_speed: 4.0f32 },
        gemini: Gemini { spawner_delay: (1.5f32, 3.0f32), spawner_speed: 1.0f32, bullet_delay: 5.0f32, rotation_speed: 0.3f32, bullet_speed: 300.0f32 },
        u_fo: UFO { ufohp: 9999.0f32, ufospeed: 325.0f32, ufoproximity_a: 140.0f32, ufoproximity_b: 340.0f32, beam_duration: 0.65f32, ufodelay: 1.6f32, ufostring: &["A,B,A,A,B,B,A", "B,A,B,B,A,A,B", "A,A,B,A,A,B,B", "B,B,A,B,A,A,A", "A,B,A,B,A,A,B", "B,A,A,B,A,A,B"], ufowarning_beam_duration: 0.3f32, ufoinitial_delay: 0.5f32, moon_atkanticipation: 1.5f32, moon_atkduration: 8.0f32, moon_wait_for_next_atk: 2.0f32, invincibility: false },
        gear: Gear { parry_count: 2, bounce_speed: -255.0f32, bounce_height: 1100.0f32 },
    },
    State {
        health_trigger: 0.95f32,
        patterns: &[&[]],
        name: States::Gemini,
        move_: Move { path_speed: 5.1f32, inital_attack_delay_range: (1.3f32, 2.8f32) },
        dash_summon: DashSummon { pattern_string: &["D0.5,1"], hold: 1.0f32, dash_speed: 2700.0f32, reeentry_delay: 0.1f32, summon_speed: 780.0f32, summon_hesitate: 3.0f32 },
        enemy: Enemy { active: true, hp: 10, speed: 805.0f32, shot_delay: 0.4f32, stop_distance: (60.0f32, 100.0f32), string_delay: 3.6f32, spawn_string: &["600,200,500,300,100,550,150,450,250,50"], type_string: &["A,A,B"], spread_angle: (0.0f32, 90.0f32), num_bullets: 5, aspeed: 575.0f32, bspeed: 525.0f32, apink_occurance: (1.0f32, 2.0f32) },
        tornado: Tornado { move_speed: 600.0f32, homing_speed: 1.05f32, loop_duration: 1.0f32, hesitate_after_attack: 2.6f32 },
        shoot: Shoot { speed_min: 450.0f32, speed_max: 1800.0f32, acceleration_time: 1450.0f32, hesitate_after_attack_range: (1.2f32, 1.5f32) },
        morph: Morph { crazy_ahold: 0.4f32, crazy_bhold: 2.3f32 },
        stars: Stars { speed_x: (350.0f32, 800.0f32), speed_y: 5.0f32, sine_size: 5.0f32, delay: 0.9f32, type_string: &["A,B,C,A,C,A,A,B,C,C,A,B,C,B,A,A,P", "B,C,A,A,C,B,A,B,B,C,A,B,C,C,B,A,P"], position_string: &["100,300,400,500,600,200,350,550,50,600", "300,600,400,50,200,500,50,550,450,150"] },
        sagittarius: Sagittarius { arrow_hp: 10, movement_speed: 3, attack_delay_range: (3.0f32, 5.1f32), arrow_initial_speed: 755.0f32, arrow_warning: 0.5f32, homing_spread_angle: (0.0f32, 90.0f32), homing_delay: 1.45f32, homing_speed: 495.0f32, homing_rotation: 2.5f32, homing_duration_range: (5.0f32, 8.0f32) },
        taurus: Taurus { attack_delay_range: (1.7f32, 3.9f32), movement_speed: 4.0f32 },
        gemini: Gemini { spawner_delay: (1.5f32, 3.0f32), spawner_speed: 1.0f32, bullet_delay: 5.0f32, rotation_speed: 0.3f32, bullet_speed: 300.0f32 },
        u_fo: UFO { ufohp: 9999.0f32, ufospeed: 325.0f32, ufoproximity_a: 140.0f32, ufoproximity_b: 340.0f32, beam_duration: 0.65f32, ufodelay: 1.6f32, ufostring: &["A,B,A,A,B,B,A", "B,A,B,B,A,A,B", "A,A,B,A,A,B,B", "B,B,A,B,A,A,A", "A,B,A,B,A,A,B", "B,A,A,B,A,A,B"], ufowarning_beam_duration: 0.3f32, ufoinitial_delay: 0.5f32, moon_atkanticipation: 1.5f32, moon_atkduration: 8.0f32, moon_wait_for_next_atk: 2.0f32, invincibility: false },
        gear: Gear { parry_count: 2, bounce_speed: -255.0f32, bounce_height: 1100.0f32 },
    },
    State {
        health_trigger: 0.8f32,
        patterns: &[&[Pattern::Shoot, Pattern::Tornado, Pattern::Shoot, Pattern::Shoot, Pattern::Tornado]],
        name: States::Generic,
        move_: Move { path_speed: 5.1f32, inital_attack_delay_range: (1.3f32, 2.8f32) },
        dash_summon: DashSummon { pattern_string: &["D0.5,1"], hold: 1.0f32, dash_speed: 2700.0f32, reeentry_delay: 0.1f32, summon_speed: 780.0f32, summon_hesitate: 3.0f32 },
        enemy: Enemy { active: true, hp: 10, speed: 805.0f32, shot_delay: 0.4f32, stop_distance: (50.0f32, 100.0f32), string_delay: 3.2f32, spawn_string: &["600,200,500,300,100,550,150,450,250,50"], type_string: &["B"], spread_angle: (0.0f32, 90.0f32), num_bullets: 5, aspeed: 575.0f32, bspeed: 525.0f32, apink_occurance: (1.0f32, 2.0f32) },
        tornado: Tornado { move_speed: 600.0f32, homing_speed: 1.05f32, loop_duration: 1.0f32, hesitate_after_attack: 2.6f32 },
        shoot: Shoot { speed_min: 450.0f32, speed_max: 1800.0f32, acceleration_time: 1450.0f32, hesitate_after_attack_range: (1.2f32, 1.5f32) },
        morph: Morph { crazy_ahold: 0.4f32, crazy_bhold: 2.3f32 },
        stars: Stars { speed_x: (350.0f32, 800.0f32), speed_y: 5.0f32, sine_size: 5.0f32, delay: 0.9f32, type_string: &["A,B,C,A,C,A,A,B,C,C,A,B,C,B,A,A,P", "B,C,A,A,C,B,A,B,B,C,A,B,C,C,B,A,P"], position_string: &["100,300,400,500,600,200,350,550,50,600", "300,600,400,50,200,500,50,550,450,150"] },
        sagittarius: Sagittarius { arrow_hp: 10, movement_speed: 3, attack_delay_range: (3.0f32, 5.1f32), arrow_initial_speed: 755.0f32, arrow_warning: 0.5f32, homing_spread_angle: (0.0f32, 90.0f32), homing_delay: 1.45f32, homing_speed: 495.0f32, homing_rotation: 2.5f32, homing_duration_range: (5.0f32, 8.0f32) },
        taurus: Taurus { attack_delay_range: (1.7f32, 3.9f32), movement_speed: 4.0f32 },
        gemini: Gemini { spawner_delay: (1.5f32, 3.0f32), spawner_speed: 1.0f32, bullet_delay: 5.0f32, rotation_speed: 0.3f32, bullet_speed: 300.0f32 },
        u_fo: UFO { ufohp: 9999.0f32, ufospeed: 325.0f32, ufoproximity_a: 140.0f32, ufoproximity_b: 340.0f32, beam_duration: 0.65f32, ufodelay: 1.6f32, ufostring: &["A,B,A,A,B,B,A", "B,A,B,B,A,A,B", "A,A,B,A,A,B,B", "B,B,A,B,A,A,A", "A,B,A,B,A,A,B", "B,A,A,B,A,A,B"], ufowarning_beam_duration: 0.3f32, ufoinitial_delay: 0.5f32, moon_atkanticipation: 1.5f32, moon_atkduration: 8.0f32, moon_wait_for_next_atk: 2.0f32, invincibility: false },
        gear: Gear { parry_count: 2, bounce_speed: -255.0f32, bounce_height: 1100.0f32 },
    },
    State {
        health_trigger: 0.67f32,
        patterns: &[&[]],
        name: States::Sagittarius,
        move_: Move { path_speed: 5.1f32, inital_attack_delay_range: (1.3f32, 2.8f32) },
        dash_summon: DashSummon { pattern_string: &["D0.5,1"], hold: 1.0f32, dash_speed: 2700.0f32, reeentry_delay: 0.1f32, summon_speed: 780.0f32, summon_hesitate: 3.0f32 },
        enemy: Enemy { active: true, hp: 10, speed: 805.0f32, shot_delay: 0.4f32, stop_distance: (10.0f32, 80.0f32), string_delay: 3.0f32, spawn_string: &["600,200,500,300,100,550,150,450,250,50"], type_string: &["A,B,A"], spread_angle: (0.0f32, 90.0f32), num_bullets: 5, aspeed: 575.0f32, bspeed: 525.0f32, apink_occurance: (1.0f32, 2.0f32) },
        tornado: Tornado { move_speed: 600.0f32, homing_speed: 1.05f32, loop_duration: 1.0f32, hesitate_after_attack: 2.6f32 },
        shoot: Shoot { speed_min: 450.0f32, speed_max: 1800.0f32, acceleration_time: 1450.0f32, hesitate_after_attack_range: (1.2f32, 1.5f32) },
        morph: Morph { crazy_ahold: 0.4f32, crazy_bhold: 2.3f32 },
        stars: Stars { speed_x: (350.0f32, 800.0f32), speed_y: 5.0f32, sine_size: 5.0f32, delay: 0.9f32, type_string: &["A,B,C,A,C,A,A,B,C,C,A,B,C,B,A,A,P", "B,C,A,A,C,B,A,B,B,C,A,B,C,C,B,A,P"], position_string: &["100,300,400,500,600,200,350,550,50,600", "300,600,400,50,200,500,50,550,450,150"] },
        sagittarius: Sagittarius { arrow_hp: 10, movement_speed: 3, attack_delay_range: (3.0f32, 5.1f32), arrow_initial_speed: 755.0f32, arrow_warning: 0.5f32, homing_spread_angle: (0.0f32, 90.0f32), homing_delay: 1.45f32, homing_speed: 495.0f32, homing_rotation: 2.5f32, homing_duration_range: (5.0f32, 8.0f32) },
        taurus: Taurus { attack_delay_range: (1.7f32, 3.9f32), movement_speed: 4.0f32 },
        gemini: Gemini { spawner_delay: (1.5f32, 3.0f32), spawner_speed: 1.0f32, bullet_delay: 5.0f32, rotation_speed: 0.3f32, bullet_speed: 300.0f32 },
        u_fo: UFO { ufohp: 9999.0f32, ufospeed: 325.0f32, ufoproximity_a: 140.0f32, ufoproximity_b: 340.0f32, beam_duration: 0.65f32, ufodelay: 1.6f32, ufostring: &["A,B,A,A,B,B,A", "B,A,B,B,A,A,B", "A,A,B,A,A,B,B", "B,B,A,B,A,A,A", "A,B,A,B,A,A,B", "B,A,A,B,A,A,B"], ufowarning_beam_duration: 0.3f32, ufoinitial_delay: 0.5f32, moon_atkanticipation: 1.5f32, moon_atkduration: 8.0f32, moon_wait_for_next_atk: 2.0f32, invincibility: false },
        gear: Gear { parry_count: 2, bounce_speed: -255.0f32, bounce_height: 1100.0f32 },
    },
    State {
        health_trigger: 0.51f32,
        patterns: &[&[Pattern::Shoot, Pattern::Shoot, Pattern::Tornado, Pattern::Shoot, Pattern::Shoot, Pattern::Shoot, Pattern::Tornado]],
        name: States::Generic,
        move_: Move { path_speed: 5.1f32, inital_attack_delay_range: (1.3f32, 2.8f32) },
        dash_summon: DashSummon { pattern_string: &["D0.5,1"], hold: 1.0f32, dash_speed: 2700.0f32, reeentry_delay: 0.1f32, summon_speed: 780.0f32, summon_hesitate: 3.0f32 },
        enemy: Enemy { active: true, hp: 10, speed: 805.0f32, shot_delay: 0.4f32, stop_distance: (10.0f32, 80.0f32), string_delay: 3.2f32, spawn_string: &["600-200,500-300,600-400,100-550,150-450,250-50"], type_string: &["A,A,A,B"], spread_angle: (0.0f32, 90.0f32), num_bullets: 5, aspeed: 575.0f32, bspeed: 525.0f32, apink_occurance: (1.0f32, 2.0f32) },
        tornado: Tornado { move_speed: 600.0f32, homing_speed: 1.05f32, loop_duration: 1.0f32, hesitate_after_attack: 2.6f32 },
        shoot: Shoot { speed_min: 450.0f32, speed_max: 1800.0f32, acceleration_time: 1450.0f32, hesitate_after_attack_range: (1.2f32, 1.5f32) },
        morph: Morph { crazy_ahold: 0.4f32, crazy_bhold: 2.3f32 },
        stars: Stars { speed_x: (350.0f32, 800.0f32), speed_y: 5.0f32, sine_size: 5.0f32, delay: 0.9f32, type_string: &["A,B,C,A,C,A,A,B,C,C,A,B,C,B,A,A,P", "B,C,A,A,C,B,A,B,B,C,A,B,C,C,B,A,P"], position_string: &["100,300,400,500,600,200,350,550,50,600", "300,600,400,50,200,500,50,550,450,150"] },
        sagittarius: Sagittarius { arrow_hp: 10, movement_speed: 3, attack_delay_range: (3.0f32, 5.1f32), arrow_initial_speed: 755.0f32, arrow_warning: 0.5f32, homing_spread_angle: (0.0f32, 90.0f32), homing_delay: 1.45f32, homing_speed: 495.0f32, homing_rotation: 2.5f32, homing_duration_range: (5.0f32, 8.0f32) },
        taurus: Taurus { attack_delay_range: (1.7f32, 3.9f32), movement_speed: 4.0f32 },
        gemini: Gemini { spawner_delay: (1.5f32, 3.0f32), spawner_speed: 1.0f32, bullet_delay: 5.0f32, rotation_speed: 0.3f32, bullet_speed: 300.0f32 },
        u_fo: UFO { ufohp: 9999.0f32, ufospeed: 325.0f32, ufoproximity_a: 140.0f32, ufoproximity_b: 340.0f32, beam_duration: 0.65f32, ufodelay: 1.6f32, ufostring: &["A,B,A,A,B,B,A", "B,A,B,B,A,A,B", "A,A,B,A,A,B,B", "B,B,A,B,A,A,A", "A,B,A,B,A,A,B", "B,A,A,B,A,A,B"], ufowarning_beam_duration: 0.3f32, ufoinitial_delay: 0.5f32, moon_atkanticipation: 1.5f32, moon_atkduration: 8.0f32, moon_wait_for_next_atk: 2.0f32, invincibility: false },
        gear: Gear { parry_count: 2, bounce_speed: -255.0f32, bounce_height: 1100.0f32 },
    },
    State {
        health_trigger: 0.39f32,
        patterns: &[&[]],
        name: States::Moon,
        move_: Move { path_speed: 5.1f32, inital_attack_delay_range: (1.3f32, 2.8f32) },
        dash_summon: DashSummon { pattern_string: &["D0.5,1"], hold: 1.0f32, dash_speed: 2700.0f32, reeentry_delay: 0.1f32, summon_speed: 780.0f32, summon_hesitate: 3.0f32 },
        enemy: Enemy { active: true, hp: 10, speed: 805.0f32, shot_delay: 0.4f32, stop_distance: (10.0f32, 80.0f32), string_delay: 3.2f32, spawn_string: &["600-200,500-300,600-400,100-550,150-450,250-50"], type_string: &["A,A,A,B"], spread_angle: (0.0f32, 90.0f32), num_bullets: 5, aspeed: 575.0f32, bspeed: 525.0f32, apink_occurance: (1.0f32, 2.0f32) },
        tornado: Tornado { move_speed: 600.0f32, homing_speed: 1.05f32, loop_duration: 1.0f32, hesitate_after_attack: 2.6f32 },
        shoot: Shoot { speed_min: 450.0f32, speed_max: 1800.0f32, acceleration_time: 1450.0f32, hesitate_after_attack_range: (1.2f32, 1.5f32) },
        morph: Morph { crazy_ahold: 0.4f32, crazy_bhold: 2.3f32 },
        stars: Stars { speed_x: (350.0f32, 800.0f32), speed_y: 5.0f32, sine_size: 5.0f32, delay: 0.9f32, type_string: &["A,B,C,A,C,A,A,B,C,C,A,B,C,B,A,A,P", "B,C,A,A,C,B,A,B,B,C,A,B,C,C,B,A,P"], position_string: &["100,300,400,500,600,200,350,550,50,600", "300,600,400,50,200,500,50,550,450,150"] },
        sagittarius: Sagittarius { arrow_hp: 10, movement_speed: 3, attack_delay_range: (3.0f32, 5.1f32), arrow_initial_speed: 755.0f32, arrow_warning: 0.5f32, homing_spread_angle: (0.0f32, 90.0f32), homing_delay: 1.45f32, homing_speed: 495.0f32, homing_rotation: 2.5f32, homing_duration_range: (5.0f32, 8.0f32) },
        taurus: Taurus { attack_delay_range: (1.7f32, 3.9f32), movement_speed: 4.0f32 },
        gemini: Gemini { spawner_delay: (1.5f32, 3.0f32), spawner_speed: 1.0f32, bullet_delay: 5.0f32, rotation_speed: 0.3f32, bullet_speed: 300.0f32 },
        u_fo: UFO { ufohp: 9999.0f32, ufospeed: 325.0f32, ufoproximity_a: 140.0f32, ufoproximity_b: 340.0f32, beam_duration: 0.65f32, ufodelay: 1.6f32, ufostring: &["A,B,A,A,B,B,A", "B,A,B,B,A,A,B", "A,A,B,A,A,B,B", "B,B,A,B,A,A,A", "A,B,A,B,A,A,B", "B,A,A,B,A,A,B"], ufowarning_beam_duration: 0.3f32, ufoinitial_delay: 0.5f32, moon_atkanticipation: 1.5f32, moon_atkduration: 8.0f32, moon_wait_for_next_atk: 2.0f32, invincibility: false },
        gear: Gear { parry_count: 2, bounce_speed: -255.0f32, bounce_height: 1100.0f32 },
    },
];

pub fn pattern_by_id(id: &str) -> Option<Pattern> {
    if id.eq_ignore_ascii_case("D") {
        Some(Pattern::Dash)
    } else if id.eq_ignore_ascii_case("T") {
        Some(Pattern::Tornado)
    } else if id.eq_ignore_ascii_case("S") {
        Some(Pattern::Shoot)
    } else {
        None
    }
}
