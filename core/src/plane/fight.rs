//! Arnes compartido de combate para jefes de avion (Isla 2 en adelante: Djimmi, Wally, Dr. Kahl, Cala Maria).
//!
//! Un nivel implementa [`PlaneBoss`] sobre un tipo vacio y guarda un [`PlaneRig`] en su estado; con eso reutiliza
//! intro, movimiento, disparo basico, EX, bombas, explosiones, bomba EX, super, parry, Whetstone, Smoke Dash,
//! sonidos de barra y muerte, sin volver a copiar `pweapons.rs` ni `plane.rs` en cada jefe.
//!
//! Nota: `levels/blimp/` no se migra aqui para no tocar sus trazas Golden Master de Isla 1.
use super::anim_plane_gen as pa;
use super::peashot::{self, BASIC_BOX, DAMAGE as PEA_DAMAGE, SHRUNK_CIRCLE, SHRUNK_DAMAGE_MULT};
use super::projectiles::{
    Arsenal, BEX_DAMAGE, BOMB_BOX, BOMB_DAMAGE, BOMB_SIZE_EXPLOSION, BOOM_RADIUS, Boom, EX_DAMAGE_RATE, MAX_BEX,
    MAX_BOMBS, MAX_BOOMS, MAX_EX, PEA_SEEN, PeaMeta,
};
use super::sfx::*;
use super::super_bomb::{DAMAGE as SUPER_DAMAGE, DAMAGE_RATE as SUPER_RATE};
use super::{PARRY_RADIUS, PlaneBounds, PlaneInput, PlanePlayer, SCREEN_BOUNDS};
use crate::levels::common::{box_box, circle_box, obb_box};
use crate::levels::rand::rand_int;
use crate::math::{cosf, sinf};
use crate::types::*;

/// Dano del parry con el amuleto Whetstone en avion.
pub const WHETSTONE_DAMAGE: f32 = 16.0;
/// `Level.startBattle_cr` llama a `PlayIntro` del avion a los 0.4 + 0.25 s.
pub const PLANE_PLAY_INTRO: f32 = 0.4 + 0.25;
/// `anim_id` de la muerte del avion.
const ANIM_DEAD: u8 = 41;

/// Forma de un proyectil del avion o de una prueba de impacto.
#[derive(Clone, Copy, Debug)]
pub enum Probe {
    Circle(f32, f32, f32),
    Box(f32, f32, f32, f32),
    /// centro, semiejes y angulo (radianes).
    Obb(f32, f32, f32, f32, f32),
}

impl Probe {
    /// ¿Toca el circulo `(x, y, r)`?
    pub fn hits_circle(self, x: f32, y: f32, r: f32) -> bool {
        match self {
            Probe::Circle(a, b, q) => (x - a) * (x - a) + (y - b) * (y - b) <= (r + q) * (r + q),
            Probe::Box(a, b, w, h) => circle_box(x, y, r, a, b, w, h),
            Probe::Obb(a, b, w, h, ang) => {
                let (s, c) = (sinf(ang), cosf(ang));
                let (dx, dy) = (x - a, y - b);
                circle_box(dx * c + dy * s, -dx * s + dy * c, r, 0.0, 0.0, w, h)
            }
        }
    }

    /// ¿Toca la caja `(x, y, hw, hh)`?
    pub fn hits_box(self, x: f32, y: f32, hw: f32, hh: f32) -> bool {
        match self {
            Probe::Circle(a, b, r) => circle_box(a, b, r, x, y, hw, hh),
            Probe::Box(a, b, w, h) => box_box(a, b, w, h, x, y, hw, hh),
            Probe::Obb(a, b, w, h, ang) => obb_box(a, b, w, h, ang, x, y, hw, hh),
        }
    }
}

/// Estado del avion que todo jefe aereo necesita dentro de `level_data`.
#[repr(C)]
#[derive(Clone, Copy)]
pub struct PlaneRig {
    pub plane: PlanePlayer,
    pub arsenal: Arsenal,
    /// Sonidos del jugador de este cuadro (bits `plane::sfx::PSFX_*`).
    pub psfx: u32,
    pub incr_playing: f32,
    pub meter_cards: u8,
    pub intro_played: bool,
}

impl PlaneRig {
    pub fn new(start_x: f32, start_y: f32) -> Self {
        let mut plane = PlanePlayer::new();
        plane.spawn(start_x, start_y);
        PlaneRig { plane, arsenal: Arsenal::new(), psfx: 0, incr_playing: 0.0, meter_cards: 0, intro_played: false }
    }

