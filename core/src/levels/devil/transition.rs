// Transicion de Fase 1 a 2 (separada de underground.rs).
use super::*;

// Transicion de Fase 1 a 2 (DevilLevel.phase_1_end_trans + ZoomOut + GiantHead.intro_cr), con
// t = trans_timer desde que el jugador cruza el foso (DevilLevelHole.PHASE_1_COMPLETE):
//  0..1 s    camara sube a y=50 (slide_camera_cr, easeInOutSine);
//  1..4.3 s  camara hacia y=600 en 3.3 s y todo "Phase1" (sala del trono, cueva y la cabeza gigante,
//            que esta en y=-3684) sube 3685 px con easeInOutSine; el suelo se desvanece en 0.5 s;
//  3 s       ZoomOut: zoom -> 0.811 (Lerp por cuadro, 10 s), la camara vuelve a y=0 en 2 s, se activan
//            las plataformas y el foso, el jugador aparece en Phase2P1Spawn con Intro_Scared y sin control;
//  4.3 s     fin del scroll: la cabeza empieza (plataformas y fichas ya corren) y a 1 s queda Idle;
//            el fondo del infierno aparece en 2 s y suena la musica nueva con "transition_sting";
//  6.3 s     se apaga Phase1.
pub const TR_SLIDE_UP: f32 = 1.0;
pub const TR_SCROLL_TIME: f32 = 3.3;
pub const TR_ZOOM_AT: f32 = TR_SLIDE_UP + 2.0;
pub const TR_LOOP_END: f32 = TR_SLIDE_UP + TR_SCROLL_TIME;
pub const TR_BG_FADE: f32 = 2.0;
pub const TR_PHASE1_OFF: f32 = TR_LOOP_END + 2.0;
pub const TR_SCROLL_DIST: f32 = 3685.0;
pub const PLAYER_SCARED_LEN: f32 = 115.0 / 60.0; // disable_input_cr en DevilLevel.cs: 115 cuadros desde ZoomOut
const TR_CAM_BACK: f32 = 2.0;
const TR_ZOOM_TIME: f32 = 10.0;
const TR_END: f32 = TR_ZOOM_AT + TR_ZOOM_TIME;
const P2_ZOOM: f32 = 0.811;
pub const DEVIL_VOID_GROUND_Y: f32 = -10000.0;

/// Hueco central tras caer MiddleGround: LeftGround borde der = -85.65, RightGround izq = +100.65 (+-25 jugador).
#[inline]
pub fn in_hole_x(x: f32) -> bool {
    x > -60.65 && x < 75.65
}

/// Altura de suelo en Fase 1 / caida por el agujero (sin suelo sobre el hueco o ya bajo la losa).
#[inline]
pub fn phase1_ground_y(state: &GameState) -> f32 {
    if state.devil.underground || state.devil.boss_state == DEVIL_STATE_P2_TRANS {
        return DEVIL_VOID_GROUND_Y;
    }
    if state.devil.hole_open && (in_hole_x(state.x) || state.y < DEVIL_GROUND_Y - 20.0) {
        return DEVIL_VOID_GROUND_Y;
    }
    DEVIL_GROUND_Y
}

/// Altura de la camara durante la transicion (los dos slide_camera_cr que se pisan: el de ZoomOut,
/// iniciado despues, escribe al final del cuadro y manda desde t=3).
pub fn transition_cam_y(t: f32) -> f32 {
    let at_zoom = 50.0 + 550.0 * ease_in_out_sine(0.0, 1.0, (TR_ZOOM_AT - TR_SLIDE_UP) / TR_SCROLL_TIME);
    if t < TR_SLIDE_UP {
        ease_in_out_sine(0.0, 50.0, t / TR_SLIDE_UP)
    } else if t < TR_ZOOM_AT {
        ease_in_out_sine(50.0, 600.0, (t - TR_SLIDE_UP) / TR_SCROLL_TIME)
    } else {
        ease_in_out_sine(at_zoom, 0.0, (t - TR_ZOOM_AT) / TR_CAM_BACK)
    }
}

