// Replay asistido de Golden Master (solo tests). El abanico de la rana alta lo arranca rollFan_cr y lo
// acelera/frena fanPowerTween_cr, corrutinas que avanzan con el deltaTime real de Update, y su duracion sale
// de MinMax.RandomFloat() (RNG de Unity). Ninguna de las dos cosas se puede simular cuadro a cuadro, asi que
// el arnes marca en que fila de la traza sonaron "level_frogs_tall_fan_start" (empieza fanAccelerate_cr) y
// "level_frogs_tall_fan_end" (0.2 s antes de OnFanEnd + fanDecelerate_cr) en <traza>_av.jsonl.
// El viento sigue saliendo de fan_force(); solo se alinea su reloj. Fuera de tests no hace nada.

pub const FAN_NONE: u8 = 0;
pub const FAN_START: u8 = 1;
pub const FAN_END: u8 = 2;

#[cfg(test)]
std::thread_local! {
    pub(crate) static FAN_ASSIST: core::cell::Cell<Option<u8>> = const { core::cell::Cell::new(None) };
}

// Con la vida del jefe tomada de la traza, el ultimo golpe lo decide la traza (boss_hp = 0): un impacto de
// Rust un cuadro antes no debe adelantar el K.O. (Steam 232649: muere en la fila 3274, Rust golpeaba en 3272).
// Igual con los parry: los decide parry_hit de la traza (233019 f1435: Rust paraba una bola rosa que en
// Steam no estaba ahi); hits::parry_from_trace aplica el efecto sobre el objeto del nivel.
#[cfg(test)]
std::thread_local! {
    pub(crate) static TRACE_ASSIST: core::cell::Cell<bool> = const { core::cell::Cell::new(false) };
}

pub fn trace_assist() -> bool {
    #[cfg(test)]
    return TRACE_ASSIST.with(|c| c.get());
    #[cfg(not(test))]
    false
}

/// None = juego normal; Some(FAN_*) = evento grabado en la fila que se simula.
pub fn fan_assist() -> Option<u8> {
    #[cfg(test)]
    return FAN_ASSIST.with(|c| c.get());
    #[cfg(not(test))]
    None
}

// La tragamonedas elige la figura con Random.Range(0, 3): el arnes da, en orden, la figura de la primera
// plataforma que aparece en el _av.jsonl tras cada "level_frogs_morphed_attack" (232809: Tigre, Serpiente).
#[cfg(test)]
std::thread_local! {
    pub(crate) static SLOT_ASSIST: core::cell::RefCell<std::vec::Vec<u8>> = const { core::cell::RefCell::new(std::vec::Vec::new()) };
}

/// Siguiente figura grabada (MODE_*), si el arnes la conoce.
pub fn slot_assist() -> Option<u8> {
    #[cfg(test)]
    return SLOT_ASSIST.with(|v| {
        let mut v = v.borrow_mut();
        if v.is_empty() { None } else { Some(v.remove(0)) }
    });
    #[cfg(not(test))]
    None
}

// pattern_cr encadena cinco CupheadTime.WaitForSeconds (3 s, 1 s, 3 x 0.8 s, por slotSelectionDurationPercentage)
// con el deltaTime real: Steam tarda 126 o 127 cuadros del Spin al Stop y 144 o 145 del Stop al ataque
// (232809: 3821/3947/4091 y 4938/5065/5210). El arnes marca la fila de "level_frogs_morphed_attack" (OnAttack);
// desde ahi las plataformas salen con los tiempos del port (FixedUpdate, sin ruido). Some(false) = esperar.
#[cfg(test)]
std::thread_local! {
    pub(crate) static ATTACK_ASSIST: core::cell::Cell<Option<bool>> = const { core::cell::Cell::new(None) };
}

pub fn attack_assist() -> Option<bool> {
    #[cfg(test)]
    return ATTACK_ASSIST.with(|c| c.get());
    #[cfg(not(test))]
    None
}

// La velocidad de cada plataforma es MinMax.GetFloatAt(t / tiempo), con t sumando el deltaTime real de Update:
// en Steam 002504 la serpiente del cuadro 4689 sale a 730.1 px/s y no a 730.0, y en 1.7 s de viaje el jugador
// subido encima se separa mas de 0.05. El arnes mide cada plataforma en el _av.jsonl (primera y ultima muestra
// de su recorrido) y da su velocidad en el orden de salida; None = usar la del port.
#[cfg(test)]
std::thread_local! {
    pub(crate) static SPEED_ASSIST: core::cell::RefCell<std::vec::Vec<Option<f32>>> = const { core::cell::RefCell::new(std::vec::Vec::new()) };
    pub(crate) static SPAWN_ASSIST: core::cell::RefCell<std::vec::Vec<Option<f32>>> = const { core::cell::RefCell::new(std::vec::Vec::new()) };
    pub(crate) static SPAWN_EXHAUSTED: core::cell::Cell<bool> = const { core::cell::Cell::new(false) };
}

