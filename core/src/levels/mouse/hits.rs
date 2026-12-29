//! Balas del jugador, dano, parry y contacto, todo sobre `pieces::visit`.
use super::pieces::{self, HAZARD, HURT, Piece, PieceKind, shape};
use super::*;

/// Lo primero que una bala en (`x`, `y`) toca: los fantasmas tapan al gato.
fn aim(g: &MouseState, x: f32, y: f32, r: f32) -> Option<u8> {
    let (mut ghost, mut boss) = (None, None);
    pieces::visit(g, &mut |p: Piece| {
        if p.roles & HURT != 0 && shape(&p).touches_circle(x, y, r) {
            if p.kind == PieceKind::Ghost {
                ghost = ghost.or(Some(1 + p.id));
            } else {
                boss = Some(0);
            }
        }
    });
    ghost.or(boss)
}

/// Anota a quien toco para el `apply_damage` que sigue.
pub fn circle_hits(state: &mut GameState, x: f32, y: f32, r: f32) -> bool {
    let hit = aim(game_ref(state), x, y, r);
    game(state).target = hit.unwrap_or(0);
    hit.is_some()
}

pub fn vulnerable(state: &GameState) -> bool {
    let g = game_ref(state);
    !state.level_won && (g.target > 0 || matches!(g.stage, Stage::Can | Stage::Broken | Stage::Cat))
}

pub fn apply_damage(state: &mut GameState, dmg: f32) {
    if state.level_won || dmg <= 0.0 {
        return;
    }
    let mut g = *game(state);
    match core::mem::take(&mut g.target) {
        0 => {
            // con la lata reventando o siendo comida no hay a quien pegar
            if matches!(g.stage, Stage::Explode | Stage::Transform) {
                return;
            }
            if g.life.hit(state, dmg) == DamageOutcome::Knockout {
                state.sfx_flags |= SFX_BOSS_EXPLO;
                let (x, y, ..) = pieces::main_body(&g);
                boom(state, x, y);
                g.knock_out(&mut state.rng);
            }
        }
        i => g.ghosts.list[i as usize - 1].damage(dmg, &mut state.rng),
    }
    sync_enemy(state, &g);
    *game(state) = g;
}

/// El parry mas cercano: bombas rosas, bolas rosas de los fantasmas y resortes.
pub fn try_parry(state: &mut GameState, player_cy: f32) -> bool {
    if !can_parry(state) {
        return false;
    }
    let px = state.x;
    // Sin `Option<(f32, _)>`: ver `plane::fight::find_target` (excepcion de la FPU en PSP).
    let (mut nearest, mut best) = (f32::MAX, None);
    pieces::visit(game_ref(state), &mut |p: Piece| {
        if !p.pink || !shape(&p).touches_circle(px, player_cy, PARRY_RADIUS) {
            return;
        }
        let d = (p.x - px) * (p.x - px) + (p.y - player_cy) * (p.y - player_cy);
        if d < nearest {
            (nearest, best) = (d, Some(p));
        }
    });
    let Some(piece) = best else { return false };
    let spring = piece.kind == PieceKind::Spring;
    if spring {
        game(state).springs[piece.id as usize].parried();
    } else {
        let g = game(state);
        g.shots[piece.id as usize].kind = 0;
        if piece.kind == PieceKind::GhostBall {
            g.fx.add(FxKind::BallDeath, 2, piece.x, piece.y);
        }
    }
    do_parry(state, piece.x, piece.y);
    if spring {
        // `OnTrampolineKnockUp(-1.5)`: el resorte lanza mucho mas alto que un parry
        state.y_norm = -1.5;
        state.jump_holding = false;
    }
    true
}

pub fn hits_player(state: &mut GameState, px: f32, py: f32, hw: f32, hh: f32) -> bool {
    let mut hit = false;
    pieces::visit(game_ref(state), &mut |p: Piece| {
        hit |= p.roles & HAZARD != 0 && shape(&p).touches_box(px, py, hw, hh);
    });
    hit
}
