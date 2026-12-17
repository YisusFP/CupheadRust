//! Golden Master: lo que el arnes le pasa a los enemigos del arbol en cada tick (solo pruebas).
use super::*;

std::thread_local! {
    /// Golden Master: posiciones de Steam (filas L de BossCapture) de movers del cuadro: (mover, x, y, activa).
    /// Se aplican despues de las corrutinas de Update y antes del arrastre del jugador.
    pub static MOVER_SYNC: core::cell::RefCell<Vec<(usize, f32, f32, bool)>> = const { core::cell::RefCell::new(Vec::new()) };
    /// Golden Master: (mosquito, mosquito::EV_*) que Steam muestra en este cuadro (azar de Start, balas aun sin portar).
    /// Golden Master: dano de Steam a la libelula en este tick (filas H, con el multiplicador del amuleto).
    /// Golden Master: la libelula llama a Shoot() por primera vez en este tick (fin de _initialShotDelay).
    /// Some(false) en los demas ticks: la espera no acaba por su cuenta.
    pub static DF_FIRST_SHOT: core::cell::Cell<Option<bool>> = const { core::cell::Cell::new(None) };
    /// Golden Master: delayIndex de Steam (Random.Range de Start), visto en cual ciclo espera 0.6 s.
    pub static DF_DELAY_IDX: core::cell::Cell<Option<u8>> = const { core::cell::Cell::new(None) };
    /// Golden Master: Some(true) en el tick en que acaba la espera de fall_cr (Steam), Some(false) en los demas.
    pub static DF_FALL: core::cell::Cell<Option<bool>> = const { core::cell::Cell::new(None) };
    /// Golden Master: (mosquito, tick en que shoot_cr lo elige) del proximo KillPlatform de la libelula en Steam.
    pub static DF_TARGET: core::cell::Cell<Option<(u8, u32)>> = const { core::cell::Cell::new(None) };
    pub static DF_DAMAGE: core::cell::Cell<f32> = const { core::cell::Cell::new(0.0) };
    /// Golden Master: la pausa del parry acaba en este cuadro (traza del jugador).
    pub static PAUSE_END: core::cell::Cell<Option<bool>> = const { core::cell::Cell::new(None) };
    pub static MOSQ_EVENTS: core::cell::RefCell<Vec<(u8, u8)>> = const { core::cell::RefCell::new(Vec::new()) };
}

std::thread_local! {
    /// Golden Master: Update de Steam entre este FixedUpdate y el siguiente: (cuantos, deltaTime total). Sale de los
    /// frame_count de `_ev.csv` y del avance de los Animator de BossCapture. n < 0 = sin dato (paso del juego). Puede
    /// haber 0 (dos FixedUpdate en un cuadro de render) o 2 (un cuadro sin FixedUpdate): 145127 f1549-f1551.
    pub static UPDATES: core::cell::Cell<(i32, f32)> = const { core::cell::Cell::new((-1, 0.0)) };
    /// Golden Master: el arnes decide los escarabajos (Random.Range de Steam). activar: indice o -1; matar: bits.
    pub static BEETLE_SYNC: core::cell::Cell<Option<(i32, u32)>> = const { core::cell::Cell::new(None) };
    /// Golden Master: troncos que disparan en cada vuelta de shoot_cr de cada handler (Random.Range de Steam).
    /// (puesto, primer tick posible): el deltaTime de cada Update dentro de un tick con varios no se graba, asi que el
    /// fin del WaitForSeconds puede quedar un cuadro antes que en Steam; el OnShoot espera a ese tick.
    pub static LOG_PICKS: core::cell::RefCell<Option<[std::collections::VecDeque<(u8, u32)>; LOG_HANDLERS.len()]>> = const { core::cell::RefCell::new(None) };
    /// Golden Master: tick que corre.
    pub static LOG_TICK: core::cell::Cell<u32> = const { core::cell::Cell::new(0) };
    /// Golden Master: dano de las balas a cada handler en este tick (filas H de Steam); Some = las balas de Rust no
    /// hacen dano a los troncos.
    pub static LOG_DAMAGE: core::cell::Cell<Option<[f32; LOG_HANDLERS.len()]>> = const { core::cell::Cell::new(None) };
    /// Golden Master: mariquitas que Steam crea en este tick: (tipo, vida en la traza, camara de Steam en ese Spawn: la
    /// fila K siguiente, con su temblor, que Rust no reproduce: Random.insideUnitCircle).
    pub static LADYBUG_SYNC: core::cell::RefCell<Option<Vec<(u8, u8, (f32, f32))>>> = const { core::cell::RefCell::new(None) };
    /// Golden Master: dano de las balas a cada vida de mariquita en este tick (filas H).
    pub static LADYBUG_DAMAGE: core::cell::RefCell<Option<Vec<(u8, f32)>>> = const { core::cell::RefCell::new(None) };
    /// Golden Master: el parry sale de la traza del jugador; try_parry no toca nada del nivel.
    pub static PARRY_FROM_TRACE: core::cell::Cell<bool> = const { core::cell::Cell::new(false) };
    /// Golden Master: en este tick Steam hizo parry contra la mariquita rosa mas cercana.
    pub static LADYBUG_PARRY: core::cell::Cell<bool> = const { core::cell::Cell::new(false) };
    /// Golden Master: camara de Steam (x, y con su temblor al azar) para el ContainsPoint de las mariquitas.
    /// Golden Master: (vida, sigue viva tras el tick) de las mariquitas con fila de Steam en este tick.
    pub static LADYBUG_FATE: core::cell::RefCell<Option<Vec<(u8, bool)>>> = const { core::cell::RefCell::new(None) };
    pub static LADYBUG_VIEW: core::cell::Cell<Option<(f32, f32)>> = const { core::cell::Cell::new(None) };
    /// Golden Master: cuadros de render de este tick con el juego en pausa (parry). < 0 = sin dato.
    pub static PAUSE_FRAMES: core::cell::Cell<i32> = const { core::cell::Cell::new(-1) };
}
