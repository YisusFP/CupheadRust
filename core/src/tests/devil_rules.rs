// The Devil: reglas de cola de fases, esbirros, plataformas y contacto
// Extraido de tests/devil.rs (sin cambios).
use super::*;
use core::mem::MaybeUninit;

#[test]
fn devil_queues_phase_changes_during_windup_and_finishes_the_active_attack() {
    use crate::levels::devil::*;
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    game_init_devil(&mut s, 42);
    s.devil.boss_state = DEVIL_STATE_CLAP;
    s.devil.body_anim = ANIM_RAM_START;
    s.enemy.hp = DEVIL_P1_END_HP + 1.0;

    apply_devil_boss_damage(&mut s, 5.0);
    update_ai(&mut s, dt);
    assert_eq!(s.devil.boss_state, DEVIL_STATE_CLAP);
    assert_eq!(s.devil.body_anim, ANIM_RAM_START);
    assert_eq!(s.enemy.hp, DEVIL_P1_END_HP - 4.0);
    let mut clapped = false;
    for _i in 0..420 {
        s.devil.sfx_flags = 0;
        update_ai(&mut s, dt);
        clapped |= s.devil.sfx_flags & DEVIL_SFX_RAM_CLAP != 0;
        if s.devil.boss_state == DEVIL_STATE_END_P1 {
            break;
        }
    }
    assert!(clapped);
    assert_eq!(s.devil.boss_state, DEVIL_STATE_END_P1);
    assert_eq!(s.devil.arm_state, 0);
}

#[test]
fn devil_finishes_the_eye_attack_and_the_active_platform_before_advancing() {
    use crate::levels::devil::*;
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    game_init_devil(&mut s, 42);
    s.devil.underground = true;
    s.devil.boss_state = DEVIL_STATE_P2_GIANT;
    s.devil.sub_phase = 1;
    s.devil.p3_head_anim = P3_HEAD_BOMB_L;
    s.devil.bomb_on_left = true;
    s.devil.state_timer = 1.4;
    s.devil.hesitate_timer = 1.9;
    s.devil.plats[0].state_id = 1;
    s.devil.plat_timer = 0.0;
    s.devil.chip_timer = 60.0;
    s.enemy.hp = DEVIL_P2_END_HP + 1.0;

    // The burst crosses two thresholds; the next phase still has to play its entry.
    apply_devil_boss_damage(&mut s, DEVIL_P2_END_HP);
    for _ in 0..15 {
        step_devil_platforms(&mut s, dt);
        update_ai(&mut s, dt);
    }
    assert_eq!(s.devil.boss_state, DEVIL_STATE_P2_GIANT);
    assert!(s.devil.hazards.iter().any(|h| h.active && h.kind == HAZ_BOMB));
    assert!(s.devil.plats[1..].iter().all(|p| p.state_id == 0));
    for _ in 0..105 {
        step_devil_platforms(&mut s, dt);
        update_ai(&mut s, dt);
    }
    assert_eq!(s.devil.boss_state, DEVIL_STATE_P2_GIANT);
    assert_eq!(s.devil.sub_phase, 0);
    for _ in 0..200 {
        // la plataforma activa tarda 1.435 s en subir, 1 s arriba y 1.435 s en bajar
        step_devil_platforms(&mut s, dt);
        update_ai(&mut s, dt);
        if s.devil.boss_state == DEVIL_STATE_P3_HANDS {
            break;
        }
    }
    assert_eq!(s.devil.boss_state, DEVIL_STATE_P3_HANDS);
    assert_eq!(s.devil.p3_head_anim, P3_HEAD_TRANS_A);
}

