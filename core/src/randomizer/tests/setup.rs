//! Pantalla previa.
use super::*;

fn press(set: impl Fn(&mut MenuInput)) -> MenuInput {
    let mut i: MenuInput = unsafe { core::mem::zeroed() };
    set(&mut i);
    i
}

#[test]
fn setup_screen_picks_options_seed_and_start() {
    let (up, down) = (press(|i| i.up = true), press(|i| i.down = true));
    let (right, ok, back) = (press(|i| i.right = true), press(|i| i.confirm = true), press(|i| i.back = true));
    let mut s = RandoSetup::new(5, 0);
    let first = s.seed;
    let shown = |s: &RandoSetup| decode(&s.code[..CODE_TEXT - 1]);
    assert_eq!(s.update(&press(|_| ())), ACT_NONE);
    for bit in [OPT_WEAPONS, OPT_SUPER, OPT_CHARM] {
        assert_eq!(s.update(&ok), ACT_CHANGE);
        assert!(s.options & bit != 0);
        assert_eq!(shown(&s), Ok((first, s.options)), "el codigo a la vista siempre es el del reto");
        assert_eq!(s.update(&down), ACT_MOVE);
    }
    assert_eq!((s.row, s.update(&right)), (ROW_SEED, ACT_CHANGE));
    assert!(s.seed != first && shown(&s) == Ok((s.seed, OPT_ALL)));
    s.update(&down);
    assert_eq!((s.row, s.update(&right), s.update(&ok)), (ROW_START, ACT_NONE, ACT_START));
    s.update(&down);
    assert_eq!(s.row, ROW_WEAPONS);
    s.update(&up);
    assert_eq!((s.row, s.update(&back)), (ROW_START, ACT_BACK));
}

#[test]
fn setup_screen_takes_a_code_with_the_pad_or_the_keyboard() {
    let (up, down) = (press(|i| i.up = true), press(|i| i.down = true));
    let (left, right) = (press(|i| i.left = true), press(|i| i.right = true));
    let (ok, back) = (press(|i| i.confirm = true), press(|i| i.back = true));
    let friend = text(&encode(0xBEEF_1234, OPT_SUPER));
    let open = || {
        let mut s = RandoSetup::new(77, OPT_WEAPONS);
        s.row = ROW_SEED;
        s.update(&ok);
        assert!(s.editing);
        s
    };

    // Con la cruceta: arriba hasta que coincida, y a la derecha.
    let mut s = open();
    for i in 0..CODE_LEN {
        assert_eq!(s.pos as usize, text_index(i));
        while s.code[s.pos as usize] != friend[s.pos as usize] {
            assert_eq!(s.update(&up), ACT_CHANGE);
        }
        s.update(&right);
    }
    assert_eq!(s.pos, 0, "da la vuelta");
    s.update(&left);
    assert_eq!(s.pos as usize, CODE_TEXT - 2);
    s.update(&down);
    assert_eq!((s.update(&ok), s.error, s.editing), (ACT_ERROR, CodeError::Check as u8, true));
    s.update(&up);
    assert_eq!((s.error, s.update(&ok), s.editing), (0, ACT_CHANGE, false));
    assert_eq!((s.seed, s.options, s.code), (0xBEEF_1234, OPT_SUPER, friend));

    // Pegado del portapapeles, con guion.
    let mut s = open();
    for &ch in &friend[..CODE_TEXT - 1] {
        s.type_char(ch.to_ascii_lowercase());
    }
    assert_eq!(s.type_char(b'!'), ACT_ERROR);
    assert_eq!((s.update(&ok), s.seed), (ACT_CHANGE, 0xBEEF_1234));
    assert_eq!(s.type_char(b'A'), ACT_NONE, "fuera de la edicion no se escribe");

    // Volver sin aceptar deja lo de antes.
    let mut s = open();
    let before = (s.seed, s.options, s.code);
    s.type_char(b'Z');
    s.type_char(b'Z');
    s.update(&back);
    assert_eq!((s.seed, s.options, s.code, s.editing), (before.0, before.1, before.2, false));
}
