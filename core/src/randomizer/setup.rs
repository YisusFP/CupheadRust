//! Pantalla previa al reto: que se sortea, la semilla (nueva o escrita a mano) y empezar. Solo la logica; el dibujo y
//! los sonidos son de cada plataforma.
use super::code::{ALPHABET, CODE_LEN, CODE_TEXT, decode, encode, symbol, text, text_index};
use super::draw::next_seed;
use super::{OPT_ALL, OPT_CHARM, OPT_SUPER, OPT_WEAPONS};
use crate::menu::MenuInput;

pub const ROW_WEAPONS: u8 = 0;
pub const ROW_SUPER: u8 = 1;
pub const ROW_CHARM: u8 = 2;
pub const ROW_SEED: u8 = 3;
pub const ROW_START: u8 = 4;
const ROWS: u8 = 5;

// Lo que paso en el cuadro.
pub const ACT_NONE: u8 = 0;
pub const ACT_MOVE: u8 = 1;
pub const ACT_CHANGE: u8 = 2;
pub const ACT_ERROR: u8 = 3; // el motivo queda en `error`
pub const ACT_START: u8 = 4;
pub const ACT_BACK: u8 = 5;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct RandoSetup {
    pub seed: u32,
    pub row: u8, // ROW_*
    pub options: u8,
    pub editing: bool, // escribiendo el codigo de otra persona
    pub pos: u8,       // posicion en `code` del simbolo que se edita
    pub error: u8,     // CodeError, o 0
    pub code: [u8; CODE_TEXT],
    pub _pad: [u8; 3],
}

const _: () = assert!(core::mem::size_of::<RandoSetup>() == 24);

fn cycle(v: u8, n: u8, forward: bool) -> u8 {
    (v + if forward { 1 } else { n - 1 }) % n
}

impl RandoSetup {
    pub fn new(entropy: u32, options: u8) -> Self {
        let mut s = RandoSetup {
            seed: next_seed(entropy),
            row: ROW_WEAPONS,
            options: options & OPT_ALL,
            editing: false,
            pos: 0,
            error: 0,
            code: [0; CODE_TEXT],
            _pad: [0; 3],
        };
        s.show_code();
        s
    }

    fn show_code(&mut self) {
        self.code = text(&encode(self.seed, self.options));
        self.error = 0;
    }

    /// Simbolo (0..CODE_LEN) que se edita. `pos` cuenta tambien el guion.
    fn symbol_index(&self) -> usize {
        (0..CODE_LEN).find(|&i| text_index(i) == self.pos as usize).unwrap_or(0)
    }

    pub fn update(&mut self, input: &MenuInput) -> u8 {
        if self.editing { self.update_editing(input) } else { self.update_rows(input) }
    }

    fn update_rows(&mut self, input: &MenuInput) -> u8 {
        if input.back {
            return ACT_BACK;
        }
        if input.up || input.down {
            self.row = cycle(self.row, ROWS, input.down);
            return ACT_MOVE;
        }
        let side = input.left || input.right;
        if !side && !input.confirm {
            return ACT_NONE;
        }
        match self.row {
            ROW_WEAPONS => self.options ^= OPT_WEAPONS,
            ROW_SUPER => self.options ^= OPT_SUPER,
            ROW_CHARM => self.options ^= OPT_CHARM,
            ROW_SEED if side => self.seed = next_seed(self.seed),
            ROW_SEED => {
                self.editing = true;
                self.pos = 0;
                return ACT_CHANGE;
            }
            ROW_START if input.confirm => return ACT_START,
            _ => return ACT_NONE,
        }
        self.show_code();
        ACT_CHANGE
    }

    fn update_editing(&mut self, input: &MenuInput) -> u8 {
        if input.back {
            self.editing = false;
            self.show_code();
            return ACT_CHANGE;
        }
        if input.confirm {
            return match decode(&self.code[..CODE_TEXT - 1]) {
                Ok((seed, options)) => {
                    (self.seed, self.options, self.editing) = (seed, options, false);
                    self.show_code();
                    ACT_CHANGE
                }
                Err(e) => {
                    self.error = e as u8;
                    ACT_ERROR
                }
            };
        }
        if input.left || input.right {
            self.pos = text_index(cycle(self.symbol_index() as u8, CODE_LEN as u8, input.right) as usize) as u8;
            return ACT_MOVE;
        }
        if input.up || input.down {
            let at = self.pos as usize;
            let v = symbol(self.code[at]).unwrap_or(0);
            self.code[at] = ALPHABET[cycle(v, ALPHABET.len() as u8, input.up) as usize];
            self.error = 0;
            return ACT_CHANGE;
        }
        ACT_NONE
    }

    /// Un caracter del teclado o del portapapeles: lo pone y avanza. Guiones y espacios se saltan.
    pub fn type_char(&mut self, ch: u8) -> u8 {
        if !self.editing || ch == b'-' || ch.is_ascii_whitespace() {
            return ACT_NONE;
        }
        let Some(v) = symbol(ch) else { return ACT_ERROR };
        self.code[self.pos as usize] = ALPHABET[v as usize];
        self.pos = text_index((self.symbol_index() + 1).min(CODE_LEN - 1)) as u8;
        self.error = 0;
        ACT_CHANGE
    }
}
