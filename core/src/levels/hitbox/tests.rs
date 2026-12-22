//! Cajas fijas y animadas, roles, varias cajas a la vez y bordes del clip.
use super::*;

const LINEAR: Interp = Interp::Ease(Ease::Linear);

fn key(t: f32, enabled: bool, ox: f32, hw_or_r: f32, interp: Interp) -> HitKey {
    HitKey { t, ox, oy: ox * 0.5, hw_or_r, hh: hw_or_r * 2.0, enabled, interp }
}

/// Una sola caja animada con esas claves.
fn clip(b: Hitbox, keys: &[HitKey]) -> HitTable<1, 8> {
    let t = HitTable::new().with_clip(b, keys);
    assert_eq!((t.n_boxes, t.n_keys as usize), (1, keys.len()));
    t
}

/// La unica caja activa en `t`, con el jefe en el origen.
fn pose<const B: usize, const K: usize>(h: &HitTable<B, K>, t: f32) -> Option<PlacedBox> {
    h.at(0.0, 0.0, 0, t).iter().next().map(|(_, b)| b)
}

#[test]
fn fixed_box_follows_the_boss_and_respects_shape_and_phase() {
    static T: HitTable<2, 0> = HitTable::new()
        .with(Hitbox::fixed(HitRole::Hurt, 10.0, -20.0, Shape::Box { hw: 30.0, hh: 50.0 }).phases(0b001))
        .with(Hitbox::fixed(HitRole::Hurt, 0.0, 100.0, Shape::Circle { r: 25.0 }).phases(0b110));
    // fase 0: caja centrada en (110, -20) con el jefe en (100, 0); el tiempo no importa
    for t in [0.0, 3.0, 1000.0] {
        let p = T.at(100.0, 0.0, 0, t);
        assert!(p.circle_hits_hurtbox(110.0 + 30.0 + 4.9, -20.0, 5.0) && !p.circle_hits_hurtbox(145.1, -20.0, 5.0));
        assert!(p.circle_hits_hurtbox(110.0, 30.0 + 4.9, 5.0) && !p.circle_hits_hurtbox(110.0, 35.1, 5.0));
        assert!(!p.circle_hits_hurtbox(100.0, 100.0, 5.0), "el circulo es de otras fases");
    }
    // fases 1 y 2: solo el circulo; en la esquina de su caja envolvente no toca
    for ph in [1, 2] {
        let p = T.at(100.0, 0.0, ph, 0.0);
        assert!(p.circle_hits_hurtbox(100.0, 100.0 + 25.0 + 4.9, 5.0) && !p.circle_hits_hurtbox(110.0, -20.0, 5.0));
        assert!(!p.circle_hits_hurtbox(100.0 + 24.0, 100.0 + 24.0, 5.0));
    }
    // fase 3: ninguna
    assert_eq!(T.at(100.0, 0.0, 3, 0.0).iter().count(), 0);
}

#[test]
fn step_holds_each_key_and_ease_travels_between_them() {
    let run = |i: Interp| {
        let keys = [key(1.0, true, 0.0, 10.0, i), key(3.0, true, 100.0, 50.0, i)];
        clip(Hitbox::animated(HitRole::Hurt, ShapeKind::Box), &keys)
    };
    let at = |x: f32, hw: f32| PlacedBox { x, y: x * 0.5, shape: Shape::Box { hw, hh: hw * 2.0 }, role: HitRole::Hurt };
    let step = run(Interp::Step);
    assert_eq!(pose(&step, 0.0), Some(at(0.0, 10.0)), "antes de la primera clave esta como en ella");
    assert_eq!(pose(&step, 2.999), Some(at(0.0, 10.0)), "sigue igual hasta la siguiente");
    assert_eq!(pose(&step, 3.0), Some(at(100.0, 50.0)), "cambia de golpe justo en la clave");
    for ease in [Ease::Linear, Ease::InOutSine, Ease::OutSine] {
        let e = run(Interp::Ease(ease));
        assert_eq!(pose(&e, 0.5), Some(at(0.0, 10.0)));
        assert_eq!(pose(&e, 1.0), Some(at(0.0, 10.0)));
        for t in [1.25f32, 1.5, 2.0, 2.75] {
            let k = ease.apply((t - 1.0) / 2.0);
            let p = pose(&e, t).unwrap();
            let Shape::Box { hw, hh } = p.shape else { panic!("cambio de forma") };
            assert!((p.x - 100.0 * k).abs() < 1e-3 && (p.y - 50.0 * k).abs() < 1e-3, "{ease:?} t={t}: {p:?}");
            assert!((hw - (10.0 + 40.0 * k)).abs() < 1e-3 && (hh - 2.0 * hw).abs() < 1e-3);
        }
        assert_eq!(pose(&e, 3.0), Some(at(100.0, 50.0)), "{ease:?} llega exacto");
    }
    // un circulo usa `hw_or_r` como radio e ignora `hh`
    let c = clip(Hitbox::animated(HitRole::Hurt, ShapeKind::Circle), &[key(0.0, true, 0.0, 7.0, Interp::Step)]);
    assert_eq!(pose(&c, 0.0).unwrap().shape, Shape::Circle { r: 7.0 });
}

