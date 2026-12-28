use super::*;

/// Puntos a los que se llega andando desde la entrada de la isla con esas compuertas abiertas (rejilla de 0.1).
fn walkable(world: u8, unlocked: u16, start: (f32, f32)) -> std::collections::HashSet<(i32, i32)> {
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

fn reached(world: u8, unlocked: u16) -> Vec<u8> {
    let land = walkable(world, unlocked, isle(world).unwrap().spawn);
    let near = |e: &&EntryDef| {
        land.iter().any(|&(x, y)| {
            let (dx, dy) = (x as f32 / 10.0 - e.point.0, y as f32 / 10.0 - e.point.1);
            dx * dx + dy * dy <= e.distance * e.distance
        })
    };
    entries(world).iter().filter(near).map(|e| e.id).collect()
}

#[test]
fn return_positions_are_clear_of_static_colliders() {
    for (world, e) in (1..=3).flat_map(|w| entries(w).iter().map(move |e| (w, e))) {
        let mut x = e.ret.0;
        let mut y = e.ret.1;
        resolve_map_collisions(world, &mut x, &mut y, ALL_GATES);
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
    assert_eq!(reached(2, 0), start);
    // Las dos carpas llevan a las orillas, unidas por el pasadizo de detras de la montana; el genio, a la plaza.
    let shores = [ENTRY_GRIM, ENTRY_WALLY, ENTRY_CIRCUS, ENTRY_FUNHOUSE, ENTRY_DIE_HOUSE_2];
    let plaza = [ENTRY_SHOP_2, ENTRY_MAUSOLEUM_2];
    let with = |extra: &[u8]| {
        let mut v = [&start, extra].concat();
        v.sort();
        v
    };
    assert_eq!(reached(2, MAP2_GATE_BARONESS), with(&shores));
    assert_eq!(reached(2, MAP2_GATE_CLOWN), with(&shores));
    assert_eq!(reached(2, MAP2_GATE_DJIMMI), with(&plaza));
    for bridge in [MAP2_GATE_GRIM, MAP2_GATE_WALLY, MAP2_GATE_CIRCUS, MAP2_GATE_FUNHOUSE] {
        assert_eq!(reached(2, bridge), start, "solo no se llega al puente");
        assert_eq!(reached(2, bridge | MAP2_GATE_CLOWN), with(&[&shores[..], &plaza].concat()), "puente {bridge:#04x}");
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
        map_update_gated(ms, &west, 1.0 / 60.0, ALL_GATES);
        if ms.hidden && x_hidden.is_none() {
            x_hidden = Some(ms.x);
        }
    }
    let x = x_hidden.expect("se esconde al entrar");
    assert!((x - 7.0).abs() < 0.2, "{x}");
    for _ in 0..240 {
        map_update_gated(ms, &east, 1.0 / 60.0, ALL_GATES);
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

/// Que abre cada compuerta de la isla 3, andando de verdad por las colisiones de la escena.
#[test]
fn world3_gates_open_the_same_paths_as_the_original() {
    let start = [ENTRY_BEE, ENTRY_PIRATE, ENTRY_DIE_HOUSE_3];
    let with = |extra: &[u8]| {
        let mut v = [&start, extra].concat();
        v.sort();
        v
    };
    let square = [ENTRY_MOUSE, ENTRY_SHOP_3, ENTRY_MAUSOLEUM_3];
    assert_eq!(reached(3, 0), start);
    // Rumor abre la calle del laboratorio; el pirata, el muelle; el raton, la plaza.
    assert_eq!(reached(3, MAP3_GATE_BEE), with(&[ENTRY_ROBOT, ENTRY_MOUNTAIN]));
    assert_eq!(reached(3, MAP3_GATE_PIRATE), with(&[ENTRY_MERMAID, ENTRY_HARBOUR]));
    // A la plaza se llega por cualquiera de los dos Run & Gun.
    assert_eq!(reached(3, MAP3_GATE_BEE | MAP3_GATE_MOUNTAIN), with(&[&[ENTRY_ROBOT, ENTRY_MOUNTAIN][..], &square].concat()));
    assert_eq!(reached(3, MAP3_GATE_PIRATE | MAP3_GATE_HARBOUR), with(&[&[ENTRY_MERMAID, ENTRY_HARBOUR][..], &square].concat()));
    // Al teatro, por la cochera del robot o por la escalera de la sirena.
    assert_eq!(reached(3, MAP3_GATE_BEE | MAP3_GATE_ROBOT), with(&[ENTRY_SALLY, ENTRY_ROBOT, ENTRY_MOUNTAIN]));
    let theatre = [ENTRY_SALLY, ENTRY_MERMAID, ENTRY_HARBOUR];
    assert_eq!(reached(3, MAP3_GATE_PIRATE | MAP3_GATE_MERMAID), with(&theatre));
    // Sally abre el puente al tren, y el tren, la entrada del casino.
    let bridge = MAP3_GATE_PIRATE | MAP3_GATE_MERMAID | MAP3_GATE_SALLY;
    assert_eq!(reached(3, bridge), with(&[&theatre[..], &[ENTRY_TRAIN]].concat()));
    assert_eq!(reached(3, bridge | MAP3_GATE_TRAIN), with(&[&theatre[..], &[ENTRY_TRAIN, ENTRY_HELL_GATE]].concat()));
    // El porton del teatro (SharedMapGate) lo une con la plaza.
    assert_eq!(reached(3, bridge | MAP3_GATE_THEATRE), with(&[&theatre[..], &[ENTRY_TRAIN], &square].concat()));
    assert_eq!(reached(3, 0x3FF).len(), world3_data::ENTRIES.len());
}

fn isle3(x: f32, y: f32) -> MapState {
    let mut ms = core::mem::MaybeUninit::<MapState>::zeroed();
    map_init_world(ms.as_mut_ptr(), 7, 3);
    let mut ms = unsafe { ms.assume_init() };
    unsafe { map_place_player(&mut ms, x, y) };
    ms
}

/// El pasadizo de detras del laboratorio llega a los coches del teatro con la cochera cerrada.
#[test]
fn world3_secret_passage_hides_the_player_behind_the_laboratory() {
    let mut ms = isle3(-13.8, 2.4);
    let mut hidden_from = None;
    for _ in 0..1200 {
        let input = MapInput { move_x: 1, move_y: if ms.x < -9.2 { 1 } else { -1 } };
        map_update_gated(&mut ms, &input, 1.0 / 60.0, MAP3_GATE_BEE);
        if ms.hidden && hidden_from.is_none() {
            hidden_from = Some(ms.x);
        }
        if ms.hidden {
            assert!(ms.x > -13.4 && ms.x < -7.6, "escondido en ({}, {})", ms.x, ms.y);
        }
        if ms.x > -6.4 {
            break;
        }
    }
    let x = hidden_from.expect("se esconde al entrar");
    assert!((x + 13.0).abs() < 0.4, "{x}");
    assert!(ms.x > -6.4 && !ms.hidden, "sale a la calle del teatro: ({}, {})", ms.x, ms.y);
}

/// MapLayerChanger: detras de la valla del tren y ante el porton cerrado del teatro el jugador va por encima de lo fijo.
#[test]
fn world3_layer_changers_raise_the_player() {
    let walk = |ms: &mut MapState, x: i8, y: i8, gates: u16| {
        for _ in 0..40 {
            map_update_gated(ms, &MapInput { move_x: x, move_y: y }, 1.0 / 60.0, gates);
        }
    };
    let mut ms = isle3(7.2, 5.6);
    walk(&mut ms, 1, 0, 0);
    assert_eq!((ms.over, ms.hidden), (17, false), "al este del cruce: ({}, {})", ms.x, ms.y);
    walk(&mut ms, -1, 0, 0);
    walk(&mut ms, -1, 0, 0);
    assert_eq!(ms.over, 0, "de vuelta: ({}, {})", ms.x, ms.y);
    let mut ms = isle3(-2.4, 0.6);
    walk(&mut ms, 0, 1, 0);
    assert_eq!(ms.over, 49, "pegado al porton: ({}, {})", ms.x, ms.y);
    let mut ms = isle3(-2.4, 0.6);
    walk(&mut ms, 0, 1, MAP3_GATE_THEATRE);
    assert_eq!(ms.over, 0, "con el porton abierto no hay cambio");
}

#[test]
fn world3_coin_and_camera_stay_inside_the_island() {
    let mut ms = core::mem::MaybeUninit::<MapState>::zeroed();
    map_init_world(ms.as_mut_ptr(), 7, 3);
    let ms = unsafe { ms.assume_init_mut() };
    assert_eq!((ms.x, ms.y), world3_data::SPAWN);
    assert_eq!(ms.cam_x, world3_data::LEFT + MAP_CAM_HALF_W);
    let land = walkable(3, 0x3FF, world3_data::SPAWN);
    let coin = land.iter().any(|&(x, y)| {
        unsafe { map_place_player(ms, x as f32 / 10.0, y as f32 / 10.0) };
        unsafe { map_at_hidden_coin(ms) }
    });
    assert!(coin, "la moneda se alcanza andando");
}

#[test]
fn world2_and_world3_npcs_are_reachable() {
    let check = |world: u8, expected: &[u8]| {
        let land = walkable(world, ALL_GATES, isle(world).unwrap().spawn);
        let mut ms = core::mem::MaybeUninit::<MapState>::zeroed();
        map_init_world(ms.as_mut_ptr(), 7, world);
        let ms = unsafe { ms.assume_init_mut() };
        let mut found = std::collections::BTreeSet::new();
        for &(x, y) in &land {
            unsafe { map_place_player(ms, x as f32 / 10.0, y as f32 / 10.0) };
            let id = unsafe { map_npc_at(ms) };
            if id != MAP_NPC_NONE {
                found.insert(id);
            }
        }
        let want: std::collections::BTreeSet<u8> = expected.iter().copied().collect();
        assert_eq!(found, want, "world {world} NPCs");
    };
    check(2, &[MAP_NPC_CIRCUSGIRL, MAP_NPC_QUARTET, MAP_NPC_LOSTBARBER, MAP_NPC_SCHOLAR, MAP_NPC_QUADRATUS, MAP_NPC_JUGGLER, MAP_NPC_CANTEEN_2]);
    check(3, &[MAP_NPC_PIRATEGIRL, MAP_NPC_WOLFGANG, MAP_NPC_LUDWIG, MAP_NPC_PROFESSIONAL, MAP_NPC_PACIFIST]);
}
