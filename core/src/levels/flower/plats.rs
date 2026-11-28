//! Plataformas de la flor (FlowerLevelPlatform): suben y bajan en ciclo de 3 s (EaseInOutSine);
//! al aterrizar el jugador bajan con un rebote y se quedan abajo hasta que se baja.
use super::consts::*;
use super::state::*;

fn ease_sine(a: f32, b: f32, p: f32) -> f32 {
    -(b - a) / 2.0 * (crate::math::cosf(core::f32::consts::PI * p) - 1.0) + a
}

pub fn init() -> [Plat; 3] {
    let mut p = [PLAT0; 3];
    for (i, pl) in p.iter_mut().enumerate() {
        let down = PLAT_START_DOWN[i];
        let (y, to) = if down { (PLAT_Y_DOWN, PLAT_Y_UP) } else { (PLAT_Y_UP, PLAT_Y_DOWN) };
        *pl = Plat { y, from: y, to, t: 0.0, mode: 0 };
    }
    p
}

/// `landed`: indice de la plataforma donde esta parado el jugador (-1 ninguna).
pub fn step(p: &mut [Plat; 3], landed: i8, dt: f32) {
    for (i, pl) in p.iter_mut().enumerate() {
        let on = landed == i as i8;
        match pl.mode {
            0 => {
                if on {
                    // aterrizaje: cae hasta -35 en (1 - y/-30) * 0.13 s
                    pl.mode = 1;
                    pl.from = pl.y;
                    pl.to = PLAT_Y_FALL;
                    pl.t = 0.0;
                    continue;
                }
                pl.t += dt / PLAT_TIME;
                if pl.t >= 1.0 {
                    pl.y = pl.to;
                    let (a, b) = (pl.to, pl.from);
                    pl.from = a;
                    pl.to = b;
                    pl.t -= 1.0;
                } else {
                    pl.y = ease_sine(pl.from, pl.to, pl.t);
                }
            }
            1 => {
                let dur = ((1.0 - pl.from / PLAT_Y_DOWN) * PLAT_FALL_TIME).max(0.001);
                pl.t += dt / dur;
                if pl.t >= 1.0 {
                    pl.y = PLAT_Y_FALL;
                    pl.mode = 2;
                    pl.from = PLAT_Y_FALL;
                    pl.to = PLAT_Y_DOWN;
                    pl.t = 0.0;
                } else {
                    // easeOutSine
                    let v = crate::math::sinf(pl.t * core::f32::consts::FRAC_PI_2);
                    pl.y = pl.from + (pl.to - pl.from) * v;
                }
            }
            2 => {
                pl.t += dt / PLAT_BOUNCE_TIME;
                if pl.t >= 1.0 {
                    pl.y = PLAT_Y_DOWN;
                    pl.mode = 3;
                } else {
                    pl.y = pl.from + (pl.to - pl.from) * pl.t;
                }
            }
            _ => {
                // abajo hasta que el jugador se baja; luego sube (up_cr)
                if !on {
                    pl.mode = 0;
                    pl.from = PLAT_Y_DOWN;
                    pl.to = PLAT_Y_UP;
                    pl.t = 0.0;
                }
            }
        }
    }
}

/// Cara superior de la plataforma i.
pub fn top(p: &[Plat; 3], i: usize) -> f32 {
    p[i].y + PLAT_TOP
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn platform_falls_on_landing_and_returns_up_after() {
        let mut p = init();
        for _ in 0..30 {
            step(&mut p, 1, 1.0 / 60.0);
        }
        assert_eq!(p[1].mode, 3);
        assert!((p[1].y - PLAT_Y_DOWN).abs() < 0.01);
        step(&mut p, -1, 1.0 / 60.0);
        assert_eq!(p[1].mode, 0);
        for _ in 0..175 {
            step(&mut p, -1, 1.0 / 60.0);
        }
        assert!((p[1].y - PLAT_Y_UP).abs() < 0.5);
    }
}
