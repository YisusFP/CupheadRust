// Sonidos de Ribby & Croaks contra FrogsLevel*.cs y las capturas de Steam (_av.jsonl).
use super::*;
use crate::levels::frogs::*;
use core::mem::MaybeUninit;

fn fresh(seed: u32) -> GameState {
    let mut s = MaybeUninit::<GameState>::uninit();
    game_init_frogs(s.as_mut_ptr(), seed);
    let mut s = unsafe { s.assume_init() };
    s.intro_state = INTRO_STATE_FIGHT;
    s.intro_timer = 0.0;
    s
}

/// Tras el golpe final: suma lo que suena en los cuadros siguientes (la pausa del K.O. dura 68 cuadros).
fn after_ko(s: &mut GameState) -> (u32, u32) {
    (0..90).map(|_| tick(s)).fold((0, 0), |a, b| (a.0 | b.0, a.1 | b.1))
}

/// Avanza un cuadro y devuelve (one-shots, bucles) de la vista.
fn tick(s: &mut GameState) -> (u32, u32) {
    game_update(s, &empty_input(), 1.0 / 60.0);
    let mut v = MaybeUninit::<FrogsView>::uninit();
    assert_eq!(frogs_view(s, v.as_mut_ptr()), 1);
    let v = unsafe { v.assume_init() };
    (v.sfx, v.loops)
}

fn morphed(s: &mut GameState) {
    let g = game(s);
    g.sim.state = State::Morph;
    g.sim.final_form = true;
    g.sim.short.hidden = true;
    g.sim.tall_hidden = true;
    g.sim.morph_stage = 3;
    g.sim.morphed.enable(false, &mut 7, 1);
}

#[test]
fn morphed_death_plays_only_the_machine_death_loop() {
    // FrogsLevelShort.cs:356 y FrogsLevelTall.cs:318 se desuscriben de OnBossDeath al transformarse;
    // Steam 232809 f5658 y 002504 f6905: solo "+L:level_frogs_morphed_death_loop".
    let mut s = fresh(9);
    morphed(&mut s);
    tick(&mut s);
    {
        let g = game(&mut s);
        g.sim.hp = 3.0;
        g.sim.morphed.damageable = true;
    }
    let b = morph_box();
    assert!(circle_hits(&mut s, b.0, b.1, 10.0));
    apply_damage(&mut s, 5.0);
    assert!(s.level_won);
    let (one, lp) = after_ko(&mut s);
    assert_eq!(one & (FSFX_SHORT_DEATH | FSFX_TALL_DEATH), 0);
    assert_eq!(lp & FLOOP_SHORT_DEATH, 0);
    assert_ne!(lp & FLOOP_MORPH_DEATH, 0);
}

#[test]
fn frogs_death_before_morph_plays_both_deaths() {
    // Simple muere en Roll: OnBossDeath de la baja (short_death + bucle) y de la alta (tall_death).
    let mut s = fresh(9);
    game(&mut s).sim.hp = 3.0;
    let sb = short_box(game_ref(&s));
    assert!(circle_hits(&mut s, sb.0, sb.1, 10.0));
    apply_damage(&mut s, 5.0);
    let (one, lp) = after_ko(&mut s);
    assert_eq!(one & (FSFX_SHORT_DEATH | FSFX_TALL_DEATH), FSFX_SHORT_DEATH | FSFX_TALL_DEATH);
    assert_eq!(lp & (FLOOP_SHORT_DEATH | FLOOP_MORPH_DEATH), FLOOP_SHORT_DEATH);
}

#[test]
fn machine_open_sounds_twice_and_arm_up_never() {
    // loop_cr: Play("level_frogs_morphed_open") al habilitarse y otra vez con Play("Open") tras
    // WaitForSeconds(1) (Steam 232809: 3483 y 3543). arm_up no tiene llamada ni evento de animacion.
    let mut s = fresh(4);
    for _ in 0..600 {
        let (one, _) = tick(&mut s);
        assert_eq!(one & FSFX_OPEN, 0, "la maquina cerrada no suena al empezar");
    }
    morphed(&mut s);
    let mut opens = Vec::new();
    for f in 0..900 {
        let (one, _) = tick(&mut s);
        assert_eq!(one & FSFX_ARM_UP, 0);
        if one & FSFX_OPEN != 0 {
            opens.push(f);
        }
        if f == 200 {
            game(&mut s).sim.morphed.parry_switch(); // la palanca: Arm_Up sin sonido
        }
    }
    assert_eq!(opens.len(), 2, "{opens:?}");
    assert!((59..=62).contains(&(opens[1] - opens[0])), "{opens:?}");
}

#[test]
fn touching_the_machine_plays_clap_shock() {
    // FrogsLevelMorphed.OnCollisionPlayer: AudioManager.Play("level_frogs_short_clap_shock")
    let mut s = fresh(4);
    morphed(&mut s);
    tick(&mut s);
    let b = morph_box();
    assert!(hits_player(&mut s, b.0, b.1, 10.0, 10.0));
    let (one, _) = tick(&mut s);
    assert_ne!(one & FSFX_CLAP_SHOCK, 0);
}

#[test]
fn ko_pause_does_not_repeat_the_last_one_shots() {
    // win_cr pausa el audio (AudioListener.pause): los one-shots del cuadro del golpe suenan una sola vez.
    let mut s = fresh(9);
    game(&mut s).sim.hp = 3.0;
    tick(&mut s);
    game(&mut s).sfx = FSFX_FIREBALL; // un disparo en el mismo cuadro del golpe final
    let sb = short_box(game_ref(&s));
    assert!(circle_hits(&mut s, sb.0, sb.1, 10.0));
    apply_damage(&mut s, 5.0);
    let mut fired = 0;
    for _ in 0..90 {
        let (one, lp) = tick(&mut s);
        fired += (one & FSFX_FIREBALL != 0) as u32;
        let _ = lp;
    }
    assert_eq!(fired, 0);
}

#[test]
fn loops_whose_stop_lives_in_a_stopped_coroutine_keep_playing_after_death() {
    // Steam 232649 f3274: el K.O. llega con ragefist y fan sonando y no hay Stop.
    let mut s = fresh(9);
    game(&mut s).sim.hp = 3.0;
    tick(&mut s);
    game(&mut s).loops = FLOOP_RAGE | FLOOP_FAN | FLOOP_FLAME;
    let sb = short_box(game_ref(&s));
    assert!(circle_hits(&mut s, sb.0, sb.1, 10.0));
    apply_damage(&mut s, 5.0);
    after_ko(&mut s);
    let (_, lp) = tick(&mut s); // ya sin pausa
    assert_eq!(lp & (FLOOP_RAGE | FLOOP_FAN | FLOOP_FLAME), FLOOP_RAGE | FLOOP_FAN);
}