#[test]
fn devil_waits_for_the_minion_already_firing_and_blocks_new_attacks() {
    use crate::levels::devil::*;
    let dt = 1.0 / 60.0;
    let mut s = fresh_state(42);
    game_init_devil(&mut s, 42);
    s.devil.underground = true;
    s.devil.boss_state = DEVIL_STATE_P3_HANDS;
    s.devil.p3_head_anim = P3_HEAD_GRIMACE;
    s.devil.hands[0].state_id = 3;
    s.devil.hands[0].demon_anim = P3_FAT_ATK;
    s.devil.hands[1].state_id = 5;
    s.devil.hands[1].timer = 0.0;
    s.devil.swoop_spawn_timer = 0.0;
    s.devil.chip_timer = 60.0;
    s.enemy.hp = DEVIL_P3_END_HP + 1.0;

    // Unity StartTears / tears_cr: al cruzar 190 HP en Grimace Idle y con plataformas listas,
    // pasa a Fase 4 (OnTransB), hunde manos activas y limpia swoopers; en 0 HP Death() gana de inmediato.
    apply_devil_boss_damage(&mut s, 5.0);
    update_ai(&mut s, dt);
    assert_eq!(s.devil.boss_state, DEVIL_STATE_P4_TEARS);
    assert_eq!(s.devil.p3_head_anim, P3_HEAD_TRANS_B);
    assert_eq!(s.devil.hands[0].state_id, 4);
    assert_eq!(s.devil.hands[1].state_id, 0);
    assert!(s.devil.swoopers.iter().all(|sw| !sw.active));

    apply_devil_boss_damage(&mut s, DEVIL_P3_END_HP);
    update_ai(&mut s, dt);
    assert!(s.level_won);
}

#[test]
fn devil_imp_only_takes_peashots_that_touch_its_collider_in_the_arena() {
    use crate::levels::devil::{check_devil_minion_peashot, imp_hurtbox};

    let mut state = fresh_state(71);
    state.level_id = LEVEL_DEVIL;
    let imp = &mut state.devil.imps[0];
    imp.active = true;
    imp.hp = 4.5;
    imp.dir = 1;
    let (x, y, hw, hh) = imp_hurtbox(imp);
    assert!(!check_devil_minion_peashot(&mut state, x, y));

    state.devil.imps[0].foreground = true;
    assert!(!check_devil_minion_peashot(&mut state, x + hw + 4.5, y + hh + 4.5));
    assert!(check_devil_minion_peashot(&mut state, x + hw + 4.5, y));
    assert_eq!(state.devil.imps[0].hp, 0.5);
}

#[test]
fn devil_spider_floor_collision_starts_on_the_visible_impact_frame() {
    use crate::levels::devil::*;

    let mut uninit = MaybeUninit::<GameState>::uninit();
    game_init_devil(uninit.as_mut_ptr(), 75);
    let mut state = unsafe { uninit.assume_init() };
    let dt = 1.0 / 60.0;
    state.intro_state = INTRO_STATE_FIGHT;
    state.devil.boss_state = DEVIL_STATE_SPIDER;
    state.devil.body_anim = ANIM_SPIDER_LOOP;
    state.devil.sub_phase = 2;
    state.devil.spider_active = true;
    state.devil.spider_anim = ANIM_SPIDER_FALL;
    state.devil.spider_x = state.x;
    state.devil.spider_y = -13.0;
    state.devil.spider_timer = 520.0 / 805.0 - dt * 0.5;

    game_update(&mut state, &empty_input(), dt);
    assert_eq!(state.devil.spider_anim, ANIM_SPIDER_SPLAT);
    assert_eq!(state.devil.spider_timer, 0.0);
    assert_eq!(state.hp, 3);

    // fall_splat: el CircleCollider2D baja de y-37 a y-258 en 0.083 s (apagado despues) y entonces se
    // enciende la caja del suelo; el dano empieza en cuanto el circulo alcanza a Cuphead, no antes del impacto.
    let mut bounds = [0.0; 4];
    assert_eq!(unsafe { devil_debug_spider_collider(&state, &mut bounds) }, 1);
    for _ in 0..15 {
        game_update(&mut state, &empty_input(), dt);
        if state.hp < 3 {
            break;
        }
    }
    assert_eq!(state.hp, 2);
    assert!(state.devil.spider_timer < 0.25, "el golpe llega durante el impacto");
    while state.devil.spider_timer < 0.10 {
        game_update(&mut state, &empty_input(), dt);
    }
    assert_eq!(unsafe { devil_debug_spider_collider(&state, &mut bounds) }, 2);
    assert!(devil_boss_hit_circle(state.devil.spider_x, -273.0, PEASHOT_RADIUS, &state));
}

