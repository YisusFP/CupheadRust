//! `LevelProperties.Baroness.GetMode`: Simple, Regular y Expert, con los nombres del C#.

/// `baronessVonBonbon`: la cabeza que dispara y las cabezas que lanza el castillo al perseguir.
pub struct VonBonbon {
    /// `miniBossStart`: con cuantos minijefes ya salidos empieza a asomarse (5 = nunca).
    pub mini_boss_start: u8,
    pub time_strings: &'static [&'static str],
    pub attack_delay: (f32, f32),
    pub speed: f32,
    pub final_speed: f32,
    pub final_move_secs: f32,
    pub final_redirect_delay: f32,
    pub final_redirects: u8,
    pub final_attack_delay: (f32, f32),
    pub final_initial_delay: f32,
    pub head_toss: &'static [&'static str],
}

pub struct Jellybeans {
    pub speed: f32,
    pub types: &'static [&'static str],
    pub delay: (f32, f32),
    /// `startingPoint`: con cuantos minijefes ya salidos empiezan.
    pub start: u8,
    pub delay_change_pct: f32,
}

pub struct Gumball {
    pub hp: f32,
    /// Segundos por cruce.
    pub move_secs: f32,
    pub death_speed: f32,
    pub off: (f32, f32),
    pub on: (f32, f32),
    pub gravity: f32,
    pub vel_x: (f32, f32),
    pub rate: f32,
    pub vel_y: (f32, f32),
    /// (`offsetX.min`, `offsetX.max`): cuanto antes de cada pared da la vuelta.
    pub offset_x: (f32, f32),
}

pub struct Waffle {
    pub hp: f32,
    pub attack_delay: (f32, f32),
    pub explode_two: f32,
    pub distance: f32,
    pub x_speed: f32,
    pub pivot_move: f32,
}

pub struct CandyCorn {
    pub hp: f32,
    pub speed: f32,
    pub change: &'static [&'static str],
    pub mini_delay: (f32, f32),
    pub mini_speed: f32,
    pub minis: bool,
}

pub struct Cupcake {
    pub hp: f32,
    pub x_speed: &'static [&'static str],
    pub hold: f32,
    pub splashes: bool,
}

pub struct Jawbreaker {
    pub minis: u8,
    pub mini_space: f32,
    pub hp: f32,
    pub speed: f32,
    pub rotation: f32,
}

pub struct Props {
    /// Vida del castillo (la fase final).
    pub castle_hp: f32,
    /// `open.miniBossString`: 1 gumball, 2 waffle, 3 candy corn, 4 cupcake, 5 jawbreaker.
    pub open: &'static [&'static str],
    pub head: VonBonbon,
    pub beans: Jellybeans,
    pub gumball: Gumball,
    pub waffle: Waffle,
    pub candy: CandyCorn,
    pub cupcake: Cupcake,
    pub jaw: Jawbreaker,
    pub peppermint_speed: f32,
    pub peppermint_wait: (f32, f32),
    /// Simple no tiene persecucion: tras el tercer minijefe se vence a la Baronesa asomada.
    pub chase: bool,
}

const TOSS: &[&str] = &["H,H,D:2,H,H,D:2.5,H,H,D:1.5"];
const CUPCAKE_X: &str = "1000, 1200, 1500, 1300,1100,1050,1400";

