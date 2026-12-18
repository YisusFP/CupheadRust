//! Director de la pelea: linea de tiempo (LevelProperties), ciclos de patrones (nextPattern_cr),
//! arranque de constelaciones y comprobacion de K.O.
use super::consts::*;
use super::lady;
use super::moon;
use super::props;
use super::state::*;
use crate::levels::rand::rand_int;

/// `AbstractLevelState`: cada estado elige un array de patrones y un indice inicial al azar.
pub fn init(game: &mut BlimpGame) {
    let states = game.states();
    for i in 0..states.len() {
        let rows = states[i].patterns;
        let row = if rows.len() > 1 { rand_int(&mut game.rng, 0, rows.len() as i32) as u8 } else { 0 };
        let len = rows[row as usize].len().max(1);
        game.pat_row[i] = row;
        game.pat_idx[i] = rand_int(&mut game.rng, 0, len as i32) as u8;
    }
    game.pending = P_NONE;
    game.state_index = 0;
    game.timer = 1.0; // flyingblimpPattern_cr: WaitForSeconds(1f)
}

/// FlyingBlimpLevel.Start -> blimpLady.LevelInit: la jefa corre intro_cr (y luego move_cr) desde que
/// carga la escena, mientras Level.startBattle_cr muestra READY?/WALLOP!. Solo avanza a la jefa.
pub fn lady_prestep(game: &mut BlimpGame, dt: f32) {
    game.sfx = 0;
    if !game.lady_started {
        game.lady_started = true;
        lady::start(game);
    }
    lady::update(game, dt);
}

/// Un cuadro de la pelea. `pos` es `transform.position` del avion y `center` su `player.center`.
pub fn step(game: &mut BlimpGame, dt: f32, pos: (f32, f32), center: (f32, f32)) {
    let (px, py) = pos;
    game.sfx = 0;
    if !game.started {
        // Level.OnLevelStart: arrancan flyingblimpPattern_cr y enemies_cr (la jefa ya venia de antes).
        game.started = true;
        if !game.lady_started {
            game.lady_started = true;
            lady::start(game);
        }
        super::enemies::restart_spawner(game);
    }
    lady::update(game, dt);
    super::enemies::update(game, dt, px, py);
    super::shots::update(game, dt, pos, center);
    if game.moon_started {
        game.night_t += dt;
        moon::update(game, dt, px, py);
    }
    resolve_pending(game);
    if game.hp > 0.0 {
        let idx = timeline_index(game);
        if idx != game.state_index {
            on_state_change(game, idx);
        }
    }
    pattern_director(game, dt);
    if game.hp <= 0.0 {
        let death_started =
            if game.moon_started { game.moon.state == moon::STATE_DEATH } else { game.lady.state == S_DEATH };
        if death_started {
            ko_projectiles(game, dt);
        } else {
            kill(game);
        }
    }
}

/// `AbstractLevelProperties.DealDamage`: el ultimo estado cuyo healthTrigger supera la vida actual.
pub fn timeline_index(game: &BlimpGame) -> u8 {
    let ratio = game.hp / game.max_hp();
    let mut num = 0u8;
    for (i, st) in game.states().iter().enumerate() {
        if ratio < st.health_trigger {
            num = i as u8;
        }
    }
    num
}

/// Level.OnStateChanged: corta el patron actual, reinicia el spawner y agenda el siguiente estado.
fn on_state_change(game: &mut BlimpGame, idx: u8) {
    game.state_index = idx;
    game.timer = 1.0;
    game.lady.looping = false;
    game.lady.wait_loop = 0.0;
    game.lady.pattern_ready = false;
    game.pattern_ready = false;
    super::enemies::restart_spawner(game);
    game.pending = match game.cur_state().name {
        props::States::Taurus => P_TAURUS,
        props::States::Sagittarius => P_SAG,
        props::States::Gemini => P_GEMINI,
        props::States::SagOrGem => {
            if crate::levels::rand::rand_bool(&mut game.rng) {
                P_SAG
            } else {
                P_GEMINI
            }
        }
        props::States::Moon => P_MOON,
        _ => P_NONE,
    };
}