#[test]
fn devil_minion_ex_damage_waits_between_overlapping_hits() {
    let mut state = fresh_state(72);
    let dt = 1.0 / 60.0;
    state.level_id = LEVEL_DEVIL;
    state.devil.underground = true;
    state.devil.hands[0].state_id = 3;
    state.devil.hands[0].hp = 42.0;
    state.devil.hands[0].x = 540.0;
    state.devil.hands[0].demon_y = 100.0;
    state.ex_bullets[0].active = true;
    state.ex_bullets[0].x = 540.0;
    state.ex_bullets[0].y = 75.0;

    crate::weapons::update_ex_bullets(&mut state, dt);
    let after_first_hit = state.devil.hands[0].hp;
    assert_eq!(after_first_hit, 42.0 - EX_DAMAGE);
    for _ in 0..5 {
        crate::weapons::update_ex_bullets(&mut state, dt);
        assert_eq!(state.devil.hands[0].hp, after_first_hit);
    }
    for _ in 0..2 {
        crate::weapons::update_ex_bullets(&mut state, dt);
    }
    assert_eq!(state.devil.hands[0].hp, after_first_hit - EX_DAMAGE);
}

#[test]
fn devil_sinks_a_raised_platform_without_snapping_down() {
    use crate::levels::devil::{PLAT_BASE_Y, step_devil_platforms};

    let mut state = fresh_state(42);
    let dt = 1.0 / 60.0;
    let raised_y = PLAT_BASE_Y[0] + crate::levels::devil::PLAT_RISE_H;
    state.devil.plats[0].state_id = 4;
    state.devil.plats[0].y = raised_y;
    step_devil_platforms(&mut state, dt);
    assert!((raised_y - 1.0..raised_y).contains(&state.devil.plats[0].y));
    assert_eq!(state.devil.plats[0].prev_y, raised_y);

    for _ in 0..100 {
        step_devil_platforms(&mut state, dt); // 300 px a exitSpeed 185 = 1.62 s
    }
    assert_eq!(state.devil.plats[0].state_id, 5);
    assert_eq!(state.devil.plats[0].y, PLAT_BASE_Y[0] - 300.0);
}

#[test]
fn devil_lethal_pit_preserves_ghost_animation_on_the_damage_tick() {
    use crate::levels::devil::DEVIL_STATE_P4_TEARS;

    let mut state = fresh_state(42);
    state.level_id = LEVEL_DEVIL;
    state.devil.underground = true;
    state.devil.boss_state = DEVIL_STATE_P4_TEARS;
    state.hp = 1;
    state.grounded = false;
    state.y = -582.0;
    state.y_norm = 1.0;
    game_update(&mut state, &empty_input(), 1.0 / 60.0);
    assert_eq!(state.hp, 0);
    assert_eq!(state.anim_id, 41);
    assert_ne!(state.sfx_flags & SFX_PLAYER_DEATH, 0);
}

#[test]
fn devil_bomb_contact_grows_then_ends_before_the_outro_disappears() {
    use crate::levels::devil::*;
    let mut state = fresh_state(81);
    state.level_id = LEVEL_DEVIL;
    state.devil.underground = true;
    state.devil.boss_state = DEVIL_STATE_P2_GIANT;
    state.devil.chip_timer = 30.0;
    state.devil.hesitate_timer = 30.0;
    state.devil.hazards[0].active = true;
    state.devil.hazards[0].kind = HAZ_BOMB_EXPLO;
    let dt = 1.0 / 60.0;

    assert!(check_devil_hazards_hit_player(&state, 150.0, 0.0, 10.0, 10.0));
    assert!(!check_devil_hazards_hit_player(&state, 425.0, 0.0, 10.0, 10.0));
    for _ in 0..5 {
        update_ai(&mut state, dt);
    }
    assert!(check_devil_hazards_hit_player(&state, 425.0, 0.0, 10.0, 10.0));

    for _ in 0..120 {
        update_ai(&mut state, dt);
        if state.devil.hazards[0].sub_state == 2 {
            break;
        }
    }
    assert_eq!(state.devil.hazards[0].sub_state, 2);
    assert!(check_devil_hazards_hit_player(&state, 0.0, 0.0, 10.0, 10.0));
    for _ in 0..6 {
        update_ai(&mut state, dt);
    }
    assert!(state.devil.hazards[0].active);
    assert!(!check_devil_hazards_hit_player(&state, 0.0, 0.0, 10.0, 10.0));
}

