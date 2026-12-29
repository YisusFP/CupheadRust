//! Contrato con `shared/ffi_dice.h`: posicion y tamano de cada campo de las vistas y de `Hub`, clips, piezas y avisos de sonido.
//! El C++ comprueba los mismos numeros al compilar (`FFI_AT`); aqui se comprueba que tambien sean los de Rust.
use super::*;
use std::collections::BTreeMap;
use std::string::{String, ToString};
use std::vec::Vec;

const HEADER: &str = include_str!("../../../../shared/ffi_dice.h");

/// (campo, posicion, tamano) de cada `FFI_AT` de un struct, y los nombres de sus campos segun el struct mismo.
fn declared(name: &str) -> (Vec<(String, usize, usize)>, Vec<String>) {
    let start = std::format!("FFI_AT({name}, ");
    let checks = HEADER.lines().filter_map(|l| l.strip_prefix(&start)?.strip_suffix(");"));
    let checks = checks.map(|l| {
        let v: Vec<&str> = l.split(", ").collect();
        (v[0].to_string(), v[1].parse().unwrap(), v[2].parse().unwrap())
    });
    let body = HEADER.split(&std::format!("\nstruct {name}\n{{\n")).nth(1).unwrap_or_else(|| panic!("falta {name}"));
    let body = body.split("\n};").next().unwrap();
    let field = |l: &str| Some(l.trim().strip_suffix(';')?.split(' ').nth(1)?.split('[').next()?.to_string());
    (checks.collect(), body.lines().filter(|l| !l.trim().starts_with("//")).filter_map(field).collect())
}

fn width<T, F>(_: fn(&T) -> &F) -> usize {
    core::mem::size_of::<F>()
}

macro_rules! same_layout {
    ($t:ty, $name:literal, $($f:ident)+) => {{
        let rust = std::vec![$((
            stringify!($f).to_string(),
            core::mem::offset_of!($t, $f),
            width(|v: &$t| &v.$f),
        )),+];
        let (cpp, names) = declared($name);
        assert_eq!(cpp, rust, "{}: FFI_AT de ffi_dice.h contra Rust", $name);
        let mine: Vec<String> = rust.into_iter().map(|f| f.0).collect();
        assert_eq!(names, mine, "{}: campos del struct de C++", $name);
        let size = std::format!("static_assert(sizeof({}) == {},", $name, core::mem::size_of::<$t>());
        assert!(HEADER.contains(&size), "{}: mide {}", $name, core::mem::size_of::<$t>());
    }};
}

