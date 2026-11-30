// Generado por tools/gen_collider_curves.py (m_FloatCurves de colliders y m_PositionCurves de hijos). NO editar a mano.
// Un arreglo por Animator con una entrada por estado de la capa 0 (mismo orden que anim_*_gen.rs).
// target: 0 collider de la raiz, 1 hijo (TaurusCollider / Beam). prop: 0 enabled, 1 offset.x,
// 2 offset.y, 3 radius, 4 size.x, 5 size.y, 6/7 localPosition x/y del hijo (m_PositionCurves).
// Pendientes infinitas = escalon.
#![allow(clippy::approx_constant, clippy::excessive_precision, clippy::unreadable_literal)]
use super::colliders::{Key, Track};

pub static LADY: [&[Track]; 28] = [
    // anim_level_flying_blimp_blimp_intro_start
    &[],
    // anim_level_flying_blimp_blimp_dash_start
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 80.0f32, i: 0.0f32, o: 297.59998f32 }, Key { t: 0.125f32, v: 117.2f32, i: 192.68576f32, o: 192.68571f32 }, Key { t: 0.41666666f32, v: 142.8f32, i: 87.77146f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: 25.0f32, i: 0.0f32, o: 94.079994f32 }, Key { t: 0.41666666f32, v: 64.2f32, i: 94.079994f32, o: 0.0f32 }] }, Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 110.0f32, i: 0.0f32, o: 48.0f32 }, Key { t: 0.41666666f32, v: 130.0f32, i: 48.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_dash_hold
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 146.3f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.041666668f32, v: 146.3f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: 66.3f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.041666668f32, v: 66.3f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 142.1f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.041666668f32, v: 142.1f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_dash_finish
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 60.1f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.125f32, v: 60.1f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 120.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.125f32, v: 120.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: 53.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.125f32, v: 53.0f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_dash_deflate
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 151.8f32, i: 0.0f32, o: 33.599854f32 }, Key { t: 0.041666668f32, v: 153.2f32, i: -26.39996f32, o: -26.399963f32 }, Key { t: 0.083333336f32, v: 149.6f32, i: -32.399952f32, o: -32.399963f32 }, Key { t: 0.125f32, v: 150.5f32, i: -226.80005f32, o: -226.80008f32 }, Key { t: 0.16666667f32, v: 130.7f32, i: -457.19998f32, o: -457.2f32 }, Key { t: 0.20833333f32, v: 112.4f32, i: -241.2001f32, o: -241.20003f32 }, Key { t: 0.25f32, v: 110.6f32, i: -43.200073f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: 64.4f32, i: 0.0f32, o: -36.0f32 }, Key { t: 0.125f32, v: 59.9f32, i: -34.80002f32, o: -34.80002f32 }, Key { t: 0.20833333f32, v: 57.1f32, i: -268.8f32, o: -268.8f32 }, Key { t: 0.25f32, v: 36.1f32, i: -503.99997f32, o: 0.0f32 }] }, Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 130.0f32, i: 0.0f32, o: -29.40001f32 }, Key { t: 0.16666667f32, v: 125.1f32, i: 44.10002f32, o: 44.10003f32 }, Key { t: 0.20833333f32, v: 130.0f32, i: -61.199936f32, o: -61.19995f32 }, Key { t: 0.25f32, v: 120.0f32, i: -239.99992f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_dash_dashing
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 72.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 120.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: 50.2f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_summon_start
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 74.1f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.5833333f32, v: 74.1f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: 87.6f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.5833333f32, v: 87.6f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 110.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.5833333f32, v: 110.0f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_summon_finish
    &[Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: 86.3f32, i: 0.0f32, o: -197.76003f32 }, Key { t: 0.20833333f32, v: 45.1f32, i: -197.76003f32, o: 0.0f32 }] }, Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 57.6f32, i: 0.0f32, o: 188.40005f32 }, Key { t: 0.083333336f32, v: 73.3f32, i: 151.40005f32, o: 151.40001f32 }, Key { t: 0.20833333f32, v: 87.6f32, i: 114.39998f32, o: 0.0f32 }] }, Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 110.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.16666667f32, v: 110.0f32, i: 64.80003f32, o: 64.80003f32 }, Key { t: 0.20833333f32, v: 115.4f32, i: 129.60005f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_tornado_start
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 81.9f32, i: 0.0f32, o: 267.84f32 }, Key { t: 0.20833333f32, v: 137.7f32, i: 207.12015f32, o: 207.12006f32 }, Key { t: 0.25f32, v: 143.8f32, i: 171.60007f32, o: 171.60007f32 }, Key { t: 0.45833334f32, v: 184.8f32, i: 259.19998f32, o: 259.19998f32 }, Key { t: 0.6666667f32, v: 251.8f32, i: 77.279976f32, o: 77.27998f32 }, Key { t: 1.0833334f32, v: 182.2f32, i: -294.12015f32, o: -294.12015f32 }, Key { t: 1.1666666f32, v: 147.1f32, i: -421.20032f32, o: 0.0f32 }] }, Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 110.0f32, i: 0.0f32, o: 24.799988f32 }, Key { t: 0.25f32, v: 116.2f32, i: 25.599995f32, o: 25.599995f32 }, Key { t: 0.6666667f32, v: 127.2f32, i: 27.599997f32, o: 27.599998f32 }, Key { t: 1.0833334f32, v: 139.2f32, i: -40.800034f32, o: -40.800034f32 }, Key { t: 1.1666666f32, v: 130.0f32, i: -110.40006f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: 24.91f32, i: 0.0f32, o: 8.112002f32 }, Key { t: 0.20833333f32, v: 26.6f32, i: 24.455984f32, o: 24.455986f32 }, Key { t: 0.25f32, v: 28.3f32, i: 84.839966f32, o: 84.83998f32 }, Key { t: 0.6666667f32, v: 82.0f32, i: 12.840036f32, o: 12.839996f32 }, Key { t: 1.0833334f32, v: 39.0f32, i: -103.2001f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_tornado_hold
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 147.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.29166666f32, v: 147.0f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_tornado_finish
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 147.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.083333336f32, v: 100.0f32, i: 0.00010085105f32, o: 0.0f32 }] }, Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 130.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.083333336f32, v: 110.0f32, i: 4.291534e-05f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_shoot_start
    &[Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 110.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.16666667f32, v: 110.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 80.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.16666667f32, v: 80.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: 25.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.16666667f32, v: 25.0f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_shoot_end
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 80.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.5416666f32, v: 80.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: 25.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.5416666f32, v: 25.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 110.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.5416666f32, v: 110.0f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_die
    &[],
    // anim_level_flying_blimp_blimp_taurus_idle
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 180.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.6666667f32, v: 180.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 160.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.6666667f32, v: 160.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: 13.5f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.6666667f32, v: 13.5f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_taurus_attack
    &[Track { target: 1, prop: 6, keys: &[Key { t: 0.0f32, v: -344.54486f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.41666666f32, v: 117.0f32, i: -0.00024844217f32, o: 0.0f32 }, Key { t: 0.45833334f32, v: -46.0f32, i: 0.0007756393f32, o: 0.0f32 }, Key { t: 0.5f32, v: -37.0f32, i: 6.4850035e-05f32, o: 0.0f32 }] }, Track { target: 1, prop: 7, keys: &[Key { t: 0.0f32, v: 167.41931f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.41666666f32, v: 4.8760223f32, i: -33.827312f32, o: -33.827095f32 }, Key { t: 0.45833334f32, v: 1.0f32, i: -3.8230144e-05f32, o: 0.0f32 }, Key { t: 0.5f32, v: 1.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 160.0f32, i: 0.0f32, o: -89.39996f32 }, Key { t: 0.16666667f32, v: 145.1f32, i: -80.69998f32, o: -80.69998f32 }, Key { t: 0.25f32, v: 139.1f32, i: -3.6000316f32, o: -3.6000443f32 }, Key { t: 0.33333334f32, v: 144.5f32, i: 243.60007f32, o: 243.60008f32 }, Key { t: 0.375f32, v: 162.1f32, i: -184.20003f32, o: -184.19987f32 }, Key { t: 0.45833334f32, v: 96.2f32, i: -178.91982f32, o: -178.92001f32 }, Key { t: 0.6666667f32, v: 186.4f32, i: 195.47945f32, o: 195.47998f32 }, Key { t: 0.8333333f32, v: 179.4f32, i: -42.00003f32, o: 0.0f32 }] }, Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 215.5f32, i: 0.0f32, o: 82.400024f32 }, Key { t: 0.25f32, v: 236.1f32, i: 32.200012f32, o: 32.200012f32 }, Key { t: 0.33333334f32, v: 234.6f32, i: -210.00005f32, o: -210.00005f32 }, Key { t: 0.375f32, v: 217.85f32, i: -4269.2993f32, o: -4269.3f32 }, Key { t: 0.45833334f32, v: -460.2f32, i: -3247.8982f32, o: -3247.8997f32 }, Key { t: 0.8333333f32, v: 155.1f32, i: 1640.8005f32, o: 0.0f32 }] }, Track { target: 0, prop: 0, keys: &[Key { t: 0.0f32, v: 1.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.125f32, v: 1.0f32, i: 0.0f32, o: f32::INFINITY }, Key { t: 0.41666666f32, v: 0.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.45833334f32, v: 0.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.6666667f32, v: 0.0f32, i: 0.0f32, o: f32::INFINITY }, Key { t: 0.8333333f32, v: 1.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 1, prop: 0, keys: &[Key { t: 0.0f32, v: 0.0f32, i: 0.0f32, o: f32::INFINITY }, Key { t: 0.41666666f32, v: 1.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.45833334f32, v: 1.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 1, prop: 4, keys: &[Key { t: 0.0f32, v: 1.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.41666666f32, v: 436.7f32, i: 1572.0222f32, o: 1572.0219f32 }, Key { t: 0.45833334f32, v: 721.51f32, i: 0.003793461f32, o: 0.0f32 }, Key { t: 0.5f32, v: 710.86f32, i: -4.011896e-05f32, o: 0.0f32 }, Key { t: 0.5416667f32, v: 853.2f32, i: 142.08034f32, o: 142.0793f32 }, Key { t: 0.7083333f32, v: 860.6f32, i: 8.519752e-07f32, o: 0.0f32 }, Key { t: 0.75f32, v: 702.8f32, i: -2934.3997f32, o: -2934.4f32 }, Key { t: 0.8333333f32, v: 493.8f32, i: -7.260811e-05f32, o: 0.0f32 }] }, Track { target: 1, prop: 5, keys: &[Key { t: 0.0f32, v: 1.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.45833334f32, v: 134.37f32, i: 0.00018595347f32, o: 0.0f32 }] }, Track { target: 1, prop: 1, keys: &[Key { t: 0.0f32, v: 0.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.41666666f32, v: -7.8f32, i: -32.509094f32, o: -32.50909f32 }, Key { t: 0.45833334f32, v: -14.9f32, i: -340.80002f32, o: -340.79996f32 }, Key { t: 0.5f32, v: -177.8f32, i: -3508.7993f32, o: -3508.7996f32 }, Key { t: 0.5416667f32, v: -307.3f32, i: -2535.599f32, o: -2535.6006f32 }, Key { t: 0.5833333f32, v: -389.1f32, i: 0.0004386679f32, o: 0.0f32 }, Key { t: 0.6666667f32, v: -387.1f32, i: 63.999996f32, o: 64.0f32 }, Key { t: 0.7083333f32, v: -306.7f32, i: 2806.8018f32, o: 2806.8008f32 }, Key { t: 0.75f32, v: -153.2f32, i: 4444.7983f32, o: 4444.7983f32 }, Key { t: 0.7916667f32, v: 63.7f32, i: 4072.8008f32, o: 4072.8008f32 }, Key { t: 0.8333333f32, v: 186.2f32, i: 0.000102770086f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.25f32, v: -37.7f32, i: 0.0f32, o: 31.200024f32 }, Key { t: 0.33333334f32, v: -35.1f32, i: 91.200005f32, o: 91.20002f32 }, Key { t: 0.375f32, v: -28.8f32, i: 605.3997f32, o: 605.3999f32 }, Key { t: 0.45833334f32, v: 59.5f32, i: 441.78036f32, o: 441.77994f32 }, Key { t: 0.5416667f32, v: 44.83f32, i: -167.27167f32, o: -167.27142f32 }, Key { t: 0.8333333f32, v: -1.4f32, i: -158.50284f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_gemini
    &[Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 190.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.41666666f32, v: 190.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 0.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.41666666f32, v: 0.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: -40.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.41666666f32, v: -40.0f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_idle
    &[Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 110.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.8333333f32, v: 110.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 80.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.8333333f32, v: 80.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: 25.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.8333333f32, v: 25.0f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_intro_continue
    &[],
    // anim_level_flying_blimp_blimp_intro_end
    &[Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 110.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 1.125f32, v: 110.0f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_appear
    &[Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 110.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.5416667f32, v: 110.0f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_sagittarius_idle
    &[Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 150.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.45833334f32, v: 150.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: 20.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.45833334f32, v: 20.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 105.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.45833334f32, v: 105.0f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_sagittarius_attack
    &[Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 150.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.33333334f32, v: 150.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 105.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.33333334f32, v: 105.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: 20.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.33333334f32, v: 20.0f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_sagittarius_attack_start
    &[Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 150.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.083333336f32, v: 150.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 105.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.083333336f32, v: 105.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: 20.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.083333336f32, v: 20.0f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_sagittarius_attack_loop
    &[Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 150.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.041666668f32, v: 150.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 105.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.041666668f32, v: 105.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: 20.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.041666668f32, v: 20.0f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_gemini_attack
    &[Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 190.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 1.875f32, v: 190.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 0.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 1.875f32, v: 0.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: 0.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 1.875f32, v: 0.0f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_gemini_continue
    &[Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 190.0f32, i: 0.0f32, o: -72.0f32 }, Key { t: 0.41666666f32, v: 160.0f32, i: 1.3478595e-05f32, o: 7.6293945e-06f32 }, Key { t: 0.83333325f32, v: 190.0f32, i: 72.000046f32, o: 0.0f32 }] }, Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 0.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.83333325f32, v: 0.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: -20.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.83333325f32, v: -20.0f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_blimp_dash_effect
    &[],
];

pub static MOON: [&[Track]; 11] = [
    // anim_level_flying_blimp_moon_morph_start
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 10.42f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: -80.8f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 84.7f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_moon_morph_crazy_a
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 4.9f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.20833333f32, v: 4.9f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: -73.8f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.20833333f32, v: -73.8f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 92.8f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.20833333f32, v: 92.8f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_moon_morph_darken
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 7.6f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.29166666f32, v: 7.6f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: -76.7f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.29166666f32, v: -76.7f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 97.7f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.29166666f32, v: 97.7f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_moon_morph_crazy_b
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 8.67f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.45833334f32, v: 8.67f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: -72.6f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.45833334f32, v: -72.6f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 96.6f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.45833334f32, v: 96.6f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_moon_morph_end
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 16.0f32, i: 0.0f32, o: -156.8f32 }, Key { t: 0.25f32, v: -23.2f32, i: -59.50006f32, o: -59.5f32 }, Key { t: 0.5833333f32, v: -10.6f32, i: 318.09998f32, o: 318.09998f32 }, Key { t: 0.7083333f32, v: 64.2f32, i: 228.00012f32, o: 227.99998f32 }, Key { t: 0.9583333f32, v: 28.6f32, i: 264.03662f32, o: 264.03638f32 }, Key { t: 1.4166666f32, v: 335.9f32, i: 670.47266f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: -72.1f32, i: 0.0f32, o: 76.79999f32 }, Key { t: 0.25f32, v: -52.9f32, i: -22.350006f32, o: -22.35001f32 }, Key { t: 0.5833333f32, v: -93.4f32, i: 260.05005f32, o: 260.05002f32 }, Key { t: 0.7083333f32, v: -13.2f32, i: 641.59973f32, o: 0.0f32 }] }, Track { target: 0, prop: 3, keys: &[Key { t: 0.0f32, v: 78.4f32, i: 0.0f32, o: -13.600006f32 }, Key { t: 0.25f32, v: 75.0f32, i: 29.650005f32, o: 29.650005f32 }, Key { t: 0.5833333f32, v: 99.3f32, i: 412.8499f32, o: 412.84998f32 }, Key { t: 0.7083333f32, v: 193.4f32, i: 752.8002f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_moon_idle
    &[],
    // anim_level_flying_blimp_moon_death
    &[],
    // anim_level_flying_blimp_moon_attack_anticipation
    &[],
    // anim_level_flying_blimp_moon_attack
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 300.7f32, i: 0.0f32, o: 478.79993f32 }, Key { t: 0.083333336f32, v: 340.6f32, i: -996.60034f32, o: -996.60016f32 }, Key { t: 0.125f32, v: 237.6f32, i: -1086.0011f32, o: -1086.0001f32 }, Key { t: 0.16666667f32, v: 250.1f32, i: -1389.6002f32, o: -1389.6005f32 }, Key { t: 0.20833333f32, v: 121.8f32, i: -1977.603f32, o: -1977.6003f32 }, Key { t: 0.25f32, v: 85.3f32, i: -876.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_moon_attack_loop
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 11.1f32, i: 0.0f32, o: 30.857143f32 }, Key { t: 0.29166666f32, v: 20.1f32, i: 30.857143f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_moon_attack_to_idle
    &[Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 55.7f32, i: 0.0f32, o: 1646.4001f32 }, Key { t: 0.041666668f32, v: 124.3f32, i: 2115.6003f32, o: 2115.6f32 }, Key { t: 0.125f32, v: 339.7f32, i: 1181.9996f32, o: 1182.0f32 }, Key { t: 0.20833333f32, v: 321.3f32, i: -220.80095f32, o: 0.0f32 }] }],
];

pub static UFO_A: [&[Track]; 5] = [
    // None
    &[],
    // anim_level_flying_blimp_ufo_a_warning
    &[Track { target: 1, prop: 0, keys: &[Key { t: 0.0f32, v: 0.0f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_ufo_a_beam_start
    &[Track { target: 1, prop: 0, keys: &[Key { t: 0.0f32, v: 1.0f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_ufo_a_beam
    &[Track { target: 1, prop: 0, keys: &[Key { t: 0.0f32, v: 1.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 1, prop: 4, keys: &[Key { t: 0.0f32, v: 42.75f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.16666667f32, v: 42.75f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 1, prop: 5, keys: &[Key { t: 0.0f32, v: 664.5f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.16666667f32, v: 664.5f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_ufo_a_beam_end
    &[Track { target: 1, prop: 0, keys: &[Key { t: 0.0f32, v: 1.0f32, i: 0.0f32, o: f32::INFINITY }, Key { t: 0.083333336f32, v: 0.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 1, prop: 5, keys: &[Key { t: 0.0f32, v: 676.7f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.29166666f32, v: 676.7f32, i: 0.0f32, o: 0.0f32 }] }],
];

pub static UFO_B: [&[Track]; 5] = [
    // None
    &[],
    // anim_level_flying_blimp_ufo_b_beam_start
    &[Track { target: 1, prop: 0, keys: &[Key { t: 0.0f32, v: 1.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 1, prop: 4, keys: &[Key { t: 0.0f32, v: 42.75f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.041666668f32, v: 42.75f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 1, prop: 5, keys: &[Key { t: 0.0f32, v: 664.5f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.041666668f32, v: 664.5f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_ufo_b_beam
    &[Track { target: 1, prop: 0, keys: &[Key { t: 0.0f32, v: 1.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 1, prop: 4, keys: &[Key { t: 0.0f32, v: 42.75f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.16666667f32, v: 42.75f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 1, prop: 5, keys: &[Key { t: 0.0f32, v: 664.5f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.16666667f32, v: 664.5f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_ufo_b_beam_end
    &[Track { target: 1, prop: 0, keys: &[Key { t: 0.0f32, v: 1.0f32, i: 0.0f32, o: f32::INFINITY }, Key { t: 0.083333336f32, v: 0.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 1, prop: 5, keys: &[Key { t: 0.0f32, v: 661.4f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.29166666f32, v: 661.4f32, i: 0.0f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_ufo_b_warning
    &[],
];

pub static GEMINI_SHOT: [&[Track]; 1] = [
    // anim_level_flying_blimp_gemini_projectile
    &[Track { target: 0, prop: 4, keys: &[Key { t: 0.0f32, v: 40.0f32, i: 0.0f32, o: 1360.7999f32 }, Key { t: 0.041666668f32, v: 96.7f32, i: 1341.6005f32, o: 1341.6001f32 }, Key { t: 0.083333336f32, v: 151.8f32, i: 930.00006f32, o: 930.0f32 }, Key { t: 0.125f32, v: 174.2f32, i: -83.99978f32, o: -83.99994f32 }, Key { t: 0.16666667f32, v: 144.8f32, i: 723.6005f32, o: 723.60034f32 }, Key { t: 0.20833333f32, v: 234.5f32, i: 242.40038f32, o: 242.40039f32 }, Key { t: 0.25f32, v: 165.0f32, i: -1702.7997f32, o: -1702.7998f32 }, Key { t: 0.33333334f32, v: 20.2f32, i: -1737.6008f32, o: 0.0f32 }] }, Track { target: 0, prop: 1, keys: &[Key { t: 0.0f32, v: 15.9f32, i: 0.0f32, o: 1332.0f32 }, Key { t: 0.041666668f32, v: 71.4f32, i: 2612.4001f32, o: 2612.4001f32 }, Key { t: 0.083333336f32, v: 233.6f32, i: 4411.4404f32, o: 4411.4404f32 }, Key { t: 0.125f32, v: 439.02f32, i: -1057.1974f32, o: -1057.1995f32 }, Key { t: 0.16666667f32, v: 145.5f32, i: -1435.4402f32, o: -1435.439f32 }, Key { t: 0.20833333f32, v: 319.4f32, i: 5562.596f32, o: 5562.6f32 }, Key { t: 0.25f32, v: 609.05f32, i: 6367.919f32, o: 6367.9204f32 }, Key { t: 0.29166666f32, v: 850.06f32, i: -3866.995f32, o: -3866.9958f32 }, Key { t: 0.33333334f32, v: 286.8f32, i: -13518.234f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: -0.96f32, i: 0.0f32, o: -56.159996f32 }, Key { t: 0.041666668f32, v: -3.3f32, i: -11.879982f32, o: -11.879997f32 }, Key { t: 0.125f32, v: -0.6f32, i: -18.840015f32, o: -18.839996f32 }, Key { t: 0.16666667f32, v: -3.52f32, i: 16.800032f32, o: 16.800018f32 }, Key { t: 0.20833333f32, v: 0.8f32, i: 40.24002f32, o: 40.240017f32 }, Key { t: 0.33333334f32, v: -2.1f32, i: -23.200024f32, o: 0.0f32 }] }, Track { target: 0, prop: 0, keys: &[Key { t: 0.0f32, v: 1.0f32, i: 0.0f32, o: f32::INFINITY }, Key { t: 0.375f32, v: 0.0f32, i: 0.0f32, o: 0.0f32 }] }],
];

pub static GEMINI: [&[Track]; 3] = [
    // anim_level_flying_blimp_gemini_sphere_intro
    &[Track { target: 0, prop: 0, keys: &[Key { t: 0.0f32, v: 0.0f32, i: 0.0f32, o: f32::INFINITY }, Key { t: 0.125f32, v: 1.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.16666667f32, v: 1.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.20833333f32, v: 1.0f32, i: 0.0f32, o: 0.0f32 }, Key { t: 0.25f32, v: 1.0f32, i: 0.0f32, o: 0.0f32 }] }, Track { target: 0, prop: 2, keys: &[Key { t: 0.0f32, v: -233.29f32, i: 0.0f32, o: 2128.72f32 }, Key { t: 0.125f32, v: 32.8f32, i: 609.56104f32, o: 609.56006f32 }, Key { t: 0.16666667f32, v: -5.1f32, i: -415.2004f32, o: -415.19992f32 }, Key { t: 0.20833333f32, v: -1.8f32, i: 183.59985f32, o: 183.59999f32 }, Key { t: 0.25f32, v: 10.2f32, i: 287.99994f32, o: 0.0f32 }] }],
    // anim_level_flying_blimp_gemini_sphere_attack
    &[],
    // anim_level_flying_blimp_gemini_sphere_leave
    &[],
];

pub static SAG_STAR: [&[Track]; 2] = [
    // anim_level_flying_blimp_sagittarius_star_move
    &[],
    // anim_level_flying_blimp_star_death
    &[Track { target: 0, prop: 0, keys: &[Key { t: 0.0f32, v: 0.0f32, i: 0.0f32, o: 0.0f32 }] }],
];
