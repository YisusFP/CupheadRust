//! Movimiento del jefe (Move Trigger): la linea de tiempo de `MoveSpec` mueve el cuerpo con el mismo tween que las
//! plataformas. Todo lo que depende de donde esta el jefe (caja de dano, origen de los tiros, explosiones del K.O.)
//! lee `body`, nunca `boss.x/y` del nivel, que solo es la posicion inicial.
use super::super::platform::Ease;
use super::MAX_MOVES;
use super::state::CustomState;

impl CustomState {
    /// Posicion actual del centro del jefe.
    pub fn boss_pos(&self) -> (f32, f32) {
        (self.body.x, self.body.y)
    }

    /// Arma los movimientos de la fase actual (los de otras fases quedan apagados). Un tween en curso sigue.
    pub(super) fn arm_moves(&mut self) {
        let ph = self.life.phase.min(7);
        self.disarm_moves();
        for (i, m) in self.spec().active_moves().iter().enumerate() {
            if (m.phase_mask >> ph) & 1 == 1 {
                self.next_move[i] = m.at_time;
            }
        }
    }

    /// Apaga todos los movimientos pendientes (cambio de fase o K.O.).
    pub(super) fn disarm_moves(&mut self) {
        self.next_move = [f32::INFINITY; MAX_MOVES];
    }

    /// Inicia los movimientos que ya tocan en la linea de tiempo de la fase.
    pub(super) fn fire_moves(&mut self) {
        for (i, m) in self.spec().active_moves().iter().enumerate() {
            // tope por cuadro, igual que los disparadores
            for _ in 0..4 {
                if self.phase_t < self.next_move[i] {
                    break;
                }
                self.body.move_to(m.x, m.y, m.secs, m.ease);
                self.next_move[i] =
                    if m.repeat_every > 0.0 { self.next_move[i] + m.repeat_every } else { f32::INFINITY };
            }
        }
    }

    /// Detiene al jefe donde esta (K.O.): las explosiones salen alrededor de su ultima posicion.
    pub(super) fn freeze_boss(&mut self) {
        let (x, y) = self.boss_pos();
        self.body.move_to(x, y, 0.0, Ease::Linear);
    }
}
