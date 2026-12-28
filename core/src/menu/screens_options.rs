// Extraido de menu/mod.rs (sin cambios de logica).
use super::*;
use core::sync::atomic::{AtomicU8, Ordering};

static FILTER_UNLOCK_MASK: AtomicU8 = AtomicU8::new(0); // bit 0 = Two-Strip (1), bit 1 = B&W (2)

/// Desbloqueos globales de filtros visuales (Silverworth y Turtle en Isla 3).
#[unsafe(no_mangle)]
pub extern "C" fn menu_set_unlocked_filters(mask: u8) {
    FILTER_UNLOCK_MASK.store(mask & 3, Ordering::Relaxed);
}

fn cycle_filter(cur: u8, dir: i8) -> u8 {
    let mask = FILTER_UNLOCK_MASK.load(Ordering::Relaxed);
    let mut vals = [FILTER_NONE; 3];
    let mut n = 1usize;
    if (mask & 1) != 0 {
        vals[n] = FILTER_2STRIP;
        n += 1;
    }
    if (mask & 2) != 0 {
        vals[n] = FILTER_BW;
        n += 1;
    }
    if n == 1 {
        return FILTER_NONE;
    }
    let pos = (0..n).find(|&i| vals[i] == cur).unwrap_or(0);
    let next = (pos as i8 + dir + n as i8) as usize % n;
    vals[next]
}

#[allow(unused_variables)]
pub(super) fn update_options(s: &mut MenuState, inp: &MenuInput, dt: f32) {
    if inp.up {
        s.opt_cursor = if s.opt_cursor == 0 { 4 } else { s.opt_cursor - 1 };
        s.sfx_flags |= MENU_SFX_MOVE;
    } else if inp.down {
        s.opt_cursor = (s.opt_cursor + 1) % 5;
        s.sfx_flags |= MENU_SFX_MOVE;
    } else if inp.confirm {
        s.sfx_flags |= MENU_SFX_SELECT;
        match s.opt_cursor {
            0 => {
                s.screen = MENU_SCREEN_OPT_AUDIO;
                s.sub_cursor = 0;
                s.timer = 0.0;
            }
            1 => {
                s.screen = MENU_SCREEN_OPT_VISUAL;
                s.sub_cursor = 0;
                s.timer = 0.0;
            }
            2 => {
                s.screen = MENU_SCREEN_OPT_CONTROLS;
                s.sub_cursor = 0;
                s.timer = 0.0;
            }
            3 => {
                s.screen = MENU_SCREEN_OPT_LANGUAGE;
                s.sub_cursor = 0;
                s.timer = 0.0;
            }
            _ => {
                s.screen = if s.in_pause { MENU_SCREEN_PAUSE } else { MENU_SCREEN_MAIN };
                s.timer = 1.0;
            }
        }
    } else if inp.back {
        s.screen = if s.in_pause { MENU_SCREEN_PAUSE } else { MENU_SCREEN_MAIN };
        s.timer = 1.0;
        s.sfx_flags |= MENU_SFX_SELECT;
    }
}

#[allow(unused_variables)]
pub(super) fn update_opt_audio(s: &mut MenuState, inp: &MenuInput, dt: f32) {
    // 0=Master, 1=SFX, 2=Music, 3=Vintage, 4=Back
    if inp.up {
        s.sub_cursor = if s.sub_cursor == 0 { 4 } else { s.sub_cursor - 1 };
        s.sfx_flags |= MENU_SFX_MOVE;
    } else if inp.down {
        s.sub_cursor = (s.sub_cursor + 1) % 5;
        s.sfx_flags |= MENU_SFX_MOVE;
    } else if inp.left || inp.right {
        let dir: i8 = if inp.right { 1 } else { -1 };
        match s.sub_cursor {
            0 => {
                let nv = (s.master_vol as i8 + dir).clamp(0, 10) as u8;
                if nv != s.master_vol {
                    s.master_vol = nv;
                    s.action = MENU_ACT_APPLY_OPTIONS;
                    s.sfx_flags |= MENU_SFX_SELECT;
                }
            }
            1 => {
                let nv = (s.sfx_vol as i8 + dir).clamp(0, 10) as u8;
                if nv != s.sfx_vol {
                    s.sfx_vol = nv;
                    s.action = MENU_ACT_APPLY_OPTIONS;
                    s.sfx_flags |= MENU_SFX_SELECT;
                }
            }
            2 => {
                let nv = (s.music_vol as i8 + dir).clamp(0, 10) as u8;
                if nv != s.music_vol {
                    s.music_vol = nv;
                    s.action = MENU_ACT_APPLY_OPTIONS;
                    s.sfx_flags |= MENU_SFX_SELECT;
                }
            }
            3 => {
                s.vintage_mode = !s.vintage_mode;
                s.action = MENU_ACT_APPLY_OPTIONS;
                s.sfx_flags |= MENU_SFX_SELECT;
            }
            _ => {}
        }
    } else if inp.confirm {
        if s.sub_cursor == 3 {
            s.vintage_mode = !s.vintage_mode;
            s.action = MENU_ACT_APPLY_OPTIONS;
            s.sfx_flags |= MENU_SFX_SELECT;
        } else if s.sub_cursor == 4 {
            s.screen = MENU_SCREEN_OPTIONS;
            s.timer = 0.0;
            s.sfx_flags |= MENU_SFX_SELECT;
        }
    } else if inp.back {
        s.screen = MENU_SCREEN_OPTIONS;
        s.timer = 0.0;
        s.sfx_flags |= MENU_SFX_SELECT;
    }
}