/// True mientras el jugador sigue sin control en Intro_Scared tras ZoomOut (antes cae con fisica normal).
pub fn player_in_transition(state: &GameState) -> bool {
    state.devil.underground && (TR_ZOOM_AT..TR_ZOOM_AT + PLAYER_SCARED_LEN).contains(&state.devil.trans_timer)
}

pub fn start_underground_transition(state: &mut GameState) {
    if state.devil.boss_state >= DEVIL_STATE_P2_TRANS {
        return;
    }
    state.devil.boss_state = DEVIL_STATE_P2_TRANS;
    state.devil.sub_phase = 0;
    state.devil.trans_timer = 0.0;
    state.devil.hole_open = false; // RemoveFire
    state.devil.go_sign_on = false;
    state.devil.plunging_hole = false;
    state.ground_y = DEVIL_VOID_GROUND_Y; // groundHandler.SetActive(false)
    state.enemy.phase = 1; // Retrato y frase de Fase 2 en Death Card
    // El Animator de la cabeza ya toca "Idle" desde Awake: sube por la cueva en Idle (no hay intro propia).
    state.devil.p3_head_anim = P3_HEAD_IDLE;
    state.devil.p3_head_x = -35.0;
    state.enemy.anim_time = 0.0;
}

fn transition_zoom_out(state: &mut GameState) {
    state.devil.underground = true; // plataformas de Fase 3 y foso activos
    state.x = -363.0; // Phase2P1Spawn (sin reiniciar velocityManager.y: conserva caida terminal)
    state.y = -254.0;
    state.facing = 1;
    state.grounded = false;
    state.devil.grounded_plat = -1;
    state.anim_id = PLAYER_ANIM_SCARED;
    state.anim_time = 0.0;
    state.devil.sfx_flags |= DEVIL_SFX_PLAYER_SCARED;
}

/// Reloj de la transicion (corre desde la IA, tambien despues de Fase 2 mientras termina el zoom y camara Y).
pub fn step_transition(state: &mut GameState, dt: f32) {
    if state.devil.boss_state != DEVIL_STATE_P2_TRANS
        && !(state.devil.underground && state.devil.trans_timer >= TR_ZOOM_AT)
    {
        return;
    }
    let prev = state.devil.trans_timer;
    state.devil.trans_timer += dt; // sigue contando toda la pelea: reloj del fondo del infierno
    let t = state.devil.trans_timer;
    if prev < TR_END {
        if prev >= TR_ZOOM_AT {
            // change_zoom_cr: zoom = Lerp(zoom, 0.811, t/10) y luego t += dt
            let tz = prev - TR_ZOOM_AT;
            state.devil.cam_zoom += (P2_ZOOM - state.devil.cam_zoom) * (tz / TR_ZOOM_TIME).min(1.0);
            if t >= TR_END {
                state.devil.cam_zoom = P2_ZOOM;
            }
        }
        if t < TR_ZOOM_AT + TR_CAM_BACK {
            state.devil.cam_y_off = transition_cam_y(t);
        }
    }
    if t >= TR_ZOOM_AT + TR_CAM_BACK {
        // CupheadLevelCamera.UpdateModeRelative: bottom/top = +-360 * (1 - zoom), bounds (-306..460)
        let half_span = 360.0 * (1.0 - state.devil.cam_zoom).max(0.0);
        let pct = ((state.y + 52.5 - (-306.0)) / (460.0 - (-306.0))).clamp(0.0, 1.0);
        let target_y = -half_span + 2.0 * half_span * pct;
        state.devil.cam_y_off += (target_y - state.devil.cam_y_off) * (5.0 * dt).min(1.0);
    }
    if prev < TR_ZOOM_AT && t >= TR_ZOOM_AT {
        transition_zoom_out(state);
    }
    if prev < TR_LOOP_END && t >= TR_LOOP_END {
        // giantHead.StartIntroTransform: platforms_cr y fireballs_cr ya; Idle a 1 s (devilPattern_cr espera eso).
        state.devil.boss_state = DEVIL_STATE_P2_GIANT;
        state.devil.sub_phase = 0;
        state.devil.p3_head_anim = P3_HEAD_IDLE;
        state.devil.hesitate_timer = 1.0;
        // AbstractLevelState: patternIndex = Random.Range(0, patterns.Length); NextPattern incrementa antes de leer
        state.devil.p3_pattern_idx = (next_rand(&mut state.rng) % GIANT_HEAD_PATTERNS.len() as u32) as u8;
        state.devil.plat_timer = 0.0; // platforms_cr arranca ya (el punto de riseString se sorteo en init)
        state.devil.bgm_p3_started = true;
        state.devil.sfx_flags |= DEVIL_SFX_TRANS_STING;
        state.devil.sfx_p3_flags |= DEVIL_P3_SFX_INTRO_END;
    }
}

