//! Auditoria de hitboxes contra `trace_blimp_20261129_130144_av.jsonl` (Steam): cada snapshot `bx` trae
//! los Collider2D activos (centro y semiejes en mundo) y `sp` los SpriteRenderer (`b` = rect completo del
//! sprite, centrado en el pivote + (0.5 - pivot) * tamaño). Con el pivote de cada sprite (Assets/Sprite/*.asset)
//! se obtiene el transform y se compara el collider de Rust (offset del prefab o curva del clip).
use crate::levels::blimp::colliders::{child_box, child_pos};
use crate::levels::blimp::colliders_gen::LADY;
use crate::levels::blimp::{anim_lady_gen as la, consts::*};

/// Objeto de un snapshot: nombre (`o`), sprite (`s`, vacio en `bx`) y `b` = [cx, cy, hw, hh].
struct AvObj {
    o: String,
    s: String,
    b: [f32; 4],
}

struct AvFrame {
    f: u32,
    sp: Vec<AvObj>,
    bx: Vec<AvObj>,
}

fn field<'a>(obj: &'a str, key: &str) -> Option<&'a str> {
    let k = format!("\"{key}\":");
    let i = obj.find(&k)? + k.len();
    Some(&obj[i..])
}

fn str_field(obj: &str, key: &str) -> String {
    field(obj, key).and_then(|v| v.strip_prefix('"')).and_then(|v| v.split('"').next()).unwrap_or("").to_string()
}

/// Objetos `{...}` del arreglo `key` de una linea (los objetos no anidan llaves).
fn objs(line: &str, key: &str) -> Vec<AvObj> {
    let Some(rest) = field(line, key).and_then(|v| v.strip_prefix('[')) else { return Vec::new() };
    let mut out = Vec::new();
    let mut s = rest;
    while let Some(st) = s.find('{') {
        if s[..st].contains(']') {
            break; // fin del arreglo (entre objetos solo hay comas)
        }
        let en = st + s[st..].find('}').unwrap();
        let o = &s[st + 1..en];
        let b = field(o, "b").unwrap_or("[0,0,0,0]");
        let nums: Vec<f32> = b[1..b.find(']').unwrap()].split(',').map(|x| x.trim().parse().unwrap()).collect();
        out.push(AvObj { o: str_field(o, "o"), s: str_field(o, "s"), b: [nums[0], nums[1], nums[2], nums[3]] });
        s = &s[en + 1..];
    }
    out
}

fn load() -> Option<Vec<AvFrame>> {
    let path =
        std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("src/tests/traces/trace_blimp_20261129_130144_av.jsonl");
    let txt = std::fs::read_to_string(path).ok()?;
    let mut v = Vec::new();
    for l in txt.lines() {
        let f = field(l, "f").and_then(|x| x.split(|c| c == ',' || c == '}').next()).unwrap().parse().unwrap();
        if l.contains("\"bx\":") {
            v.push(AvFrame { f, sp: objs(l, "sp"), bx: objs(l, "bx") });
        }
    }
    Some(v)
}

fn near(a: f32, b: f32, eps: f32) -> bool {
    (a - b).abs() <= eps
}

