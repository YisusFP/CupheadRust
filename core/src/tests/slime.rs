// Ruse of an Ooze (Goopy Le Grande).
use super::*;
use core::mem::MaybeUninit;

// ---------------------------------------------------------------------------
// 'Ruse of an Ooze' (Goopy Le Grande) — scene_level_slime.unity
// ---------------------------------------------------------------------------
use crate::levels::slime::*;

fn fresh_slime_state(seed: u32) -> GameState {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_slime(s.as_mut_ptr(), seed);
    let mut s = unsafe { s.assume_init() };
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s
}

fn step_slime(s: &mut GameState, frames: usize) {
    let inp = empty_input();
    for _ in 0..frames {
        game_update(s, &inp, 1.0 / 60.0);
    }
}

#[test]
fn slime_level_initial_state() {
    let s = fresh_slime_state(7);
    assert_eq!(s.level_id, LEVEL_SLIME);
    assert_eq!(s.ground_y, SLIME_GROUND_Y);
    assert_eq!(s.enemy.hp, 1200.0); // LevelProperties.Slime Normal
    assert_eq!(s.slime.mode, MODE_SMALL);
    assert_eq!(s.slime.sub, SUB_INTRO);
    assert_eq!(s.slime.anim, A_SMALL_INTRO);
    assert_eq!(s.slime.jumps_before_punch, 3);
    // SlimeLevelTombstone.StartIntro y move_cr hacen los sorteos, no LevelInit.
    assert_eq!(s.rng, 7);
    assert_eq!(s.slime.tomb_attack_delay, 0.0);
    let mut state = s;
    let mut tomb = state.slime;
    tombstone::start_intro(&mut state, &mut tomb);
    assert!(tomb.tomb_offset_idx < 6);
    assert_eq!(tomb.tomb_attack_delay, 0.0);
    tombstone::start_move(&mut state, &mut tomb, 0.0);
    assert!(tomb.tomb_attack_delay > 2.0 && tomb.tomb_attack_delay <= 4.0);
}

#[test]
fn slime_jumps_after_the_hat_tip_intro() {
    let mut s = fresh_slime_state(11);
    // anim_level_slime_small_slime_intro dura 3.2083s y arranca INTRO_ANIM_LEAD (0.65 s) antes de las
    // tarjetas (Steam: en Level.Started ya esta en Intro_Loop): aun quedan 2.56 s de Intro
    step_slime(&mut s, 60 * 2);
    assert_eq!(s.slime.sub, SUB_INTRO);
    assert_eq!(s.slime.anim, A_SMALL_INTRO);
    // tras Intro_Loop (exitTime, 0.4167 s) arranca el ciclo de saltos (squish en el suelo)
    step_slime(&mut s, 60);
    assert_ne!(s.slime.sub, SUB_INTRO);
    // en algun momento deja el suelo
    let mut left_ground = false;
    for _ in 0..(60 * 4) {
        step_slime(&mut s, 1);
        if s.slime.in_air {
            left_ground = true;
            break;
        }
    }
    assert!(left_ground, "el slime debe saltar tras la intro");
    assert!(s.enemy.y >= SLIME_GROUND_Y);
}

#[test]
fn slime_jump_apex_matches_level_properties() {
    // high jump Normal: v0 2350, g 6500 -> altura = v0^2 / (2g) = 424.8 px
    let mut s = fresh_slime_state(21);
    step_slime(&mut s, (60.0 * 3.25) as usize);
    // mide un salto completo: espera a que este en el suelo
    while s.slime.in_air {
        step_slime(&mut s, 1);
    }
    let mut start_y = 0.0f32;
    let mut peak = f32::MIN;
    for _ in 0..(60 * 8) {
        let ground_y = s.enemy.y;
        step_slime(&mut s, 1);
        if s.slime.in_air {
            if start_y == 0.0 {
                start_y = ground_y;
            }
            peak = peak.max(s.enemy.y);
        } else if start_y != 0.0 {
            break;
        }
    }
    assert!(start_y != 0.0, "no se detecto ningun salto");
    let rise = peak - start_y;
    assert!(rise > 150.0 && rise <= 430.0, "altura de salto fuera de rango: {rise}");
}

#[test]
fn slime_transforms_into_big_slime_below_76_percent() {
    let mut s = fresh_slime_state(3);
    crate::levels::slime::apply_damage(&mut s, 300.0); // hp 900 = 0.75
    assert_eq!(s.enemy.hp, 900.0);
    assert!(s.slime.wants_transform);
    for _ in 0..(60 * 30) {
        if s.slime.mode == MODE_BIG {
            break;
        }
        step_slime(&mut s, 1);
    }
    assert_eq!(s.slime.mode, MODE_BIG);
    // jumpsBeforeFirstPunch viene de LevelInit (estado Main): 3 en Regular. Steam: 3 saltos antes del puno.
    assert_eq!(s.slime.jumps_before_punch, 3);
}

