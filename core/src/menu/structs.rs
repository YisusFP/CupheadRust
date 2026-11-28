// Extraido de menu/mod.rs (sin cambios de logica).

#[repr(C)]
#[derive(Clone, Copy)]
pub struct MenuInput {
    pub up: bool,
    pub down: bool,
    pub left: bool,
    pub right: bool,
    pub confirm: bool,
    pub back: bool,
    pub delete_pressed: bool,
    pub any_key: bool,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct SaveSlot {
    pub used: bool,
    pub is_mugman: bool,
    pub percent: u8,
    pub world: u8,
}

#[repr(C)]
pub struct MenuState {
    pub screen: u8,
    pub main_cursor: u8,     // 0=Start, 1=Options, 2=Exit
    pub slot_cursor: u8,     // 0..2
    pub player_cursor: u8,   // 0=Cuphead, 1=Mugman
    pub delete_cursor: u8,   // 0=No, 1=Yes
    pub opt_cursor: u8,      // 0=Audio, 1=Visual, 2=Controls, 3=Language, 4=Back
    pub sub_cursor: u8,      // submenu cursor
    pub pause_cursor: u8,    // 0..N in Pause Menu
    pub master_vol: u8,      // 0..10
    pub music_vol: u8,       // 0..10
    pub sfx_vol: u8,         // 0..10
    pub vintage_mode: bool,
    pub resolution: u8,      // 0=1280x720, 1=1600x900, 2=1920x1080
    pub fullscreen: bool,
    pub vsync: bool,
    pub overscan: u8,        // 0..10
    pub brightness: u8,      // 0..10 (default 5 -> 0.0)
    pub color_bleed: u8,     // 0..10 (default 5 -> 1.0)
    pub filter: u8,          // 0=None, 1=2-Strip, 2=B&W
    pub language: u8,        // 0=EN, 1=ES_LA, 2=ES_EU
    pub bgm_started: bool,
    pub sting_played: bool,
    pub title_fading: bool,
    pub in_pause: bool,
    pub pause_has_retry: bool,
    pub pause_has_map: bool,
    pub action: u8,
    pub active_slot: u8,
    pub pselect_phase: u8,   // PSEL_*
    pub konami_idx: u8,  // progreso del codigo secreto de StartScreenAudio.cs
    pub konami_done: u8, // 1 = ya activado
    pub _p2: u8,
    pub timer: f32,
    pub world_time: f32,
    pub title_fade: f32,
    pub pselect_timer: f32,
    pub slot_noise_timer: f32,
    pub sfx_flags: u32,
    pub slots: [SaveSlot; 3],
}

const _: () = {
    assert!(core::mem::size_of::<MenuInput>() == 8);
    assert!(core::mem::size_of::<SaveSlot>() == 4);
    assert!(core::mem::size_of::<MenuState>() == 68);
};
