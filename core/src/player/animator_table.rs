// Generado por tools/gen_player_animator.py desde animator_player.controller. NO editar a mano.
#![allow(dead_code)]
use super::{Clip, Cond, Go};

pub const IDLE: u8 = 0;
pub const JUMP: u8 = 1;
pub const SHOOT_HOLD: u8 = 2;
pub const LOOK_UP: u8 = 3;
pub const SHOOT_UP_HOLD: u8 = 4;
pub const PARRY: u8 = 5;
pub const SHOOT_FIRE: u8 = 6;
pub const SHOOT_UP_FIRE: u8 = 7;
pub const PARRYATTACK: u8 = 8;
pub const RUNNING_RUN: u8 = 9;
pub const RUNNING_TURN_RUN: u8 = 10;
pub const DUCK_DUCK_TURN: u8 = 11;
pub const DUCK_DUCK_SHOOT_HOLD: u8 = 12;
pub const DUCK_DUCK_IDLE: u8 = 13;
pub const DUCK_DUCK_IN: u8 = 14;
pub const DUCK_DUCK_OUT: u8 = 15;
pub const DUCK_DUCK_SHOOT_FIRE: u8 = 16;
pub const LOCKED_SHOOT_D_UP_HOLD: u8 = 17;
pub const LOCKED_SHOOT_UP_HOLD: u8 = 18;
pub const LOCKED_LOCKED_D_UP: u8 = 19;
pub const LOCKED_LOCKED_DOWN: u8 = 20;
pub const LOCKED_LOCKED_D_DOWN: u8 = 21;
pub const LOCKED_SHOOT_D_DOWN_HOLD: u8 = 22;
pub const LOCKED_SHOOT_DOWN_HOLD: u8 = 23;
pub const LOCKED_LOCKED_UP: u8 = 24;
pub const LOCKED_START: u8 = 25;
pub const LOCKED_SHOOT_FORWARD_HOLD: u8 = 26;
pub const LOCKED_LOCKED_FORWARD: u8 = 27;
pub const LOCKED_SHOOT_D_DOWN_FIRE: u8 = 28;
pub const LOCKED_SHOOT_DOWN_FIRE: u8 = 29;
pub const LOCKED_SHOOT_FORWARD_FIRE: u8 = 30;
pub const LOCKED_SHOOT_UP_FIRE: u8 = 31;
pub const LOCKED_SHOOT_D_UP_FIRE: u8 = 32;
pub const EX_FORWARD_GROUND: u8 = 33;
pub const EX_UP_GROUND: u8 = 34;
pub const EX_DIAGONAL_UP_GROUND: u8 = 35;
pub const EX_DOWN_GROUND: u8 = 36;
pub const EX_DIAGONAL_DOWN_GROUND: u8 = 37;
pub const EX_FORWARD_AIR: u8 = 38;
pub const EX_UP_AIR: u8 = 39;
pub const EX_DIAGONAL_UP_AIR: u8 = 40;
pub const EX_DOWN_AIR: u8 = 41;
pub const EX_DIAGONAL_DOWN_AIR: u8 = 42;
pub const HIT_HIT_AIR: u8 = 43;
pub const DASH_AIR: u8 = 44;
pub const DASH_AIR_LOOP: u8 = 45;

pub const P_MOVEX: usize = 0;
pub const P_MOVEY: usize = 1;
pub const P_LOOKX: usize = 2;
pub const P_LOOKY: usize = 3;
pub const P_GROUNDED: u16 = 1 << 0;
pub const P_SHOOTING: u16 = 1 << 1;
pub const P_LOCKED: u16 = 1 << 2;
pub const P_DASHING: u16 = 1 << 3;
pub const P_TURNING: u16 = 1 << 4;
pub const P_HASPARRYCHARM: u16 = 1 << 5;
pub const P_HASPARRYATTACK: u16 = 1 << 6;
pub const P_ONPARRY: u16 = 1 << 7;
pub const P_ONFIRE: u16 = 1 << 8;