#[test]
fn slime_becomes_tombstone_below_31_percent() {
    let mut s = fresh_slime_state(5);
    crate::levels::slime::apply_damage(&mut s, 300.0);
    for _ in 0..(60 * 30) {
        if s.slime.mode == MODE_BIG {
            break;
        }
        step_slime(&mut s, 1);
    }
    assert_eq!(s.slime.mode, MODE_BIG);
    crate::levels::slime::apply_damage(&mut s, 600.0); // hp 300 = 0.25
    assert!(s.slime.sub == SUB_DYING);
    for _ in 0..(60 * 12) {
        if s.slime.mode == MODE_TOMB {
            break;
        }
        step_slime(&mut s, 1);
    }
    assert_eq!(s.slime.mode, MODE_TOMB);
    assert!(s.slime.tomb_y <= 550.0);
}

#[test]
fn slime_knockout_sets_level_won() {
    // AbstractLevelProperties.DealDamage: si la vida llega a 0 se llama WinInstantly()
    // antes de mirar los umbrales. En modo pequeno el controlador no tiene estados de
    // muerte, asi que el cuerpo conserva su animacion mientras corren las explosiones.
    let mut s = fresh_slime_state(9);
    let anim_before = s.slime.anim;
    crate::levels::slime::apply_damage(&mut s, 5000.0);
    assert_eq!(s.enemy.hp, 0.0);
    assert!(s.level_won);
    assert_eq!(s.slime.mode, MODE_SMALL);
    assert_eq!(s.slime.anim, anim_before);
    assert_ne!(s.slime.sub, SUB_DYING);
    // El KO en modo grande si reproduce GroundDeath/AirDeath y despues Death_Loop.
    let mut b = fresh_slime_state(10);
    b.slime.mode = MODE_BIG;
    b.slime.sub = SUB_SQUISH;
    crate::levels::slime::apply_damage(&mut b, 5000.0);
    assert!(b.level_won);
    assert_eq!(b.slime.anim, A_BIG_DEATH_GROUND);
    // LevelEnd.win_cr pausa el juego durante la tarjeta KO (1.125s) antes de seguir.
    step_slime(&mut b, 150);
    assert_eq!(b.slime.anim, A_BIG_DEATH_LOOP);
}

#[test]
fn slime_punch_has_no_extended_hitbox() {
    // ArmCollider de scene_level_slime.unity es un BoxCollider2D 1x1 con DamageReceiverChild:
    // es hurtbox, no DamageDealer. El punetazo no extiende el dano; solo el cuerpo.
    let mut s = fresh_slime_state(13);
    s.enemy.x = 0.0;
    s.enemy.y = SLIME_GROUND_Y;
    s.slime.mode = MODE_BIG;
    s.slime.sub = SUB_PUNCH;
    s.slime.punch_damage = true;
    s.slime.facing = -1;
    assert!(!crate::levels::slime::contact_hits_player(&s, -400.0, SLIME_GROUND_Y + 60.0, 25.0, 52.5));
    assert!(crate::levels::slime::contact_hits_player(&s, 0.0, SLIME_GROUND_Y + 120.0, 25.0, 52.5));
}

#[test]
fn slime_plays_intro_loop_during_ready_cards() {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_slime(s.as_mut_ptr(), 23);
    let mut s = unsafe { s.assume_init() };
    assert_eq!(s.intro_state, INTRO_STATE_BATTLE);
    let inp = empty_input();
    // 2s de tarjetas: el Animator ya reproduce Intro (3.2083s)
    for _ in 0..(60 * 2) {
        game_update(&mut s, &inp, 1.0 / 60.0);
    }

    assert_eq!(s.intro_state, INTRO_STATE_BATTLE);
    assert_eq!(s.slime.sub, SUB_INTRO);
    assert_eq!(s.slime.anim, A_SMALL_INTRO);
    assert!(!s.slime.in_air);
    // Al terminar Intro pasa a Intro_Loop y el trigger Jump del nivel arranca el ciclo.
    for _ in 0..(60 * 2) {
        game_update(&mut s, &inp, 1.0 / 60.0);
    }
    assert_ne!(s.slime.anim, A_SMALL_INTRO);
    assert_ne!(s.slime.sub, SUB_INTRO);
    assert!(s.enemy.y >= SLIME_GROUND_Y);
}

#[test]
fn slime_intro_audio_fires_once_when_the_clip_starts() {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_slime(s.as_mut_ptr(), 29);
    let mut s = unsafe { s.assume_init() };
    let inp = empty_input();
    game_update(&mut s, &inp, 1.0 / 60.0);
    assert!(s.slime.sfx_flags & SLIME_SFX_INTRO != 0);
    game_update(&mut s, &inp, 1.0 / 60.0);
    assert!(s.slime.sfx_flags & SLIME_SFX_INTRO == 0);
}

