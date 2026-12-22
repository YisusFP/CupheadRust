//! Director: convierte los umbrales de vida en etapas y reparte el cuadro (FlyingGenieLevel.OnStateChanged
//! y las corrutinas que esperan a que el genio quede Idle).
use super::consts::*;
use super::state::*;
use super::{coffin, giant, marionette, pillars, shots, treasure};

/// Un cuadro del jefe. `player` es el centro de la caja del avion y `shrunk` si va encogido.
pub fn step(g: &mut DjimmiState, player: (f32, f32), shrunk: bool, dt: f32) {
    g.st += dt;
    let phase = g.life.phase;
    match g.stage {
        Stage::Intro => {
            if g.st >= INTRO_LEN + g.props.intro_hesitate + INTRO_END_LEN {
                let attack = g.treasure_deck.next(&mut g.rng);
                g.enter(Stage::Treasure);
                treasure::start(g, attack);
            }
        }
        Stage::Treasure => {
            if phase >= 1 {
                g.enter(Stage::TreasureExit);
            } else {
                treasure::attack(g, player, dt);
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
        giant::update_objects(g, dt);
    }
    shots::update(g, player, dt);
}

/// K.O.: se apaga todo lo que ataca.
pub fn die(g: &mut DjimmiState) {
    g.enter(Stage::Dead);
    g.hat.on = false;
    g.tiny.on = false;
    g.coffin.open = false;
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
    g.orbit_t = -1.0;
}
