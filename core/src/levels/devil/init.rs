// Extraido de levels/devil/mod.rs (sin cambios de logica).
use super::*;

pub fn init_devil_state(rng: &mut u32) -> DevilState {
    let spider_next = rand_bool(rng);
    let spider_offset_idx = (next_rand(rng) % (SPIDER_OFFSETS.len() as u32)) as u8;
    let pitchfork_group = (next_rand(rng) % 3) as u8;
    let group_len = if pitchfork_group == 1 { 4 } else { 3 };
    let pitchfork_idx = (next_rand(rng) % group_len) as u8;
    let bouncer_angle_idx = (next_rand(rng) % 11) as u8;
    let spinner_angle_idx = (next_rand(rng) % 11) as u8;
    let ring_angle_idx = (next_rand(rng) % 11) as u8;
    let imp_from_left = rand_bool(rng);
    let pattern_idx = (next_rand(rng) % 7) as u8;
    let plat_seq_idx = (next_rand(rng) % (PLAT_RISE_SEQ.len() as u32)) as u8;
    let chip_from_right = rand_bool(rng);
    let hand_left_turn = rand_bool(rng);
    let hand_pink_idx = (next_rand(rng) % 5) as u8;
    let hand_right_pink_idx = (next_rand(rng) % 5) as u8;
    let swoop_slot_cursor = (next_rand(rng) % 13) as u8;

    let mut plats =
        [DevilPlatform { y: 0.0, prev_y: 0.0, timer: 0.0, state_id: 0, _pad0: 0, _pad1: 0, _pad2: 0 }; MAX_DEVIL_PLATS];
    for i in 0..MAX_DEVIL_PLATS {
        plats[i].y = PLAT_BASE_Y[i];
        plats[i].prev_y = PLAT_BASE_Y[i];
    }

    DevilState {
        sfx_flags: 0,
        sfx_p3_flags: 0,
        state_timer: 0.0,
        hesitate_timer: 1.0,
        imp_timer: 3.0,
        arm_left_x: -1132.0,
        arm_right_x: 1126.0,
        arm_timer: 0.0,
        spider_x: 6.0,
        spider_y: 507.0,
        spider_timer: 0.0,
        dragon_x: -1639.0,
        dragon_y: -113.0,
        dragon_timer: 0.0,
        trident_timer: 0.0,
        ring_fire_timer: 0.0,
        firewall_left_x: -985.0,
        firewall_right_x: 1002.0,
        death_timer: 0.0,
        trans_timer: 0.0,
        cam_zoom: 1.0,
        cam_y_off: 0.0,
        plat_timer: 1.8,
        chip_timer: 2.0,
        hand_shot_timer: 3.2,
        swoop_spawn_timer: 3.5,
        swoop_atk_timer: 2.2,
        tear_timer: 2.0,
        p3_head_x: -35.0,
        p3_explo_timer: 0.0,
        imps: [DevilImp {
            x: 0.0,
            y: 0.0,
            vx: 0.0,
            vy: 0.0,
            hp: 0.0,
            hit_flash: 0.0,
            anim_time: 0.0,
            wait_timer: 0.0,
            scale: 1.0,
            active: false,
            foreground: false,
            state_id: 0,
            dir: 1,
        }; MAX_DEVIL_IMPS],
        flames: [DevilFlame {
            x: 0.0,
            y: 0.0,
            vx: 0.0,
            vy: 0.0,
            old_vx: 0.0,
            old_vy: 0.0,
            timer: 0.0,
            anim_time: 0.0,
            angle: 0.0,
            rot_speed: 0.0,
            bounce_timer: 0.0,
            active: false,
            parryable: false,
            parried_hidden: false,
            kind: 0,
            phase: 0,
            bounces_left: 0,
            order_idx: 0,
            _fpad: 0,
        }; MAX_DEVIL_FLAMES],
        plats,
        hazards: [DevilP3Hazard {
            x: 0.0,
            y: 0.0,
            vx: 0.0,
            vy: 0.0,
            origin_x: 0.0,
            origin_y: 0.0,
            timer: 0.0,
            anim_time: 0.0,
            active: false,
            parryable: false,
            kind: 0,
            sub_state: 0,
        }; MAX_DEVIL_HAZARDS],
        hands: [
            DevilHand {
                x: -1150.0,
                hand_y: hands::DEMON_TOP_Y,
                demon_y: hands::DEMON_TOP_Y,
                hp: 42.0,
                hit_flash: 0.0,
                timer: 0.0,
                anim_time: 0.0,
                state_id: 0,
                hand_anim: P3_HAND_LOOP,
                demon_anim: P3_FAT_IDLE,
                dir_up: false,
            },
            DevilHand {
                x: 1150.0,
                hand_y: hands::DEMON_TOP_Y,
                demon_y: hands::DEMON_TOP_Y,
                hp: 42.0,
                hit_flash: 0.0,
                timer: 0.0,
                anim_time: 0.0,
                state_id: 0,
                hand_anim: P3_HAND_LOOP,
                demon_anim: P3_FAT_IDLE,
                dir_up: false,
            },
        ],
        swoopers: [DevilSwooper {
            x: 0.0,
            y: 0.0,
            vx: 0.0,
            vy: 0.0,
            hp: 3.5,
            hit_flash: 0.0,
            anim_time: 0.0,
            active: false,
            state_id: 0,
            slot_idx: 0,
            facing_right: false,
        }; MAX_DEVIL_SWOOPERS],
        boss_state: DEVIL_STATE_INTRO,
        sub_phase: 0,
        body_anim: ANIM_INTRO_WAIT,
        pattern_idx,
        spider_next,
        spider_offset_idx,
        spider_attacks_left: 0,
        spider_anim: ANIM_SPIDER_FALL,
        spider_active: false,
        arm_state: 0,
        arm_anim: ANIM_ARM_START,
        dragon_left: true,
        dragon_state: 0,
        pitchfork_group,
        pitchfork_idx,
        bouncer_angle_idx,
        spinner_angle_idx,
        ring_angle_idx,
        ring_next_order: 0,
        trident_parts_on: false,
        imp_from_left,
        hole_open: false,
        go_sign_on: false,
        plunging_hole: false,
        underground: false,
        bgm_p3_started: false,
        grounded_plat: -1,
        plat_seq_idx,
        chip_plat_idx: if chip_from_right { 4 } else { 0 },
        chip_from_right,
        p3_pattern_idx: 0,
        p3_head_anim: P3_HEAD_IDLE,
        bomb_on_left: true,
        hand_left_turn,
        hand_pink_idx,
        swoop_slot_cursor,
        tear_left_next: true,
        whince_active: false,
        _dpad0: hand_right_pink_idx,
        _dpad1: 0,
    }
}
