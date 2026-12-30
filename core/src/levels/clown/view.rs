//! Lo que hace falta para dibujar un cuadro de Beppi, sin tocar la simulacion.
//!
//! `ClownView::of` copia todo en coordenadas del mundo. Es `#[repr(C)]`, `Copy` y sin punteros: en C++ es un `struct` con
//! una lista de tamano fijo, igual en PC y en PSP. Las piezas van de atras hacia adelante.
use super::super::boss::flash_lit;
use super::coaster::N_CARS;
use super::*;

/// 1 (coche: 2 cajas) + patos con cabeza y foco + esbirros + proyectiles + doradas + tren + columpios.
pub const MAX_PIECES: usize = 2 + 3 * N_DUCKS + N_MOBS + N_SHOTS + N_GOLD + (N_CARS + 2 + 2 * 5) + 2 * N_SEATS;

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
    /// Columpio: (`x`, `y`) es su punto, no su tapa, y `t` los grados de su varilla.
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
    /// Columpio de la fila de atras, que no se pisa.
    BackSeat = 15,
}

#[repr(C)]
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct ClownPiece {
    pub x: f32,
    pub y: f32,
    /// Semiejes; en un circulo los dos son el radio.
    pub half_w: f32,
    pub half_h: f32,
    /// Velocidad, para girar el sprite. En un pinguino, el punto de su dibujo: su caja se mueve aparte.
    pub vx: f32,
    pub vy: f32,
    /// Reloj de la pieza. En un pato, lo que le queda girando; en un columpio, los grados de su varilla; en la
    /// locomotora, lo que lleva prendido el semaforo; en un pinguino, el reloj de lo que hace (`act`).
    pub t: f32,
    pub kind: PieceKind,
    pub circle: bool,
    /// Se puede parrear. En un pinguino, que ya llego a su lugar.
    pub pink: bool,
    /// Destello de golpe.
    pub flash: bool,
    /// Pinguino: 0 salta, 1 rueda, 2 parado, 3 aplaude. Herradura dorada: 0 se va, 1 vuelve por arriba, 2 espera sobre
    /// su columna, 3 cae. Perro: 1 si salio de un tubo de la derecha (va de cabeza). Coche: 1 si ya acabo el paso.
    pub act: u8,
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
    /// el que se va y, en la salida del coche, cuando quedan menos de 6.25 s, el globo que sube.
    pub transition: f32,
    /// Ataque del caballo o de la cara del carrusel: segundos desde que empezo; negativo, desde que acabo.
    pub attack_t: f32,
    /// Lo que lleva avanzado el tren por la via del fondo (-1 = no esta ahi).
    pub far_train: f32,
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
    /// Vagones con pasajeros en esta vuelta: el bit `i` es el vagon `i` (el 0 es el enganche).
    pub full_cars: u16,
    pub pieces: [ClownPiece; MAX_PIECES],
}

const _: () = assert!(core::mem::size_of::<ClownPiece>() == 36);
const _: () = assert!(core::mem::size_of::<ClownView>() == 56 + 36 * MAX_PIECES);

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
            attack_t: if g.stage == SWING { g.face.attack_t() } else { g.attack.t },
            far_train: g.far_train(),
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
            full_cars: g.train_props().map_or(0, |p| full_cars(p.cars)),
            pieces: [ClownPiece::default(); MAX_PIECES],
        };
        g.draw(&mut v, flash_lit(state.enemy.hit_flash));
        v
    }
}

/// Los vagones `F` de "E,E,F..."; el primero de la lista es el 1.
fn full_cars(cars: &str) -> u16 {
    cars.split(',').enumerate().filter(|(_, c)| *c == "F").fold(0, |bits, (i, _)| bits | 2 << i)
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
            v.put(ClownPiece { flash, act: self.car_rests() as u8, ..piece(PieceKind::Boss, b) });
        }
        for (x, y, rod, back) in self.all_seats() {
            let kind = if back { PieceKind::BackSeat } else { PieceKind::Seat };
            v.put(ClownPiece { kind, x, y, t: rod, ..ClownPiece::default() });
        }
        for car in (0..N_CARS).filter_map(|i| self.train.car(i)) {
            v.put(surface(PieceKind::TrainCar, car));
        }
        for b in self.train_props().into_iter().flat_map(|p| self.train.riders(p.cars)) {
            v.put(piece(PieceKind::TrainRider, b));
        }
        if let (Some(b), Some(p)) = (self.train.engine(), self.train_props()) {
            v.put(ClownPiece { t: self.train.lit_for(p.speed), ..piece(PieceKind::TrainEngine, b) });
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
            let flash = flash_lit(m.foe.flash);
            if m.foe.tag == PENGUIN {
                let (kind, (act, t)) = (PieceKind::Penguin, m.penguin.act());
                // el que sigue en la boca no tiene caja
                let base = match m.penguin.body() {
                    Some(b) => piece(kind, b),
                    None => ClownPiece { kind, x: m.penguin.x, y: penguin::ORIGIN_Y, ..ClownPiece::default() },
                };
                let pink = m.penguin.there;
                v.put(ClownPiece { t, act, flash, pink, vx: m.penguin.x, vy: penguin::ORIGIN_Y, ..base });
            } else if let Some(b) = m.box_now() {
                let (t, act, pink) = (m.foe.t, m.body.bounces, m.body.kind == 2);
                v.put(ClownPiece { t, act, vx: m.body.vx, vy: m.body.vy, pink, flash, ..piece(PieceKind::Dog, b) });
            }
        }
        for p in self.live_shots() {
            let kind = match p.tag {
                BULB => PieceKind::Bulb,
                GREEN => PieceKind::GreenShoe,
                _ => PieceKind::Baseball,
            };
            let (x, y, half_w, half_h, circle) = (p.x, p.y, p.r, p.r, true);
            let (vx, vy, t, pink) = (p.vx, p.vy, p.t, p.kind == 2);
            v.put(ClownPiece { kind, x, y, half_w, half_h, circle, vx, vy, t, pink, ..ClownPiece::default() });
        }
        for s in self.gold.active().iter().filter(|s| !s.is_free()) {
            let (kind, r) = (PieceKind::GoldShoe, horse::SHOE_R);
            let (x, y, act) = (s.x, s.y, s.act());
            v.put(ClownPiece { kind, x, y, act, half_w: r, half_h: r, circle: true, ..ClownPiece::default() });
        }
    }
}
