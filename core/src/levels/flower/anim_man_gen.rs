// Generado por tools/gen_animator.py desde animator_level_flower_man.controller. NO editar a mano.
// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.
// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.
#![allow(dead_code)]
use crate::animctl::*;

pub const S_INTRO_START: u8 = 0;
pub const S_IDLE: u8 = 1;
pub const S_INTRO: u8 = 2;
pub const S_TOPLASERATTACKSTART: u8 = 3;
pub const S_TOPLASERATTACKPAUSE: u8 = 4;
pub const S_TOPLASERATTACKPAUSEENDED: u8 = 5;
pub const S_TOPLASERATTACK: u8 = 6;
pub const S_TOPLASERATTACKEND: u8 = 7;
pub const S_BOTTOMLASERATTACKSTART: u8 = 8;
pub const S_BOTTOMLASERATTACKPAUSE: u8 = 9;
pub const S_BOTTOMLASERATTACKPAUSEENDED: u8 = 10;
pub const S_BOTTOMLASERATTACK: u8 = 11;
pub const S_BOTTOMLASERATTACKEND: u8 = 12;
pub const S_POTHANDSSTART: u8 = 13;
pub const S_POTHANDSATTACKHOLD: u8 = 14;
pub const S_POTHANDSOPEN: u8 = 15;
pub const S_POTHANDSOPENHOLD: u8 = 16;
pub const S_POTHANDSOPENHOLDEND: u8 = 17;
pub const S_POTHANDSEND: u8 = 18;
pub const S_GATTLINGGUNSTART: u8 = 19;
pub const S_GATTLINGGUNLOOP: u8 = 20;
pub const S_GATTLINGGUNEND: u8 = 21;
pub const S_PHASE_ONE_DEATH: u8 = 22;
pub const S_TRANSITIONINTOPHASE2: u8 = 23;
pub const S_PHASETWOIDLE: u8 = 24;
pub const S_PHASE_TWO_DEATH: u8 = 25;
pub const S_POLLENATTACKSTART: u8 = 26;
pub const S_POLLENATTACKEND: u8 = 27;
pub const S_POLLENATTACKREPEAT: u8 = 28;
pub const S_BLINK: u8 = 29;
pub const S_L1_OFF: u8 = 0;
pub const S_L1_MAIN_VINE_INTRO: u8 = 1;
pub const S_L1_MAIN_VINE_LOOP: u8 = 2;
pub const S_L2_OFF: u8 = 0;
pub const S_L2_TWINKLE: u8 = 1;

pub const P_ONBLINK: u8 = 0; // trigger
pub const P_TOPLASER: u8 = 1; // bool
pub const P_BOTTOMLASER: u8 = 2; // bool
pub const P_POTHANDSATTACK: u8 = 3; // bool
pub const P_GATTLINGGUNATTACK: u8 = 4; // bool
pub const P_ONATTACKCHARGECOMPLETE: u8 = 5; // trigger
pub const P_ONATTACKCOMPLETE: u8 = 6; // trigger
pub const P_PHASETWOTRANSITION: u8 = 7; // trigger
pub const P_SPAWNMAINVINE: u8 = 8; // trigger
pub const P_PHASETWODEATH: u8 = 9; // trigger
pub const P_PHASEONEDEATH: u8 = 10; // trigger
pub const P_ONPOLLENATTACK: u8 = 11; // bool
pub const P_ONINTROENDED: u8 = 12; // trigger

/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).
pub fn init_params(_a: &mut Animator) {
}