    pub fn begin_frame(&mut self) {
        self.psfx = 0;
    }

    /// Junta los sonidos del avion (tambien en pausa) y dispara `PSFX_POWER_INCREMENT` al subir una carta.
    pub fn end_frame(&mut self, meter: f32, dt: f32) {
        self.incr_playing = (self.incr_playing - dt).max(0.0);
        let mut s = self.psfx | self.plane.take_sfx();
        if s & PSFX_PARRY_POWER != 0 && meter >= SUPER_METER_MAX {
            s = (s & !PSFX_PARRY_POWER) | PSFX_PARRY_POWER_FULL;
        }
        let cards = (meter / (SUPER_METER_MAX / 5.0)).clamp(0.0, 5.0) as u8;
        if cards > self.meter_cards && self.incr_playing <= 0.0 {
            s |= PSFX_POWER_INCREMENT;
            self.incr_playing = POWER_INCREMENT_LEN;
        }
        self.meter_cards = cards;
        self.psfx = s;
    }

    pub fn sync_shrink_prev(&mut self, shrink_held: bool) {
        self.plane.sync_shrink_prev(shrink_held);
    }

    pub fn set_health(&mut self, hp: i32) {
        self.plane.status.health = hp;
    }

    pub fn super_paused(&self) -> bool {
        self.plane.world_paused()
    }

    pub fn step_super_paused(&mut self, dt: f32) {
        self.plane.super_intro_step(dt);
    }

    pub fn count_ex(&self) -> usize {
        self.arsenal.ex.iter().filter(|e| e.active).count()
            + self.arsenal.bex.iter().filter(|b| b.active && b.needs_target).count()
    }

    /// Avanza la animacion de entrada durante las tarjetas (`INTRO_STATE_BATTLE`).
    pub fn step_intro(&mut self, intro_state: u8, intro_timer: f32, dt: f32) {
        if intro_state != INTRO_STATE_BATTLE {
            return;
        }
        if self.intro_played {
            self.plane.anim.step(&pa::TABLE, dt);
        } else if intro_timer >= PLANE_PLAY_INTRO {
            self.intro_played = true;
            self.plane.anim.play(pa::S_INTRO);
            self.plane.anim.step(&pa::TABLE, intro_timer - PLANE_PLAY_INTRO);
        }
    }
}

/// Contrato minimo de un jefe de avion para conectarse con `plane::fight`.
pub trait PlaneBoss {
    fn rig(state: &GameState) -> &PlaneRig;
    fn rig_mut(state: &mut GameState) -> &mut PlaneRig;

    /// Numero de blancos (`id` en `0..id_end()`, maximo 64 para el bitmask de explosiones).
    fn id_end() -> u8;
    /// Id del blanco principal del jefe (para `sup.boss_hits`).
    fn boss_id() -> u8 {
        0
    }
    fn target_touches(state: &GameState, id: u8, probe: Probe) -> bool;
    fn target_center(state: &GameState, id: u8) -> Option<(f32, f32)>;
    /// Prioridad al golpear con proyectiles de un solo blanco (peashot, bomba, bomba EX).
    fn first_hit(state: &GameState, probe: Probe) -> Option<u8> {
        (0..Self::id_end()).find(|&id| Self::target_touches(state, id, probe))
    }
    /// Un disparo que toca varios blancos en el mismo cuadro los dana a todos, como `OnTriggerEnter2D` en Unity. Solo en
    /// los niveles ya comprobados asi; en los demas, al primero de `first_hit`.
    fn hits_all() -> bool {
        false
    }
    /// Radio de la explosion de la bomba. En Steam crece (`Boom::grown_radius`); el fijo se queda en los niveles que aun
    /// no se han comparado asi.
    fn boom_radius(_boom: &Boom) -> f32 {
        BOOM_RADIUS * BOMB_SIZE_EXPLOSION
    }
    /// Bloque solido que se come balas y bombas sin recibir daño (`CollisionDeath.Other`: columnas de Djimmi, orbe).
    fn blocks_bullet(_state: &GameState, _probe: Probe) -> bool {
        false
    }
    fn damage(state: &mut GameState, id: u8, dmg: f32);
    fn death_progress(state: &GameState) -> f32;
    fn bounds(_state: &GameState) -> PlaneBounds {
        SCREEN_BOUNDS
    }
    /// La pelea ya corre con `WALLOP!` (`Level.Started`, el cuadro 0 de las trazas) y el avion queda suelto ahi mismo.
    fn starts_with_wallop() -> bool {
        false
    }
    /// Altura de la camara, sin el temblor (0 donde no sube ni baja con el avion).
    fn camera_y(_state: &GameState) -> f32 {
        0.0
    }
    /// Intenta parrear un peligro rosa propio del jefe (sin tocar `plane.parry_hit` ni `hitstop`).
    fn try_parry(state: &mut GameState) -> bool;
    /// Devuelve `true` si un peligro toco al avion (los proyectiles deben morir aunque este invulnerable).
    fn touch_player(state: &mut GameState, area: (f32, f32, f32, f32)) -> bool;
    /// Limpieza extra tras revisar contacto (p. ej. enemigos que mueren al chocar con el avion).
    fn after_contact(_state: &mut GameState, _area: (f32, f32, f32, f32)) {}
}