/// Corre las corrutinas `*_cr` que esperan a que la jefa este Idle para empezar el dash.
fn resolve_pending(game: &mut BlimpGame) {
    if game.pending == P_NONE || game.lady.state != S_IDLE {
        return;
    }
    match game.pending {
        P_TAURUS => {
            game.lady.constellation = C_TAURUS;
            game.lady.looping = true;
            lady::start_dash(game, C_TAURUS);
        }
        P_SAG => {
            game.lady.constellation = C_SAGITTARIUS;
            game.lady.looping = true;
            lady::start_dash(game, C_SAGITTARIUS);
        }
        P_GEMINI => {
            game.lady.constellation = C_GEMINI;
            game.lady.looping = true;
            lady::start_dash(game, C_GEMINI);
        }
        P_MOON => {
            // morph_to_moon_cr -> SpawnMoonLady -> spawn_moon_lady_cr: espera a que el bucle circular pase por
            // |angle| <= PI/12 (PathMovement deja angle en [0, 2 PI]) y recien ahi MoonLady.StartIntro().
            let a = game.lady.angle;
            if a > core::f32::consts::PI / 12.0 || a < -core::f32::consts::PI / 12.0 {
                return;
            }
            if !game.moon_started {
                moon::start(game);
            }
        }
        _ => {}
    }
    game.pending = P_NONE;
}

/// flyingblimpPattern_cr / nextPattern_cr. El WaitForSeconds(1f) del arranque (y el de cada patron
/// vacio) es CupheadTime: corre aunque la jefa siga en otro ataque o volviendo de una constelacion;
/// solo tornado_cr/shoot_cr esperan `state == Idle` para arrancar.
pub(super) fn pattern_director(game: &mut BlimpGame, dt: f32) {
    if !game.started || game.moon_started {
        return;
    }
    if game.timer > 0.0 {
        game.timer -= dt;
        return;
    }
    if game.pending != P_NONE || game.lady.state != S_IDLE {
        return;
    }
    #[allow(unused_mut)]
    let mut pat = next_pattern(game);
    #[cfg(test)]
    if let Some(t) = super::sync::next_is_tornado() {
        pat = if t { props::Pattern::Tornado } else { props::Pattern::Shoot };
    }
    match pat {
        props::Pattern::Tornado => {
            let l = &mut game.lady;
            l.state = S_TORNADO;
            l.sub = 0;
            l.timer = 0.0;
            l.moving = false;
            l.pattern_ready = false;
        }
        props::Pattern::Shoot => {
            let l = &mut game.lady;
            l.state = S_SHOOT;
            l.sub = 0;
            l.timer = 0.0;
            l.pattern_ready = false;
        }
        _ => {
            game.timer = 1.0; // default: WaitForSeconds(1f)
        }
    }
}

/// AbstractLevelState.NextPattern: incrementa primero y devuelve el patron (con vuelta).
fn next_pattern(game: &mut BlimpGame) -> props::Pattern {
    let i = game.state_index as usize;
    let row = game.cur_state().patterns[game.pat_row[i] as usize];
    let len = row.len();
    if len == 0 {
        return props::Pattern::Uninitialized;
    }
    let next = (game.pat_idx[i] as usize + 1) % len;
    game.pat_idx[i] = next as u8;
    row[next]
}

/// OnBossDeath (zHack_OnWin): la jefa/luna entra en Death y los canoneros se destruyen
/// (FlyingBlimpLevelEnemy escucha BlimpLady.OnDeathEvent). Las balas, estrellas y flechas son
/// AbstractProjectile: siguen vivas hasta `ko_projectiles` (LevelEnd.win_cr). Los OVNIs y los colliders
/// hijos de la luna tambien siguen (MoonLady.die_cr solo apaga el collider de la raiz).
fn kill(game: &mut BlimpGame) {
    game.hp = 0.0;
    if game.moon_started {
        moon::start_death(game);
    } else {
        lady::start_death(game);
    }
    for e in &mut game.enemies {
        // FlyingBlimpLevelEnemy.Die(): StopAllCoroutines + Destroy
        e.active = false;
    }
    // Pendiente de auditar con el original (no ocurre en el flujo normal: el K.O. siempre llega en la
    // fase de luna): la esfera de Geminis y el tornado no son AbstractProjectile.
    if let Some(g) = game.gemini.as_mut() {
        g.leave = true;
        g.attacking = false;
    }
    game.tornado.active = false;
    game.loops = 0;
    game.sfx |= SFX_KNOCKOUT;
    game.ko_t = 0.0;
    game.ko_burst = 0;
    game.ko_clock = 0.0;
}

/// LevelEnd.win_cr tras `BossDeathTime + 0.3` s: AbstractProjectile.OnLevelEnd -> Die() (collider fuera).
fn ko_projectiles(game: &mut BlimpGame, dt: f32) {
    let before = game.ko_clock;
    game.ko_clock += dt;
    if before >= KO_PROJECTILE_CLEAR || game.ko_clock < KO_PROJECTILE_CLEAR {
        return;
    }
    for s in &mut game.shots {
        s.active = false;
    }
    for st in &mut game.stars {
        st.active = false;
    }
    for a in &mut game.arrows {
        a.active = false;
    }
}