pub const EV_ONIDLEEND: u8 = 0;
pub const EV_PHASE1INTROAUDIO: u8 = 1;
pub const EV_TOPLASERATTACKSTARTAUDIO: u8 = 2;
pub const EV_ONHOLDCOMPLETE: u8 = 3;
pub const EV_TOPLASERATTACKHOLDAUDIO: u8 = 4;
pub const EV_TOPLASERATTACKENDAUDIO: u8 = 5;
pub const EV_ONLASERCOMPLETE: u8 = 6;
pub const EV_PODHANDSSTARTAUDIO: u8 = 7;
pub const EV_PODHANDSOPENAUDIO: u8 = 8;
pub const EV_PODHANDSFX: u8 = 9;
pub const EV_SPAWNPROJECTILE: u8 = 10;
pub const EV_PODHANDSCLOSEAUDIO: u8 = 11;
pub const EV_ONPOTHANDSSTARTED: u8 = 12;
pub const EV_GATTLINGSTARTAUDIO: u8 = 13;
pub const EV_GATTLINGLOOPAUDIO: u8 = 14;
pub const EV_GATTLINGENDAUDIO: u8 = 15;
pub const EV_PHASE1_2TRANSITIONAUDIO: u8 = 16;
pub const EV_SPAWNMAINVINE: u8 = 17;
pub const EV_STARTVINEHANDSATTACK: u8 = 18;
pub const EV_SPITSTARTAUDIO: u8 = 19;
pub const EV_LAUNCHPOLLEN: u8 = 20;
pub const EV_POLLENSHOTEND: u8 = 21;
pub const EV_MAINVINESPAWNED: u8 = 22;

