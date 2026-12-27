//! PlanePlayerWeaponManager.cs: arma basica, EX (ex_cr), super (super_cr, ver super_bomb.rs) y
//! cambio peashot <-> bomba.
use super::peashot::{Peashot, PeashotShot, RAPID_FIRE_RATE, WeaponCore, muzzle};
use super::projectiles::*;

/// PlayerStatsManager.EX_COST / SuperMeterMax.
pub const EX_COST: f32 = 10.0;
pub const SUPER_METER_MAX: f32 = 50.0;
/// endFiringAnimation_cr: IsShooting = false a los 1/6 s.
pub const END_FIRING_TIME: f32 = 1.0 / 6.0;

pub const WEAPON_PEASHOT: u8 = 0;
pub const WEAPON_BOMB: u8 = 1;
const WEAPON_NONE: u8 = 255;

/// PlanePlayerWeaponManager.States.Ex.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum ExState {
    Ready,
    Intro,
    Fire,
    Ending,
}

/// Que hizo CheckEx en este cuadro.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum ExStart {
    None,
    Ex,
    Super,
}

#[derive(Clone, Copy, Debug)]
pub struct WeaponManager {
    /// state == Ready (false = Inactive, durante EX/super).
    pub ready: bool,
    pub ex: ExState,
    pub can_interrupt: bool,
    pub is_shooting: bool,
    pub current: u8,
    unshrunk: u8,
    pub peashot: Peashot,
    pub bomb: WeaponCore,
    /// PlaneWeaponBomb.ex_cr: oleada pendiente (0 = ninguna) y su espera.
    bomb_wave: u8,
    bomb_wave_t: f32,
    end_anim_t: f32,
    prev_shoot: bool,
    /// super_cr en curso (de StartSuper hasta ver State == Ending); tambien PlayerStatsManager.State == Super.
    pub in_super: bool,
    /// player_plane_weapon_fire_loop_cuphead sonando (PlayLoop en fireBasic del peashot, Stop en EndBasic).
    pub fire_loop: bool,
    /// Sonidos pendientes (bits `sfx::PSFX_*`).
    pub sfx: u32,
    /// OnWeaponChangeEvent: arma elegida y cuantos cambios van. Al encogerse `current` cambia sin evento.
    pub changed: [u8; 2],
}

impl WeaponManager {
    pub fn new() -> Self {
        WeaponManager {
            ready: true,
            ex: ExState::Ready,
            can_interrupt: true,
            is_shooting: false,
            current: WEAPON_PEASHOT,
            unshrunk: WEAPON_NONE,
            peashot: Peashot::new(),
            bomb: WeaponCore::new(),
            bomb_wave: 0,
            bomb_wave_t: 0.0,
            end_anim_t: 0.0,
            prev_shoot: false,
            in_super: false,
            fire_loop: false,
            sfx: 0,
            changed: [WEAPON_PEASHOT, 0],
        }
    }

    /// PlanePlayerController.WeaponBusy.
    pub fn busy(&self) -> bool {
        !self.ready || !self.can_interrupt
    }

    fn core(&mut self, w: u8) -> &mut WeaponCore {
        if w == WEAPON_BOMB { &mut self.bomb } else { &mut self.peashot.core }
    }

    fn begin_basic(&mut self) {
        self.is_shooting = true;
        let w = self.current;
        self.core(w).basic = true;
    }

    fn start_basic(&mut self, shrunk: bool) {
        if self.current == WEAPON_BOMB && shrunk {
            self.unshrunk = self.current;
            self.current = WEAPON_PEASHOT;
        }
        self.begin_basic();
    }

    /// EndBasic + StopSound (el fire_loop_end lo toca el render al ver que el bucle se apaga).
    fn end_basic(&mut self) {
        self.fire_loop = false;
        self.is_shooting = false;
        let w = self.current;
        self.core(w).basic = false;
        if self.unshrunk != WEAPON_NONE {
            self.current = self.unshrunk;
            self.unshrunk = WEAPON_NONE;
        }
    }

    /// SwitchWeapon: termina el basico, cambia y vuelve a empezar si se sigue disparando.
    fn switch_weapon(&mut self, w: u8, shoot: bool, shrunk: bool) {
        self.end_basic();
        self.current = w;
        self.changed = [w, self.changed[1].wrapping_add(1)];
        if shoot {
            self.start_basic(shrunk);
        }
    }

    /// FixedUpdate: CheckBasic, CheckEx y HandleWeaponSwitch (solo con state Ready).
    /// `bomb_unlocked` = PlayerData.IsUnlocked(plane_weapon_bomb).
    #[allow(clippy::too_many_arguments)]
    pub fn check(
        &mut self,
        shoot: bool,
        ex_pressed: bool,
        buffered_super: bool,
        switch_pressed: bool,
        bomb_unlocked: bool,
        shrunk: bool,
        parrying: bool,
        meter: &mut f32,
    ) -> ExStart {
        let down = shoot && !self.prev_shoot;
        let up = !shoot && self.prev_shoot;
        self.prev_shoot = shoot;
        if !self.ready {
            return ExStart::None;
        }
        // CheckBasic
        if down || (shoot && !self.is_shooting) {
            self.start_basic(shrunk);
        } else if up || (!shoot && self.is_shooting) {
            self.end_basic();
        } else if (!shrunk && self.unshrunk != WEAPON_NONE)
            || (self.is_shooting && shrunk && self.current != WEAPON_PEASHOT)
        {
            self.end_basic();
            if shoot {
                self.start_basic(shrunk);
            }
        }
        // CheckEx: CanUseEx = SuperMeter >= ExCost
        let mut started = ExStart::None;
        if *meter >= EX_COST && !parrying && !shrunk && (ex_pressed || buffered_super) {
            if *meter >= SUPER_METER_MAX {
                self.start_super(meter);
                started = ExStart::Super;
            } else {
                self.start_ex(meter);
                started = ExStart::Ex;
            }
        }
        // HandleWeaponSwitch
        if self.ready && switch_pressed && bomb_unlocked {
            let w = if self.current == WEAPON_PEASHOT { WEAPON_BOMB } else { WEAPON_PEASHOT };
            self.switch_weapon(w, shoot, shrunk);
        }
        started
    }

