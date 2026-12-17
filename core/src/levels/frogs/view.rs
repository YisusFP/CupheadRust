// Vista plana (repr(C)) del estado de las ranas para el render de plataform_pc.
use super::fx::MAX_FX;
use super::game::*;
use super::morph::*;
use super::sim::*;
use crate::types::*;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct FrogsObj {
    pub alive: u8,
    pub kind: u8, // bala: tipo/flags (ver cada lista)
    pub flag: u8,
    pub flag2: u8,
    pub x: f32,
    pub y: f32,
    pub age: f32,
    pub extra: f32,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct FrogsView {
    pub sfx: u32,
    pub loops: u32,
    pub state: u8, // 0 Main, 1 Roll, 2 Morph
    pub short_anim: u8,
    pub short_hidden: u8,
    pub short_right: u8,
    pub short_x: f32,
    pub short_y: f32,
    pub short_t: f32,
    pub tall_anim: u8,
    pub tall_hidden: u8,
    pub demon_alive: u8,
    pub morph_active: u8,
    pub tall_x: f32,
    pub tall_t: f32,
    pub morph_anim: u8,
    pub morph_dead: u8,
    pub morph_demon: u8,
    pub slots_visible: u8,
    pub morph_t: f32,
    pub mouth_t: f32,
    pub slot_offset: [f32; 3],
    pub slot_flash: [u8; 4],
    pub fan_force: f32,
    pub handle_enabled: u8,
    pub damageable: u8,
    pub frogs_dead: u8, // OnBossDeath con las ranas aun en escena (Simple muere en Roll): clip Death
    pub _pad: u8,
    pub fireballs: [FrogsObj; MAX_FIREBALLS],
    pub claps: [FrogsObj; MAX_CLAPS],
    pub fireflies: [FrogsObj; MAX_FIREFLIES],
    pub coins: [FrogsObj; MAX_COINS],
    pub slot_bullets: [FrogsObj; MAX_SLOT_BULLETS],
    /// efectos (fx.rs): kind = FX_*, flag / flag2 = escala x / y -1, age = segundos del clip
    pub fx: [FrogsObj; MAX_FX],
    /// HitFlash: bit 0 baja, 1 alta, 2 maquina, 3 + i luciernaga i (color de dano en este cuadro)
    pub hit_flash: u32,
}

fn obj(alive: bool, kind: u8, flag: u8, flag2: u8, x: f32, y: f32, age: f32, extra: f32) -> FrogsObj {
    FrogsObj { alive: alive as u8, kind, flag, flag2, x, y, age, extra }
}

/// Rellena la vista; devuelve 0 si el estado no es de las ranas.
#[allow(clippy::not_unsafe_ptr_arg_deref)]
#[unsafe(no_mangle)]
pub extern "C" fn frogs_view(state: *const GameState, out: *mut FrogsView) -> i32 {
    if state.is_null() || out.is_null() {
        return 0;
    }
    let st = unsafe { &*state };
    if st.level_id != LEVEL_FROGS {
        return 0;
    }
    let won = st.level_won;
    let g = game_ref(st);
    let s = &g.sim;
    let m = &s.morphed;
    let mut v: FrogsView = unsafe { core::mem::zeroed() };
    // LevelEnd.win_cr: PauseManager.Pause (AudioListener.pause) durante la tarjeta del K.O.; el core no corre
    // update y g.sfx se queda con los one-shots del cuadro del golpe: no se repiten en cada cuadro de la pausa.
    let ko_paused = won && st.win_timer > 0.0 && st.win_timer < WIN_KO_LEN + super::sched::UNITY_DT;
    v.sfx = if ko_paused { 0 } else { g.sfx };
    v.loops = g.loops;
    v.state = match s.state {
        super::consts::State::Main => 0,
        super::consts::State::Roll => 1,
        super::consts::State::Morph => 2,
    };
    let (sa, st) = super::anim::resolve_short(s.short.anim, g.short_anim_t);
    let (ta, tt) = super::anim::resolve_tall(s.tall.anim, g.tall_anim_t);
    v.short_anim = sa;
    v.short_hidden = s.short.hidden as u8;
    v.short_right = s.short.facing_right as u8;
    v.short_x = s.short.x;
    v.short_y = s.short.y;
    v.short_t = st;
    v.tall_anim = ta;
    v.tall_hidden = s.tall_hidden as u8;
    v.demon_alive = s.demon_alive as u8;
    v.morph_active = m.active as u8;
    v.tall_x = s.tall.x;
    v.tall_t = tt;
    v.morph_anim = m.anim;
    v.morph_dead = m.dead as u8;
    v.morph_demon = m.demon as u8;
    v.slots_visible = m.slots_visible as u8;
    v.morph_t = g.morph_anim_t;
    v.mouth_t = m.mouth_t;
    v.slot_offset = m.slot_offset;
    v.slot_flash = [m.slot_flash[0] as u8, m.slot_flash[1] as u8, m.slot_flash[2] as u8, 0];
    v.fan_force = s.fan_force;
    v.handle_enabled = m.handle_enabled as u8;
    v.damageable = m.damageable as u8;
    v.frogs_dead = (won && !m.active) as u8;
    if v.frogs_dead != 0 {
        // SetTrigger("OnDeath"): el clip Death corre desde el K.O. (short_t / tall_t = segundos en Death)
        v.short_t = g.dead_t;
        v.tall_t = g.dead_t;
    }
    for (i, f) in s.fireballs.iter().enumerate() {
        v.fireballs[i] = obj(f.alive, f.parry as u8, (f.vx < 0.0) as u8, 0, f.x, f.y, g.fire_age[i], 0.0);
    }
    for (i, c) in s.claps.iter().enumerate() {
        // go_cr: LookAt2D hacia la velocidad; extra = angulo en grados (antihorario, como Unity)
        let ang = crate::math::atan2f(c.vy, c.vx) * 57.295_78;
        v.claps[i] = obj(c.alive, c.bounced, (c.vx < 0.0) as u8, 0, c.x, c.y, g.clap_age[i], ang);
    }
    for (i, f) in s.fireflies.iter().enumerate() {
        // kind: fase del vuelo (0 vuelo, 1 frenado, 2 espera = Idle, 3 salto) o 4 = Move_Down
        let kind = if f.moving_down() { 4 } else { f.phase };
        v.fireflies[i] =
            obj(f.alive, kind, (f.facing > 0) as u8, (f.dying > 0.0) as u8, f.x, f.y, g.firefly_age[i], f.dying);
    }
    for (i, c) in m.coins.iter().enumerate() {
        v.coins[i] = obj(c.alive, 0, 0, 0, c.x, c.y, g.coin_age[i], 0.0);
    }
    for (i, b) in m.bullets.iter().enumerate() {
        v.slot_bullets[i] = obj(
            b.alive,
            b.kind,
            b.up as u8,
            (b.big as u8) | ((b.flame_on as u8) << 1),
            b.x,
            b.y,
            g.slot_age[i],
            if b.kind == MODE_BISON { b.big_t } else { b.ball_off },
        );
    }
    for (i, f) in s.fx.iter().enumerate() {
        v.fx[i] = obj(f.alive, f.kind, f.flip_x as u8, f.flip_y as u8, f.x, f.y, f.age, 0.0);
    }
    v.hit_flash = s.flash.mask();
    unsafe { core::ptr::write(out, v) };
    1
}

const _: () = assert!(core::mem::size_of::<FrogsObj>() == 20);
const _: () = assert!(core::mem::size_of::<FrogsView>() == 1196);

#[cfg(test)]
mod tests {
    use super::*;
    use core::mem::MaybeUninit;

    #[test]
    fn view_reports_frogs_and_rejects_other_levels() {
        let mut s = MaybeUninit::<GameState>::uninit();
        crate::init::game_init_frogs(s.as_mut_ptr(), 1);
        let st = unsafe { s.assume_init() };
        let mut v = MaybeUninit::<FrogsView>::uninit();
        assert_eq!(frogs_view(&st, v.as_mut_ptr()), 1);
        let v = unsafe { v.assume_init() };
        assert_eq!(v.short_x, 543.0);
        assert_eq!(v.state, 0);
        let mut s2 = MaybeUninit::<GameState>::uninit();
        crate::init::game_init(s2.as_mut_ptr(), 1);
        let st2 = unsafe { s2.assume_init() };
        let mut v2 = MaybeUninit::<FrogsView>::uninit();
        assert_eq!(frogs_view(&st2, v2.as_mut_ptr()), 0);
        std::println!(
            "FrogsView = {} bytes, FrogsObj = {}",
            core::mem::size_of::<FrogsView>(),
            core::mem::size_of::<FrogsObj>()
        );
    }
}