/// `Player::update` compartido del nivel de avion.
pub fn step_plane<B: PlaneBoss>(state: &mut GameState, input: &InputState, dt: f32) {
    let started = state.intro_state == INTRO_STATE_FIGHT
        || (state.intro_state == INTRO_STATE_SPAWN && B::starts_with_wallop());
    let flying = started && state.hp > 0;
    let fighting = flying && !state.level_won;
    let switch_pressed = crate::weapons::loadout::take_plane_switch(state);
    let bomb_unlocked = crate::weapons::loadout::ws_ref(state).plane_bomb_unlocked;
    let inp = PlaneInput {
        mx: if flying { input.move_x } else { 0 },
        my: if flying { input.move_y } else { 0 },
        shrink_held: fighting && (input.lock_held || input.dash_held || input.dash_pressed),
        parry_pressed: fighting && input.jump_pressed,
        firing: fighting && input.shoot_held,
        ex_pressed: fighting && input.ex_pressed,
        switch_pressed: fighting && switch_pressed,
    };
    let area = B::bounds(state);
    let mut rng = state.rng;
    let mut meter = state.super_meter;
    let rig = B::rig_mut(state);
    rig.plane.bomb_unlocked = bomb_unlocked;
    let ex_before = rig.count_ex();
    let shot = rig.plane.step(&inp, &area, &mut rng, &mut meter, &mut rig.arsenal, dt);
    let new_ex = rig.count_ex() > ex_before;
    let changed = rig.plane.weapons.changed;
    crate::weapons::loadout::ws(state).plane_changed = changed;
    state.rng = rng;
    state.super_meter = meter;
    if new_ex {
        crate::vfx::trigger_shake(state, 5.0, 0.5);
    }
    if let Some(s) = shot
        && let Some(i) = state.bullets.iter().position(|b| !b.active)
    {
        state.bullets[i] = Bullet { active: true, x: s.x, y: s.y, vx: s.speed, vy: 0.0 };
        let variant = rand_int(&mut state.vfx_rng, 0, 3) as u8;
        B::rig_mut(state).arsenal.pea[i] =
            PeaMeta { start_x: s.x, destroy_distance: s.destroy_distance as u16, shrunk: s.shrunk, variant };
    }
    let rig = B::rig(state);
    let (x, y, dead, inv) = (rig.plane.motor.x, rig.plane.motor.y, rig.plane.dead(), rig.plane.invulnerable());
    (state.x, state.y) = (x, y);
    state.invuln_timer = if inv { 1.0 } else { 0.0 };
    state.is_shooting = inp.firing;
    if dead {
        state.death_timer += dt;
        state.anim_id = ANIM_DEAD;
        state.anim_time = state.death_timer;
    }
}

fn hit<B: PlaneBoss>(state: &mut GameState, id: u8, dmg: f32, meter: bool, use_charm: bool) {
    let applied = if use_charm { dmg * crate::weapons::loadout::charm_damage_mult(state) } else { dmg };
    B::damage(state, id, applied);
    if meter {
        state.super_meter = (state.super_meter + 0.0625 * dmg).min(SUPER_METER_MAX);
    }
}

/// Un disparo normal (balas y bombas) contra lo que toque. Devuelve si dio en algo.
fn strike<B: PlaneBoss>(state: &mut GameState, probe: Probe, dmg: f32) -> bool {
    let Some(first) = B::first_hit(state, probe) else { return false };
    hit::<B>(state, first, dmg, true, true);
    if B::hits_all() {
        for id in first + 1..B::id_end() {
            if B::target_touches(state, id, probe) {
                hit::<B>(state, id, dmg, true, true);
            }
        }
    }
    true
}

