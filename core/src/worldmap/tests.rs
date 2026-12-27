use super::*;

/// Puntos a los que se llega andando desde la entrada de la isla con esas compuertas abiertas (rejilla de 0.1).
fn walkable(world: u8, unlocked: u8, start: (f32, f32)) -> std::collections::HashSet<(i32, i32)> {
    let cell = |v: f32| (v * 10.0).round() as i32;
    let mut seen = std::collections::HashSet::from([(cell(start.0), cell(start.1))]);
    let mut todo = vec![(cell(start.0), cell(start.1))];
    while let Some((cx, cy)) = todo.pop() {
        for (dx, dy) in [(1, 0), (-1, 0), (0, 1), (0, -1)] {
            let next = (cx + dx, cy + dy);
            if seen.contains(&next) {
                continue;
            }
            // Medio paso y paso entero sin que ninguna pared empuje.
            let clear = [0.5f32, 1.0].iter().all(|k| {
                let (x0, y0) = ((cx as f32 + dx as f32 * k) / 10.0, (cy as f32 + dy as f32 * k) / 10.0);
                let (mut x, mut y) = (x0, y0);
                resolve_map_collisions(world, &mut x, &mut y, unlocked);
                (x - x0).abs() + (y - y0).abs() < 0.06
            });
            if clear {
                seen.insert(next);
                todo.push(next);
            }
        }
    }
    seen
}

fn reached(unlocked: u8) -> Vec<u8> {
    let land = walkable(2, unlocked, world2_data::SPAWN);
    let near = |e: &&EntryDef| {
        land.iter().any(|&(x, y)| {
            let (dx, dy) = (x as f32 / 10.0 - e.point.0, y as f32 / 10.0 - e.point.1);
            dx * dx + dy * dy <= e.distance * e.distance
        })
    };
    world2_data::ENTRIES.iter().filter(near).map(|e| e.id).collect()
}

#[test]
fn return_positions_are_clear_of_static_colliders() {
    for (world, e) in ENTRIES.iter().map(|e| (1, e)).chain(world2_data::ENTRIES.iter().map(|e| (2, e))) {
        let mut x = e.ret.0;
        let mut y = e.ret.1;
        resolve_map_collisions(world, &mut x, &mut y, 0xFF);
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

/// Que abre cada compuerta de la isla 2, andando de verdad por las colisiones de la escena.
#[test]
fn world2_gates_open_the_same_paths_as_the_original() {
    let start = [ENTRY_BARONESS, ENTRY_DJIMMI, ENTRY_CLOWN, ENTRY_DIE_HOUSE_1];
    assert_eq!(reached(0), start);
    // Las dos carpas llevan a las orillas, unidas por el pasadizo de detras de la montana; el genio, a la plaza.
    let shores = [ENTRY_GRIM, ENTRY_WALLY, ENTRY_CIRCUS, ENTRY_FUNHOUSE, ENTRY_DIE_HOUSE_2];
    let plaza = [ENTRY_SHOP_2, ENTRY_MAUSOLEUM_2];
    let with = |extra: &[u8]| {
        let mut v = [&start, extra].concat();
        v.sort();
        v
    };
    assert_eq!(reached(MAP2_GATE_BARONESS), with(&shores));
    assert_eq!(reached(MAP2_GATE_CLOWN), with(&shores));
    assert_eq!(reached(MAP2_GATE_DJIMMI), with(&plaza));
    for bridge in [MAP2_GATE_GRIM, MAP2_GATE_WALLY, MAP2_GATE_CIRCUS, MAP2_GATE_FUNHOUSE] {
        assert_eq!(reached(bridge), start, "solo no se llega al puente");
        assert_eq!(reached(bridge | MAP2_GATE_CLOWN), with(&[&shores[..], &plaza].concat()), "puente {bridge:#04x}");
    }
}

#[test]
fn world2_passage_hides_the_player_until_the_other_side() {
    let mut ms = core::mem::MaybeUninit::<MapState>::zeroed();
    map_init_world(ms.as_mut_ptr(), 7, 2);
    let ms = unsafe { ms.assume_init_mut() };
    let land = walkable(2, MAP2_GATE_CLOWN, world2_data::SPAWN);
    // Entre las dos lineas "Hide" solo se pisa la cueva.
    let cave: Vec<_> = land.iter().filter(|c| c.1 > 48 && c.0 > -95 && c.0 < 66).collect();
    assert!(!cave.is_empty(), "la cueva une las dos orillas");
    unsafe { map_place_player(ms, 8.2, 6.0) };
    assert!(ms.world == 2 && !ms.hidden);
    let west = MapInput { move_x: -1, move_y: 0 };
    let east = MapInput { move_x: 1, move_y: 0 };
    let mut x_hidden = None;
    for _ in 0..240 {
        map_update_gated(ms, &west, 1.0 / 60.0, 0xFF);
        if ms.hidden && x_hidden.is_none() {
            x_hidden = Some(ms.x);
        }
    }
    let x = x_hidden.expect("se esconde al entrar");
    assert!((x - 7.0).abs() < 0.2, "{x}");
    for _ in 0..240 {
        map_update_gated(ms, &east, 1.0 / 60.0, 0xFF);
    }
    assert!(!ms.hidden, "se vuelve a ver al salir por ({}, {})", ms.x, ms.y);
}

#[test]
fn world2_coin_and_camera_stay_inside_the_island() {
    let mut ms = core::mem::MaybeUninit::<MapState>::zeroed();
    map_init_world(ms.as_mut_ptr(), 7, 2);
    let ms = unsafe { ms.assume_init_mut() };
    assert_eq!((ms.x, ms.y), world2_data::SPAWN);
    assert_eq!((ms.cam_x, ms.cam_y), (world2_data::LEFT + MAP_CAM_HALF_W, ms.y));
    let land = walkable(2, 0x7F, world2_data::SPAWN);
    let coin = land.iter().any(|&(x, y)| {
        unsafe { map_place_player(ms, x as f32 / 10.0, y as f32 / 10.0) };
        unsafe { map_at_hidden_coin(ms) }
    });
    assert!(coin, "la moneda se alcanza andando");
}