#[test]
fn vulnerable_window_opens_and_closes_without_interpolating_enabled() {
    // cerrada, abierta de 1.0 a 1.5 s creciendo, cerrada otra vez
    let keys =
        [key(0.0, false, 0.0, 10.0, LINEAR), key(1.0, true, 0.0, 20.0, LINEAR), key(1.5, false, 0.0, 40.0, LINEAR)];
    let h = clip(Hitbox::animated(HitRole::Both, ShapeKind::Circle), &keys);
    let hit = |t: f32| {
        let p = h.at(500.0, 0.0, 0, t);
        let (bullet, touch) = (p.circle_hits_hurtbox(500.0, 0.0, 1.0), p.box_hits_hazard(500.0, 0.0, 1.0, 1.0));
        assert_eq!(bullet, touch, "apagada no recibe ni lastima");
        bullet
    };
    assert!(!hit(0.0) && !hit(0.999), "cerrada aunque ya vaya creciendo hacia la clave abierta");
    assert!(hit(1.0) && hit(1.499));
    assert!(!hit(1.5) && !hit(60.0));
    // ya abierta, el tamano si viaja: radio 30 a la mitad de la ventana
    assert!((pose(&h, 1.25).map(|b| b.shape)) == Some(Shape::Circle { r: 30.0 }));
}

#[test]
fn several_targets_are_live_at_once_and_report_which_one_was_hit() {
    // dos objetivos a cada lado, el derecho con clip propio, y un suelo que solo lastima
    let h: HitTable<3, 2> = HitTable::new()
        .with(Hitbox::fixed(HitRole::Hurt, -200.0, 0.0, Shape::Circle { r: 30.0 }))
        .with_clip(
            Hitbox::animated(HitRole::Hurt, ShapeKind::Box),
            &[key(0.0, false, 200.0, 30.0, Interp::Step), key(1.0, true, 200.0, 30.0, Interp::Step)],
        )
        .with(Hitbox::fixed(HitRole::Hazard, 0.0, -100.0, Shape::Box { hw: 300.0, hh: 10.0 }));
    let (p0, p1) = (h.at(0.0, 0.0, 0, 0.5), h.at(0.0, 0.0, 0, 1.5));
    assert_eq!(p0.hurtbox_hit(-200.0, 0.0, 5.0), Some(0));
    assert_eq!(p0.hurtbox_hit(200.0, 100.0, 5.0), None, "el derecho aun no abre");
    assert_eq!(p1.hurtbox_hit(-200.0, 0.0, 5.0), Some(0));
    assert_eq!(p1.hurtbox_hit(200.0, 100.0, 5.0), Some(1));
    assert_eq!(p1.hurtbox_hit(0.0, 0.0, 5.0), None, "entre los dos no hay nada");
    assert_eq!(p1.hazard_hit(0.0, -80.0, 20.0, 15.0), Some(2));
    assert_eq!((p0.iter().count(), p1.iter().count()), (2, 3));
    // una bala enorme que toca varios da en el primero de la tabla
    assert_eq!(p1.hurtbox_hit(0.0, 0.0, 400.0), Some(0));
}