    /// ex_cr hasta el primer yield: state Inactive, Intro, EndBasic y stats.OnEx (-10 de barra).
    fn start_ex(&mut self, meter: &mut f32) {
        self.sfx |= super::sfx::PSFX_SPECIAL_FIRE;
        self.ready = false;
        self.ex = ExState::Intro;
        self.can_interrupt = false;
        self.end_basic();
        *meter = (*meter - EX_COST).max(0.0);
    }

    /// super_cr hasta el primer yield: state Inactive, CanInterupt false, EndBasic y stats.OnSuper
    /// (SuperMeter = 0). El nivel crea el PlaneSuperBomb (`SuperBomb::start`).
    fn start_super(&mut self, meter: &mut f32) {
        self.ready = false;
        self.can_interrupt = false;
        self.in_super = true;
        self.end_basic();
        *meter = 0.0;
    }

    /// super_cr tras ver State == Ending: stats.OnSuperEnd, state Ready, StartBasic si el disparo se
    /// acaba de presionar y CanInterupt.
    pub fn finish_super(&mut self, shoot_down: bool, shrunk: bool) {
        self.in_super = false;
        self.ready = true;
        if shoot_down {
            self.start_basic(shrunk);
        }
        self.can_interrupt = true;
    }

    /// Corrutinas fireWeapon_cr de las dos armas (tras WaitForFixedUpdate) y PlaneWeaponBomb.ex_cr.
    /// Crea los proyectiles en `ars`; el peashot basico se devuelve para que el nivel lo meta en `bullets`.
    #[allow(clippy::too_many_arguments)]
    pub fn fire(
        &mut self,
        px: f32,
        py: f32,
        plane_vel_x: f32,
        shrunk: bool,
        rng: &mut u32,
        ars: &mut Arsenal,
        dt: f32,
    ) -> Option<PeashotShot> {
        let mut shot = None;
        let pea_cur = self.current == WEAPON_PEASHOT;
        let f = self.peashot.core.step(RAPID_FIRE_RATE, true, pea_cur, dt);
        if f.basic {
            shot = Some(self.peashot.fire_basic(shrunk, px, py, rng));
            self.fire_loop = true; // PlaneWeaponPeashot.fireBasic: PlayLoop si no sonaba
        }
        if f.ex {
            let (x, y) = muzzle(px, py, rng);
            ars.add_ex(ExShot::spawn(x, y, plane_vel_x));
        }
        let fb = self.bomb.step(BOMB_RATE, true, self.current == WEAPON_BOMB, dt);
        if fb.basic {
            let (x, y) = muzzle(px, py, rng);
            ars.add_bomb(BombShot::spawn(x, y));
        }
        if fb.ex {
            self.bomb_wave(0, px, py, rng, ars);
            self.bomb_wave = 1;
            self.bomb_wave_t = 0.0;
        } else if self.bomb_wave > 0 {
            self.bomb_wave_t += dt;
            if self.bomb_wave_t >= BEX_WAVE_DELAY {
                self.bomb_wave(1, px, py, rng, ars);
                self.bomb_wave = 0;
            }
        }
        if f.end_anim || fb.end_anim {
            self.end_anim_t = END_FIRING_TIME;
        }
        if self.end_anim_t > 0.0 {
            self.end_anim_t -= dt;
            if self.end_anim_t <= 0.0 {
                self.is_shooting = false;
            }
        }
        shot
    }

    /// Una oleada de PlaneWeaponBomb.ex_cr: angulo Lerp(0, angle, i / count) - 90.
    fn bomb_wave(&mut self, wave: usize, px: f32, py: f32, rng: &mut u32, ars: &mut Arsenal) {
        let (count, angle) = (BEX_COUNTS[wave], BEX_ANGLES[wave]);
        for i in 0..count {
            let rot = angle * (i as f32 / count as f32) - 90.0;
            let (x, y) = muzzle(px, py, rng);
            ars.add_bex(BombExShot::spawn(x, y, rot));
        }
    }

    /// ex_cr tras cada yield. `fire_event` = OnExFireAnimEvent de este cuadro;
    /// `in_ex_end` = el Animator esta en Ex_End.
    pub fn update_ex(&mut self, fire_event: bool, in_ex_end: bool) {
        match self.ex {
            ExState::Intro => {
                if fire_event {
                    self.ex = ExState::Fire;
                }
            }
            ExState::Fire => {
                self.sfx |= super::sfx::PSFX_UP_EX_END; // BeginEx + player_plane_up_ex_end
                let w = self.current;
                self.core(w).ex = true;
                self.ex = ExState::Ending;
                if !in_ex_end {
                    self.finish_ex();
                }
            }
            ExState::Ending => {
                if !in_ex_end {
                    self.finish_ex();
                }
            }
            ExState::Ready => {}
        }
    }

    fn finish_ex(&mut self) {
        self.ready = true;
        self.ex = ExState::Ready;
        self.can_interrupt = true;
    }
}

impl Default for WeaponManager {
    fn default() -> Self {
        Self::new()
    }
}