/// Whetstone: 16 de daño al primer blanco dentro del circulo de parry.
pub fn try_whetstone<B: PlaneBoss>(state: &mut GameState) -> bool {
    let (x, y, ..) = B::rig(state).plane.hurtbox();
    let Some(id) = B::first_hit(state, Probe::Circle(x, y, PARRY_RADIUS)) else { return false };
    hit::<B>(state, id, WHETSTONE_DAMAGE, false, false);
    true
}

fn damage_player<B: PlaneBoss>(state: &mut GameState) {
    let rig = B::rig_mut(state);
    if !rig.plane.hit() {
        return;
    }
    let (hp, dead) = (rig.plane.status.health, rig.plane.dead());
    crate::vfx::trigger_shake(state, 20.0, 0.60);
    state.hp = hp;
    if dead {
        state.hp = 0;
        state.sfx_flags |= SFX_PLAYER_DEATH;
        state.death_timer = 0.0;
        state.death_progress = B::death_progress(state);
    }
}

fn parry_step<B: PlaneBoss>(state: &mut GameState) -> bool {
    if !B::rig(state).plane.parrying() || !B::try_parry(state) {
        return false;
    }
    let pl = &mut B::rig_mut(state).plane;
    pl.attack_parry_used = true;
    pl.parry_hit();
    state.parries_count = state.parries_count.saturating_add(1);
    state.hitstop_timer = HITSTOP_TIME;
    state.super_meter = (state.super_meter + EX_COST).min(SUPER_METER_MAX);
    true
}

/// Parry, Whetstone, contacto, Smoke Dash y explosion del super.
pub fn combat_step<B: PlaneBoss>(state: &mut GameState, dt: f32) {
    if state.hp > 0 && !B::rig(state).plane.paused {
        let parried = !state.level_won && parry_step::<B>(state);
        if !state.level_won
            && !parried
            && crate::weapons::loadout::charm(state) == CHARM_PARRY_ATTACK
            && !B::rig(state).plane.attack_parry_used
            && B::rig(state).plane.parrying()
            && try_whetstone::<B>(state)
        {
            let pl = &mut B::rig_mut(state).plane;
            pl.attack_parry_used = true;
            pl.sfx |= PSFX_PARRY;
            state.hitstop_timer = 0.13875;
        }
        // En el mismo cuadro en que un parry acierta (entra hitstop), no herir al avion por un objeto solapado.
        if !parried {
            let area = B::rig(state).plane.hurtbox();
            let invulnerable = B::rig(state).plane.invulnerable();
            if B::touch_player(state, area) && !invulnerable {
                if state.level_won {
                    B::rig_mut(state).plane.hit_ending();
                } else if B::rig(state).plane.weapons.in_super {
                    B::rig_mut(state).plane.hit();
                } else if !(crate::weapons::loadout::charm(state) == CHARM_SMOKE_DASH && B::rig(state).plane.shrinking) {
                    damage_player::<B>(state);
                }
            }
            B::after_contact(state, area);
        }
    }
    let p = &B::rig(state).plane;
    if p.super_active() || p.weapons.in_super {
        super_hits::<B>(state);
        B::rig_mut(state).plane.post_step(dt);
    }
}

/// `DestroyedAfterLeavingScreen`: se borra al salir (margen de 150) tras haberse visto.
fn gone(state: &GameState, cam_y: f32, x: f32, y: f32, meta: &mut PeaMeta) -> bool {
    let inside = (x - state.shake_x).abs() <= SCREEN_BOUNDS.right + 150.0
        && (y - cam_y - state.shake_y).abs() <= SCREEN_BOUNDS.ceiling + 150.0;
    if inside {
        meta.variant |= PEA_SEEN;
    }
    !inside && meta.variant & PEA_SEEN != 0
}

fn on_camera(x: f32, y: f32) -> bool {
    x.abs() <= SCREEN_BOUNDS.right && y.abs() <= SCREEN_BOUNDS.ceiling
}

