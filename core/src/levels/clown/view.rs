//! Lo que hace falta para dibujar un cuadro de Beppi, sin tocar la simulacion.
//!
//! `ClownView::of` copia todo en coordenadas del mundo. Es `#[repr(C)]`, `Copy` y sin punteros: en C++ es un `struct` con
//! una lista de tamano fijo, igual en PC y en PSP. Las piezas van de atras hacia adelante.
use super::coaster::N_CARS;
use super::*;

/// 1 (coche: 2 cajas) + patos con cabeza y foco + esbirros + proyectiles + doradas + tren + columpios.
pub const MAX_PIECES: usize = 2 + 3 * N_DUCKS + N_MOBS + N_SHOTS + N_GOLD + (N_CARS + 2 + 2 * 5) + N_SEATS;

/// Que es cada pieza (`ClownPiece::kind`).
#[repr(u8)]
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum PieceKind {
    #[default]
    None = 0,
    Boss = 1,
    /// Vagon: `y` es el centro de su tapa.
    TrainCar = 2,
    TrainRider = 3,
    TrainEngine = 4,
    TrainNose = 5,
    /// Asiento: `y` es el centro de su tapa.
    Seat = 6,
    Duck = 7,
    DuckHead = 8,
    /// Foco, puesto o cayendo.
    Bulb = 9,
    Dog = 10,
    Penguin = 11,
    GreenShoe = 12,
    GoldShoe = 13,
    Baseball = 14,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct ClownPiece {
    pub x: f32,
    pub y: f32,
    /// Semiejes; en un circulo los dos son el radio.
    pub half_w: f32,
    pub half_h: f32,
    /// Velocidad, para girar el sprite.
    pub vx: f32,
    pub vy: f32,
    /// Reloj de la pieza (en un pato, lo que le queda girando).
    pub t: f32,
    pub kind: PieceKind,
    pub circle: bool,
    /// Se puede parrear.
    pub pink: bool,
    /// Destello de golpe.
    pub flash: bool,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct ClownView {
    pub x: f32,
    pub y: f32,
    /// 1 mira a la izquierda, -1 a la derecha.
    pub scale: f32,
    pub hp: f32,
    pub max_hp: f32,
    pub hit_flash: f32,
    /// Reloj de la fase, y de la animacion del coche.
    pub phase_t: f32,
    pub anim_t: f32,
    /// Segundos que le quedan al cambio de fase (0 = se esta peleando). Mientras tanto no hay piezas `Boss`: (`x`, `y`) es
    /// el que se va y, en la salida del coche, cuando quedan menos de 5.33 s, el globo que sube.
    pub transition: f32,
    pub difficulty: u8,
    /// Fase en pantalla: 0 coche, 1 globo, 2 caballo, 3 carrusel.
    pub stage: u8,
    /// Coche: su clip (0 avanza, 1 retrocede, 2 avisa, 3 embiste, 4 frena). Caballo: 1 si escupe verdes.
    pub action: u8,
    pub vulnerable: bool,
    pub dead: bool,
    /// Semaforo de la montana rusa encendido.
    pub train_lights: bool,
    pub n_pieces: u16,
    pub pieces: [ClownPiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<ClownPiece>() == 32);

impl ClownView {
    pub fn pieces(&self) -> &[ClownPiece] {
        &self.pieces[..(self.n_pieces as usize).min(MAX_PIECES)]
    }

    fn put(&mut self, piece: ClownPiece) {
        if let Some(slot) = self.pieces.get_mut(self.n_pieces as usize) {
            *slot = piece;
            self.n_pieces += 1;
        }
    }

    /// La vista de lo que hay ahora en `state`.
    pub fn of(state: &GameState) -> Self {
        let g = game_ref(state);
        let mut v = ClownView {
            x: g.x,
            y: g.y,
            scale: g.scale,
            hp: g.life.hp,
            max_hp: g.life.max_hp,
            hit_flash: state.enemy.hit_flash,
            phase_t: g.t,
            anim_t: g.car.anim.t,
            transition: g.exit,
            difficulty: g.difficulty,
            stage: g.stage,
            action: match g.stage {
                CAR => g.car.clip,
                HORSE => g.horse.wave as u8,
                _ => 0,
            },
            vulnerable: g.fighting(),
            dead: g.life.dead,
            train_lights: g.train.lights(),
            n_pieces: 0,
            pieces: [ClownPiece::default(); MAX_PIECES],
        };
        g.draw(&mut v, state.enemy.hit_flash > 0.0);
        v
    }
}

/// Una pieza a partir de su caja de golpe.
fn piece(kind: PieceKind, b: PlacedBox) -> ClownPiece {
    let (half_w, half_h, circle) = match b.shape {
        Shape::Box { hw, hh } => (hw, hh, false),
        Shape::Circle { r } => (r, r, true),
    };
    ClownPiece { kind, x: b.x, y: b.y, half_w, half_h, circle, ..ClownPiece::default() }
}

fn surface(kind: PieceKind, p: MovingPlatform) -> ClownPiece {
    ClownPiece { kind, x: p.x, y: p.top_y(), half_w: p.half_w, ..ClownPiece::default() }
}

impl ClownState {
    fn draw(&self, v: &mut ClownView, flash: bool) {
        for b in self.boss_boxes() {
            v.put(ClownPiece { flash, ..piece(PieceKind::Boss, b) });
        }
        for seat in (0..N_SEATS).filter_map(|i| self.seat(i)) {
            v.put(surface(PieceKind::Seat, seat));
        }
        for car in (0..N_CARS).filter_map(|i| self.train.car(i)) {
            v.put(surface(PieceKind::TrainCar, car));
        }
        for b in self.train_props().into_iter().flat_map(|p| self.train.riders(p.cars)) {
            v.put(piece(PieceKind::TrainRider, b));
        }
        if let Some(b) = self.train.engine() {
            v.put(piece(PieceKind::TrainEngine, b));
        }
        if let Some(b) = self.train.nose() {
            v.put(ClownPiece { pink: true, ..piece(PieceKind::TrainNose, b) });
        }
        for d in self.ducks.active().iter().filter(|d| !d.is_free()) {
            // girando no tiene cajas, pero se sigue viendo
            for (i, b) in boxes::DUCK.at(d.x, d.y, 0, 0.0).with_open(boxes::DUCK_BULB_OPEN).iter() {
                let kind = [PieceKind::Duck, PieceKind::DuckHead, PieceKind::Bulb][i];
                if kind != PieceKind::Bulb || d.bulb {
                    v.put(ClownPiece { t: d.spin, pink: d.kind == 2, ..piece(kind, b) });
                }
            }
        }
        for (_, m) in self.live_mobs() {
            let kind = if m.body.tag == PENGUIN { PieceKind::Penguin } else { PieceKind::Dog };
            let (vx, vy, pink, flash) = (m.body.vx, m.body.vy, m.body.kind == 2, m.foe.flash > 0.0);
            v.put(ClownPiece { t: m.foe.t, vx, vy, pink, flash, ..piece(kind, m.box_now()) });
        }
        for p in self.live_shots() {
            let kind = match p.tag {
                BULB => PieceKind::Bulb,
                GREEN => PieceKind::GreenShoe,
                _ => PieceKind::Baseball,
            };
            let (x, y, half_w, half_h, circle) = (p.x, p.y, p.r, p.r, true);
            let (vx, vy, t, pink) = (p.vx, p.vy, p.t, p.kind == 2);
            v.put(ClownPiece { kind, x, y, half_w, half_h, circle, vx, vy, t, pink, flash: false });
        }
        for s in self.gold.active().iter().filter(|s| !s.is_free()) {
            let (kind, r) = (PieceKind::GoldShoe, horse::SHOE_R);
            v.put(ClownPiece { kind, x: s.x, y: s.y, half_w: r, half_h: r, circle: true, ..ClownPiece::default() });
        }
    }
}