#[allow(unused_variables)]
pub(super) fn update_opt_visual(s: &mut MenuState, inp: &MenuInput, dt: f32) {
    // 0=Resolution, 1=Display, 2=VSync, 3=Overscan, 4=Brightness, 5=Color Bleed, 6=Filter, 7=Back
    if inp.up {
        s.sub_cursor = if s.sub_cursor == 0 { 7 } else { s.sub_cursor - 1 };
        s.sfx_flags |= MENU_SFX_MOVE;
    } else if inp.down {
        s.sub_cursor = (s.sub_cursor + 1) % 8;
        s.sfx_flags |= MENU_SFX_MOVE;
    } else if inp.left || inp.right {
        let dir: i8 = if inp.right { 1 } else { -1 };
        match s.sub_cursor {
            0 => {
                s.resolution = ((s.resolution as i8 + dir + 3) % 3) as u8;
                s.action = MENU_ACT_APPLY_OPTIONS;
                s.sfx_flags |= MENU_SFX_SELECT;
            }
            1 => {
                s.fullscreen = !s.fullscreen;
                s.action = MENU_ACT_APPLY_OPTIONS;
                s.sfx_flags |= MENU_SFX_SELECT;
            }
            2 => {
                s.vsync = !s.vsync;
                s.action = MENU_ACT_APPLY_OPTIONS;
                s.sfx_flags |= MENU_SFX_SELECT;
            }
            3 => {
                let nv = (s.overscan as i8 + dir).clamp(0, 10) as u8;
                if nv != s.overscan {
                    s.overscan = nv;
                    s.action = MENU_ACT_APPLY_OPTIONS;
                    s.sfx_flags |= MENU_SFX_SELECT;
                }
            }
            4 => {
                let nv = (s.brightness as i8 + dir).clamp(0, 10) as u8;
                if nv != s.brightness {
                    s.brightness = nv;
                    s.action = MENU_ACT_APPLY_OPTIONS;
                    s.sfx_flags |= MENU_SFX_SELECT;
                }
            }
            5 => {
                let nv = (s.color_bleed as i8 + dir).clamp(0, 10) as u8;
                if nv != s.color_bleed {
                    s.color_bleed = nv;
                    s.action = MENU_ACT_APPLY_OPTIONS;
                    s.sfx_flags |= MENU_SFX_SELECT;
                }
            }
            6 => {
                let nv = cycle_filter(s.filter, dir);
                if nv != s.filter {
                    s.filter = nv;
                    s.action = MENU_ACT_APPLY_OPTIONS;
                    s.sfx_flags |= MENU_SFX_SELECT;
                } else {
                    s.sfx_flags |= MENU_SFX_LOCKED;
                }
            }
            _ => {}
        }
    } else if inp.confirm {
        if s.sub_cursor == 7 {
            s.screen = MENU_SCREEN_OPTIONS;
            s.timer = 0.0;
            s.sfx_flags |= MENU_SFX_SELECT;
        } else {
            match s.sub_cursor {
                0 => { s.resolution = (s.resolution + 1) % 3; s.action = MENU_ACT_APPLY_OPTIONS; s.sfx_flags |= MENU_SFX_SELECT; }
                1 => { s.fullscreen = !s.fullscreen; s.action = MENU_ACT_APPLY_OPTIONS; s.sfx_flags |= MENU_SFX_SELECT; }
                2 => { s.vsync = !s.vsync; s.action = MENU_ACT_APPLY_OPTIONS; s.sfx_flags |= MENU_SFX_SELECT; }
                6 => {
                    let nv = cycle_filter(s.filter, 1);
                    if nv != s.filter {
                        s.filter = nv;
                        s.action = MENU_ACT_APPLY_OPTIONS;
                        s.sfx_flags |= MENU_SFX_SELECT;
                    } else {
                        s.sfx_flags |= MENU_SFX_LOCKED;
                    }
                }
                _ => { s.action = MENU_ACT_APPLY_OPTIONS; s.sfx_flags |= MENU_SFX_SELECT; }
            }
        }
    } else if inp.back {
        s.screen = MENU_SCREEN_OPTIONS;
        s.timer = 0.0;
        s.sfx_flags |= MENU_SFX_SELECT;
    }
}

#[allow(unused_variables)]
pub(super) fn update_opt_controls(s: &mut MenuState, inp: &MenuInput, dt: f32) {
    if inp.confirm || inp.back {
        s.screen = MENU_SCREEN_OPTIONS;
        s.timer = 0.0;
        s.sfx_flags |= MENU_SFX_SELECT;
    }
}

#[allow(unused_variables)]
pub(super) fn update_opt_language(s: &mut MenuState, inp: &MenuInput, dt: f32) {
    // 0=Language (EN / ES_LA / ES_EU), 1=Back
    if inp.up || inp.down {
        s.sub_cursor = 1 - s.sub_cursor;
        s.sfx_flags |= MENU_SFX_MOVE;
    } else if (inp.left || inp.right) && s.sub_cursor == 0 {
        let dir: i8 = if inp.right { 1 } else { -1 };
        s.language = ((s.language as i8 + dir + 3) % 3) as u8;
        s.action = MENU_ACT_APPLY_OPTIONS;
        s.sfx_flags |= MENU_SFX_SELECT;
    } else if inp.confirm {
        if s.sub_cursor == 0 {
            s.language = (s.language + 1) % 3;
            s.action = MENU_ACT_APPLY_OPTIONS;
            s.sfx_flags |= MENU_SFX_SELECT;
        } else {
            s.screen = MENU_SCREEN_OPTIONS;
            s.timer = 0.0;
            s.sfx_flags |= MENU_SFX_SELECT;
        }
    } else if inp.back {
        s.screen = MENU_SCREEN_OPTIONS;
        s.timer = 0.0;
        s.sfx_flags |= MENU_SFX_SELECT;
    }
}
