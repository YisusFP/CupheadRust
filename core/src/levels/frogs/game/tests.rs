use super::*;

#[test]
fn frogs_game_fits_reserved_space() {
    let n = core::mem::size_of::<FrogsGame>();
    assert!(n <= FROGS_WORDS * 8, "FrogsGame ocupa {} bytes", n);
    std::println!("FrogsGame = {} bytes", n);
}
