//! Juega un nivel `.chlvl` con el motor real del juego y cuenta lo que paso. Solo PC; la libreria sigue `no_std`.
//!
//! ```text
//! cargo run --release --example sim_chlvl -- nivel.chlvl [--difficulty simple|regular|expert] [--frames 3600]
//!                                            [--bot basico|dispara|quieto] [--seed 1] [--out trace.json]
//! ```
//! Escribe el resumen de balance en la salida y, con `--out`, la traza que reproduce `tools/level_editor`.
//!
//! La libreria es un `staticlib` con casi todo privado: un ejemplo no puede enlazarla. Por eso `motor` compila aqui los
//! mismos archivos de `core/src`, con los mismos modulos que `lib.rs` (si alli se agrega uno, hay que agregarlo aqui).
//! La unica diferencia es `levels::hooks`, que ademas conoce `LEVEL_CUSTOM`: asi corre `game_update` completo (jugador,
//! armas, combate, pausa del parry, K.O.) como lo hara cuando el juego tenga esa fila.
#![allow(dead_code, unused_imports, ambiguous_glob_reexports)] // usa una parte de la libreria, y aqui todo es visible
#![allow(clippy::approx_constant, clippy::collapsible_if)] // igual que lib.rs
use std::process::ExitCode;

#[path = "../src"]
mod motor {
    pub mod animctl;
    pub mod coltab;
    pub mod combat;
    pub mod init;
    pub mod intro;
    pub mod math;
    pub mod menu;
    pub mod overworld;
    pub mod plane;
    pub mod player;
    pub mod rig;
    pub mod rng;
    pub mod shop;
    #[cfg(test)]
    mod tests;
    pub mod types;
    pub mod update;
    pub mod vfx;
    pub mod weapons;
    pub mod worldmap;
    pub use init::*;
    pub use types::*;
    pub use update::*;

    #[path = "levels/mod.rs"]
    pub mod niveles;
    /// `levels` con una fila mas en la tabla de enganches; todo lo demas es el modulo real.
    pub mod levels {
        pub use super::niveles::*;
        mod hooks; // levels/hooks.rs
        use std::cell::Cell;

        /// Id del nivel custom real del core.
        pub use super::LEVEL_CUSTOM;
        thread_local! {
            static FILA: Cell<Option<&'static hooks::LevelHooks>> = const { Cell::new(None) };
        }

        /// Prepara la fila de `LEVEL_CUSTOM` para el nivel que se va a jugar (los limites dependen de su arena).
        pub fn set_custom(update: fn(&mut super::GameState, f32), x_bounds: (f32, f32)) {
            FILA.set(Some(Box::leak(Box::new(hooks::LevelHooks {
                update,
                update_intro: custom::update_intro,
                circle_hits: custom::circle_hits,
                vulnerable: custom::vulnerable,
                target_damageable: |_| true,
                apply_damage: custom::apply_damage,
                try_parry: custom::try_parry,
                hits_player: custom::hits_player,
                death_progress: custom::death_progress,
                platforms_before_player: custom::platforms_before_player,
                x_bounds,
                camera_x: None,
            }))));
        }

        pub fn hooks(level_id: u8) -> Option<&'static hooks::LevelHooks> {
            let own = if level_id == LEVEL_CUSTOM { FILA.get() } else { None };
            own.or_else(|| hooks::hooks(level_id)) // sin fila propia (las pruebas del core), la del juego
        }
    }
}
pub use motor::*;

#[path = "sim_chlvl/bot.rs"]
mod bot;
#[cfg(test)]
#[path = "sim_chlvl/tests.rs"]
mod chlvl_tests;
#[path = "sim_chlvl/sim.rs"]
mod sim;
#[path = "sim_chlvl/trace.rs"]
mod trace;

use bot::Bot;
use levels::custom::{Difficulty, decode_level};

const USO: &str = "uso: sim_chlvl nivel.chlvl [--difficulty simple|regular|expert] [--frames N (1 a 36000)] \
                   [--bot basico|dispara|quieto] [--seed N] [--out trace.json]";

#[derive(Debug, PartialEq)]
struct Args {
    level: String,
    out: Option<String>,
    difficulty: Difficulty,
    bot: Bot,
    frames: usize,
    seed: u32,
}

fn parse(args: impl Iterator<Item = String>) -> Result<Args, String> {
    let mut a = Args {
        level: String::new(),
        out: None,
        difficulty: Difficulty::Regular,
        bot: Bot::Basico,
        frames: 3600,
        seed: 1,
    };
    let mut args = args;
    while let Some(arg) = args.next() {
        if !arg.starts_with("--") {
            if !a.level.is_empty() {
                return Err(format!("sobra \"{arg}\""));
            }
            a.level = arg;
            continue;
        }
        let v = args.next().ok_or(format!("falta el valor de {arg}"))?;
        let bad = || format!("{arg}: no se acepta \"{v}\"");
        match arg.as_str() {
            "--difficulty" => {
                a.difficulty = match v.as_str() {
                    "simple" => Difficulty::Simple,
                    "regular" => Difficulty::Regular,
                    "expert" => Difficulty::Expert,
                    _ => return Err(bad()),
                }
            }
            "--bot" => a.bot = Bot::from_name(&v).ok_or_else(bad)?,
            "--frames" => a.frames = v.parse().ok().filter(|n| (1..=36_000).contains(n)).ok_or_else(bad)?,
            "--seed" => a.seed = v.parse().map_err(|_| bad())?,
            "--out" => a.out = Some(v),
            _ => return Err(format!("no existe la opcion {arg}")),
        }
    }
    if a.level.is_empty() { Err("falta el nivel .chlvl".into()) } else { Ok(a) }
}

fn run(a: &Args) -> Result<String, String> {
    let bytes = std::fs::read(&a.level).map_err(|e| format!("{}: {e}", a.level))?;
    let spec = decode_level(&bytes).map_err(|e| format!("{}: no es un nivel valido: {e:?}", a.level))?;
    let run = sim::play(spec, a.difficulty, a.bot, a.frames, a.seed);
    if let Some(out) = &a.out {
        std::fs::write(out, trace::json(&run)).map_err(|e| format!("{out}: {e}"))?;
    }
    Ok(run.report.text())
}

fn main() -> ExitCode {
    let args = match parse(std::env::args().skip(1)) {
        Ok(a) => a,
        Err(e) => {
            eprintln!("error: {e}\n{USO}");
            return ExitCode::from(2);
        }
    };
    match run(&args) {
        Ok(text) => {
            print!("{text}");
            ExitCode::SUCCESS
        }
        Err(e) => {
            eprintln!("error: {e}");
            ExitCode::FAILURE
        }
    }
}
