//! Proyectiles del nivel: balas de los canoneros, "HA" del disparo, balas y orbe de Geminis,
//! flechas de Sagitario, estrellas de la luna y el tornado. Las colisiones viven en hits.rs.
use super::consts::*;
use super::state::*;
use crate::levels::hit_flash::HitFlash;
use crate::math::{atan2f, cosf, sinf};

/// Devuelve el indice ocupado (None si no quedan huecos).
pub fn spawn_shot(
    game: &mut BlimpGame,
    x: f32,
    y: f32,
    vx: f32,
    vy: f32,
    kind: u8,
    variant: u8,
    parry: bool,
) -> Option<usize> {
    let i = game.shots.iter().position(|s| !s.active)?;
    game.shots[i] = Shot { x, y, vx, vy, t: 0.0, kind, variant, parry, active: true, seen: false };
    Some(i)
}

/// BasicProjectile.DestroyedAfterLeavingScreen (AbstractProjectile.Update): con la camara en (cx, cy), el
/// proyectil queda "visto" al entrar en el rectangulo de la camara agrandado 150 px y se destruye al salir.
pub fn left_screen(cx: f32, cy: f32, x: f32, y: f32, seen: &mut bool) -> bool {
    let inside = (x - cx).abs() <= 640.0 + 150.0 && (y - cy).abs() <= 360.0 + 150.0;
    if inside {
        *seen = true;
        false
    } else {
        *seen
    }
}

/// FlyingBlimpLevelEnemy.FireSingle: angulo al jugador (o 90/-90 si esta a la derecha).
pub fn spawn_enemy_bullet(game: &mut BlimpGame, x: f32, y: f32, angle: f32, speed: f32, variant: u8, parry: bool) {
    let a = angle * core::f32::consts::PI / 180.0;
    spawn_shot(game, x, y, cosf(a) * speed, sinf(a) * speed, 0, variant, parry);
}

/// FlyingBlimpLevelShootProjectile: sale del morro hacia la izquierda acelerando 1300 px/s^2.
pub fn spawn_ha(game: &mut BlimpGame) {
    let p = game.cur_state().shoot;
    let x = game.lady.x + PROJECTILE_ROOT.0;
    let y = game.lady.y + PROJECTILE_ROOT.1;
    for s in &mut game.shots {
        if !s.active {
            *s = Shot {
                x,
                y,
                vx: p.speed_min,
                vy: 0.0,
                t: 0.0,
                kind: 1,
                variant: 0,
                parry: false,
                active: true,
                seen: false,
            };
            return;
        }
    }
}

pub fn spawn_tornado(game: &mut BlimpGame) {
    game.tornado = Tornado {
        x: game.lady.x + PROJECTILE_ROOT.0,
        y: game.lady.y + PROJECTILE_ROOT.1,
        t: 0.0,
        active: true,
        moving: false,
    };
}

/// FlyingBlimpLevelArrowProjectile (HomingProjectile): lanza recto y luego persigue al jugador.
pub fn spawn_arrow(game: &mut BlimpGame, x: f32, y: f32, angle_deg: f32, launch: f32, hp: f32, death: f32, speed: f32) {
    let a = angle_deg * core::f32::consts::PI / 180.0;
    let (dx, dy) = (cosf(a), sinf(a));
    for ar in &mut game.arrows {
        if !ar.active {
            *ar = Arrow {
                x,
                y,
                dx,
                dy,
                launch_x: dx * launch,
                launch_y: dy * launch,
                speed,
                hp,
                flash: HitFlash::NEW,
                t: 0.0,
                death_t: death,
                homing: true,
                active: true,
            };
            return;
        }
    }
}

/// FlyingBlimp_Sagittarius_Main_Arrow: la flecha grande que cruza la pantalla.
pub fn spawn_main_arrow(game: &mut BlimpGame, x: f32, y: f32, speed: f32) {
    spawn_shot(game, x, y, -speed, 0.0, 3, 0, false);
}

