//! `LevelProperties.Train.GetMode`: Simple, Normal y Experto.

pub struct Specter {
    pub hp: f32,
    pub loops: u8,
    /// Altura (absoluta) a la que sube un ojo.
    pub height: (f32, f32),
    pub time_x: (f32, f32),
    pub time_y: (f32, f32),
    pub hesitate: f32,
    pub eye_hp: f32,
}

pub struct Skeleton {
    pub hp: f32,
    /// Espera antes de la palmada con la vida llena y con la vida en cero.
    pub delay_full: f32,
    pub delay_low: f32,
    pub appear: f32,
    pub hold: f32,
}

pub struct Ghouls {
    pub hp: f32,
    pub init_delay: f32,
    pub main_delay: f32,
    pub warning: f32,
    pub move_time: f32,
    pub distance: f32,
    pub cannon_delay: f32,
    pub ghost_delay: f32,
    pub ghost_speed: f32,
    pub ghost_aim: f32,
    pub ghost_hp: f32,
    pub skull_speed: f32,
}

pub struct Engine {
    /// 0 = la dificultad no llega a la locomotora.
    pub hp: f32,
    pub forward: f32,
    pub back: f32,
    pub door_time: (f32, f32),
    pub tail_delay: f32,
    pub max_x: f32,
    pub min_x: f32,
    pub fire_delay: f32,
    pub fire_gravity: f32,
    pub fire_vx: (f32, f32),
    pub fire_vy: (f32, f32),
    pub drop_delay: f32,
    pub drop_up: f32,
    pub drop_speed: f32,
    pub drop_gravity: f32,
}

pub struct Pumpkins {
    /// Bit `i` = caen calabazas en la fase `i`.
    pub phases: u8,
    pub hp: f32,
    pub speed: f32,
    pub fall: f32,
    pub delay: f32,
}

pub struct Props {
    pub specter: Specter,
    pub skeleton: Skeleton,
    pub ghouls: Ghouls,
    pub engine: Engine,
    pub pumpkins: Pumpkins,
}

impl Props {
    pub fn total_hp(&self) -> f32 {
        self.specter.hp + self.skeleton.hp + 2.0 * self.ghouls.hp + self.engine.hp
    }
}

#[rustfmt::skip]
pub static PROPS: [Props; 3] = [
    Props {
        specter: Specter { hp: 400.0, loops: 2, height: (150.0, 300.0), time_x: (3.5, 4.5), time_y: (0.7, 0.9),
            hesitate: 3.0, eye_hp: 3.5 },
        skeleton: Skeleton { hp: 320.0, delay_full: 3.5, delay_low: 1.5, appear: 2.0, hold: 2.3 },
        ghouls: Ghouls { hp: 180.0, init_delay: 2.0, main_delay: 1.5, warning: 1.0, move_time: 3.3, distance: 600.0,
            cannon_delay: 5.5, ghost_delay: 1.0, ghost_speed: 250.0, ghost_aim: 1.35, ghost_hp: 5.0, skull_speed: 800.0 },
        engine: Engine { hp: 0.0, forward: 3.3, back: 5.0, door_time: (4.0, 6.0), tail_delay: 1.8, max_x: 0.0, min_x: 0.0,
            fire_delay: 0.25, fire_gravity: 1000.0, fire_vx: (-300.0, 300.0), fire_vy: (500.0, 800.0), drop_delay: 4.2,
            drop_up: 650.0, drop_speed: 1000.0, drop_gravity: 1000.0 },
        pumpkins: Pumpkins { phases: 0, hp: 4.0, speed: 200.0, fall: 1.5, delay: 5.0 },
    },
    Props {
        specter: Specter { hp: 425.0, loops: 2, height: (60.0, 220.0), time_x: (3.9, 4.8), time_y: (0.5, 0.7),
            hesitate: 1.4, eye_hp: 3.5 },
        skeleton: Skeleton { hp: 325.0, delay_full: 2.5, delay_low: 0.5, appear: 2.0, hold: 2.0 },
        ghouls: Ghouls { hp: 200.0, init_delay: 2.0, main_delay: 1.25, warning: 1.0, move_time: 2.6, distance: 700.0,
            cannon_delay: 3.4, ghost_delay: 1.0, ghost_speed: 250.0, ghost_aim: 1.35, ghost_hp: 5.0, skull_speed: 900.0 },
        engine: Engine { hp: 200.0, forward: 3.3, back: 5.0, door_time: (4.5, 6.0), tail_delay: 1.0, max_x: 300.0,
            min_x: -425.0, fire_delay: 0.45, fire_gravity: 800.0, fire_vx: (-350.0, 350.0), fire_vy: (350.0, 600.0),
            drop_delay: 4.2, drop_up: 650.0, drop_speed: 750.0, drop_gravity: 1000.0 },
        pumpkins: Pumpkins { phases: 0b0011, hp: 4.0, speed: 200.0, fall: 1.5, delay: 5.0 },
    },
    Props {
        specter: Specter { hp: 425.0, loops: 3, height: (100.0, 300.0), time_x: (3.4, 4.3), time_y: (0.5, 0.7),
            hesitate: 1.4, eye_hp: 3.5 },
        skeleton: Skeleton { hp: 325.0, delay_full: 2.0, delay_low: 0.5, appear: 2.0, hold: 1.5 },
        ghouls: Ghouls { hp: 200.0, init_delay: 1.5, main_delay: 0.5, warning: 1.0, move_time: 1.8, distance: 600.0,
            cannon_delay: 2.7, ghost_delay: 1.0, ghost_speed: 275.0, ghost_aim: 1.35, ghost_hp: 5.0, skull_speed: 900.0 },
        engine: Engine { hp: 200.0, forward: 2.9, back: 3.6, door_time: (4.5, 6.0), tail_delay: 1.0, max_x: -300.0,
            min_x: 425.0, fire_delay: 0.35, fire_gravity: 800.0, fire_vx: (-325.0, 325.0), fire_vy: (400.0, 650.0),
            drop_delay: 3.8, drop_up: 650.0, drop_speed: 850.0, drop_gravity: 1000.0 },
        pumpkins: Pumpkins { phases: 0b1011, hp: 4.0, speed: 250.0, fall: 1.5, delay: 4.5 },
    },
];
