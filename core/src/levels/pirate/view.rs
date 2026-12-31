//! `PirateView`: lo que hace falta para dibujar un cuadro (sin punteros).
use super::*;

/// Un proyectil: `kind` 0 = libre, 1 = normal, 2 = rosa (en `shots`, los cuadros que lleva volando).
#[repr(C)]
#[derive(Clone, Copy, Default, Debug)]
pub struct PirateShot {
    pub x: f32,
    pub y: f32,
    pub kind: u32,
    /// Cual de los tres dibujos lleva (balas de la pistola).
    pub skin: u32,
    /// Angulo fijo de la velocidad en grados (balas de la pistola).
    pub angle: f32,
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
    /// `HitFlash` encendido en este cuadro.
    pub lit: u32,
}

/// Un efecto suelto: `kind` 0 = libre, `FX_*`.
#[repr(C)]
#[derive(Clone, Copy, Default, Debug)]
pub struct PirateFxView {
    pub x: f32,
    pub y: f32,
    pub kind: u32,
    pub variant: u32,
    /// Cuadros desde que nacio (negativo = todavia no sale).
    pub t: i32,
}

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct PirateView {
    /// Balanceo del barco (0 una vez transformado).
    pub bob: f32,
    /// Cuanto ha subido el pirata al salir volando.
    pub pirate_lift: f32,
    pub pirate_present: u32,
    /// `P_*`: 0 quieto, 1 risa, 2 saca pistola, 3 apunta, 4 dispara, 5 guarda, 6 silba; 7 cierra el ojo, 8 levanta el
    /// parche y 9 las dos cosas.
    pub pirate_clip: u32,
    pub pirate_clip_t: u32,
    /// `BOAT_*` (0 = sin transformar) y cuadros en la etapa.
    pub boat_stage: u32,
    pub boat_t: u32,
    /// Cuadros de la animacion del canon (0 = quieto).
    pub cannon_t: u32,
    /// Campanilla: 0 = collider apagado.
    pub uvula_on: u8,
    /// `HitFlash` del pulpo y del tiburon, encendido en este cuadro.
    pub squid_lit: bool,
    pub shark_lit: bool,
    pub _pad: u8,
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
    /// Cuadros desde que entro el periscopio (0 = no ha entrado).
    pub scope_t: u32,
    pub ko: u32,
    /// Cuadros desde `transform_start`, desde el disparo de la campanilla, y del laser (naciendo y apagandose);
    /// en todos 0 = no esta pasando.
    pub fly_t: u32,
    pub uvula_t: u32,
    pub beam_t: u32,
    pub beam_end_t: u32,
    /// El tiburon huye apurado por las balas.
    pub shark_hurry: u32,
    /// `transform.position.x` del tiburon (la raiz de la que cuelgan aleta, cuerpo y salpicadura).
    pub shark_root: f32,
    /// Que viene despues de la pistola, o ya esta aqui: 1 pulpo, 2 tiburon, 3 perros, 4 el barco, 0 nada. En las
    /// tarjetas, 5 mientras falta la risa.
    pub coming: u32,
    pub dogs: [PirateDog; N_DOGS],
    pub bullets: [PirateShot; N_BULLETS],
    pub balls: [PirateShot; N_BALLS],
    pub shots: [PirateShot; N_SHOTS],
    pub blobs: [PirateShot; N_BLOBS],
    pub fx: [PirateFxView; N_FX],
}

const _: () = assert!(core::mem::size_of::<PirateView>() == 1896);

fn shot(p: &Proj) -> PirateShot {
    let angle = if p.vx != 0.0 || p.vy != 0.0 {
        crate::math::atan2f(p.vy, p.vx) * (180.0 / core::f32::consts::PI)
    } else {
        0.0
    };
    PirateShot { x: p.x, y: p.y, kind: p.kind as u32, skin: p.tag as u32, angle }
}

// `derive(Default)` no llega a arreglos de mas de 32.
impl Default for PirateView {
    fn default() -> Self {
        // Todo son numeros: el cero es un estado valido (sin nada que dibujar).
        unsafe { core::mem::zeroed() }
    }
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
            uvula_on: uvula.is_some() as u8,
            squid_lit: super::super::boss::flash_lit(g.squid.flash),
            shark_lit: super::super::boss::flash_lit(g.shark.flash),
            _pad: 0,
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
            scope_t: u32::from(g.scope_t),
            ko: g.life.dead as u32,
            fly_t: u32::from(g.boat.fly_t),
            uvula_t: u32::from(g.boat.uvula_t),
            beam_t: u32::from(g.boat.beam_t),
            beam_end_t: u32::from(g.boat.beam_end_t),
            shark_hurry: u32::from(g.shark.hurrying()),
            shark_root: g.shark.root,
            coming: match g.dir.coming(props) {
                _ if g.lead > gunner::LAUGH_LEAD => 5,
                b'Q' => 1,
                b'H' => 2,
                b'D' => 3,
                b'B' => 4,
                _ => 0,
            },
            ..PirateView::default()
        };
        for (out, d) in v.dogs.iter_mut().zip(g.dogs.active()) {
            let lit = u32::from(super::super::boss::flash_lit(d.flash));
            *out = PirateDog { x: d.x, y: d.y, stage: d.stage as u32, t: d.t as u32, lit };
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
                *out = PirateShot { x, y, kind: u32::from(s.age), skin: 0, angle: 0.0 };
            }
        }
        for (out, f) in v.fx.iter_mut().zip(g.fx.active()) {
            let (kind, variant, t) = (u32::from(f.kind), u32::from(f.variant), i32::from(f.t));
            *out = PirateFxView { x: f.x, y: f.y, kind, variant, t };
        }
        v
    }
}