pub static PROPS: [Props; 3] = [
    Props {
        castle_hp: 400.0,
        open: &["2,5,1,3", "5,1,3,2"],
        head: VonBonbon {
            mini_boss_start: 5,
            time_strings: &["4,6,8,4,9"],
            attack_delay: (2.4, 3.7),
            speed: 480.0,
            final_speed: 650.0,
            final_move_secs: 0.7,
            final_redirect_delay: 0.5,
            final_redirects: 5,
            final_attack_delay: (4.5, 7.5),
            final_initial_delay: 1.5,
            head_toss: TOSS,
        },
        beans: Jellybeans {
            speed: 300.0,
            types: &["P,P,P,R,P,P,P,P,R"],
            delay: (4.6, 6.4),
            start: 2,
            delay_change_pct: 5.0,
        },
        gumball: Gumball {
            hp: 270.0,
            move_secs: 3.7,
            death_speed: 600.0,
            off: (9000.0, 9005.0),
            on: (0.0, 0.0),
            gravity: 850.0,
            vel_x: (-290.0, 290.0),
            rate: 0.5,
            vel_y: (-150.0, 150.0),
            offset_x: (0.0, 205.0),
        },
        waffle: Waffle {
            hp: 250.0,
            attack_delay: (9000.0, 9005.0),
            explode_two: 0.0,
            distance: 400.0,
            x_speed: 150.0,
            pivot_move: 430.0,
        },
        candy: CandyCorn {
            hp: 225.0,
            speed: 505.0,
            change: &["Y,Y,N,Y,Y,N,Y,N,Y,N", "N,Y,N,N,Y,Y,Y,Y,N"],
            mini_delay: (2000.0, 2002.0),
            mini_speed: 70.0,
            minis: false,
        },
        cupcake: Cupcake { hp: 185.0, x_speed: &[CUPCAKE_X], hold: 0.7, splashes: false },
        jaw: Jawbreaker { minis: 0, mini_space: 235.0, hp: 180.0, speed: 300.0, rotation: 1.9 },
        peppermint_speed: 330.0,
        peppermint_wait: (4.0, 7.7),
        chase: false,
    },
    Props {
        castle_hp: 430.0,
        open: &["1,2,3,4,5", "1,3,5,2,4", "5,4,2,3,1"],
        head: VonBonbon {
            mini_boss_start: 3,
            time_strings: &["6,5,7,5.5,7.5,6,6,5", "5,8,5.5,7,5,6,8"],
            attack_delay: (4.0, 6.5),
            speed: 250.0,
            final_speed: 565.0,
            final_move_secs: 0.7,
            final_redirect_delay: 0.5,
            final_redirects: 5,
            final_attack_delay: (7.5, 8.1),
            final_initial_delay: 0.2,
            head_toss: TOSS,
        },
        beans: Jellybeans {
            speed: 300.0,
            types: &["R,R,P,R,P,R,P,P", "P,R,P,R,R,P,R,P"],
            delay: (4.8, 6.6),
            start: 2,
            delay_change_pct: 5.0,
        },
        gumball: Gumball {
            hp: 270.0,
            move_secs: 2.3,
            death_speed: 500.0,
            off: (2.0, 3.5),
            on: (3.5, 5.0),
            gravity: 950.0,
            vel_x: (-255.0, 450.0),
            rate: 0.23,
            vel_y: (600.0, 800.0),
            offset_x: (330.0, 600.0),
        },
        waffle: Waffle {
            hp: 250.0,
            attack_delay: (2.0, 5.0),
            explode_two: 0.001,
            distance: 425.0,
            x_speed: 110.0,
            pivot_move: 380.0,
        },
        candy: CandyCorn {
            hp: 225.0,
            speed: 465.0,
            change: &["Y,N,Y,Y,N,Y,N,Y,Y,N,N,Y,N,Y,Y"],
            mini_delay: (1.5, 2.3),
            mini_speed: 80.0,
            minis: true,
        },
        cupcake: Cupcake {
            hp: 185.0,
            x_speed: &[CUPCAKE_X, "1150,1400,1300,1000,1200,1100"],
            hold: 1.25,
            splashes: true,
        },
        jaw: Jawbreaker { minis: 1, mini_space: 245.0, hp: 180.0, speed: 265.0, rotation: 2.1 },
        peppermint_speed: 325.0,
        peppermint_wait: (4.0, 7.7),
        chase: true,
    },
    Props {
        castle_hp: 530.0,
        open: &["1,2,3,4,5"],
        head: VonBonbon {
            mini_boss_start: 3,
            time_strings: &["5,7,9,7,8,6,7"],
            attack_delay: (2.0, 3.2),
            speed: 300.0,
            final_speed: 620.0,
            final_move_secs: 0.61,
            final_redirect_delay: 0.45,
            final_redirects: 6,
            final_attack_delay: (4.3, 6.7),
            final_initial_delay: 1.5,
            head_toss: &["H,H,D:2.4,H,H,D:2.7,H,H,D:3"],
        },
        beans: Jellybeans {
            speed: 315.0,
            types: &["R,R,P,R,P,P,R,R,P", "R,P,R,P,R,R,P", "P,P,R,R,P,R,R,P"],
            delay: (5.0, 6.8),
            start: 1,
            delay_change_pct: 5.0,
        },
        gumball: Gumball {
            hp: 320.0,
            move_secs: 1.85,
            death_speed: 500.0,
            off: (2.0, 3.5),
            on: (4.3, 5.7),
            gravity: 950.0,
            vel_x: (-260.0, 450.0),
            rate: 0.16,
            vel_y: (600.0, 850.0),
            offset_x: (330.0, 600.0),
        },
        waffle: Waffle {
            hp: 305.0,
            attack_delay: (2.0, 5.0),
            explode_two: 1.0,
            distance: 450.0,
            x_speed: 130.0,
            pivot_move: 380.0,
        },
        candy: CandyCorn {
            hp: 250.0,
            speed: 535.0,
            change: &["Y,N,Y,Y,N,N,Y,Y,Y,N,Y,N,N", "Y,Y,Y,N,Y,N,N,Y,N,N,Y,Y,Y"],
            mini_delay: (1.3, 2.0),
            mini_speed: 80.0,
            minis: true,
        },
        cupcake: Cupcake {
            hp: 235.0,
            x_speed: &[CUPCAKE_X, "950,1150,1400,1300,1000,1000,1500"],
            hold: 0.85,
            splashes: true,
        },
        jaw: Jawbreaker { minis: 2, mini_space: 230.0, hp: 220.0, speed: 265.0, rotation: 1.8 },
        peppermint_speed: 340.0,
        peppermint_wait: (3.5, 6.7),
        chase: true,
    },
];
