//! El palacio entero por la FFI, como lo hara la plataforma: tablero, minijefe, tablero... hasta el K.O. del Rey Dado.
use super::super::boss::test_state;
use super::*;
use std::boxed::Box;
use std::vec::Vec;

const DT: f32 = 1.0 / 60.0;
/// `CourtView::die`: gira y se puede parrear.
const DIE_SPINS: u8 = 1;
const IDLE: InputState = unsafe { core::mem::zeroed() };

/// Nivel nuevo con lo que se trae del anterior.
fn open(level: u8, difficulty: u8, hub: &Hub, seed: u32) -> Box<GameState> {
    let mut s = test_state(seed);
    assert_eq!(crate::game_init_dice(&mut *s, level, seed), 1, "nivel {level}");
    crate::game_set_difficulty(&mut *s, difficulty);
    crate::dice_hub_enter(&mut *s, hub);
    s
}

/// Salta bajo el dado y lo parrea cuando ensena `face`, hasta que toque un minijefe o empiece la pelea.
pub(crate) fn play_board(s: &mut GameState, face: u8) {
    let mut held = false;
    for _ in 0..60 * 400 {
        if crate::dice_hub_next(s) != 0 || court::CourtView::of(s).battle {
            return;
        }
        s.invuln_timer = 1.0;
        let v = court::CourtView::of(s);
        let mut input = IDLE;
        let dx = v.die_x - s.x;
        input.move_x = if dx.abs() < 12.0 { 0 } else { dx.signum() as i8 };
        let near = (s.x - v.die_x).abs() < 40.0;
        let reach = (s.y + 60.0 - v.die_y).abs() < 70.0;
        let press = v.die == DIE_SPINS && near && (s.grounded || (reach && v.die_face == face)) && !held;
        (input.jump_pressed, input.jump_held) = (press, press);
        held = press;
        crate::game_update(s, &input, DT);
    }
    panic!("el tablero no avanza: rey {:?}", court::CourtView::of(s));
}

/// Deja correr la pelea y le quita vida al jefe por el mismo enganche que las balas.
pub(crate) fn beat(s: &mut GameState, hp: i32) {
    let level = s.level_id;
    for _ in 0..6000 {
        s.invuln_timer = 1.0;
        if s.level_won {
            return;
        }
        crate::game_update(s, &IDLE, DT);
        match level {
            LEVEL_DICE_HORSE => horse::set_plane_health(s, hp), // el avion no mira `invuln_timer`
            LEVEL_DICE_MEMORY => memory::set_plane_health(s, hp),
            _ => {}
        }
        if s.intro_state == INTRO_STATE_FIGHT {
            if level == LEVEL_DICE_MEMORY {
                memory::open_up(s);
            }
            (crate::levels::hooks(level).unwrap().apply_damage)(s, 4.0);
        }
    }
    panic!("nivel {level}: no muere (vida del jugador {hp})");
}

fn walk(difficulty: u8, seed: u32) -> (Vec<u8>, u32) {
    let mut hub = Hub::new(&mut 1);
    crate::dice_hub_reset(&mut hub, seed);
    let mut visited = Vec::new();
    for turn in 0..40 {
        let mut s = open(LEVEL_KING_DICE, difficulty, &hub, seed.wrapping_mul(31).wrapping_add(turn));
        let hp_in = s.hp;
        play_board(&mut s, 1 + ((seed + turn * seed) % 3) as u8);
        if court::CourtView::of(&s).battle {
            beat(&mut s, hp_in);
            return (visited, turn);
        }
        let level = crate::dice_hub_next(&*s);
        crate::dice_hub_leave(&*s, &mut hub);
        assert!(!visited.contains(&level), "semilla {seed}: repite {level}");
        visited.push(level);
        let hp = hub.hp as i32;
        let mut m = open(level, difficulty, &hub, seed + turn);
        assert_eq!((m.hp, m.super_meter), (hp, hub.super_meter), "nivel {level}: vida y cartas al entrar");
        beat(&mut m, hp);
        assert_eq!(m.hp, hp, "nivel {level}: la vida se pierde en el camino");
        crate::dice_hub_leave(&*m, &mut hub);
        assert_eq!(hub.hp as i32, hp, "nivel {level}: vida al salir");
    }
    panic!("semilla {seed}: no llega a la meta {hub:?}");
}

#[test]
fn the_whole_palace_can_be_played_from_the_door_to_the_knockout() {
    let mut seen = [false; 256];
    for difficulty in 0..3 {
        for seed in 1..=6 {
            let (visited, turns) = walk(difficulty, seed);
            std::println!("dif {difficulty} semilla {seed}: {visited:?} en {turns}");
            visited.iter().for_each(|&l| seen[l as usize] = true);
        }
    }
    assert!((LEVEL_DICE_BOOZE..=LEVEL_DICE_ROULETTE).all(|l| seen[l as usize]), "algun minijefe no salio");
}