fn find_target<B: PlaneBoss>(state: &GameState, aim: (f32, f32)) -> Option<u8> {
    // Sin `Option<(f32, _)>`: en PSP se comparaba con el hueco sin valor de `None`, y si ahi quedaba un NaN la FPU
    // lanza una excepcion y la consola se apaga.
    let (mut nearest, mut best) = (f32::MAX, None);
    for id in 0..B::id_end() {
        if let Some((x, y)) = B::target_center(state, id).filter(|c| on_camera(c.0, c.1 - B::camera_y(state))) {
            let d = (aim.0 - x) * (aim.0 - x) + (aim.1 - y) * (aim.1 - y);
            if d < nearest {
                (nearest, best) = (d, Some(id));
            }
        }
    }
    best
}

/// `variant`: 0 normal; 1 y 2, el clip A o B del encogido (`shared/render_plane.h`).
fn pea_dies(state: &mut GameState, i: usize, shrunk: bool) {
    let look = if shrunk { 1 + (i as u8 & 1) } else { 0 };
    let (x, y) = (state.bullets[i].x, state.bullets[i].y);
    crate::vfx::spawn_vfx(state, VFX_PEASHOT_DIE, look, x, y, 0.0, 0.0, 0.0, 0.0, 1);
}

fn update_peas<B: PlaneBoss>(state: &mut GameState, dt: f32, can: bool) {
    for i in 0..MAX_BULLETS {
        if !state.bullets[i].active {
            continue;
        }
        state.bullets[i].x += state.bullets[i].vx * dt;
        state.bullets[i].y += state.bullets[i].vy * dt;
        let (bx, by) = (state.bullets[i].x, state.bullets[i].y);
        let mut meta = B::rig(state).arsenal.pea[i];
        let (probe, dmg) = if meta.shrunk {
            let (ox, oy, r) = SHRUNK_CIRCLE;
            (Probe::Circle(bx + ox, by + oy, r), PEA_DAMAGE * SHRUNK_DAMAGE_MULT)
        } else {
            let (ox, oy, hw, hh) = BASIC_BOX;
            (Probe::Box(bx + ox, by + oy, hw, hh), PEA_DAMAGE)
        };
        if can {
            let struck = strike::<B>(state, probe, dmg);
            if struck || B::blocks_bullet(state, probe) {
                state.bullets[i].active = false;
                // `BasicProjectile.OnCollisionDie`: suena distinto contra algo sin `DamageReceiver`
                B::rig_mut(state).psfx |= if struck { PSFX_SHOOT_HIT } else { PSFX_PEASHOT_MISS };
                pea_dies(state, i, meta.shrunk);
                continue;
            }
        }
        if (bx - meta.start_x).abs() >= meta.destroy_distance as f32 {
            state.bullets[i].active = false;
            if meta.shrunk {
                pea_dies(state, i, meta.shrunk);
            }
            continue;
        }
        state.bullets[i].active = !gone(state, B::camera_y(state), bx, by, &mut meta);
        B::rig_mut(state).arsenal.pea[i] = meta;
    }
}