#[rustfmt::skip]
pub static STATES: [Clip; 46] = [
    // Idle (anim_player_idle)
    Clip { len: 0.5, go: &[
        Go { to: LOCKED_START, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, true)] },
        Go { to: DUCK_DUCK_SHOOT_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 4, 0), Cond::Bit(P_SHOOTING, true)] },
        Go { to: DUCK_DUCK_IN, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 4, 0)] },
        Go { to: JUMP, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_GROUNDED, false)] },
        Go { to: RUNNING_RUN, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_MOVEX, 7, 0)] },
        Go { to: LOOK_UP, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 3, 0)] },
        Go { to: SHOOT_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_SHOOTING, true)] },
    ] },
    // Jump (anim_player_jump)
    Clip { len: 0.266667, go: &[
        Go { to: IDLE, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_GROUNDED, true)] },
        Go { to: PARRY, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_ONPARRY, true), Cond::Bit(P_HASPARRYATTACK, false)] },
        Go { to: PARRYATTACK, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_ONPARRY, true), Cond::Bit(P_HASPARRYATTACK, true)] },
    ] },
    // Shoot_Hold (anim_player_shoot_forward_hold)
    Clip { len: 0.125, go: &[
        Go { to: SHOOT_FIRE, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_ONFIRE, true)] },
        Go { to: IDLE, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_SHOOTING, false)] },
        Go { to: DUCK_DUCK_IN, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 4, 0)] },
        Go { to: LOCKED_START, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, true)] },
        Go { to: JUMP, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_GROUNDED, false)] },
        Go { to: SHOOT_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 3, 0)] },
        Go { to: RUNNING_RUN, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_MOVEX, 7, 0)] },
    ] },
    // Look_Up (anim_player_locked_up)
    Clip { len: 0.5, go: &[
        Go { to: IDLE, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 4, 1)] },
        Go { to: RUNNING_RUN, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_MOVEX, 7, 0)] },
        Go { to: SHOOT_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_SHOOTING, true)] },
        Go { to: JUMP, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_GROUNDED, false)] },
    ] },
    // Shoot_Up_Hold (anim_player_shoot_up_hold)
    Clip { len: 0.125, go: &[
        Go { to: SHOOT_UP_FIRE, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_ONFIRE, true)] },
        Go { to: LOOK_UP, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_SHOOTING, false)] },
        Go { to: LOOK_UP, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 4, 1)] },
        Go { to: JUMP, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_GROUNDED, false)] },
        Go { to: LOCKED_LOCKED_UP, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, true)] },
        Go { to: RUNNING_RUN, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_MOVEX, 7, 0)] },
    ] },
    // Parry (anim_player_parry)
    Clip { len: 0.266667, go: &[
        Go { to: JUMP, exit: 1.0, offset: 0.0, conds: &[Cond::Bit(P_HASPARRYCHARM, false)] },
        Go { to: JUMP, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_GROUNDED, true)] },
        Go { to: IDLE, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_GROUNDED, true), Cond::Bit(P_HASPARRYCHARM, true)] },
    ] },
    // Shoot_Fire (anim_player_shoot_forward_fire)
    Clip { len: 0.125, go: &[
        Go { to: SHOOT_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_GROUNDED, false)] },
        Go { to: SHOOT_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_MOVEX, 7, 0)] },
        Go { to: SHOOT_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 7, 0)] },
        Go { to: SHOOT_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, true)] },
        Go { to: SHOOT_HOLD, exit: 0.0, offset: 0.0, conds: &[] },
    ] },
    // Shoot_Up_Fire (anim_player_shoot_up_fire)
    Clip { len: 0.125, go: &[
        Go { to: SHOOT_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_GROUNDED, false)] },
        Go { to: SHOOT_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_MOVEX, 7, 0)] },
        Go { to: SHOOT_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 4, 1)] },
        Go { to: SHOOT_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, true)] },
        Go { to: SHOOT_UP_HOLD, exit: 0.0, offset: 0.0, conds: &[] },
    ] },
    // ParryAttack (anim_player_parry_attack)
    Clip { len: 0.266667, go: &[
        Go { to: IDLE, exit: 0.75, offset: 0.0, conds: &[Cond::Bit(P_GROUNDED, true), Cond::Bit(P_HASPARRYCHARM, true)] },
        Go { to: JUMP, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_GROUNDED, true)] },
        Go { to: JUMP, exit: 1.0, offset: 0.0, conds: &[Cond::Bit(P_HASPARRYCHARM, false)] },
    ] },
    // Running.Run (anim_player_run)
    Clip { len: 0.666667, go: &[
        Go { to: DUCK_DUCK_IN, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 4, 0)] },
        Go { to: JUMP, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_GROUNDED, false)] },
        Go { to: RUNNING_TURN_RUN, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_TURNING, true)] },
        Go { to: IDLE, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_MOVEX, 6, 0)] },
    ] },
    // Running.Turn_Run (anim_player_run_turnaround)
    Clip { len: 0.083333, go: &[
        Go { to: RUNNING_RUN, exit: 1.0, offset: 0.0, conds: &[] },
    ] },
    // Duck.Duck_Turn (anim_player_duck_turn)
    Clip { len: 0.041667, go: &[
        Go { to: DUCK_DUCK_IDLE, exit: 1.0, offset: 0.0, conds: &[] },
        Go { to: DUCK_DUCK_IDLE, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_GROUNDED, false)] },
    ] },
    // Duck.Duck_Shoot_Hold (anim_player_duck_shooting_hold)
    Clip { len: 0.125, go: &[
        Go { to: DUCK_DUCK_SHOOT_FIRE, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_ONFIRE, true)] },
        Go { to: JUMP, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_MOVEY, 7, 0)] },
        Go { to: LOCKED_START, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, true)] },
        Go { to: RUNNING_RUN, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 3, -1), Cond::Int(P_MOVEX, 7, 0)] },
        Go { to: DUCK_DUCK_OUT, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 3, -1)] },
        Go { to: DUCK_DUCK_IDLE, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_SHOOTING, false)] },
        Go { to: DUCK_DUCK_TURN, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_TURNING, true)] },
    ] },
    // Duck.Duck_Idle (anim_player_duck_idle)
    Clip { len: 0.5, go: &[
        Go { to: JUMP, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_MOVEY, 7, 0)] },
        Go { to: LOCKED_START, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, true)] },
        Go { to: RUNNING_RUN, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 3, -1), Cond::Int(P_MOVEX, 7, 0)] },
        Go { to: DUCK_DUCK_OUT, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 3, -1)] },
        Go { to: DUCK_DUCK_SHOOT_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_SHOOTING, true)] },
        Go { to: DUCK_DUCK_TURN, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_TURNING, true)] },
    ] },
    // Duck.Duck_In (anim_player_duck_transition_in)
    Clip { len: 0.291667, go: &[
        Go { to: JUMP, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_GROUNDED, false)] },
        Go { to: DUCK_DUCK_IDLE, exit: 1.0, offset: 0.0, conds: &[] },
        Go { to: DUCK_DUCK_IDLE, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 3, -1)] },
        Go { to: DUCK_DUCK_SHOOT_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_SHOOTING, true)] },
    ] },
    // Duck.Duck_Out (anim_player_duck_transition_out)
    Clip { len: 0.041667, go: &[
        Go { to: JUMP, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_GROUNDED, false)] },
        Go { to: IDLE, exit: 1.0, offset: 0.746526, conds: &[] },
    ] },
    // Duck.Duck_Shoot_Fire (anim_player_duck_shooting_fire)
    Clip { len: 0.125, go: &[
        Go { to: DUCK_DUCK_SHOOT_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 3, -1)] },
        Go { to: DUCK_DUCK_SHOOT_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, true)] },
        Go { to: DUCK_DUCK_SHOOT_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_MOVEY, 7, 0)] },
        Go { to: DUCK_DUCK_SHOOT_HOLD, exit: 0.0, offset: 0.0, conds: &[] },
        Go { to: DUCK_DUCK_TURN, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_TURNING, true)] },
    ] },
    // Locked.Shoot_D_Up_Hold (anim_player_shoot_diagonal_up_hold)
    Clip { len: 0.125, go: &[
        Go { to: LOCKED_SHOOT_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKX, 6, 0)] },
        Go { to: LOCKED_SHOOT_FORWARD_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 4, 1)] },
        Go { to: LOCKED_START, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, false)] },
        Go { to: LOCKED_SHOOT_D_UP_FIRE, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_ONFIRE, true)] },
        Go { to: LOCKED_LOCKED_D_UP, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_SHOOTING, false)] },
    ] },
    // Locked.Shoot_Up_Hold (anim_player_shoot_up_hold)
    Clip { len: 0.125, go: &[
        Go { to: LOCKED_SHOOT_D_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKX, 7, 0)] },
        Go { to: LOCKED_SHOOT_FORWARD_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 4, 1)] },
        Go { to: LOCKED_SHOOT_UP_FIRE, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_ONFIRE, true)] },
        Go { to: SHOOT_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, false)] },
        Go { to: LOCKED_LOCKED_UP, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_SHOOTING, false)] },
    ] },
    // Locked.Locked_D_Up (anim_player_locked_diagonal_up)
    Clip { len: 0.5, go: &[
        Go { to: LOCKED_SHOOT_D_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_SHOOTING, true)] },
        Go { to: LOCKED_LOCKED_UP, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKX, 6, 0)] },
        Go { to: LOCKED_LOCKED_FORWARD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 4, 1)] },
        Go { to: LOCKED_START, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, false)] },
    ] },
    // Locked.Locked_Down (anim_player_locked_down)
    Clip { len: 0.5, go: &[
        Go { to: DUCK_DUCK_IN, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, false)] },
        Go { to: LOCKED_SHOOT_DOWN_HOLD, exit: -1.0, offset: 0.231579, conds: &[Cond::Bit(P_SHOOTING, true)] },
        Go { to: LOCKED_LOCKED_FORWARD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 3, -1)] },
        Go { to: LOCKED_LOCKED_D_DOWN, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKX, 7, 0)] },
    ] },
    // Locked.Locked_D_Down (anim_player_locked_diagonal_down)
    Clip { len: 0.5, go: &[
        Go { to: DUCK_DUCK_SHOOT_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, false)] },
        Go { to: LOCKED_SHOOT_D_DOWN_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_SHOOTING, true)] },
        Go { to: LOCKED_LOCKED_DOWN, exit: -1.0, offset: 0.15579, conds: &[Cond::Int(P_LOOKX, 6, 0)] },
        Go { to: LOCKED_LOCKED_FORWARD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 3, -1)] },
    ] },
    // Locked.Shoot_D_Down_Hold (anim_player_shoot_diagonal_down_hold)
    Clip { len: 0.125, go: &[
        Go { to: LOCKED_SHOOT_DOWN_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKX, 6, 0)] },
        Go { to: LOCKED_SHOOT_FORWARD_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 3, -1)] },
        Go { to: LOCKED_START, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, false)] },
        Go { to: LOCKED_SHOOT_D_DOWN_FIRE, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_ONFIRE, true)] },
        Go { to: LOCKED_LOCKED_D_DOWN, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_SHOOTING, false)] },
    ] },
    // Locked.Shoot_Down_Hold (anim_player_shoot_down_hold)
    Clip { len: 0.125, go: &[
        Go { to: LOCKED_SHOOT_D_DOWN_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKX, 7, 0)] },
        Go { to: LOCKED_SHOOT_FORWARD_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 3, -1)] },
        Go { to: LOCKED_START, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, false)] },
        Go { to: LOCKED_SHOOT_DOWN_FIRE, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_ONFIRE, true)] },
        Go { to: LOCKED_LOCKED_DOWN, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_SHOOTING, false)] },
    ] },
    // Locked.Locked_Up (anim_player_locked_up)
    Clip { len: 0.5, go: &[
        Go { to: LOCKED_SHOOT_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_SHOOTING, true)] },
        Go { to: LOCKED_LOCKED_D_UP, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKX, 7, 0)] },
        Go { to: LOCKED_LOCKED_FORWARD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 4, 1)] },
        Go { to: LOOK_UP, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, false)] },
    ] },
    // Locked.Start (None)
    Clip { len: 1.0, go: &[
        Go { to: IDLE, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, false)] },
        Go { to: LOCKED_LOCKED_FORWARD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, true)] },
    ] },
    // Locked.Shoot_Forward_Hold (anim_player_shoot_forward_hold)
    Clip { len: 0.125, go: &[
        Go { to: LOCKED_SHOOT_D_DOWN_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 4, 0)] },
        Go { to: LOCKED_SHOOT_D_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 3, 0)] },
        Go { to: LOCKED_SHOOT_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 3, 0)] },
        Go { to: LOCKED_SHOOT_DOWN_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 4, 0)] },
        Go { to: LOCKED_START, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, false)] },
        Go { to: LOCKED_SHOOT_FORWARD_FIRE, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_ONFIRE, true)] },
        Go { to: LOCKED_LOCKED_FORWARD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_SHOOTING, false)] },
    ] },
    // Locked.Locked_Forward (anim_player_locked_forward)
    Clip { len: 0.5, go: &[
        Go { to: LOCKED_START, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, false)] },
        Go { to: LOCKED_SHOOT_FORWARD_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_SHOOTING, true)] },
        Go { to: LOCKED_LOCKED_D_UP, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 3, 0), Cond::Int(P_LOOKX, 7, 0)] },
        Go { to: LOCKED_LOCKED_UP, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 3, 0)] },
        Go { to: LOCKED_LOCKED_D_DOWN, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 4, 0), Cond::Int(P_LOOKX, 7, 0)] },
        Go { to: LOCKED_LOCKED_DOWN, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 4, 0)] },
    ] },
    // Locked.Shoot_D_Down_Fire (anim_player_shoot_diagonal_down_fire)
    Clip { len: 0.125, go: &[
        Go { to: LOCKED_SHOOT_D_DOWN_HOLD, exit: 0.0, offset: 0.0, conds: &[] },
        Go { to: LOCKED_SHOOT_D_DOWN_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 3, -1)] },
        Go { to: LOCKED_SHOOT_D_DOWN_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKX, 6, 0)] },
        Go { to: LOCKED_SHOOT_D_DOWN_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, false)] },
    ] },
    // Locked.Shoot_Down_Fire (anim_player_shoot_down_fire)
    Clip { len: 0.125, go: &[
        Go { to: LOCKED_SHOOT_DOWN_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 3, -1)] },
        Go { to: LOCKED_SHOOT_DOWN_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKX, 7, 0)] },
        Go { to: LOCKED_SHOOT_DOWN_HOLD, exit: 0.0, offset: 0.0, conds: &[] },
        Go { to: LOCKED_SHOOT_DOWN_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, false)] },
    ] },
    // Locked.Shoot_Forward_Fire (anim_player_shoot_forward_fire)
    Clip { len: 0.125, go: &[
        Go { to: LOCKED_SHOOT_FORWARD_HOLD, exit: 0.0, offset: 0.0, conds: &[] },
        Go { to: LOCKED_SHOOT_FORWARD_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 7, 0)] },
        Go { to: LOCKED_SHOOT_FORWARD_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, false)] },
    ] },
    // Locked.Shoot_Up_Fire (anim_player_shoot_up_fire)
    Clip { len: 0.125, go: &[
        Go { to: LOCKED_SHOOT_UP_HOLD, exit: 0.0, offset: 0.0, conds: &[] },
        Go { to: LOCKED_SHOOT_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 4, 1)] },
        Go { to: LOCKED_SHOOT_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKX, 3, 0)] },
        Go { to: LOCKED_SHOOT_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, false)] },
    ] },
    // Locked.Shoot_D_Up_Fire (anim_player_shoot_diagonal_up_fire)
    Clip { len: 0.125, go: &[
        Go { to: LOCKED_SHOOT_D_UP_HOLD, exit: 0.0, offset: 0.0, conds: &[] },
        Go { to: LOCKED_SHOOT_D_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKY, 4, 1)] },
        Go { to: LOCKED_SHOOT_D_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Int(P_LOOKX, 6, 0)] },
        Go { to: LOCKED_SHOOT_D_UP_HOLD, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_LOCKED, false)] },
    ] },
    // Ex.Forward_Ground (anim_player_ex_forward_ground)
    Clip { len: 0.625, go: &[
        Go { to: IDLE, exit: 1.0, offset: 0.0, conds: &[] },
    ] },
    // Ex.Up_Ground (anim_player_ex_up_ground)
    Clip { len: 0.625, go: &[
        Go { to: IDLE, exit: 1.0, offset: 0.0, conds: &[] },
    ] },
    // Ex.Diagonal_Up_Ground (anim_player_ex_diagonal_up_ground)
    Clip { len: 0.625, go: &[
        Go { to: IDLE, exit: 1.0, offset: 0.0, conds: &[] },
    ] },
    // Ex.Down_Ground (anim_player_ex_down_ground)
    Clip { len: 0.625, go: &[
        Go { to: IDLE, exit: 1.0, offset: 0.0, conds: &[] },
    ] },
    // Ex.Diagonal_Down_Ground (anim_player_ex_diagonal_down_ground)
    Clip { len: 0.625, go: &[
        Go { to: IDLE, exit: 1.0, offset: 0.0, conds: &[] },
    ] },
    // Ex.Forward_Air (anim_player_ex_forward_air)
    Clip { len: 0.625, go: &[
        Go { to: IDLE, exit: 1.0, offset: 0.0, conds: &[] },
    ] },
    // Ex.Up_Air (anim_player_ex_up_air)
    Clip { len: 0.625, go: &[
        Go { to: IDLE, exit: 1.0, offset: 0.0, conds: &[] },
    ] },
    // Ex.Diagonal_Up_Air (anim_player_ex_diagonal_up_air)
    Clip { len: 0.625, go: &[
        Go { to: IDLE, exit: 1.0, offset: 0.0, conds: &[] },
    ] },
    // Ex.Down_Air (anim_player_ex_down_air)
    Clip { len: 0.625, go: &[
        Go { to: IDLE, exit: 1.0, offset: 0.0, conds: &[] },
    ] },
    // Ex.Diagonal_Down_Air (anim_player_ex_diagonal_down_air)
    Clip { len: 0.625, go: &[
        Go { to: IDLE, exit: 1.0, offset: 0.0, conds: &[] },
    ] },
    // Hit.Hit_Air (anim_player_hit_air)
    Clip { len: 0.416667, go: &[
        Go { to: IDLE, exit: 0.0, offset: 0.0, conds: &[] },
    ] },
    // Dash.Air (anim_player_dash_air_pre)
    Clip { len: 0.083333, go: &[
        Go { to: DASH_AIR_LOOP, exit: 1.0, offset: 0.0, conds: &[] },
    ] },
    // Dash.Air_Loop (anim_player_dash_air)
    Clip { len: 0.25, go: &[
        Go { to: IDLE, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_DASHING, false), Cond::Bit(P_GROUNDED, true)] },
        Go { to: JUMP, exit: -1.0, offset: 0.0, conds: &[Cond::Bit(P_DASHING, false), Cond::Bit(P_GROUNDED, false)] },
        Go { to: IDLE, exit: 0.0, offset: 0.0, conds: &[Cond::Bit(P_DASHING, false)] },
    ] },
];

