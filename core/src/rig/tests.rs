//! Titeres: curvas, piezas unidas y archivos danados. El arte es el de `levels/custom/tests/fixtures/arte`.
use super::*;
use crate::levels::custom::codec::crc32;
use std::vec::Vec;

const FILE: &[u8] = include_bytes!("../levels/custom/tests/fixtures/arte/arte.charte");

fn pose(rig: u16, clip: u16, t: f32, at: Affine) -> Vec<SpriteDraw> {
    let art = Art::open(FILE).unwrap();
    let mut buf = [SpriteDraw::default(); 32];
    let mut out = DrawList::new(&mut buf);
    draw(&art, rig, Play { clip, t }, None, Look { at, z: 0, alpha: 1.0, flash: false }, &mut out);
    out.sort();
    out.as_slice().to_vec()
}

fn mid(d: &SpriteDraw) -> (f32, f32) {
    ((d.quad[0] + d.quad[4]) * 0.5, (d.quad[1] + d.quad[5]) * 0.5)
}

fn near(a: (f32, f32), b: (f32, f32)) -> bool {
    (a.0 - b.0).abs() < 0.01 && (a.1 - b.1).abs() < 0.01
}

#[test]
fn hermite_matches_unity() {
    // AnimationCurve de anim_level_flying_genie_genie_intro_end: extremos y pendientes exactos, sin pasar por enteros
    assert_eq!((hermite(0.0, 3.5, 9.0, -2.25, 1.0), hermite(1.0, 3.5, 9.0, -2.25, 1.0)), (3.5, -2.25));
    // con las dos tangentes de la recta es una recta; con tangentes planas es smoothstep
    assert!((hermite(0.3, 0.0, 10.0, 10.0, 10.0) - 3.0).abs() < 1e-5);
    assert!((hermite(0.25, 0.0, 0.0, 1.0, 0.0) - 0.15625).abs() < 1e-6);
}

#[test]
fn children_follow_every_change_of_their_parent() {
    // brazo en (10, 20) del torso; su pivote esta a 2 px de su borde: el dibujo va de -1 a 29 (con 1 px de margen)
    let rest = pose(0, 1, 0.0, Affine::ID);
    let hand = rest.iter().find(|d| d.z == 2).unwrap();
    let (hx, hy) = mid(hand);
    for (x, y, deg, sx, sy) in [(100.0, -40.0, 0.0, 1.0, 1.0), (0.0, 0.0, 90.0, 1.0, 1.0), (5.0, 5.0, 30.0, -2.0, 0.5)]
    {
        let at = Affine::trs(x, y, deg, sx, sy);
        let moved = pose(0, 1, 0.0, at);
        assert!(near(mid(moved.iter().find(|d| d.z == 2).unwrap()), at.apply(hx, hy)));
    }
    // a mitad del golpe el brazo apunta hacia arriba y la mano esta en su punta: (10, 20) + 26 px hacia arriba
    let up = pose(0, 1, 0.25, Affine::ID);
    let up = mid(up.iter().find(|d| d.z == 2).unwrap());
    assert!(near(up, (10.0 - (hy - 20.0), 20.0 + (hx - 10.0))), "{up:?}");
}

#[test]
fn clips_wrap_wait_and_flip_through_frames() {
    let y = |clip, t| mid(pose(0, clip, t, Affine::ID).iter().find(|d| d.z == 0).unwrap()).1;
    let base = y(0, 0.0);
    assert!((y(0, 1.0) - base - 10.0).abs() < 1e-3 && (y(0, 0.5) - base - 5.0).abs() < 1e-3);
    assert_eq!(y(0, 2.5), y(0, 0.5), "en bucle");
    assert!((y(0, -0.5) - y(0, 1.5)).abs() < 1e-3, "tambien hacia atras");
    assert_eq!(y(2, 9.0), y(2, 1.0), "sin bucle espera al final");
    let eye = |t| pose(0, 0, t, Affine::ID).iter().find(|d| d.z == 3).unwrap().src;
    assert!(eye(0.0) == eye(0.49) && eye(0.0) != eye(0.51), "2 cuadros por segundo");
}

#[test]
fn damaged_files_are_rejected_and_never_panic() {
    assert_eq!(Art::open(&[]).err(), Some(ArtError::Truncated));
    assert_eq!(Art::open(&FILE[..FILE.len() - 1]).err(), Some(ArtError::Truncated));
    let with = |at: usize, b: u8| {
        let mut f = FILE.to_vec();
        f[at] = b;
        f
    };
    assert_eq!(Art::open(&with(0, b'X')).err(), Some(ArtError::BadMagic));
    assert_eq!(Art::open(&with(4, 9)).err(), Some(ArtError::BadVersion(9)));
    assert_eq!(Art::open(&with(200, FILE[200] ^ 1)).err(), Some(ArtError::BadCrc));
    // contenidos al azar con el sello correcto: o se rechazan, o se dibujan sin salirse de nada
    let mut rng = 0x9E37_79B9u32;
    let mut next = || {
        rng ^= rng << 13;
        rng ^= rng >> 17;
        rng ^= rng << 5;
        rng
    };
    let (mut fine, mut buf) = (0, [SpriteDraw::default(); 64]);
    for _ in 0..20_000 {
        let mut f = FILE.to_vec();
        for _ in 0..1 + next() % 3 {
            let at = 16 + next() as usize % 1400;
            f[at] = next() as u8;
        }
        let crc = crc32(&f[16..]);
        f[12..16].copy_from_slice(&crc.to_le_bytes());
        let Ok(art) = Art::open(&f) else { continue };
        fine += 1;
        for rig in 0..3 {
            for clip in 0..3 {
                let mut out = DrawList::new(&mut buf);
                let look = Look { at: Affine::ID, z: 0, alpha: 1.0, flash: true };
                draw(&art, rig, Play { clip, t: next() as f32 * 1e-7 }, None, look, &mut out);
            }
        }
        let _ = (art.binds().count(), art.layers().count(), art.page(next() as usize % 9));
    }
    assert!(fine > 2000, "{fine}");
}
