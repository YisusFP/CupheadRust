//! TreePlatformingLevelButterflySpawner y TreePlatformingLevelButterfly (SmallButterfly: decorado; la rosa es un
//! ParrySwitch que se apaga al pararla).
use super::super::camera::Cam;
use super::data::BUTTERFLY_SPAWNER;
use super::util::*;

pub const N_BUTTERFLIES: usize = 5;

#[derive(Clone, Copy, Default)]
pub struct Butterfly {
    pub active: bool,
    /// SelectColor: 1 amarilla, 2 morada, 3 rosa (ParrySwitch), 4 ninguna visible.
    pub color: u8,
    pub scale: i8,
    pub x: f32,
    pub y: f32,
    pub vx: f32,
    pub vy: f32,
    pub frame_t: f32,
    /// switch_y_cr: espera, lerp y velocidades.
    pub sy_wait: Wait,
    pub sy_t: f32,
    pub sy_time: f32,
    pub sy_to: f32,
    pub sy_lerp: bool,
    /// adjust_x_speed: espera y velocidad final (el bucle del C# nunca avanza su t: queda en endVel).
    pub ax_wait: Wait,
    pub ax_end: f32,
    pub ax_done: bool,
}

#[derive(Clone, Copy, Default)]
pub struct Spawner {
    /// spawner_cr: 0 initalDelay (6 s), 1 buscando hueco, 2 esperando delay, 3 yield tras el delay.
    pub phase: u8,
    pub wait: Wait,
    pub begun: bool,
    pub found: i8,
}

const VEL_X: (f32, f32) = (300.0, 600.0);

/// spawner_cr (Update). `px`, `py` = transform del jugador.
pub fn step_spawner(
    sp: &mut Spawner,
    bs: &mut [Butterfly; N_BUTTERFLIES],
    px: f32,
    py: f32,
    cam: &Cam,
    rng: &mut u32,
    dt: f32,
) {
    if !sp.begun {
        sp.begun = true;
        sp.wait = Wait::start(6.0, dt);
        return;
    }
    match sp.phase {
        0 | 2 => {
            if sp.wait.poll(dt) {
                sp.phase = if sp.phase == 0 { 1 } else { 3 };
                sp.found = -1;
            }
        }
        3 => sp.phase = 1, // yield return null tras el WaitForSeconds
        _ => {
            if sp.found >= 0 {
                spawn(&mut bs[sp.found as usize], cam, rng, dt);
                sp.wait = Wait::start(rnd(rng, (1.5, 3.0)), dt);
                sp.phase = 2;
                return;
            }
            if px < BUTTERFLY_SPAWNER.2 || py > BUTTERFLY_SPAWNER.3 {
                return;
            }
            // foreach hasta un hueco y yield return null (el spawn va en el cuadro siguiente)
            if let Some(k) = bs.iter().position(|b| !b.active) {
                sp.found = k as i8;
            }
        }
    }
}

fn spawn(b: &mut Butterfly, cam: &Cam, rng: &mut u32, dt: f32) {
    let on_left = rnd_bool(rng);
    let bd = cam_bounds(cam);
    let y = rnd(rng, (bd.2 + 50.0, bd.3 - 50.0));
    let x = if on_left { bd.0 - 50.0 } else { bd.1 + 50.0 };
    let vx = rnd(rng, VEL_X);
    let vy = rnd_int(rng, 100, 200) as f32;
    let vy = if !rnd_bool(rng) { -vy } else { vy };
    let color = rnd_int(rng, 1, 5) as u8;
    *b = Butterfly {
        active: true,
        color,
        scale: if on_left { 1 } else { -1 },
        x,
        y,
        vx: if on_left { vx } else { -vx },
        vy,
        ..Default::default()
    };
    // Setup(): Play("P" + Random.Range(1, 5)) y las corrutinas
    let _ = rnd_int(rng, 1, 5);
    b.sy_time = rnd(rng, (1.0, 2.0));
    b.sy_to = -b.vy;
    b.sy_wait = Wait::start(rnd(rng, (3.0, 6.0)), dt);
    let _ = rnd(rng, (1.0, 2.0));
    b.ax_end = if b.vx >= 0.0 { rnd(rng, VEL_X) } else { -rnd(rng, VEL_X) };
    b.ax_wait = Wait::start(rnd(rng, (4.0, 6.0)), dt);
}

/// Corrutinas de una mariposa activa (Update).
pub fn step(b: &mut Butterfly, cam: &Cam, rng: &mut u32, dt: f32) {
    if !b.active {
        return;
    }
    // check_dist_cr
    let (dx, dy) = (cam.x + cam.shake.0 - b.x, cam.y + cam.shake.1 - b.y);
    if dx * dx + dy * dy > 2000.0 * 2000.0 {
        b.active = false;
        return;
    }
    // move_cr: avanza velocity * Delta solo una vez cada 1/12 s
    b.frame_t += dt;
    if b.frame_t > 1.0 / 12.0 {
        b.frame_t -= 1.0 / 12.0;
        b.x += b.vx * dt;
        b.y += b.vy * dt;
    }
    // switch_y_cr
    if b.sy_lerp {
        if b.sy_t < b.sy_time {
            b.sy_t += dt;
            b.vy = -b.sy_to + 2.0 * b.sy_to * (b.sy_t / b.sy_time).clamp(0.0, 1.0); // Lerp(startVel, -startVel)
        } else {
            b.vy = b.sy_to;
            b.sy_t = 0.0;
            b.sy_to = -b.vy;
            b.sy_lerp = false;
            b.sy_wait = Wait::start(rnd(rng, (3.0, 6.0)), dt);
        }
    } else if b.sy_wait.poll(dt) {
        b.sy_lerp = true;
    }
    // adjust_x_speed
    if !b.ax_done && b.ax_wait.poll(dt) {
        b.vx = b.ax_end;
        b.ax_done = true;
    }
}

/// Caja de la rosa (ParrySwitch): solo con color 3.
pub fn pink_box(b: &Butterfly) -> Option<(f32, f32, f32, f32)> {
    use super::props::*;
    (b.active && b.color == 3).then_some((b.x + BUTTERFLY_OFF_X * b.scale as f32, b.y, BUTTERFLY_HW, BUTTERFLY_HH))
}
