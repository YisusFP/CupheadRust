//! `PirateView`: lo que hace falta para dibujar un cuadro (sin punteros).
use super::*;

/// Un proyectil: `kind` 0 = libre, 1 = normal, 2 = rosa.
#[repr(C)]
#[derive(Clone, Copy, Default, Debug)]
pub struct PirateShot {
    pub x: f32,
    pub y: f32,
    pub kind: u32,
}

#[repr(C)]
#[derive(Clone, Copy, Default, Debug)]
pub struct PirateDog {
    pub x: f32,
    pub y: f32,
    /// `DOG_*`: 0 libre, 1 salta, 2 resbala, 3 flota muerto.
    pub stage: u32,
    /// Cuadros en la etapa.
    pub t: u32,
}

#[repr(C)]
#[derive(Clone, Copy, Default, Debug)]
pub struct PirateView {
    /// Balanceo del barco (0 una vez transformado).
    pub bob: f32,
    /// Cuanto ha subido el pirata al salir volando.
    pub pirate_lift: f32,
    pub pirate_present: u32,
    /// `P_*`: 0 quieto, 1 risa, 2 saca pistola, 3 apunta, 4 dispara, 5 guarda, 6 silba.
    pub pirate_clip: u32,
    pub pirate_clip_t: u32,
    /// `BOAT_*` (0 = sin transformar) y cuadros en la etapa.
    pub boat_stage: u32,
    pub boat_t: u32,
    /// Cuadros de la animacion del canon (0 = quieto).
    pub cannon_t: u32,
    /// Campanilla: 0 = collider apagado.
    pub uvula_on: u32,
    pub uvula_x: f32,
    pub uvula_y: f32,
    /// Semialto del laser (0 = apagado); va de x = -1510 a 490 en y = -64.86.
    pub beam_half: f32,
    pub barrel_x: f32,
    pub barrel_y: f32,
    pub barrel_stage: u32,
    pub barrel_t: u32,
    /// `SHARK_*`, cuadros, x de la aleta y centro x de la mordida.
    pub shark_stage: u32,
    pub shark_t: u32,
    pub shark_fin_x: f32,
    pub shark_x: f32,
    /// `SQUID_*`.
    pub squid_stage: u32,
    pub squid_t: u32,
    pub squid_x: f32,
    pub squid_y: f32,
    /// Oscuridad de la tinta en pantalla (0..1).
    pub ink: f32,
    pub scope: u32,
    pub ko: u32,
    pub dogs: [PirateDog; N_DOGS],
    pub bullets: [PirateShot; N_BULLETS],
    pub balls: [PirateShot; N_BALLS],
    pub shots: [PirateShot; N_SHOTS],
    pub blobs: [PirateShot; N_BLOBS],
}

const _: () = assert!(core::mem::size_of::<PirateView>() == 708);

fn shot(p: &Proj) -> PirateShot {
    PirateShot { x: p.x, y: p.y, kind: p.kind as u32 }
}

impl PirateView {
    pub fn of(state: &GameState) -> Self {
        let g = game_ref(state);
        let props = g.props();
        let lift = g.boat.pirate_lift();
        let uvula = g.boat.raised().then(|| g.boat.uvula()).flatten();
        let mut v = PirateView {
            bob: g.bob(),
            pirate_lift: lift.unwrap_or(0.0),
            pirate_present: lift.is_some() as u32,
            pirate_clip: g.gunner.clip as u32,
            pirate_clip_t: g.gunner.clip_t as u32,
            boat_stage: g.boat.stage as u32,
            boat_t: g.boat.t as u32,
            cannon_t: g.gunner.cannon_anim as u32,
            uvula_on: uvula.is_some() as u32,
            uvula_x: uvula.map_or(0.0, |u| u.0),
            uvula_y: uvula.map_or(0.0, |u| u.1),
            beam_half: g.boat.beam_half().unwrap_or(0.0),
            barrel_x: g.barrel.x,
            barrel_y: g.barrel.y,
            barrel_stage: g.barrel.stage as u32,
            barrel_t: g.barrel.t as u32,
            shark_stage: g.shark.stage as u32,
            shark_t: g.shark.t as u32,
            shark_fin_x: g.shark.fin_x(&props.shark),
            shark_x: g.shark.body_x().unwrap_or(0.0),
            squid_stage: g.squid.stage as u32,
            squid_t: g.squid.t as u32,
            squid_x: g.squid.x,
            squid_y: g.squid.y(),
            ink: g.ink.dark,
            scope: g.scope as u32,
            ko: g.life.dead as u32,
            ..PirateView::default()
        };
        for (out, d) in v.dogs.iter_mut().zip(g.dogs.active()) {
            *out = PirateDog { x: d.x, y: d.y, stage: d.stage as u32, t: d.t as u32 };
        }
        for (out, p) in v.bullets.iter_mut().zip(g.gunner.bullets.active()) {
            *out = shot(p);
        }
        for (out, p) in v.balls.iter_mut().zip(g.gunner.balls.active()) {
            *out = shot(p);
        }
        for (out, p) in v.blobs.iter_mut().zip(g.blobs.active()) {
            *out = shot(p);
        }
        if let Some(b) = props.boat.as_ref() {
            for (out, s) in v.shots.iter_mut().zip(g.boat.shots.active()) {
                let (x, y) = s.pos(b.bullet_speed, b.bullet_spin);
                *out = PirateShot { x, y, kind: (s.age != 0) as u32 };
            }
        }
        v
    }
}