#[test]
fn slime_question_mark_can_be_parried() {
    let mut s = fresh_slime_state(31);
    s.slime.sub = SUB_MORPH;
    s.slime.morph_timer = 3.0;
    s.slime.qmarks_on = true;
    s.slime.qmark_timer = 0.5;
    s.hit_stun_timer = 0.0;
    s.parry_timer = PARRY_DURATION;
    let (cx, cy) = crate::levels::slime::qmark_center(&s, 1);
    s.x = cx;
    let meter = s.super_meter;
    assert!(crate::levels::slime::try_parry_qmark(&mut s, cy));
    assert!(s.slime.qmark_gone & 0b0010 != 0);
    assert!(s.super_meter > meter);
    assert!(!crate::levels::slime::qmark_active(&s, 1));
}

#[test]
fn slime_question_mark_contact_does_not_damage_player() {
    let mut s = fresh_slime_state(32);
    s.slime.sub = SUB_MORPH;
    s.slime.morph_timer = 3.0;
    s.slime.qmarks_on = true;
    s.slime.qmark_timer = 0.5;
    let (cx, cy) = crate::levels::slime::qmark_center(&s, 0);
    assert!(!crate::levels::slime::contact_hits_player(&s, cx, cy, 25.0, 25.0));
}

#[test]
fn slime_tombstone_first_pass_uses_dust_start_then_landing_puff() {
    let mut s = fresh_slime_state(37);
    s.enemy.hp = 300.0;
    s.slime.mode = MODE_BIG;
    crate::levels::slime::body::begin_big_death(&mut s.slime);
    let mut saw_land_puff = false;
    for _ in 0..(60 * 10) {
        step_slime(&mut s, 1);
        if s.slime.land_puff_t > 0.0 {
            saw_land_puff = true;
        }
        // move_cr espera a Move_* (Land 1.9167 s + Move_*_Start) antes de Dust_Start y de moverse
        if s.slime.mode == MODE_TOMB && s.slime.sub == TOMB_MOVE && s.slime.anim_hold <= 0.0 {
            break;
        }
    }
    assert_eq!(s.slime.mode, MODE_TOMB);
    assert_eq!(s.slime.sub, TOMB_MOVE);
    assert!(saw_land_puff, "el aterrizaje de la lapida debe crear la nube de polvo");
    assert!(!s.slime.tomb_first_move, "el primer barrido consume Dust_Start");
}

#[test]
fn slime_body_contact_uses_scene_colliders() {
    let mut s = fresh_slime_state(17);
    s.enemy.x = 0.0;
    s.enemy.y = SLIME_GROUND_Y;
    // slime pequeno: CircleCollider2D offset (0,75) radio 80
    let (cx, cy, r) = crate::levels::slime::hurtbox_circle(&s);
    assert_eq!((cx, cy, r), (0.0, SLIME_GROUND_Y + 75.0, 80.0));
    assert!(crate::levels::slime::contact_hits_player(&s, 0.0, SLIME_GROUND_Y + 60.0, 25.0, 52.5));
    assert!(!crate::levels::slime::contact_hits_player(&s, 0.0, SLIME_GROUND_Y + 400.0, 25.0, 52.5));
}

#[test]
fn slime_tombstone_shows_fall_sprite_until_it_lands() {
    // animator_level_slime_tombstone.controller: "Fall" no tiene clip (sprite de escena slime_tomb_fall_0001);
    // Continue -> Land al terminar TweenPositionY(550, -80, 0.2). Steam av 122534: fall en f2790-2796, slam en f2802.
    let mut s = fresh_slime_state(41);
    s.enemy.hp = 300.0;
    s.slime.mode = MODE_BIG;
    crate::levels::slime::body::begin_big_death(&mut s.slime);
    for _ in 0..(60 * 10) {
        if s.slime.mode == MODE_TOMB {
            break;
        }
        step_slime(&mut s, 1);
    }
    assert_eq!(s.slime.sub, TOMB_FALL);
    assert_eq!(s.slime.anim, A_TOMB_FALL);
    let mut fall_frames = 0;
    while s.slime.sub == TOMB_FALL && !s.slime.tomb_landed {
        assert_eq!(s.slime.anim, A_TOMB_FALL, "sin Land durante la caida");
        step_slime(&mut s, 1);
        fall_frames += 1;
    }
    assert!((11..=13).contains(&fall_frames), "caida de 0.2 s: {fall_frames} cuadros");
    assert_eq!(s.slime.anim, A_TOMB_LAND);
    assert!(s.slime.anim_time < 1.0 / 30.0, "Land arranca al tocar el suelo");
}

#[test]
fn slime_anim_ids_match_generated_atlas_header() {
    // tools/pack_slime_atlas.py genera el enum SlimeAnim; los A_* del core son su contrato.
    let h = include_str!("../../../shared/slime_atlas.h");
    for (name, id) in [
        ("TOMB_LAND", A_TOMB_LAND),
        ("SLIME_SHADOW", A_SHADOW),
        ("TOMB_FALL", A_TOMB_FALL),
        ("TOMB_DUST2_START_END", A_TOMB_DUST2_START_END),
    ] {
        assert!(h.contains(&format!("    {name} = {id},")), "{name} = {id} no coincide con slime_atlas.h");
    }
}