#[test]
fn devil_underground_contact_is_independent_of_vulnerability() {
    use crate::levels::devil::*;
    let mut state = fresh_state(82);
    state.level_id = LEVEL_DEVIL;
    state.devil.underground = true;
    state.devil.boss_state = DEVIL_STATE_P2_GIANT;
    state.devil.p3_head_anim = P3_HEAD_IDLE;
    // La caja de la pupila sigue la animacion (clip idle): daña a los disparos, nunca al jugador.
    let mut eye = [0.0; 4];
    assert!(unsafe { devil_debug_giant_box(&state, 0, &mut eye) });
    assert!(devil_boss_hit_circle(eye[0], eye[1], PEASHOT_RADIUS, &state));
    assert!(!check_devil_hazards_hit_player(&state, eye[0], eye[1], 10.0, 10.0));

    let h = &mut state.devil.hazards[0];
    h.active = true;
    h.kind = HAZ_CHIP_PIECE;
    assert!(!check_devil_hazards_hit_player(&state, 0.0, 0.0, 10.0, 10.0));
    state.devil.hazards[0].kind = HAZ_CHIP;
    assert!(check_devil_hazards_hit_player(&state, 0.0, -65.0, 10.0, 10.0));
    state.devil.hazards[0].kind = HAZ_AXE;
    assert!(check_devil_hazards_hit_player(&state, 0.0, 0.0, 10.0, 10.0));
    state.devil.hazards[0].active = false;

    state.devil.boss_state = DEVIL_STATE_P3_HANDS;
    state.devil.hands[0].state_id = 4;
    assert!(!check_devil_minion_peashot(&mut state, 0.0, -25.0));
    assert!(check_devil_hazards_hit_player(&state, 0.0, -25.0, 10.0, 10.0));
    state.devil.hands[0].state_id = 5;
    assert!(!check_devil_hazards_hit_player(&state, 0.0, -25.0, 10.0, 10.0));

    state.devil.swoopers[0].active = true;
    state.devil.swoopers[0].state_id = 1;
    assert!(!check_devil_hazards_hit_player(&state, 0.0, 0.0, 10.0, 10.0));
    state.devil.swoopers[0].state_id = 2;
    assert!(check_devil_hazards_hit_player(&state, 0.0, 0.0, 10.0, 10.0));
    state.devil.swoopers[0].active = false;

    state.devil.hazards[0].active = true;
    state.devil.hazards[0].kind = HAZ_TEAR;
    state.devil.hazards[0].parryable = true;
    state.devil.boss_state = DEVIL_STATE_P4_TEARS;
    assert!(check_devil_hazards_hit_player(&state, 0.0, -13.0, 10.0, 10.0));
    state.x = 0.0;
    state.parry_timer = 0.15;
    assert!(!check_devil_hazards_hit_player(&state, 0.0, -13.0, 10.0, 10.0));
    assert!(check_devil_parry(&mut state, -13.0));
    assert!(!state.devil.hazards[0].active);

    state.devil.hazards[0].active = true;
    state.devil.boss_state = DEVIL_STATE_P2_TRANS;
    assert!(!check_devil_hazards_hit_player(&state, 0.0, -13.0, 10.0, 10.0));
    state.devil.boss_state = DEVIL_STATE_P4_TEARS;
    state.level_won = true;
    assert!(!check_devil_hazards_hit_player(&state, 0.0, -13.0, 10.0, 10.0));
}

#[test]
fn devil_underground_has_no_invisible_floor_for_loadout_shots() {
    use crate::weapons::{
        self,
        loadout::{ws, ws_ref},
    };
    const DT: f32 = 1.0 / 60.0;
    let mut state = fresh_state(83);
    state.level_id = LEVEL_DEVIL;
    state.devil.underground = true;
    state.devil.boss_state = crate::levels::devil::DEVIL_STATE_P2_GIANT;
    state.devil.cam_zoom = 0.811;
    state.intro_state = INTRO_STATE_FIGHT;
    state.weapon_primary = WEAPON_SPREAD;
    state.x = 0.0;
    state.y = -320.0;
    state.facing = 1;
    state.aim_x = 1;
    state.aim_y = 0;
    state.grounded = true;
    weapons::update_loadout(&mut state, DT);
    ws(&mut state).fire_ready = true;
    ws(&mut state).firing_latched = true;
    let mut input = empty_input();
    input.shoot_held = true;
    weapons::try_shoot(&mut state, &input, DT);
    let initial = ws_ref(&state).pool.shots.iter().filter(|s| s.active).count();
    assert!(initial > 0, "Spread should spawn active shots");
    for _ in 0..3 {
        weapons::update_player_bullets(&mut state, DT);
    }
    let alive = ws_ref(&state).pool.shots.iter().filter(|s| s.active).count();
    assert_eq!(alive, initial, "loadout shots must not die on an invisible GROUND_Y=-250 floor underground");
}
