//! Las 18 trazas del tablero, en el orden en que se grabaron: tres visitas al palacio, la ultima hasta el K.O.
use super::board::Step;
use super::*;

/// Clip del Rey Dado segun el nombre que escribe la traza.
pub(super) fn clip_of(name: &str) -> u8 {
    let name = name.trim_start_matches("anim_dice_palace_main_king_dice_");
    match name {
        "intro" => king::INTRO,
        "idle" => king::IDLE,
        "reveal" => king::REVEAL,
        "reveal_2" => king::REVEAL_2,
        "eager_start" => king::EAGER_START,
        "eager_left" => king::EAGER_LEFT,
        "transLR" => king::TO_RIGHT,
        "eager_right" => king::EAGER_RIGHT,
        "transRL" => king::TO_LEFT,
        "eager_to_reveal" => king::EAGER_TO_REVEAL,
        "eat_screen" => king::EAT,
        "eat_end" => king::EAT_END,
        "attack_left" | "attack_right" => king::ATTACK,
        "attack_left_loop" | "attack_right_loop" => king::ATTACK_LOOP,
        "attack_left_end" | "attack_right_end" => king::ATTACK_END,
        "death" => king::DEATH,
        other => panic!("clip desconocido: {other}"),
    }
}

/// Lo que dio una visita al tablero.
struct Visit {
    state: Box<GameState>,
    /// Cuadros en los que el Rey Dado hace otra cosa.
    off: usize,
    /// Mayor diferencia al empezar un clip.
    late: usize,
    rolls: u32,
}

/// `spins`: bit `i` = la tirada `i` gira al reves. `early`: cuadros que Steam se adelanto en cada espera larga (su `deltaTime` varia y las corrutinas ganan o pierden uno).
fn visit(t: &Trace, hub: &Hub, spins: u32, early: u16) -> Visit {
    let mut s = test_state(1);
    crate::game_init_dice(&mut *s, LEVEL_KING_DICE, 1);
    crate::dice_hub_enter(&mut *s, hub);
    run_intro(&mut s);
    let clips: Vec<u8> = t.clips.iter().filter(|c| c.1 == "KingDice").map(|c| clip_of(&c.2)).collect();
    // la escena de Steam no siempre tarda lo mismo en cargar: +-2 cuadros
    let ours = game(&mut s);
    let first = t.clips.iter().find(|c| c.1 == "KingDice").unwrap().3;
    let theirs = (first - 1.0) * ours.king.length();
    assert_eq!(ours.king.clip, king::IDLE);
    near(ours.king.t - ours.king.length(), theirs, 0.034, "reloj de la escena");
    ours.king.t = theirs + ours.king.length();
    let mut v = Visit { state: s, off: 0, late: 0, rolls: 0 };
    let (mut was_paused, mut streak, mut spinning, mut step) = (false, 0, false, Step::Reveal);
    for (k, r) in t.rows.iter().enumerate() {
        let s = &mut v.state;
        let clip = game_ref(s).king.clip;
        if clip != clips[k] {
            v.off += 1;
            streak += 1;
            v.late = v.late.max(streak);
        } else {
            streak = 0;
        }
        s.invuln_timer = 1.0;
        (s.x, s.y) = r.at;
        if r.parry && !was_paused {
            let g = game(s);
            let reach = circle_box(r.at.0, r.body.1, PARRY_RADIUS, g.die.x, g.die.y, die::HALF.0, die::HALF.1);
            if !g.die.on || !reach {
                v.off = usize::MAX; // con esta tirada Steam no habria podido parrear el dado aqui
                return v;
            }
            g.die.parry();
            v.rolls += 1;
        }
        was_paused = r.paused;
        if !r.paused {
            update(s, DT);
        }
        let g = game(s);
        if g.board.step != step && matches!(g.board.step, Step::Move | Step::Heart) {
            g.board.hurry(early);
        }
        step = g.board.step;
        let spin = g.die.clip == die::SPIN;
        if spin && !spinning {
            g.die.reverse = spins & (1 << v.rolls) != 0;
        }
        spinning = spin;
        if g.battle {
            break;
        }
    }
    v
}

/// (traza, minijefe al que entro, corazon). En la ultima cae en la meta.
type Stop = (&'static str, Option<Space>, bool);

#[rustfmt::skip]
const RUNS: [&[Stop]; 3] = [
    &[
        ("20261221_235821", Some(Space::Cigar), true), ("20261221_235922", Some(Space::Rabbit), true),
        ("20261222_000025", Some(Space::Roulette), true), ("20261222_000133", Some(Space::Booze), false),
        ("20261222_000308", Some(Space::Chips), false), ("20261222_000409", Some(Space::Domino), false),
    ],
    &[
        ("20261222_000504", Some(Space::Booze), false), ("20261222_000546", Some(Space::Cigar), false),
        ("20261222_000644", Some(Space::Rabbit), false), ("20261222_000737", Some(Space::FlyingHorse), false),
        ("20261222_000829", Some(Space::EightBall), true), ("20261222_000919", Some(Space::Domino), true),
        ("20261222_001052", Some(Space::FlyingMemory), false),
    ],
    &[
        ("20261222_001337", Some(Space::Cigar), true), ("20261222_001436", Some(Space::Domino), true),
        ("20261222_001544", Some(Space::EightBall), true), ("20261222_001646", Some(Space::FlyingMemory), false),
        ("20261222_001942", None, false),
    ],
];

/// Los tiempos del Rey Dado, la cara del dado en cada parry, la ficha y los corazones llevan a la misma casilla que Steam.
#[test]
fn every_visit_to_the_board_lands_where_steam_did() {
    for run in RUNS {
        let mut hub = Hub::new(&mut 1);
        hub.hearts = [-1; 3];
        for &(name, goal, heart) in run {
            let Some(t) = trace::load(&std::format!("dicepalacemain_{name}")) else { return };
            let at = goal.map(|g| SPACES.iter().position(|s| *s == g).unwrap() as i8);
            hub.hearts[0] = if heart { at.unwrap() } else { -1 };
            hub.hp = t.rows[0].hp as u8;
            let want = goal.map_or(0, level_of);
            let tries = (0..48).map(|i| visit(&t, &hub, i % 16, (i / 16) as u16));
            let fits = |v: &Visit| next_level(&v.state) == want && game_ref(&v.state).battle == goal.is_none();
            let best = tries.filter(fits).min_by_key(|v| v.off);
            let v = best.unwrap_or_else(|| panic!("{name}: ningun giro lleva a {goal:?} desde {hub:?}"));
            std::println!(
                "{name}: {goal:?} fuera {} de {}, tarde {}, tiradas {}",
                v.off,
                t.rows.len(),
                v.late,
                v.rolls
            );
            assert!(v.late <= 3, "{name}: el Rey Dado se retrasa {} cuadros", v.late);
            if goal.is_some() {
                assert_eq!(v.state.hp, t.rows.last().unwrap().hp, "{name}: vida");
            }
            hub.leave(&v.state);
        }
    }
}
