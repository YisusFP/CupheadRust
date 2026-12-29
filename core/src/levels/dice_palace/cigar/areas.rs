//! Colliders animados: curvas de `anim_level_dice_palace_cigar_*.anim` en cada cuadro de 60 Hz, en decimas de px.

/// Lo que se mueve en vertical el `BoxCollider2D` del jefe y su semialto.
pub type Tall = [i16; 2];

/// Valor de `table` en `ticks` cuadros (con decimales: los clips casi nunca empiezan en un cuadro justo), en px. `None` si ya
/// acabo.
pub fn tall(table: &[Tall], ticks: f32) -> Option<(f32, f32)> {
    let i = ticks as usize;
    let a = table.get(i)?;
    let b = table.get(i + 1).unwrap_or(a);
    let k = ticks - i as f32;
    let mix = |j: usize| (a[j] as f32 + (b[j] - a[j]) as f32 * k) * 0.1;
    Some((mix(0), mix(1)))
}

/// `cigar_teleport`. Al acabar la tabla (cuadro 36 de 24 fps) el collider se apaga.
#[rustfmt::skip]
pub const VANISH: [Tall; 90] = [
    [0, 2480], [0, 2480], [1, 2481], [2, 2482], [3, 2484], [4, 2487], [6, 2490], [8, 2493], [10, 2496], [13, 2500],
    [16, 2505], [19, 2510], [22, 2515], [25, 2520], [29, 2526], [32, 2531], [36, 2538], [40, 2544], [44, 2550],
    [49, 2557], [53, 2564], [57, 2570], [61, 2577], [66, 2584], [70, 2591], [75, 2598], [79, 2605], [83, 2612],
    [88, 2619], [92, 2626], [96, 2632], [100, 2639], [104, 2645], [108, 2651], [112, 2657], [115, 2663],
    [119, 2668], [122, 2673], [125, 2678], [128, 2683], [131, 2687], [133, 2691], [135, 2694], [137, 2697],
    [139, 2700], [140, 2702], [141, 2703], [141, 2704], [142, 2705], [142, 2705], [141, 2704], [140, 2703],
    [139, 2701], [138, 2698], [135, 2695], [133, 2691], [130, 2686], [126, 2680], [122, 2674], [118, 2667],
    [113, 2659], [107, 2650], [101, 2641], [95, 2630], [87, 2619], [80, 2606], [71, 2593], [62, 2578], [52, 2563],
    [42, 2546], [31, 2529], [19, 2510], [7, 2490], [-4, 2470], [1, 2453], [16, 2437], [35, 2419], [50, 2396],
    [53, 2366], [39, 2325], [-2, 2271], [-76, 2202], [-190, 2114], [-377, 2000], [-714, 1845], [-1005, 1660],
    [-1128, 1462], [-1183, 1266], [-1217, 1174], [-1217, 1174],
];

/// Cuadro en el que se enciende al reaparecer (4 de 24 fps).
pub const APPEAR_AT: f32 = 10.0;

/// `cigar_teleport_end` desde `APPEAR_AT`; despues ya mide lo normal.
#[rustfmt::skip]
pub const APPEAR: [Tall; 13] = [
    [-1459, 724], [-1453, 730], [-1411, 782], [-1336, 871], [-1235, 993], [-1112, 1142], [-972, 1310], [-820, 1493],
    [-661, 1684], [-501, 1877], [-344, 2066], [-196, 2244], [-61, 2407],
];

/// `cigar_demon`: cuanto se corre a los lados la caja del fantasma (da la vuelta cada 50 cuadros).
#[rustfmt::skip]
pub const GHOST_X: [i16; 50] = [
    -123, -121, -116, -108, -97, -84, -68, -51, -31, -11, 12, 35, 58, 83, 107, 131, 155, 179, 201, 223, 243, 262,
    278, 293, 305, 314, 321, 324, 324, 316, 302, 281, 256, 225, 192, 155, 116, 77, 36, -4, -42, -79, -113, -143,
    -168, -189, -203, -211, -212, -212,
];
