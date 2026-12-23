//! Director: convierte los umbrales de vida en etapas y reparte el cuadro (FlyingGenieLevel.OnStateChanged
//! y las corrutinas que esperan a que el genio quede Idle).
use super::consts::*;
use super::state::*;
use super::{coffin, game, giant, marionette, pillars, shots, treasure};
use crate::levels::boss::HIT_FLASH_TIME;
use crate::types::GameState;

/// Un cuadro del jefe. `player` es el centro de la caja del avion y `shrunk` si va encogido.
pub fn step(g: &mut DjimmiState, player: (f32, f32), shrunk: bool, dt: f32) {
    g.st += dt;
    let phase = g.life.phase;
    match g.stage {
        Stage::Intro => {
            if g.st >= INTRO_LEN + g.props.intro_hesitate {
                let attack = g.treasure_deck.next(&mut g.rng);
                g.enter(Stage::Treasure);
                treasure::start(g, attack);
            }
        }
        Stage::Treasure => {
            if phase == 0 {
                treasure::attack(g, player, dt);
            } else if treasure::finish(g, dt) {
                g.enter(Stage::TreasureExit);
            }
        }
        Stage::TreasureExit => {
            if g.st >= CHEST_OUTRO + MEDITATE_LEN {
                g.enter(Stage::Pillars);
                pillars::start(g);
            }
        }
        Stage::Pillars => pillars::step(g, dt),
        Stage::Coffin => coffin::step(g, dt),
        Stage::CoffinExit => coffin::leave(g, dt),
        Stage::ToPuppet => {
            if g.st >= HEADROLL_LEN {
                marionette::start_morph(g);
            }
        }
        Stage::Morph => marionette::morph(g, shrunk, dt),
        Stage::Marionette => {
            if phase >= 3 {
                giant::start_intro(g);
            } else {
                marionette::step(g, player, dt);
            }
        }
        Stage::PuppetLeave => giant::puppet_leave(g),
        Stage::GiantIntro => giant::intro(g, dt),
        Stage::Giant => giant::step(g, player, dt),
        Stage::Dead => {}
    }
    if g.stage != Stage::Dead {
        treasure::update_objects(g, player, dt);
        pillars::update_objects(g, dt);
        coffin::update_objects(g, player, dt);
        marionette::update_objects(g, player, dt);
    }
    // tras el K.O. las piramides siguen girando (ya no lastiman) y el titere pequeño se retira
    giant::update_objects(g, dt);
    shots::update(g, player, dt);
    g.fx.step(dt);
}

/// K.O.: se apaga todo lo que ataca.
pub fn die(g: &mut DjimmiState) {
    g.died_in = g.stage;
    g.enter(Stage::Dead);
    g.hat.on = false;
    g.coffin.open = false;
    giant::tiny_dies(g);
}

/// `LevelBossDeathExploder` de cada cuerpo que se retira sin acabar la pelea: (desfase, radio).
const TOMB_BURST: ((f32, f32), f32) = ((0.0, 0.0), 100.0);
const PUPPET_BURST: ((f32, f32), f32) = ((100.0, 0.0), 100.0);
const TINY_BURST: ((f32, f32), f32) = ((0.0, -170.0), 100.0);

/// Explosiones del sarcofago, de la marioneta o del titere pequeño mientras se van.
pub fn leaving_bursts(state: &mut GameState, dt: f32) {
    let g = game(state);
    let (at, (offset, radius)) = match g.stage {
        _ if g.tiny.on && g.tiny.stage == 4 => ((g.tiny.x, g.tiny.y), TINY_BURST),
        Stage::CoffinExit if g.coffin.x < COFFIN_LEAVE_X => ((g.coffin.x, g.coffin.y), TOMB_BURST),
        Stage::GiantIntro if g.st < 100.0 && !g.skipped => ((g.bx, g.by), PUPPET_BURST),
        _ => return g.bursts.start(),
    };
    let mut bursts = g.bursts;
    if bursts.step(state, (at.0 + offset.0, at.1 + offset.1), radius, dt) {
        state.enemy.hit_flash = HIT_FLASH_TIME;
        game(state).tiny.flash = HIT_FLASH_TIME;
    }
    game(state).bursts = bursts;
}

/// `AbstractProjectile.OnLevelEnd`: lo que siga vivo 0.3 s despues del K.O. desaparece.
pub fn clear_hazards(g: &mut DjimmiState) {
    g.shots.clear();
    g.swords.clear();
    g.sphinxes.clear();
    g.halves.clear();
    g.mummies.clear();
    g.rings.clear();
    g.columns.clear();
}