#[test]
fn roles_separate_bullets_from_contact_damage() {
    for (role, hurt, hazard) in
        [(HitRole::Hurt, true, false), (HitRole::Hazard, false, true), (HitRole::Both, true, true)]
    {
        assert_eq!((role.is_hurt(), role.is_hazard()), (hurt, hazard));
        for shape in [Shape::Box { hw: 40.0, hh: 40.0 }, Shape::Circle { r: 40.0 }] {
            let h: HitTable<1, 0> = HitTable::new().with(Hitbox::fixed(role, 0.0, 0.0, shape));
            let p = h.at(10.0, 20.0, 0, 0.0);
            assert_eq!(p.circle_hits_hurtbox(10.0, 20.0, 5.0), hurt, "{role:?} {shape:?}");
            assert_eq!(p.box_hits_hazard(10.0, 20.0, 5.0, 5.0), hazard, "{role:?} {shape:?}");
            // borde del contacto: 40 de la caja + 25 del jugador
            assert_eq!(p.box_hits_hazard(10.0 + 64.9, 20.0, 25.0, 52.5), hazard);
            assert!(!p.box_hits_hazard(10.0 + 65.1, 20.0, 25.0, 52.5));
        }
    }
}

#[test]
fn clip_end_clamps_or_loops_exactly_at_its_length() {
    let keys = [key(0.0, true, 0.0, 10.0, LINEAR), key(1.0, true, 100.0, 10.0, Interp::Step)];
    let x = |h: &HitTable<1, 8>, t: f32| pose(h, t).unwrap().x;
    let base = Hitbox::animated(HitRole::Hurt, ShapeKind::Box);
    // clamp: se queda en la ultima clave para siempre
    let c = clip(base, &keys);
    assert_eq!((x(&c, 0.5), x(&c, 1.0), x(&c, 99.0)), (50.0, 100.0, 100.0));
    // clamp con duracion menor que la ultima clave: se congela en la pose de `length`
    let cut = clip(Hitbox { length: 0.5, ..base }, &keys);
    assert_eq!((x(&cut, 0.25), x(&cut, 0.5), x(&cut, 99.0)), (25.0, 50.0, 50.0));
    // loop sin duracion propia: en t = 1.0 vuelve a la primera clave
    let l = clip(base.looping(0.0), &keys);
    assert_eq!((x(&l, 0.5), x(&l, 1.0), x(&l, 1.5), x(&l, 7.25)), (50.0, 0.0, 50.0, 25.0));
    // loop con cola: la ultima clave dura hasta `length` y vuelve de golpe
    let tail = clip(base.looping(2.0), &keys);
    assert_eq!((x(&tail, 1.0), x(&tail, 1.75), x(&tail, 2.0), x(&tail, 4.5)), (100.0, 100.0, 0.0, 50.0));
    // casos degenerados: un clip de una clave en t = 0 no divide entre cero, con o sin loop
    for b in [base, base.looping(0.0)] {
        assert_eq!(x(&clip(b, &keys[..1]), 5.0), 0.0);
    }
    // dos claves en el mismo instante: gana la segunda
    let twin = [key(0.0, true, 0.0, 1.0, LINEAR), key(1.0, true, 10.0, 1.0, LINEAR), key(1.0, true, 80.0, 1.0, LINEAR)];
    let d = clip(base, &twin);
    assert_eq!((x(&d, 0.5), x(&d, 1.0)), (5.0, 80.0));
}