/// TaurusCollider (BlimpLady/TaurusCollider): el clip Taurus_Attack anima su localPosition (m_PositionCurves),
/// no solo el collider. El transform de la jefa sale del circulo de Taurus_Idle (offset (180, 13.5)) del
/// snapshot anterior (la jefa no se mueve al embestir). El inicio del clip se busca en cuartos de cuadro
/// (el Animator de Steam corre con el deltaTime real).
#[test]
fn taurus_collider_follows_clip_position_curves() {
    let Some(frames) = load() else { return };
    let tracks = LADY[la::S_TAURUS_ATTACK as usize];
    let mut attacks = 0;
    let mut i = 0;
    while i < frames.len() {
        if !frames[i].bx.iter().any(|b| b.o == "BlimpLady/TaurusCollider") {
            i += 1;
            continue;
        }
        let idle = frames[..i].iter().rev().find(|fr| fr.sp.iter().any(|s| s.s.starts_with("taurus_idle"))).unwrap();
        let c = idle.bx.iter().find(|b| b.o == "BlimpLady").unwrap().b;
        let (tx, ty) = (c[0] - 180.0, c[1] - 13.5);
        let mut samples = Vec::new();
        while i < frames.len() {
            let Some(b) = frames[i].bx.iter().find(|b| b.o == "BlimpLady/TaurusCollider") else { break };
            samples.push((frames[i].f, b.b));
            i += 1;
        }
        let first = samples[0].0 as f32;
        let best = (0..240)
            .map(|q| {
                let f0 = first - 60.0 + q as f32 * 0.25;
                let err = samples.iter().fold(0.0f32, |m, (f, b)| {
                    let t = (*f as f32 - f0) / 60.0;
                    let Some((ox, oy, sx, sy)) = child_box(tracks, t, TAURUS_COLLIDER_DEFAULT) else { return 1e9 };
                    let (px, py) = child_pos(tracks, t, TAURUS_COLLIDER_POS);
                    let r = [tx + px + ox, ty + py + oy, sx * 0.5, sy * 0.5];
                    (0..4).fold(m, |m, k| m.max((r[k] - b[k]).abs()))
                });
                err
            })
            .fold(f32::MAX, f32::min);
        assert!(best < 2.0, "TaurusCollider a {best} px de Steam (ataque {attacks})");
        // y del collider: transform.y + 1 desde 0.5 s (antes quedaba en +167.4, arriba de la cabeza).
        assert!(samples.iter().skip(1).all(|(_, b)| near(b[1], ty + 1.0, 0.02)));
        attacks += 1;
    }
    assert_eq!(attacks, 2, "dos embestidas de Taurus en 130144");
}

/// Colliders de prefab respecto al transform (sprite con pivote centrado salvo el tornado: pivote y 0.3
/// de 772 px -> centro del sprite 154.4 por encima). Todos los snapshots coinciden con las constantes.
#[test]
fn prefab_colliders_match_steam_snapshots() {
    let Some(frames) = load() else { return };
    // (objeto, prefijo de sprite, desplazamiento centro del sprite - pivote, offset, semiejes)
    let star = |k: usize| (STAR_OFF_X[k], 0.0, STAR_R[k], STAR_R[k]);
    let cases: [(&str, &str, (f32, f32), (f32, f32, f32, f32)); 10] = [
        (
            "FlyingBlimp_ShootProjectile(Clone)",
            "blimp_ha",
            (0.0, 0.0),
            (SHOOT_OFF.0, SHOOT_OFF.1, SHOOT_HALF.0, SHOOT_HALF.1),
        ),
        (
            "FlyingBlimp_Tornado(Clone)",
            "tornado",
            (0.0, 154.4),
            (TORNADO_OFF.0, TORNADO_OFF.1, TORNADO_HALF.0, TORNADO_HALF.1),
        ),
        (
            "FlyingBlimp_EnemyA(Clone)",
            "b_blimp_enemy",
            (0.0, 0.0),
            (ENEMY_OFF.0, ENEMY_OFF.1, ENEMY_HALF.0, ENEMY_HALF.1),
        ),
        (
            "FlyingBlimp_EnemyB(Clone)",
            "a_blimp_enemy",
            (0.0, 0.0),
            (ENEMY_OFF.0, ENEMY_OFF.1, ENEMY_HALF.0, ENEMY_HALF.1),
        ),
        ("FlyingBlimp_UFO_A(Clone)", "blimp_moon_ufo", (0.0, 0.0), UFO_BOX[0]),
        ("FlyingBlimp_UFO_B(Clone)", "bronze_blimp_moon_ufo", (0.0, 0.0), UFO_BOX[1]),
        (
            "FlyingBlimp_Sagittarius_Main_Arrow(Clone)",
            "sagg_arrow",
            (0.0, 0.0),
            (MAIN_ARROW_OFF.0, MAIN_ARROW_OFF.1, MAIN_ARROW_HALF.0, MAIN_ARROW_HALF.1),
        ),
        ("FlyingBlimp_Sagittarius_Arrow(Clone)", "sagg_star", (0.0, 0.0), (0.0, 0.0, ARROW_R, ARROW_R)),
        ("FlyingBlimp_Star_C(Clone)", "blimp_star_c", (0.0, 0.0), star(2)),
        ("FlyingBlimp_Star_Pink(Clone)", "pink_blimp_star", (0.0, 0.0), star(3)),
    ];
    for (obj, spr, shift, (ox, oy, hw, hh)) in cases {
        let mut n = 0;
        for fr in &frames {
            let (sps, bxs): (Vec<_>, Vec<_>) =
                (fr.sp.iter().filter(|s| s.o == obj).collect(), fr.bx.iter().filter(|b| b.o == obj).collect());
            if sps.len() != 1 || bxs.len() != 1 || !sps[0].s.starts_with(spr) {
                continue;
            }
            let (s, b) = (sps[0].b, bxs[0].b);
            let (tx, ty) = (s[0] - shift.0, s[1] - shift.1);
            // Las estrellas voltean la raiz con escala -1 al azar (FlyingBlimpLevelStars.Start).
            let dx = if obj.contains("Star_") { (b[0] - tx).abs() * ox.signum() } else { b[0] - tx };
            let ok = near(dx, ox, 0.05) && near(b[1] - ty, oy, 0.05) && near(b[2], hw, 0.05) && near(b[3], hh, 0.05);
            assert!(ok, "{obj} cuadro {}: Steam {b:?} transform ({tx}, {ty}) vs Rust ({ox}, {oy}, {hw}, {hh})", fr.f);
            n += 1;
        }
        assert!(n > 0, "{obj} sin muestras");
    }
}

