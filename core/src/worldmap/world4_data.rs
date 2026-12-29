// Generado por tools/pack_world4_map.py desde scene_map_world_4.unity. No editar a mano.
use super::When::*;
use super::*;

// Map.cameraProperties.bounds
pub const LEFT: f32 = -8.23;
pub const RIGHT: f32 = 18.3;
pub const BOTTOM: f32 = -6.2;
pub const TOP: f32 = 14.4;
// Map.firstNode + returnPositions.singlePlayer
pub const SPAWN: (f32, f32) = (-5.420, -4.070);

pub const WALLS: &[Wall] = &[
    // orilla
    Wall { gate: 0, when: Always, points: &[
        [-7.462, -6.282], [-7.795, -4.876], [-7.449, -3.735], [-7.027, -2.837], [-6.285, -2.534],
        [-5.419, -2.170], [-4.727, -0.823], [-4.622, 1.995], [-4.248, 2.872], [-3.859, 1.819],
        [-3.423, 1.280], [-3.025, 0.986], [-2.427, 0.716], [-3.320, 0.120], [-3.328, -0.348],
        [-2.495, -0.773], [-2.327, -0.703], [-0.682, 0.565], [-0.070, 0.258], [0.456, 1.237],
        [0.830, 1.626], [1.372, 1.384], [1.064, 0.995], [0.463, 0.101], [0.470, -0.111],
        [0.663, -0.287], [-0.577, -1.230], [-0.539, -1.757], [0.260, -2.174], [0.422, -2.083],
        [1.377, -1.247], [1.769, -1.472], [1.767, -1.648], [1.837, -1.908], [2.082, -2.059],
        [2.499, -2.093], [2.741, -1.926], [2.860, -1.125], [3.792, -0.165], [4.326, -0.391],
        [3.331, -1.813], [3.225, -2.445], [3.511, -2.689], [3.904, -2.743], [3.835, -2.957],
        [1.310, -4.741], [-2.175, -5.597], [-4.025, -5.785], [-4.486, -6.131], [-8.139, -6.128],
    ] },
    // world4_door_locked
    Wall { gate: MAP4_GATE_DICE, when: Closed, points: &[
        [2.163, -1.903], [3.593, -2.583], [3.635, -1.667], [2.343, -1.061],
    ] },
];

pub const CIRCLES: &[Circle] = &[
    Circle { gate: MAP4_GATE_DICE, when: Open, x: -2.040, y: 1.849, r: 0.056 }, // Flag_DicePalace
    Circle { gate: MAP4_GATE_DEVIL, when: Open, x: 4.320, y: -1.571, r: 0.056 }, // Flag_Devil
];

// MapLayerChanger: al cruzarlos el jugador cambia de orden de dibujo (negativo: detras de la montana).
pub const PASSAGES: &[Passage] = &[
];

// MapLevelLoader: posicion + interactionPoint, interactionDistance y returnPositions.singlePlayer
pub const ENTRIES: &[EntryDef] = &[
    EntryDef { id: ENTRY_DICE_PALACE, point: (1.144, 2.046), distance: 1.00, ret: (0.614, 0.886) },
    EntryDef { id: ENTRY_DEVIL, point: (4.182, 0.301), distance: 1.00, ret: (3.642, -0.729) },
    EntryDef { id: ENTRY_HELL_EXIT, point: (-6.630, -5.170), distance: 1.50, ret: (-5.420, -4.070) },
];

pub const COIN: (f32, f32, f32) = (-2.874, 0.353, 0.117);

// MapZoomOut: al subir la escalera del casino la camara se aleja.
pub const ZOOM: ZoomOut = ZoomOut { x: 1.150, y: 1.940, area: (0.614, 2.211, 1.428, 3.481), max: 5.98 };

// ChangeLightingZone: en la cueva de la entrada el jugador va a oscuras.
pub const SHADE: Shade = Shade { x: -6.630, y: -5.170, area: (-5.282, -5.579, 8.295, 5.093), reach: 5.0, min: 0.2647 };
