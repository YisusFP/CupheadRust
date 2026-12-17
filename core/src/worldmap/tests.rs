use super::*;

#[test]
fn return_positions_are_clear_of_static_colliders() {
    for e in &ENTRIES {
        let mut x = e.ret.0;
        let mut y = e.ret.1;
        resolve_map_collisions(&mut x, &mut y, 0xFF);
        let disp = sqrtf((x - e.ret.0) * (x - e.ret.0) + (y - e.ret.1) * (y - e.ret.1));
        assert!(disp < 0.02, "entry {} ret ({}, {}) collided -> ({}, {}), disp={}", e.id, e.ret.0, e.ret.1, x, y, disp);
    }
}

#[test]
fn return_positions_for_buildings_stay_outside_entry_zones() {
    let mut ms = core::mem::MaybeUninit::<MapState>::zeroed();
    for id in [ENTRY_SHOP, ENTRY_MAUSOLEUM, ENTRY_DIE_HOUSE] {
        let (mut rx, mut ry) = (0.0f32, 0.0f32);
        unsafe {
            assert!(map_entry_return_pos(id, &mut rx, &mut ry));
            map_place_player(ms.as_mut_ptr(), rx, ry);
            assert_eq!(map_entry_at(ms.as_ptr()), ENTRY_NONE, "entry {}", id);
        }
    }
}