#[test]
fn flipping_mirrors_every_box_around_the_boss() {
    let keys = [key(0.0, true, 40.0, 5.0, LINEAR), key(1.0, true, 80.0, 5.0, LINEAR)];
    let t: HitTable<2, 2> = HitTable::new()
        .with(Hitbox::fixed(HitRole::Hazard, -30.0, 10.0, Shape::Circle { r: 8.0 }))
        .with_clip(Hitbox::animated(HitRole::Hurt, ShapeKind::Box), &keys);
    let at = |flip| t.at(100.0, 0.0, 0, 0.5).flipped(flip);
    let xs = |flip| at(flip).iter().map(|(i, b)| (i, b.x, b.y, b.shape)).collect::<std::vec::Vec<_>>();
    let (a, b) = (xs(false), xs(true));
    assert_eq!((a[0].1, a[1].1, b[0].1, b[1].1), (70.0, 160.0, 130.0, 40.0));
    assert!(a.iter().zip(&b).all(|(a, b)| (a.0, a.2, a.3) == (b.0, b.2, b.3)), "solo cambia de lado");
    // las preguntas de golpe usan la pose reflejada
    assert!(at(true).circle_hits_hurtbox(40.0, 30.0, 1.0) && !at(true).circle_hits_hurtbox(160.0, 30.0, 1.0));
    assert!(at(true).box_hits_hazard(130.0, 10.0, 1.0, 1.0) && !at(true).box_hits_hazard(70.0, 10.0, 1.0, 1.0));
    assert_eq!(
        xs(false),
        t.at(100.0, 0.0, 0, 0.5).iter().map(|(i, b)| (i, b.x, b.y, b.shape)).collect::<std::vec::Vec<_>>()
    );
}

#[test]
fn table_never_keeps_half_a_clip_and_survives_corrupt_data() {
    let k = [key(0.0, true, 0.0, 5.0, Interp::Step); 3];
    let anim = Hitbox::animated(HitRole::Hurt, ShapeKind::Box);
    let h: HitTable<2, 4> = HitTable::new().with_clip(anim, &k).with_clip(anim, &k);
    assert_eq!((h.n_boxes, h.n_keys), (1, 3), "el segundo clip no cabe entero y no entra");
    let h = h.with(Hitbox::NONE).with(Hitbox::NONE);
    assert_eq!(h.n_boxes, 2);
    // archivo danado: cuentas y rangos fuera de la tabla no rompen nada, la caja queda apagada
    let mut bad = h;
    (bad.n_boxes, bad.n_keys) = (200, 200);
    bad.boxes[0].first_key = 250;
    bad.boxes[1] = Hitbox::fixed(HitRole::Both, 0.0, 0.0, Shape::Box { hw: -5.0, hh: f32::NAN });
    assert_eq!(bad.at(0.0, 0.0, 200, 1.0).iter().count(), 1);
    let s = bad.sanitized();
    assert_eq!((s.n_boxes, s.n_keys, s.boxes[1].shape), (2, 4, Shape::Box { hw: 0.0, hh: 0.0 }));
    // claves desordenadas: `sanitized` las deja sin retroceder
    let mut un: HitTable<1, 3> = HitTable::new().with_clip(anim, &k);
    for (k, t) in un.keys.iter_mut().zip([-1.0, 2.0, 1.0]) {
        k.t = t;
    }
    assert_eq!(un.sanitized().keys.map(|k| k.t), [0.0, 2.0, 2.0]);
}

#[test]
fn part_tilted_sample_keys_and_box_list_work() {
    let p = Part::tilted(0.0, 0.0, 90.0, 20.0, 5.0);
    let (ew, eh) = p.extents();
    assert!((ew - 5.0).abs() < 1e-4 && (eh - 20.0).abs() < 1e-4);
    assert!(p.touches_circle(0.0, 19.0, 2.0));
    assert!(!p.touches_circle(19.0, 0.0, 2.0));
    assert!(p.touches_box(0.0, 19.0, 3.0, 3.0));
    let keys = [[0.0f32, 10.0], [10.0, 30.0]];
    assert_eq!(sample_keys(&keys, -5.0), [0.0, 10.0]);
    assert_eq!(sample_keys(&keys, 5.0), [5.0, 20.0]);
    assert_eq!(sample_keys(&keys, 20.0), [10.0, 30.0]);
    let mut list: BoxList<2> = BoxList::new();
    let b = PlacedBox { x: 1.0, y: 2.0, shape: Shape::Circle { r: 3.0 }, role: HitRole::Hurt };
    list.push(b);
    list.push(b);
    list.push(b); // overflow se ignora
    assert_eq!(list.len(), 2);
    assert!(!list.is_empty());
    assert_eq!(list.as_slice()[0].x, 1.0);
}