/// Un cuadro de todos los proyectiles. `pos`: transform.position del avion (tornado); `center`:
/// player.center (HomingProjectile de las flechas).
pub fn update(game: &mut BlimpGame, dt: f32, pos: (f32, f32), center: (f32, f32)) {
    let shoot_props = game.cur_state().shoot;
    for s in &mut game.shots {
        if !s.active {
            continue;
        }
        s.t += dt;
        match s.kind {
            1 => {
                if s.vx < shoot_props.speed_max {
                    s.vx += shoot_props.acceleration_time * dt;
                    s.x -= s.vx * dt;
                } else {
                    s.active = false;
                }
            }
            _ => {
                s.x += s.vx * dt;
                s.y += s.vy * dt;
            }
        }
        if s.kind == 1 {
            // FlyingBlimpLevelShootProjectile es AbstractProjectile: sin limite de pantalla (DestroyDistance 3000).
            if s.x < -2400.0 {
                s.active = false;
            }
        } else if left_screen(0.0, 0.0, s.x, s.y, &mut s.seen) {
            // Balas de canonero (rosa o no), de Geminis y flecha grande: BasicProjectile. La camara del nivel no
            // se mueve (solo el temblor, de pocos px): se usa (0, 0).
            s.active = false;
        }
        // anim_level_flying_blimp_gemini_projectile: a 0.375 s el sprite pasa a null y el collider se apaga
        // (el objeto sigue hasta DestroyLifetime pero ya no se ve ni toca nada).
        if s.kind == 2 && s.t >= GEMINI_BULLET_LIFE {
            s.active = false;
        }
    }
    update_stars(game, dt);
    update_arrows(game, dt, center.0, center.1);
    update_tornado(game, dt, pos.1);
    update_gemini(game, dt);

    fn update_stars(game: &mut BlimpGame, dt: f32) {
        let p = game.cur_state().stars;
        for st in &mut game.stars {
            if !st.active {
                continue;
            }
            st.t += dt;
            st.angle += p.speed_y * dt;
            st.y += sinf(st.angle) * p.sine_size;
            st.x -= st.speed * dt;
            if st.x < -840.0 {
                st.active = false;
            }
        }
    }

    fn update_arrows(game: &mut BlimpGame, dt: f32, px: f32, py: f32) {
        let p = game.cur_state().sagittarius;
        for ar in &mut game.arrows {
            if !ar.active {
                continue;
            }
            ar.t += dt;
            ar.flash.step(ar.hp, dt);
            let ease = p.homing_delay.max(0.0001);
            if ar.homing {
                // Slerp(a, b, min(1, FixedDelta * rotationSpeed)) sobre el angulo actual
                let cur = atan2f(ar.dy, ar.dx);
                let tgt = atan2f(py - ar.y, px - ar.x);
                let mut diff = tgt - cur;
                while diff > core::f32::consts::PI {
                    diff -= core::f32::consts::TAU;
                }
                while diff < -core::f32::consts::PI {
                    diff += core::f32::consts::TAU;
                }
                let k = (dt * p.homing_rotation).min(1.0);
                let a = cur + diff * k;
                ar.dx = cosf(a);
                ar.dy = sinf(a);
            }
            // EaseOutSine de launchVelocity a la velocidad de persecucion durante homingDelay
            let (vx, vy) = if ar.homing && ar.t < ease {
                let k = sinf((ar.t / ease) * core::f32::consts::FRAC_PI_2);
                (ar.launch_x + (ar.dx * ar.speed - ar.launch_x) * k, ar.launch_y + (ar.dy * ar.speed - ar.launch_y) * k)
            } else {
                (ar.dx * ar.speed, ar.dy * ar.speed)
            };
            // FlyingBlimpLevelArrowProjectile.timer_cr: al vencer death_t fija rumbo actual y sale a velocidad plena.
            if ar.homing && ar.t >= ar.death_t {
                let len = crate::math::sqrtf(vx * vx + vy * vy);
                if len > 0.0001 {
                    ar.dx = vx / len;
                    ar.dy = vy / len;
                }
                ar.homing = false;
            }
            ar.x += vx * dt;
            ar.y += vy * dt;
            if ar.x < -840.0 || ar.x > 900.0 || ar.y < -420.0 || ar.y > 760.0 || ar.hp <= 0.0 {
                ar.active = false;
            }
        }
    }

    /// FlyingBlimpLevelTornado.move_cr: homingDirection = player.transform.position - position.
    fn update_tornado(game: &mut BlimpGame, dt: f32, py: f32) {
        let p = game.cur_state().tornado;
        let t = &mut game.tornado;
        if t.active {
            t.t += dt;
        }
        if !t.active || !t.moving {
            return;
        }
        t.x -= p.move_speed * dt;
        // MoveTornado: vy = (player.y - y) * homingSpeed salvo al morir
        let vy = (py - t.y) * p.homing_speed;
        t.y += vy * dt;
        if t.x < -1280.0 {
            t.active = false;
        }
    }

    /// FlyingBlimpLevelGeminiShoot.rotate_cr: espera 1 s, gira 360 grados y dispara en espiral.
    fn update_gemini(game: &mut BlimpGame, dt: f32) {
        use super::anim_gemini_gen as ge;
        let p = game.cur_state().gemini;
        let mut pending: Option<(f32, f32, f32, f32)> = None;
        let Some(g) = game.gemini.as_mut() else { return };
        g.anim.step(&ge::TABLE, dt);
        g.l1.step(&ge::TABLE_L1, dt);
        g.t += dt;
        if !g.attacking {
            if g.t >= 1.0 && !g.leave {
                g.attacking = true;
                g.anim.set_bool(ge::P_ATTACK, true);
                game.sfx |= SFX_WHEEL_LOOP;
                game.loops |= SFX_WHEEL_LOOP;
            }
            if g.leave && g.anim.state == ge::S_SPHERE_LEAVE && g.anim.t >= 0.29166666 {
                game.gemini = None;
                game.loops &= !SFX_WHEEL_LOOP;
                game.sfx |= SFX_SPHERE_LEAVE;
            }
            return;
        }
        g.pct += dt * p.rotation_speed;
        g.rot = g.dir * g.pct;
        if g.pct > 1.0 {
            g.pct = 1.0;
            g.rot = if g.dir > 0.0 { 360.0 } else { -360.0 };
            g.attacking = false;
            g.leave = true;
            g.anim.set_bool(ge::P_ATTACK, false);
            g.anim.set_trigger(ge::P_LEAVE);
            game.sfx |= SFX_WHEEL_END;
            game.loops &= !SFX_WHEEL_LOOP;
            return;
        }
        // ShootBullet: delayTime++ por frame; dispara cuando supera bulletDelay (5)
        g.bullet_cd += 1.0;
        if g.bullet_cd > p.bullet_delay {
            g.bullet_cd = 0.0;
            let (lx, ly) = if g.up { GEMINI_AIM_UP } else { GEMINI_AIM_DOWN };
            let a = g.rot * core::f32::consts::PI / 180.0;
            let (rx, ry) = (lx * cosf(a) - ly * sinf(a), lx * sinf(a) + ly * cosf(a));
            let ang = atan2f(ry, rx);
            pending = Some((g.x + rx, g.y + ry, cosf(ang) * p.bullet_speed, sinf(ang) * p.bullet_speed));
        }
        if let Some((x, y, vx, vy)) = pending {
            let i = spawn_shot(game, x, y, vx, vy, 2, 0, false);
            // El Animator de FlyingBlimp_GeminiProjectile ya avanza en el cuadro en que se crea; aqui la bala nace
            // despues del bucle que suma `t`. Steam 142434 (sprite y collider asociados por angulo desde el orbe):
            // con orb_bullet_stream_0003 el collider va en ~2.45/24 s y el port lo evaluaba en ~2.05/24 s.
            if let Some(i) = i {
                game.shots[i].t = dt;
            }
        }
    }
}