pub static TABLE: AnimTable = AnimTable {
    default: 0,
    any: &[Tr { to: 22, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 10, mode: 1, v: 0.0f32 }] }, Tr { to: 25, has_exit: false, exit: 0.9f32, self_ok: true, conds: &[Cond { p: 9, mode: 1, v: 0.0f32 }] }],
    states: &[
        // Intro_Start (anim_level_flower_man_intro_start)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 12, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Idle (anim_level_flower_man_idle)
        State { len: 1.0f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 29, has_exit: false, exit: 0.9770751f32, self_ok: false, conds: &[Cond { p: 0, mode: 1, v: 0.0f32 }] }, Tr { to: 3, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 1, v: 0.0f32 }] }, Tr { to: 8, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 2, mode: 1, v: 0.0f32 }] }, Tr { to: 13, has_exit: true, exit: 0.65f32, self_ok: true, conds: &[Cond { p: 3, mode: 1, v: 0.0f32 }] }, Tr { to: 19, has_exit: true, exit: 0.61f32, self_ok: true, conds: &[Cond { p: 4, mode: 1, v: 0.0f32 }] }, Tr { to: 23, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 7, mode: 1, v: 0.0f32 }] }], events: &[Ev { t: 0.9583333f32, id: 0 }] },
        // Intro (anim_level_flower_man_intro)
        State { len: 1.4583333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 1 }] },
        // TopLaserAttackStart (anim_level_flower_man_top_laser_start)
        State { len: 0.22222222f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 4, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 2 }] },
        // TopLaserAttackPause (anim_level_flower_man_top_laser_hold)
        State { len: 0.11111111f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 5, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 5, mode: 1, v: 0.0f32 }] }], events: &[] },
        // TopLaserAttackPauseEnded (anim_level_flower_man_top_laser_attack_start)
        State { len: 0.22222222f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 6, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 3 }, Ev { t: 0.0f32, id: 4 }] },
        // TopLaserAttack (anim_level_flower_man_top_laser_attack_hold)
        State { len: 0.22222222f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 7, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 1, mode: 2, v: 0.0f32 }] }], events: &[] },
        // TopLaserAttackEnd (anim_level_flower_man_top_laser_attack_end)
        State { len: 0.2777778f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 5 }, Ev { t: 0.22222222f32, id: 6 }] },
        // BottomLaserAttackStart (anim_level_flower_man_bottom_laser_start)
        State { len: 0.22222222f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 9, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 2 }] },
        // BottomLaserAttackPause (anim_level_flower_man_bottom_laser_hold)
        State { len: 0.11111111f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 10, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 5, mode: 1, v: 0.0f32 }] }], events: &[] },
        // BottomLaserAttackPauseEnded (anim_level_flower_man_bottom_laser_attack_start)
        State { len: 0.22222222f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 11, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 3 }, Ev { t: 0.16666667f32, id: 4 }] },
        // BottomLaserAttack (anim_level_flower_man_bottom_laser_attack_hold)
        State { len: 0.22222222f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 12, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 2, mode: 2, v: 0.0f32 }] }], events: &[] },
        // BottomLaserAttackEnd (anim_level_flower_man_bottom_laser_attack_end)
        State { len: 0.2777778f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 5 }, Ev { t: 0.22222222f32, id: 6 }] },
        // PotHandsStart (anim_level_flower_man_pot_hands_start)
        State { len: 0.41666666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 14, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 7 }] },
        // PotHandsAttackHold (anim_level_flower_man_pot_hands_hold)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 15, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 5, mode: 1, v: 0.0f32 }] }], events: &[] },
        // PotHandsOpen (anim_level_flower_man_pot_hands_open)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 16, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 8 }, Ev { t: 0.083333336f32, id: 9 }, Ev { t: 0.125f32, id: 10 }] },
        // PotHandsOpenHold (anim_level_flower_man_pot_hands_open_hold)
        State { len: 0.16666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 18, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 6, mode: 1, v: 0.0f32 }] }, Tr { to: 17, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 3, mode: 2, v: 0.0f32 }] }], events: &[] },
        // PotHandsOpenHoldEnd (anim_level_flower_man_pot_hands_open_hold_end)
        State { len: 0.125f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 14, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 11 }, Ev { t: 0.083333336f32, id: 12 }] },
        // PotHandsEnd (anim_level_flower_man_pot_hands_end)
        State { len: 0.20833334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
        // GattlingGunStart (anim_level_flower_man_gattling_gun_start)
        State { len: 0.3333333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 20, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 13 }, Ev { t: 0.29166666f32, id: 10 }, Ev { t: 0.29166666f32, id: 14 }] },
        // GattlingGunLoop (anim_level_flower_man_gattling_gun_loop)
        State { len: 0.3333333f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 21, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 4, mode: 2, v: 0.0f32 }] }], events: &[] },
        // GattlingGunEnd (anim_level_flower_man_gattling_gun_end)
        State { len: 0.29166666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 15 }] },
        // Phase One Death (anim_level_flower_phase1_death)
        State { len: 0.29166666f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // TransitionIntoPhase2 (anim_level_flower_phaseOneTwo_transition)
        State { len: 3.625f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 24, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 16 }, Ev { t: 1.9583334f32, id: 17 }, Ev { t: 3.5833333f32, id: 18 }] },
        // PhaseTwoIdle (anim_level_flower_phase2_idle)
        State { len: 0.6666667f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 26, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 11, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Phase Two Death (anim_level_flower_phase2_death)
        State { len: 0.5f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
        // PollenAttackStart (anim_level_flower_phase2_spit_start)
        State { len: 0.41666666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 27, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.0f32, id: 19 }, Ev { t: 0.375f32, id: 20 }] },
        // PollenAttackEnd (anim_level_flower_phase2_spit_projectile)
        State { len: 0.5f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 28, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 11, mode: 1, v: 0.0f32 }] }, Tr { to: 24, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 11, mode: 2, v: 0.0f32 }] }], events: &[Ev { t: 0.125f32, id: 21 }] },
        // PollenAttackRepeat (anim_level_flower_phase2_spit_repeat)
        State { len: 0.083333336f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 26, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 5, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Blink (anim_level_flower_man_blink)
        State { len: 0.29166666f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: false, conds: &[] }], events: &[] },
    ],
};

pub static TABLE_L1: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[Tr { to: 1, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[Cond { p: 8, mode: 1, v: 0.0f32 }] }], events: &[] },
        // Main_Vine_Intro (anim_level_flower_main_vine_intro)
        State { len: 0.8333334f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 2, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[Ev { t: 0.7916667f32, id: 22 }] },
        // Main_Vine_Loop (anim_level_flower_main_vine_loop)
        State { len: 0.25f32, looped: true, speed: 1.0f32, trans: &[], events: &[] },
    ],
};

pub static TABLE_L2: AnimTable = AnimTable {
    default: 0,
    any: &[],
    states: &[
        // Off (None)
        State { len: 0.0f32, looped: false, speed: 1.0f32, trans: &[], events: &[] },
        // Twinkle (anim_level_flower_man_pod_hands_fx)
        State { len: 0.625f32, looped: true, speed: 1.0f32, trans: &[Tr { to: 0, has_exit: true, exit: 1.0f32, self_ok: true, conds: &[] }], events: &[] },
    ],
};

