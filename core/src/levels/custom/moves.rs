//! Movimiento del jefe (Move Trigger): la linea de tiempo de `MoveSpec` mueve el cuerpo con el mismo tween que las
//! plataformas. Todo lo que depende de donde esta el jefe (caja de dano, origen de los tiros, explosiones del K.O.)
//! lee `body`, nunca `boss.x/y` del nivel, que solo es la posicion inicial.
use super::super::platform::Ease;
use super::state::CustomState;
use super::waves::Riding;

impl CustomState {
    /// Posicion actual del centro del jefe.
    pub fn boss_pos(&self) -> (f32, f32) {
        (self.body.x, self.body.y)
    }

    /// Inicia los movimientos que ya tocan en la linea de tiempo de la fase.
    pub(super) fn fire_moves(&mut self) {
        for (i, m) in self.spec().active_moves().iter().enumerate() {
            // tope por cuadro, igual que los disparadores
            for _ in 0..4 {
                if !self.next_move.take(i, self.phase_t, m.repeat_every) {
                    break;
                }
                self.riding = Riding::NONE;
                self.body.move_to(m.x, m.y, m.secs, m.ease);
            }
        }
    }

    /// Detiene al jefe donde esta (K.O.): las explosiones salen alrededor de su ultima posicion.
    pub(super) fn freeze_boss(&mut self) {
        let (x, y) = self.boss_pos();
        self.riding = Riding::NONE;
        self.body.move_to(x, y, 0.0, Ease::Linear);
    }
}