#[test]
fn every_field_sits_where_the_header_says() {
    same_layout!(Hub, "Hub", super_meter time safe moved turns hearts hp bonus_hp entered greeted pad);
    same_layout!(court::KingCard, "KingCard", x y t kind mirror order pink);
    same_layout!(court::CourtView, "CourtView",
        hp max_hp hit_flash king_t die_x die_y die_t marker_x marker_y marker_rot heart_t heart_x heart_y battle_t safe hearts
        king king_left die die_face die_reverse marker_moves moved battle attacking dead difficulty next cues n_cards pad cards);
    same_layout!(booze::BoozePiece, "BoozePiece", x y t hp kind state pink lit);
    same_layout!(booze::BoozeView, "BoozeView", hp max_hp hit_flash cues difficulty dead n_pieces pad pieces);
    same_layout!(chips::ChipPiece, "ChipPiece", x y turn);
    same_layout!(chips::ChipsView, "ChipsView",
        hp max_hp hit_flash scene_t t head_t hat_t body_x body_y hat_x hat_y chips cues clip head_clip hat_clip difficulty
        flipped spinning dead pad);
    same_layout!(cigar::CigarPiece, "CigarPiece", x y t kind flip pad);
    same_layout!(cigar::CigarView, "CigarView",
        hp max_hp hit_flash x y t clip flip on_right dead difficulty n_pieces cues pad pieces);
    same_layout!(domino::DominoPiece, "DominoPiece", x y t rot life kind state flip_x flip_y off pad);
    same_layout!(domino::SpikeGroup, "SpikeGroup", x melt look pad);
    same_layout!(domino::DominoView, "DominoView",
        hp max_hp hit_flash x y t floor_x floor_look floor_speed mid_t wall_x cues clip difficulty dead n_groups n_pieces pad
        groups pieces);
    same_layout!(eightball::EightBallPiece, "EightBallPiece", x y t rot kind state color flip_x);
    same_layout!(eightball::EightBallView, "EightBallView",
        hp max_hp hit_flash t cues difficulty dead clip n_pieces pad pieces);
    same_layout!(horse::HorsePiece, "HorsePiece", x y t kind state look lane);
    same_layout!(horse::HorseView, "HorseView", hp max_hp hit_flash cues difficulty dead n_pieces pad pieces plane);
    same_layout!(memory::MemoryCard, "MemoryCard", x y t face up kept pink);
    same_layout!(memory::MemoryNote, "MemoryNote", x y age on pad);
    same_layout!(memory::MemoryView, "MemoryView",
        x y t cam_x hp max_hp hit_flash cues clip crane shaking difficulty dead n_notes pad cards notes plane);
    same_layout!(rabbit::RabbitPiece, "RabbitPiece", x y t alpha angle kind state alt half);
    same_layout!(rabbit::RabbitView, "RabbitView", hp max_hp hit_flash cues difficulty dead n_pieces pad pieces);
    same_layout!(roulette::RoulettePiece, "RoulettePiece", x y t kind state offset lit);
    same_layout!(roulette::RouletteView, "RouletteView", hp max_hp hit_flash cues difficulty dead n_pieces player_down pieces);
}

/// `NOMBRE = n,` de `namespace minijefe { namespace grupo { enum .. } }`.
fn in_header(boss: &str, group: &str) -> BTreeMap<String, u32> {
    let boss = HEADER.split(&std::format!("\nnamespace dice_{boss}\n")).nth(1).unwrap().split("\n}\n").next().unwrap();
    let group = boss.split(&std::format!("    namespace {group}\n")).nth(1).unwrap_or_else(|| panic!("falta {group}"));
    let list = group.split("};").next().unwrap().lines();
    list.filter_map(|l| {
        let (name, rest) = l.trim().split_once(" = ")?;
        Some((name.to_string(), rest.split(',').next()?.parse().ok()?))
    })
    .collect()
}

/// Variantes de un `enum`, o constantes `pub const NOMBRE: u8 = n;`.
fn in_rust(code: &str, wanted: Option<&str>) -> BTreeMap<String, u32> {
    let mut last = None;
    let code = match wanted {
        Some(name) => {
            code.split(&std::format!("pub enum {name} {{\n")).nth(1).unwrap().split("\n}").next().unwrap()
        }
        None => code,
    };
    let entry = |l: &str| {
        let l = l.trim();
        if wanted.is_none() {
            let (name, value) = l.strip_prefix("pub const ")?.strip_suffix(';')?.split_once(": u8 = ")?;
            return Some((name.to_string(), value.parse().ok()?));
        }
        let l = l.strip_suffix(',').filter(|_| l.starts_with(|c: char| c.is_ascii_uppercase()))?;
        let (name, value) = match l.split_once(" = ") {
            Some((name, value)) => (name, value.parse().ok()?),
            None => (l, last.map_or(0, |n: u32| n + 1)),
        };
        last = Some(value);
        Some((name.to_string(), value))
    };
    code.lines().filter_map(entry).collect()
}