/// Jugador durante la transicion: cae con Intro_Scared sin control tras ZoomOut hasta posarse en plat 2.
pub fn step_player_transition(state: &mut GameState, dt: f32) -> u8 {
    let top1 = state.devil.plats[1].y + PLAT_TOP_OFF;
    state.ground_y = top1;
    if !state.grounded {
        state.y_norm = (state.y_norm + GRAVITY_RATE * dt).min(1.0);
        state.y -= state.y_norm.clamp(-1.0, 1.0) * MAX_SPEED_Y * dt;
        if state.y < top1 + 20.0 {
            state.y_norm = 0.0;
            state.grounded = true;
            state.devil.grounded_plat = 1;
        }
    } else {
        state.y = top1;
    }
    PLAYER_ANIM_SCARED
}

/// Lo que el render necesita de la transicion (todo sale del reloj trans_timer).
#[repr(C)]
#[derive(Clone, Copy, Default)]
pub struct DevilTransView {
    pub scroll: f32,   // cuanto subio "Phase1" (0..3685)
    pub fg_alpha: f32, // phase1Foreground (suelo del trono)
    pub p2_alpha: f32, // phase2Background (infierno), 0 = apagado
    pub p2_time: f32,  // segundos con phase2Background activo (reloj de sus ScrollingSprite)
    pub head_dy: f32,  // la cabeza va dentro de Phase1 hasta el fin del scroll: y extra = scroll - 3685
    pub phase1_on: u8, // Phase1 (trono + cueva) aun activo
    pub _pad: [u8; 3],
}

pub fn devil_transition_view_of(state: &GameState) -> DevilTransView {
    let d = &state.devil;
    let in_trans = d.boss_state == DEVIL_STATE_P2_TRANS;
    let after = d.underground && d.trans_timer >= TR_ZOOM_AT;
    if !in_trans && !after {
        // Fase 1 normal, o un estado subterraneo armado sin transicion (pruebas)
        let p2 = if d.underground { 1.0 } else { 0.0 };
        return DevilTransView {
            scroll: 0.0,
            fg_alpha: 1.0,
            p2_alpha: p2,
            p2_time: state.world_time,
            head_dy: if d.underground { 0.0 } else { -TR_SCROLL_DIST },
            phase1_on: (!d.underground) as u8,
            _pad: [0; 3],
        };
    }
    let t = d.trans_timer;
    let u = ((t - TR_SLIDE_UP) / TR_SCROLL_TIME).clamp(0.0, 1.0);
    let scroll = ease_in_out_sine(0.0, TR_SCROLL_DIST, u);
    DevilTransView {
        scroll,
        fg_alpha: (1.0 - (t - TR_SLIDE_UP).max(0.0) * 2.0).clamp(0.0, 1.0),
        p2_alpha: if t < TR_LOOP_END { 0.0 } else { ((t - TR_LOOP_END) / TR_BG_FADE).min(1.0) },
        p2_time: (t - TR_LOOP_END).max(0.0),
        head_dy: scroll - TR_SCROLL_DIST,
        phase1_on: (t < TR_PHASE1_OFF) as u8,
        _pad: [0; 3],
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn devil_transition_view(state: *const GameState, out: *mut DevilTransView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let st = unsafe { &*state };
    unsafe { core::ptr::write(out, devil_transition_view_of(st)) };
    1
}
