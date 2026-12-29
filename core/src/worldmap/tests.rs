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
    for (world, e) in (1..=4).flat_map(|w| entries(w).iter().map(move |e| (w, e))) {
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
    let (mut hidden_from, mut secret) = (None, false);
    for _ in 0..1200 {
        let input = MapInput { move_x: 1, move_y: if ms.x < -9.2 { 1 } else { -1 } };
        map_update_gated(&mut ms, &input, 1.0 / 60.0, MAP3_GATE_BEE);
        secret |= unsafe { map_in_secret_passage(&ms) };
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
    assert!(secret, "cruza la linea de MapSecretAchievementUnlocker");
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

fn hell(x: f32, y: f32) -> MapState {
    let mut ms = core::mem::MaybeUninit::<MapState>::zeroed();
    map_init_world(ms.as_mut_ptr(), 7, 4);
    let mut ms = unsafe { ms.assume_init() };
    unsafe { map_place_player(&mut ms, x, y) };
    ms
}

/// scene_map_world_4: al casino se llega siempre; el porton de la torre lo abre el Rey Dado, y vencer al Diablo no abre nada.
#[test]
fn world4_king_dice_opens_the_way_to_the_devil() {
    let start = [ENTRY_DICE_PALACE, ENTRY_HELL_EXIT];
    let all = [ENTRY_DICE_PALACE, ENTRY_DEVIL, ENTRY_HELL_EXIT];
    assert_eq!(reached(4, 0), start);
    assert_eq!(reached(4, MAP4_GATE_DEVIL), start);
    assert_eq!(reached(4, MAP4_GATE_DICE), all);
    assert_eq!(reached(4, MAP4_GATE_DICE | MAP4_GATE_DEVIL), all, "la bandera del Diablo no estorba");
}

/// Se entra por la cueva, junto a la salida; ahi no se ofrece otra cosa y no hay nadie con quien hablar.
#[test]
fn world4_starts_at_the_cave_and_has_nobody_to_talk_to() {
    let mut ms = core::mem::MaybeUninit::<MapState>::zeroed();
    map_init_world(ms.as_mut_ptr(), 7, 4);
    let ms = unsafe { ms.assume_init_mut() };
    assert_eq!((ms.world, (ms.x, ms.y)), (4, world4_data::SPAWN));
    assert_eq!((ms.cam_x, ms.cam_y), (world4_data::LEFT + MAP_CAM_HALF_W, world4_data::BOTTOM + MAP_CAM_HALF_H));
    let mut coin = false;
    for (x, y) in walkable(4, MAP4_GATE_DICE, world4_data::SPAWN) {
        (ms.x, ms.y) = (x as f32 / 10.0, y as f32 / 10.0);
        assert!(unsafe { map_npc_at(ms, 0) } == MAP_NPC_NONE && !unsafe { map_in_secret_passage(ms) });
        coin |= unsafe { map_at_hidden_coin(ms) };
    }
    assert!(coin, "la moneda de detras de los dados se alcanza andando");
}

/// MapZoomOut: al subir al casino la camara se aleja, y al bajar vuelve a su tamano. En las demas islas no cambia.
#[test]
fn world4_camera_zooms_out_at_the_casino() {
    let mut ms = hell(0.6, 0.9);
    assert_eq!(ms.ortho, MAP_CAM_HALF_H);
    let still = MapInput { move_x: 0, move_y: 0 };
    for _ in 0..600 {
        map_update_gated(&mut ms, &still, 1.0 / 60.0, 0);
    }
    // A mano: d = |(0.6-1.15, 0.9-1.94, 0.9)| = 1.481; 1 - d/3.481 = 0.5746; EaseInOutQuad(3.6, 2.38, 0.5746) = 5.118.
    assert!((ms.ortho - 5.118).abs() < 0.02, "{}", ms.ortho);
    (ms.x, ms.y) = (-2.0, -4.0);
    for _ in 0..600 {
        map_update_gated(&mut ms, &still, 1.0 / 60.0, 0);
    }
    assert!((ms.ortho - MAP_CAM_HALF_H).abs() < 0.001, "{}", ms.ortho);
    let mut ms = isle3(4.0, 7.0);
    map_update(&mut ms, &still, 1.0 / 60.0);
    assert_eq!((ms.ortho, ms.shade), (MAP_CAM_HALF_H, 255));
}

/// ChangeLightingZone: en la entrada se va a menos de la mitad de luz, y al salir de la cueva, con su color.
#[test]
fn world4_cave_darkens_the_player() {
    // 0.2647 + 0.7353 * |(1.21, 1.10)| / 5 = 0.5052
    let ms = hell(world4_data::SPAWN.0, world4_data::SPAWN.1);
    assert_eq!(ms.shade, 129);
    assert_eq!(hell(-1.0, -3.0).shade, 255);
    assert_eq!(hell(0.6, 0.9).shade, 255, "al volver del Rey Dado se aparece fuera de la cueva");
}

/// Lo que se cumple en algun punto que se pisa andando desde la entrada de la isla, con todo abierto y la historia `story`.
fn anywhere(world: u8, story: u16, mut check: impl FnMut(&MapState)) {
    let mut ms = core::mem::MaybeUninit::<MapState>::zeroed();
    map_init_world(ms.as_mut_ptr(), 7, world);
    let ms = unsafe { ms.assume_init_mut() };
    for &(x, y) in &walkable(world, 0x3FFF | story, (ms.x, ms.y)) {
        (ms.x, ms.y) = (x as f32 / 10.0, y as f32 / 10.0);
        check(ms);
    }
}

/// Caminando de verdad desde `start` (que ya se alcanza) sin alejarse mas de `reach`: para pasos mas estrechos que la
/// cuadricula de `walkable`.
fn on_foot(world: u8, start: (f32, f32), reach: f32, mut check: impl FnMut(&MapState)) {
    let cell = |v: f32| (v * 10.0).round() as i32;
    let mut ms = core::mem::MaybeUninit::<MapState>::zeroed();
    map_init_world(ms.as_mut_ptr(), 7, world);
    let mut ms = unsafe { ms.assume_init() };
    assert!(walkable(world, 0x3FFF, (ms.x, ms.y)).contains(&(cell(start.0), cell(start.1))), "{start:?}");
    (ms.x, ms.y) = start;
    let (mut seen, mut queue) = (std::collections::HashSet::new(), vec![ms]);
    while let Some(ms) = queue.pop() {
        if (ms.x - start.0).hypot(ms.y - start.1) > reach || !seen.insert(((ms.x * 20.0) as i32, (ms.y * 20.0) as i32)) {
            continue;
        }
        check(&ms);
        for (move_x, move_y) in [(1, 0), (-1, 0), (0, 1), (0, -1), (1, 1), (-1, 1), (1, -1), (-1, -1)] {
            let mut next = unsafe { core::ptr::read(&ms) };
            for _ in 0..3 {
                map_update_gated(&mut next, &MapInput { move_x, move_y }, 1.0 / 60.0, 0x3FFF);
            }
            queue.push(next);
        }
    }
}

#[test]
fn every_npc_is_reachable_until_the_story_takes_him_away() {
    let found = |world: u8, story: u16| {
        let mut ids = std::collections::BTreeSet::new();
        anywhere(world, story, |ms| {
            ids.insert(unsafe { map_npc_at(ms, story) });
        });
        ids.remove(&MAP_NPC_NONE);
        ids.into_iter().collect::<Vec<_>>()
    };
    assert_eq!(found(1, 0), (MAP_NPC_APPLE..=MAP_NPC_FISHGIRL).collect::<Vec<_>>());
    assert_eq!(found(1, MAP_STORY_CHIP), found(1, 0), "Chip se corre, no se va");
    let isle2 = [MAP_NPC_CIRCUSGIRL, MAP_NPC_QUARTET, MAP_NPC_SCHOLAR, MAP_NPC_QUADRATUS, MAP_NPC_JUGGLER, MAP_NPC_CANTEEN_2];
    assert_eq!(found(2, 0), isle2);
    let (mut lost, mut back) = (false, false);
    on_foot(2, (-12.6, 0.8), 2.0, |ms| {
        lost |= unsafe { map_npc_at(ms, 0) } == MAP_NPC_LOSTBARBER;
        back |= unsafe { map_npc_at(ms, MAP_STORY_QUARTET) } == MAP_NPC_LOSTBARBER;
    });
    assert_eq!((lost, back), (true, false), "el barbero perdido, antes y despues de volver con los suyos");
    assert_eq!(found(3, 0), (MAP_NPC_PIRATEGIRL..=MAP_NPC_PACIFIST).collect::<Vec<_>>());
}

/// Las zonas de scene_map_world_2.unity llevan interactionPoint: no estan centradas en el personaje.
#[test]
fn world2_talk_zones_follow_the_interaction_point() {
    let mut ms = core::mem::MaybeUninit::<MapState>::zeroed();
    map_init_world(ms.as_mut_ptr(), 7, 2);
    let ms = unsafe { ms.assume_init_mut() };
    let mut at = |x: f32, y: f32| {
        (ms.x, ms.y) = (x, y);
        unsafe { map_npc_at(ms, 0) }
    };
    // A la derecha del trio se habla; a la izquierda, donde quedaba la zona mal centrada, ya no.
    assert_eq!((at(-0.6, -6.4), at(-3.6, -6.4)), (MAP_NPC_QUARTET, MAP_NPC_NONE));
    // Al barbero perdido solo se le habla a menos de 0,56.
    assert_eq!((at(-14.0, 0.35), at(-13.2, 0.35)), (MAP_NPC_LOSTBARBER, MAP_NPC_NONE));
}

/// MapNPCAxeman.Start mueve el objeto entero: tambien su colision.
#[test]
fn chip_moves_with_his_collider() {
    let pushed = |at: (f32, f32), story: u16| {
        let (mut x, mut y) = (at.0 - 0.1, at.1);
        resolve_map_collisions(1, &mut x, &mut y, story);
        (x - at.0).hypot(y - at.1) >= 0.45
    };
    assert!(pushed(MAP_CHIP, 0) && !pushed(MAP_CHIP_AFTER, 0));
    assert!(pushed(MAP_CHIP_AFTER, MAP_STORY_CHIP) && !pushed(MAP_CHIP, MAP_STORY_CHIP));
}

#[test]
fn the_secret_passages_of_islands_one_and_two_are_on_the_way() {
    for world in 1..=2 {
        let mut touched = false;
        anywhere(world, 0, |ms| touched |= unsafe { map_in_secret_passage(ms) });
        assert!(touched, "isla {world}");
        let mut ms = core::mem::MaybeUninit::<MapState>::zeroed();
        map_init_world(ms.as_mut_ptr(), 7, world);
        assert!(!unsafe { map_in_secret_passage(ms.as_ptr()) }, "isla {world}: no en la entrada");
    }
}

/// scene_map_world_1: por debajo del arco secreto el jugador va siempre detras de la meseta, tambien pegado al techo del
/// pasadizo; encima de ella va delante, tambien al volver del tutorial de avion.
#[test]
fn world1_secret_arch_covers_the_player_and_the_plateau_does_not() {
    let place = |x: f32, y: f32| {
        let mut ms = core::mem::MaybeUninit::<MapState>::zeroed();
        map_init(ms.as_mut_ptr(), 7);
        let mut ms = unsafe { ms.assume_init() };
        unsafe { map_place_player(&mut ms, x, y) };
        ms
    };
    // Todo lo que se pisa desde un lado del arco sin salir de el, y todo lo que se pisa arriba.
    let flood = |start: (f32, f32), inside: fn(f32, f32) -> bool| {
        let (mut seen, mut queue) = (std::collections::HashSet::new(), vec![place(start.0, start.1)]);
        let mut top = f32::MIN;
        let mut orders = std::collections::HashSet::new();
        while let Some(ms) = queue.pop() {
            if !inside(ms.x, ms.y) || !seen.insert(((ms.x * 20.0) as i32, (ms.y * 20.0) as i32)) {
                continue;
            }
            top = top.max(ms.y);
            orders.insert(ms.over != 0);
            for (move_x, move_y) in [(1, 0), (-1, 0), (0, 1), (0, -1), (1, 1), (-1, 1), (1, -1), (-1, -1)] {
                let mut next = unsafe { core::ptr::read(&ms) };
                for _ in 0..3 {
                    map_update(&mut next, &MapInput { move_x, move_y }, 1.0 / 60.0);
                }
                queue.push(next);
            }
        }
        (top, seen.len(), orders)
    };
    let (top, cells, orders) = flood((4.35, 5.4), |x, y| (4.0..6.7).contains(&x) && y > 4.7);
    assert!(top > 6.45 && cells > 200, "llega al techo del pasadizo: {top}, {cells}");
    assert_eq!(orders, [false].into(), "debajo nunca queda por encima de la meseta");
    let (_, cells, orders) = flood((5.0, 7.2), |x, y| (3.6..6.7).contains(&x) && y > 6.0);
    assert!(cells > 800, "{cells}");
    assert_eq!(orders, [true].into(), "arriba nunca queda debajo");

    let e = ENTRIES.iter().find(|e| e.id == ENTRY_SHMUP_TUT).unwrap();
    assert_ne!(place(e.ret.0, e.ret.1).over, 0, "vuelve del tutorial de avion");
    let mut ms = place(e.ret.0, e.ret.1);
    for _ in 0..40 {
        map_update(&mut ms, &MapInput { move_x: 1, move_y: 0 }, 1.0 / 60.0);
    }
    assert_eq!(ms.over, 0, "en el puente se ordena por su altura: ({}, {})", ms.x, ms.y);
    let mut ms = place(2.6, 7.0);
    assert_eq!(ms.over, 0);
    for _ in 0..40 {
        map_update(&mut ms, &MapInput { move_x: 1, move_y: 0 }, 1.0 / 60.0);
    }
    assert_ne!(ms.over, 0, "sube a la meseta por la izquierda: ({}, {})", ms.x, ms.y);
}