/// Animator.StringToHash de la ruta de cada estado (columna anim_hash de las trazas).
#[cfg(test)]
#[rustfmt::skip]
pub static HASHES: [i32; 46] = [
    1432961145, // Idle
    788460410, // Jump
    -1588715199, // Shoot_Hold
    266305350, // Look_Up
    -1424829097, // Shoot_Up_Hold
    -1690138144, // Parry
    -430299767, // Shoot_Fire
    -335097441, // Shoot_Up_Fire
    713369291, // ParryAttack
    1699158193, // Running.Run
    -2095412253, // Running.Turn_Run
    -2103023150, // Duck.Duck_Turn
    -1166967947, // Duck.Duck_Shoot_Hold
    2124597632, // Duck.Duck_Idle
    1553184005, // Duck.Duck_In
    1491569338, // Duck.Duck_Out
    -43679811, // Duck.Duck_Shoot_Fire
    -1619135549, // Locked.Shoot_D_Up_Hold
    -1353198985, // Locked.Shoot_Up_Hold
    -1847194167, // Locked.Locked_D_Up
    -399469798, // Locked.Locked_Down
    284943482, // Locked.Locked_D_Down
    -1215389656, // Locked.Shoot_D_Down_Hold
    2068769760, // Locked.Shoot_Down_Hold
    -197033179, // Locked.Locked_Up
    -1917099728, // Locked.Start
    1255569983, // Locked.Shoot_Forward_Hold
    -18313401, // Locked.Locked_Forward
    -258300704, // Locked.Shoot_D_Down_Fire
    1012592424, // Locked.Shoot_Down_Fire
    230850295, // Locked.Shoot_Forward_Fire
    -398207297, // Locked.Shoot_Up_Fire
    -664144117, // Locked.Shoot_D_Up_Fire
    931247048, // Ex.Forward_Ground
    821697907, // Ex.Up_Ground
    2038595524, // Ex.Diagonal_Up_Ground
    -1555254756, // Ex.Down_Ground
    -1418411153, // Ex.Diagonal_Down_Ground
    -103491366, // Ex.Forward_Air
    572528799, // Ex.Up_Air
    1731814764, // Ex.Diagonal_Up_Air
    -723722230, // Ex.Down_Air
    -973530388, // Ex.Diagonal_Down_Air
    1759894426, // Hit.Hit_Air
    276527570, // Dash.Air
    -1423141884, // Dash.Air_Loop
];
