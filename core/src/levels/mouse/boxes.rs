//! Medidas de colliders y curvas sacadas de `trace_mouse_20261221_222917` (`_boss.csv` filas `B`/`A`, `_av.jsonl` `bx`).
//! Todo relativo al transform del jefe; las cajas de la lata se escriben mirando a la izquierda (`scale.x` = 1).

/// Caja (dx, dy, semiancho, semialto).
pub type Rel = (f32, f32, f32, f32);

/// `Mouse_Can`: cuerpo quieto (f0: centro 408.41,-123.78 con la lata en 407,-105).
pub const CAN_BODY: Rel = (1.41, -18.8, 103.6, 150.2);
/// El mismo cuerpo aplastado durante la embestida (f1086).
pub const CAN_BODY_DASH: Rel = (0.0, -28.0, 100.0, 140.0);
/// Hijo `Hitbox` con el canon fuera (f1260-1330).
pub const CANNON_BOX: Rel = (-18.0, 189.0, 77.0, 108.0);
/// `Hitbox` durante `Dash_Start`: (cuadro desde que empieza, caja). Activa desde el 42 (f870 = 828 + 42).
pub const DASH_START_BOX: [(u16, Rel); 9] = [
    (42, (-49.0, 164.0, 65.0, 82.0)),
    (104, (-40.0, 148.0, 64.0, 68.0)),
    (112, (-4.0, 163.0, 60.0, 86.0)),
    (117, (6.0, 203.0, 60.0, 124.0)),
    (121, (3.0, 222.0, 63.0, 139.0)),
    (141, (-13.0, 219.0, 79.0, 135.0)),
    (149, (-19.0, 156.0, 86.0, 91.0)),
    (152, (-42.0, 122.0, 109.0, 61.0)),
    (157, (-119.0, 109.0, 98.0, 73.0)),
];
/// `Hitbox` mientras corre.
pub const DASH_RUN_BOX: Rel = (-125.0, 84.0, 99.0, 83.0);
/// `Hitbox` durante `Dash_End`; se apaga a los 106 cuadros (f1163).
pub const DASH_END_BOX: [(u16, Rel); 11] = [
    (0, (-136.0, 69.0, 111.0, 67.0)),
    (8, (-125.0, -13.0, 95.0, 89.0)),
    (16, (-94.0, -12.0, 50.0, 115.0)),
    (21, (-71.0, 42.0, 61.0, 112.0)),
    (24, (-59.0, 160.0, 70.0, 122.0)),
    (27, (-36.0, 192.0, 66.0, 132.0)),
    (68, (-20.0, 193.0, 53.0, 126.0)),
    (87, (13.0, 172.0, 57.0, 105.0)),
    (98, (25.0, 155.0, 69.0, 88.0)),
    (104, (25.0, 104.0, 70.0, 36.0)),
    (106, (0.0, 0.0, 0.0, 0.0)),
];

/// La caja de la clave en `t` (la ultima alcanzada).
pub fn sample(keys: &[(u16, Rel)], t: u16) -> Option<Rel> {
    keys.iter().rev().find(|(at, _)| *at <= t).map(|(_, b)| *b).filter(|b| b.2 > 0.0)
}

/// Altura del centro de la caja grande del raton sobre el carrito mientras la tijera sube (f2176-2207).
pub const RISE_UP: [f32; 31] = [
    20.0, 17.0, 30.0, 43.0, 56.0, 67.0, 78.0, 91.0, 104.0, 117.0, 131.0, 144.0, 156.0, 169.0, 181.0, 192.0, 203.0,
    215.0, 228.0, 240.0, 255.0, 267.0, 276.0, 283.0, 285.0, 282.0, 277.0, 273.0, 269.0, 267.0, 272.0,
];
/// Lo mismo al bajar (f2406-2444).
pub const RISE_DOWN: [f32; 39] = [
    272.0, 277.0, 285.0, 292.0, 289.0, 278.0, 264.0, 251.0, 239.0, 227.0, 216.0, 205.0, 193.0, 181.0, 167.0, 152.0,
    138.0, 128.0, 118.0, 107.0, 95.0, 82.0, 69.0, 56.0, 42.0, 26.0, 13.0, 4.0, -1.0, -2.0, 3.0, 8.0, 10.0, 12.0, 14.0,
    16.0, 18.0, 18.0, 20.0,
];
/// Cajas del raton de la lata rota respecto al carrito: la grande y la de la cabeza, 165 px arriba.
pub const MOUSE_DX: f32 = -20.0;
pub const MOUSE_BIG: (f32, f32) = (90.0, 100.0);
pub const MOUSE_HEAD: (f32, f32, f32) = (165.0, 35.0, 64.5);
/// Llamas respecto a (x del carrito, centro de la caja grande), f2352.
pub const FLAMES: [Rel; 4] =
    [(418.0, 36.0, 74.0, 71.3), (296.0, -75.0, 190.5, 55.0), (-456.0, 32.0, 74.0, 73.7), (-334.0, -83.0, 190.5, 55.0)];