#[test]
fn clips_pieces_and_cues_have_the_same_numbers() {
    macro_rules! source {
        ($f:literal) => {
            include_str!($f)
        };
    }
    let cues = [
        ("rey", source!("court/mod.rs")),
        ("booze", source!("booze/mod.rs")),
        ("chips", source!("chips/mod.rs")),
        ("cigar", source!("cigar/mod.rs")),
        ("domino", source!("domino/mod.rs")),
        ("eightball", source!("eightball/mod.rs")),
        ("horse", source!("horse/mod.rs")),
        ("memory", source!("memory/mod.rs")),
        ("rabbit", source!("rabbit/mod.rs")),
        ("roulette", source!("roulette/mod.rs")),
    ];
    for (boss, code) in cues {
        assert_eq!(in_header(boss, "cue"), in_rust(code, Some("Cue")), "{boss}: avisos de sonido");
    }
    let pieces = [
        ("booze", source!("booze/view.rs")),
        ("cigar", source!("cigar/view.rs")),
        ("domino", source!("domino/view.rs")),
        ("eightball", source!("eightball/view.rs")),
        ("horse", source!("horse/view.rs")),
        ("rabbit", source!("rabbit/view.rs")),
        ("roulette", source!("roulette/view.rs")),
    ];
    for (boss, code) in pieces {
        assert_eq!(in_header(boss, "piece"), in_rust(code, Some("PieceKind")), "{boss}: piezas");
    }
    let clips = [
        ("rey", "king", source!("court/king.rs")),
        ("rey", "die", source!("court/die.rs")),
        ("rey", "card", source!("court/cards.rs")),
        ("booze", "drink", source!("booze/drinks.rs")),
        ("booze", "olive", source!("booze/olives.rs")),
        ("chips", "pile", source!("chips/anim.rs")),
        ("chips", "head", source!("chips/death.rs")),
        ("chips", "hat", source!("chips/death.rs")),
        ("cigar", "boss", source!("cigar/smoker.rs")),
        ("domino", "pair", source!("domino/pair.rs")),
        ("domino", "bird", source!("domino/bird.rs")),
        ("domino", "ball", source!("domino/ball.rs")),
        ("domino", "fx", source!("domino/fx.rs")),
        ("eightball", "boss", source!("eightball/mango.rs")),
        ("eightball", "ball", source!("eightball/balls.rs")),
        ("horse", "boss", source!("horse/gifts.rs")),
        ("horse", "shoe", source!("horse/gifts.rs")),
        ("horse", "gift", source!("horse/gifts.rs")),
        ("horse", "rider", source!("horse/riders.rs")),
        ("horse", "jockey", source!("horse/riders.rs")),
        ("memory", "boss", source!("memory/anim.rs")),
        ("rabbit", "boss", source!("rabbit/boss.rs")),
        ("roulette", "boss", source!("roulette/wheel.rs")),
        ("roulette", "chip", source!("roulette/platforms.rs")),
        ("roulette", "marble", source!("roulette/marbles.rs")),
    ];
    for (boss, group, code) in clips {
        let (cpp, rust) = (in_header(boss, group), in_rust(code, None));
        assert!(!cpp.is_empty(), "{boss} {group}: vacio");
        for (name, value) in cpp {
            assert_eq!(rust.get(&name), Some(&value), "{boss} {group}: {name}");
        }
    }
}

#[test]
fn the_ten_levels_have_the_same_ids() {
    let ids = include_str!("../../../../shared/ffi_core.h");
    let all = [
        ("LEVEL_KING_DICE", LEVEL_KING_DICE),
        ("LEVEL_DICE_BOOZE", LEVEL_DICE_BOOZE),
        ("LEVEL_DICE_CHIPS", LEVEL_DICE_CHIPS),
        ("LEVEL_DICE_CIGAR", LEVEL_DICE_CIGAR),
        ("LEVEL_DICE_DOMINO", LEVEL_DICE_DOMINO),
        ("LEVEL_DICE_EIGHT_BALL", LEVEL_DICE_EIGHT_BALL),
        ("LEVEL_DICE_HORSE", LEVEL_DICE_HORSE),
        ("LEVEL_DICE_MEMORY", LEVEL_DICE_MEMORY),
        ("LEVEL_DICE_RABBIT", LEVEL_DICE_RABBIT),
        ("LEVEL_DICE_ROULETTE", LEVEL_DICE_ROULETTE),
    ];
    for (name, id) in all {
        assert!(ids.contains(&std::format!("const uint8_t {name} = {id};")), "{name} = {id}");
    }
}