/// Rayo de los OVNIs (hijo Beam en (0, -360)): A siempre 42.75 x 664.5 (o 676.7 en beam_end); B mezcla
/// su 32x32 del prefab con 42.75 x 664.5 en Warning -> Beam_Start y en beam_end vuelve a 32 de ancho.
#[test]
fn ufo_beam_sizes_match_prefab_blend() {
    let Some(frames) = load() else { return };
    let (mut blends, mut ends) = (0, 0);
    for fr in &frames {
        for b in fr.bx.iter().filter(|b| b.o.ends_with("/Beam")) {
            let k = if b.o.contains("UFO_B") { 1 } else { 0 };
            let ufo = fr.sp.iter().filter(|s| b.o.starts_with(s.o.as_str()) && !s.o.ends_with("/Beam"));
            let u = ufo.min_by(|a, c| (a.b[0] - b.b[0]).abs().total_cmp(&(c.b[0] - b.b[0]).abs())).unwrap();
            assert!(near(b.b[0], u.b[0], 0.05) && near(b.b[1] - u.b[1], UFO_BEAM[k].1, 0.05), "{} en {}", b.o, fr.f);
            let (hw, hh) = (b.b[2], b.b[3]);
            if near(hh, UFO_BEAM_END_HALF_H[k], 0.05) {
                assert!(near(hw, UFO_BEAM_END_HALF_W[k], 0.05), "ancho de beam_end {hw} ({})", b.o);
                ends += 1;
            } else {
                let (dw, dh) = UFO_BEAM_PREFAB_HALF[k];
                let (fw, fh) = (UFO_BEAM[k].2, UFO_BEAM[k].3);
                if k == 0 {
                    // El prefab A ya mide 42.75 x 664.5: la mezcla no cambia el tamaño.
                    assert!(near(hw, fw, 0.05) && near(hh, fh, 0.05), "{} en {}: {hw} x {hh}", b.o, fr.f);
                    continue;
                }
                let wh = (hh - dh) / (fh - dh);
                assert!(wh > 0.5 - 1e-3 && wh <= 1.0 + 1e-3, "mezcla {wh} con el collider encendido");
                assert!(near((hw - dw) / (fw - dw), wh, 0.01), "ancho y alto con la misma mezcla");
                blends += (wh < 0.999) as u32;
            }
        }
    }
    assert!(blends >= 2 && ends >= 2, "muestras de mezcla {blends} y de beam_end {ends}");
}