/// Un cuadro de todos los proyectiles del avion (peashot, explosiones, EX, bombas y bombas EX).
pub fn update_bullets<B: PlaneBoss>(state: &mut GameState, dt: f32) {
    let can = state.hp > 0 && !state.level_won;
    update_peas::<B>(state, dt, can);
    let mut ars = B::rig(state).arsenal;
    // Explosiones antes que bombas: la creada en este cuadro entra en contacto el siguiente.
    for k in 0..MAX_BOOMS {
        let b = ars.booms[k];
        if !b.active {
            continue;
        }
        if can && b.collider_on() {
            let blast = Probe::Circle(b.x, b.y, B::boom_radius(&b));
            for id in 0..B::id_end() {
                if ars.booms[k].hit & (1u64 << id) == 0 && B::target_touches(state, id, blast) {
                    ars.booms[k].hit |= 1u64 << id;
                    hit::<B>(state, id, BOMB_DAMAGE, false, true);
                }
            }
        }
        ars.booms[k].step(dt);
    }
    for k in 0..MAX_EX {
        if !ars.ex[k].active {
            continue;
        }
        ars.ex[k].step(dt);
        if !can {
            continue;
        }
        let e = ars.ex[k];
        let (ox, oy, hw, hh) = e.collider();
        let probe = Probe::Box(e.x + ox, e.y + oy, hw, hh);
        for id in 0..B::id_end() {
            if B::target_touches(state, id, probe) && ars.ex[k].timers.try_hit(id, EX_DAMAGE_RATE) {
                hit::<B>(state, id, peashot::EX_DAMAGE, false, true);
                ars.ex[k].on_deal_damage();
                B::rig_mut(state).psfx |= PSFX_EX_CHOMP;
            }
        }
    }
    for k in 0..MAX_BOMBS {
        if !ars.bombs[k].active {
            continue;
        }
        ars.bombs[k].step(dt);
        let b = ars.bombs[k];
        let probe = Probe::Box(b.x, b.y, BOMB_BOX.0, BOMB_BOX.1);
        if can && (strike::<B>(state, probe, BOMB_DAMAGE) || B::blocks_bullet(state, probe)) {
            ars.bombs[k].active = false;
            ars.add_boom(b.x, b.y);
        } else if b.y - B::camera_y(state) < SCREEN_BOUNDS.ground - 160.0 || b.x.abs() > SCREEN_BOUNDS.right + 160.0 {
            ars.bombs[k].active = false;
        }
    }
    for k in 0..MAX_BEX {
        if !ars.bex[k].active {
            continue;
        }
        if ars.bex[k].needs_target {
            ars.bex[k].needs_target = false;
            ars.bex[k].target = find_target::<B>(state, ars.bex[k].aim_point());
        }
        let tpos = ars.bex[k].target.and_then(|id| B::target_center(state, id));
        // muere al salir de la camara: se mueve en coordenadas de pantalla
        let cam_y = B::camera_y(state);
        ars.bex[k].y -= cam_y;
        ars.bex[k].step(tpos.map(|(x, y)| (x, y - cam_y)), dt);
        ars.bex[k].y += cam_y;
        if !can || !ars.bex[k].active {
            continue;
        }
        let (x, y, hw, hh, a) = ars.bex[k].obb();
        let probe = Probe::Obb(x, y, hw, hh, a);
        if let Some(id) = B::first_hit(state, probe) {
            hit::<B>(state, id, BEX_DAMAGE, false, true);
            ars.bex[k].active = false;
        } else if B::blocks_bullet(state, probe) {
            ars.bex[k].active = false;
        }
    }
    B::rig_mut(state).arsenal = ars;
}

/// `PlaneSuperBomb`: la explosion daña a cada blanco que toca, cada uno con su temporizador.
pub fn super_hits<B: PlaneBoss>(state: &mut GameState) {
    if state.hp <= 0 || state.level_won {
        return;
    }
    let Some((x, y, r)) = B::rig(state).plane.sup.collider() else { return };
    for id in 0..B::id_end() {
        if B::target_touches(state, id, Probe::Circle(x, y, r))
            && B::rig_mut(state).plane.sup.timers.try_hit(id, SUPER_RATE)
        {
            hit::<B>(state, id, SUPER_DAMAGE, false, false);
            if id == B::boss_id() {
                B::rig_mut(state).plane.sup.boss_hits += 1;
            }
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn probe_geometry_handles_circle_box_and_obb() {
        assert!(Probe::Circle(0.0, 0.0, 10.0).hits_circle(19.0, 0.0, 10.0));
        assert!(!Probe::Circle(0.0, 0.0, 10.0).hits_circle(21.0, 0.0, 10.0));
        assert!(Probe::Box(0.0, 0.0, 10.0, 5.0).hits_box(15.0, 0.0, 6.0, 2.0));
        assert!(!Probe::Box(0.0, 0.0, 10.0, 5.0).hits_box(20.0, 0.0, 6.0, 2.0));
        // Caja 20x4 girada 90 grados se vuelve 4x20
        let obb = Probe::Obb(0.0, 0.0, 20.0, 4.0, core::f32::consts::FRAC_PI_2);
        assert!(obb.hits_circle(0.0, 18.0, 3.0));
        assert!(!obb.hits_circle(18.0, 0.0, 3.0));
        assert!(obb.hits_box(0.0, 18.0, 2.0, 2.0));
    }

    #[test]
    fn rig_tracks_meter_cards_and_parry_full() {
        let mut rig = PlaneRig::new(-300.0, 0.0);
        rig.begin_frame();
        rig.psfx = PSFX_PARRY_POWER;
        rig.end_frame(SUPER_METER_MAX, 1.0 / 60.0);
        assert_ne!(rig.psfx & PSFX_PARRY_POWER_FULL, 0);
        assert_eq!(rig.psfx & PSFX_PARRY_POWER, 0);
        assert_ne!(rig.psfx & PSFX_POWER_INCREMENT, 0);
        assert_eq!(rig.meter_cards, 5);
    }
}
