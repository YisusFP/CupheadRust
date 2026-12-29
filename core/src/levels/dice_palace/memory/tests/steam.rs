//! Las dos partidas de Steam enteras, y los numeros sueltos que se midieron en ellas.
use super::replay::{A, B, Report, Run, Steam, is_note, replay};
use super::*;

/// Las esperas de Unity acaban en el cuadro del port o en uno de los dos vecinos; con el reloj de Steam, todo lo
/// demas cae en su sitio exacto.
fn check(run: &Run, r: &Report, steam: &Steam) {
    let rows = &steam.t.rows;
    let end = r.ko.unwrap_or(rows.len());
    std::println!(
        "{}: {} cuadros, mono {:.4} px, notas {:.4} px, camara {:.2} px, clips fuera {}, avion fuera {}, reloj {:.2}, \
         dano {:?}, K.O. {:?}",
        run.id,
        r.rows,
        r.toy,
        r.notes,
        r.camera,
        r.clips,
        r.plane,
        r.clock,
        r.damage,
        r.ko
    );
    for name in ["juicio", "abre", "apunta", "castigo"] {
        let off: Vec<i32> = r.waits.iter().filter(|w| w.0 == name).map(|w| w.2).collect();
        std::println!("  {name}: {} de {} en su cuadro", off.iter().filter(|&&o| o == 0).count(), off.len());
        assert!(off.iter().all(|o| o.abs() <= 1), "{name}: {off:?}");
    }
    assert!(r.toy < 0.01 && r.notes < 0.01, "mono {} px, notas {} px", r.toy, r.notes);
    // el cuadro del K.O. y el del golpe que aturde uno menos
    assert!(r.clips <= 1 && r.plane <= 1, "clips {}, avion {}", r.clips, r.plane);
    assert!(r.camera < 1.0 && r.clock < 1.1, "camara {} px, reloj {}", r.camera, r.clock);
    assert_eq!(r.volleys, steam.volleys, "disparos");
    let started = |on: fn(&trace::Row) -> bool| -> Vec<usize> {
        (1..rows.len()).filter(|&k| on(&rows[k]) && !on(&rows[k - 1])).collect()
    };
    assert_eq!(r.parries, started(|r| r.parry), "parrys");
    let hits: Vec<usize> = (1..rows.len()).filter(|&k| rows[k].hp < rows[k - 1].hp).collect();
    let mine: Vec<usize> = r.hits.iter().copied().filter(|&k| k < end.min(rows.len())).collect();
    assert_eq!(mine, hits, "golpes al avion");
    assert_eq!(r.deaf, 0, "Steam le hizo dano con el receptor apagado aqui");
    // cada nota dura 90 cuadros, uno arriba o abajo
    assert!(r.note_rows <= 2 * r.volleys.len(), "{} filas con otro numero de notas", r.note_rows);
    // las balas del port salen con otro desvio: aciertan casi las mismas
    assert!((r.damage.0 / r.damage.1 - 1.0).abs() < 0.08, "dano {:?}", r.damage);
}

/// Con la que se calibro. El super que la acaba (pulsado en f7444) lo resuelve entero el port.
#[test]
fn the_calibration_fight_matches_steam() {
    let (Some(r), Some(steam)) = (replay(&A), Steam::load(A.id)) else { return };
    check(&A, &r, &steam);
    let theirs = steam.t.rows.iter().position(|r| r.boss <= 0.0).unwrap();
    assert!(r.ko.is_some_and(|k| k.abs_diff(theirs) <= 1), "K.O. en {:?} (Steam {theirs})", r.ko);
}

/// La otra no se uso para ajustar nada.
#[test]
fn the_other_fight_matches_steam_too() {
    let (Some(r), Some(steam)) = (replay(&B), Steam::load(B.id)) else { return };
    check(&B, &r, &steam);
    assert_eq!(r.ko, None);
}

/// En `WALLOP!` ya anda suelto: 33 cuadros de `Idle_Closed` y 32 pasos en A, 34 y 34 en B; las cartas, abajo y boca
/// abajo. El avion responde desde el primer cuadro.
#[test]
fn it_is_already_loose_at_wallop() {
    let mut s = start(DIFF_NORMAL, 4);
    let (toy, board) = (&game_ref(&s).toy, &game_ref(&s).board);
    assert_eq!((toy.clip, toy.moving, toy.touching), (anim::CLOSED, true, false));
    near(toy.t * 60.0, 33.5, 1.0, "cuadros cerrado");
    near((toy.x - 276.0).hypot(toy.y) / (530.0 * DT), 33.0, 1.5, "pasos");
    assert_eq!((board.y, board.up, board.step), (213.0, 0, board::Step::Play));
    let x = s.x;
    crate::game_update(&mut *s, &InputState { move_x: 1, ..IDLE_INPUT }, DT);
    assert!(s.x > x && s.intro_state == INTRO_STATE_FIGHT);
}

/// Las notas de Steam se van todas antes de 92 cuadros y nunca nacen de menos de seis en seis.
#[test]
fn notes_come_in_sixes() {
    for run in [&A, &B] {
        let Some(steam) = Steam::load(run.id) else { return };
        let notes: Vec<_> = steam.t.births.iter().filter(|b| is_note(&b.name)).collect();
        assert_eq!(notes.len(), props::SPREAD * steam.volleys.len());
        for b in &notes {
            let life = steam.t.shots.iter().filter(|s| s.1 == b.id && (b.frame..b.frame + 95).contains(&s.0)).count();
            assert!(life <= (notes::BURST + 22) as usize, "f{}: {life}", b.frame);
        }
    }
}

/// `_av.jsonl` de A: altura de la fila de arriba al esconderse (el mono abre en f207) y al volver (cierra en f1328).
#[test]
fn the_board_slides_like_steam() {
    let up = [(210, 214.33), (216, 234.1), (228, 338.42), (246, 605.67), (264, 879.83), (282, 1024.71), (288, 1030.0)];
    let down = [(1332, 1027.01), (1344, 957.64), (1362, 719.13), (1380, 431.21), (1398, 239.51), (1410, 213.0)];
    let mut life = BossLife::new(800.0, 1);
    let mut s = start(DIFF_NORMAL, 1);
    let mut b = game(&mut s).board;
    b.pair_up();
    let mut step = |from: usize, want: &[(usize, f32)], life: &BossLife| {
        for f in from.. {
            let Some(last) = want.last().filter(|w| f <= w.0) else { break };
            if let Some(w) = want.iter().find(|w| w.0 == f) {
                near(b.y, w.1, 1.5, "tablero");
            }
            assert!(last.0 >= f);
            b.update(life, false);
            b.step_slide(DT);
        }
    };
    step(207, &up, &life);
    life.hp = 664.0;
    step(1328, &down, &life);
}