pub fn slot_speed() -> Option<f32> {
    #[cfg(test)]
    return SPEED_ASSIST.with(|v| {
        let mut v = v.borrow_mut();
        if v.is_empty() { None } else { v.remove(0) }
    });
    #[cfg(not(test))]
    None
}

/// True solo en Golden Master si `_av.jsonl` ya no tiene mas plataformas antes del K.O.
/// (evita generar una plataforma fantasma 1 cuadro antes del K.O. por jitter de Update()).
pub fn slot_spawn_exhausted() -> bool {
    #[cfg(test)]
    return SPAWN_EXHAUSTED.with(|c| c.get());
    #[cfg(not(test))]
    false
}

/// Diferencia `frame_actual - spawn_steam` (cuadros) para alinear el jitter de Update() en bison_cr/snake_cr/tiger_cr
/// (solo si |diff| <= 2.5 cuadros; una deriva real mayor sigue fallando).
pub fn slot_spawn_offset() -> Option<f32> {
    #[cfg(test)]
    {
        let spawn = SPAWN_ASSIST.with(|v| {
            let mut v = v.borrow_mut();
            if v.is_empty() {
                if TRACE_ASSIST.with(|c| c.get()) && SPAN_ASSIST.with(|c| c.borrow().is_some()) {
                    SPAWN_EXHAUSTED.with(|e| e.set(true));
                }
                return None;
            }
            v.remove(0)
        })?;
        let frame = SPAN_ASSIST.with(|c| c.borrow().as_ref().map(|a| a.frame))?;
        let diff = frame as f32 - spawn;
        (diff.abs() <= 2.5).then_some(diff)
    }
    #[cfg(not(test))]
    None
}

// AbstractLevelState arranca patternIndex con Random.Range(0, patterns.Length): el arnes da el primer patron
// de cada estado visto en el _av.jsonl (Easy 232649 abre con ShortRage; Hard 002504 abre el Roll con ShortRage).
// [Main, Roll]: Some(true) = ShortRage, Some(false) = el otro. Se consume al usarse.
#[cfg(test)]
std::thread_local! {
    pub(crate) static PATTERN_ASSIST: core::cell::Cell<[Option<bool>; 2]> = const { core::cell::Cell::new([None, None]) };
}

/// Toma el primer patron grabado del estado (0 = Main, 1 = Roll): Some(true) si es ShortRage.
pub fn pattern_assist(state: usize) -> Option<bool> {
    #[cfg(test)]
    return PATTERN_ASSIST.with(|c| {
        let mut v = c.get();
        let r = v[state].take();
        c.set(v);
        r
    });
    #[cfg(not(test))]
    {
        let _ = state;
        None
    }
}

// morphRoll_cr espera Idle (hasta 1.5 s) + Roll (1.25 s) + WaitForSeconds(1.5) + rueda (1 s) antes de
// ContinueMorph ("level_frogs_tall_morph_end"). La fase del Idle de la baja al llegar a Morph depende del
// jitter acumulado antes: el arnes marca esa fila exacta para no llegar tarde al primer parry de la palanca.
#[cfg(test)]
std::thread_local! {
    pub(crate) static MORPH_END_ASSIST: core::cell::Cell<Option<bool>> = const { core::cell::Cell::new(None) };
}

pub fn morph_end_assist() -> Option<bool> {
    #[cfg(test)]
    return MORPH_END_ASSIST.with(|c| c.get());
    #[cfg(not(test))]
    None
}

// fireflies_cr / clap_cr eligen su patron con Random.Range. El arnes da, por cada ataque de Steam, su primer
// cuadro y su duracion visible (primer sprite del ataque -> primer sprite de Idle, muestras cada 6 cuadros);
// el port elige el patron cuya duracion programada se le acerca mas.
pub const SPAN_TALL_SPIT: u8 = 0;
pub const SPAN_SHORT_CLAP: u8 = 1;

#[cfg(test)]
#[derive(Default)]
pub struct SpanAssist {
    pub frame: u32,
    /// (primer cuadro, tipo SPAN_*, cuadros hasta Idle)
    pub attacks: Vec<(u32, u8, u32)>,
}

#[cfg(test)]
std::thread_local! {
    pub static SPAN_ASSIST: core::cell::RefCell<Option<SpanAssist>> = const { core::cell::RefCell::new(None) };
}

/// Indice de patron (0..n) cuya duracion `span(j)` en segundos mas se acerca al ataque de Steam que empieza ahora.
#[cfg(test)]
pub fn pick_by_span(kind: u8, n: usize, span: impl Fn(usize) -> Option<f32>) -> Option<usize> {
    let want = SPAN_ASSIST.with(|c| {
        let c = c.borrow();
        let a = c.as_ref()?;
        let f = a.frame as i64;
        a.attacks
            .iter()
            .find(|e| e.1 == kind && (e.0 as i64) >= f - 10 && (e.0 as i64) <= f + 120)
            .map(|e| e.2 as f32 / 60.0)
    })?;
    (0..n).filter_map(|j| span(j).map(|d| (j, (d - want).abs()))).min_by(|a, b| a.1.total_cmp(&b.1)).map(|e| e.0)
}
