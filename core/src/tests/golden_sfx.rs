//! Paridad de audio de las armas: cuenta los eventos WSFX_* del motor y los compara con los "sfx" de Steam (_av.jsonl,
//! grabados con AudioManager.Play / PlayLoop en el GoldenMasterMod).
use crate::types::GameState;
use crate::weapons::sfx::*;
use std::path::Path;

/// (bit, clave de AudioManager, se exige paridad). Golpe/fallo dependen de colisiones con el jefe que el arnés
/// sincroniza solo en parte: se informan pero no se exigen.
const KEYS: [(u32, &str, bool); 16] = [
    (WSFX_BOUNCER, "player_weapon_bouncer", true),
    (WSFX_BOOMERANG, "player_weapon_boomerang", true),
    (WSFX_CHARGE_START, "player_weapon_charge_start", true),
    (WSFX_CHARGE_READY, "player_weapon_charge_ready", true),
    (WSFX_CHARGE_SMALL, "player_weapon_charge_fire_small", true),
    (WSFX_CHARGE_FULL, "player_weapon_charge_full_fireball", true),
    (WSFX_CHARGE_IMPACT, "player_weapon_charge_full_impact", false),
    (WSFX_HOMING_START, "player_weapon_homing_fire_start", true),
    (WSFX_HOMING_IMPACT, "player_weapon_homing_impact", false),
    (WSFX_SPREAD_EX, "player_weapon_exploder_fire", true),
    (WSFX_BOUNCER_EX_EXPLODE, "player_weapon_bouncer_ex_explosion", true),
    (WSFX_SHOOT_HIT, "player_shoot_hit_cuphead", false),
    (WSFX_MISS, "player_weapon_peashot_miss", false),
    (WSFX_EX_IMPACT, "player_ex_impact_hit", false),
    (WSFX_LOOP_SPREAD, "L:player_weapon_spread_loop", false),
    (WSFX_LOOP_HOMING, "L:player_weapon_homing_loop", false),
];

#[derive(Default)]
pub(super) struct Tally {
    rust: [u32; 16],
    prev: u32,
}

impl Tally {
    pub(super) fn record(&mut self, state: &GameState) {
        let s = crate::weapons::loadout::ws_ref(state).sfx;
        for (i, (bit, key, _)) in KEYS.iter().enumerate() {
            // los loops cuentan su arranque (como "+L:" en Steam); el resto, cada cuadro con el evento
            let on = s & bit != 0;
            if on && (!key.starts_with("L:") || self.prev & bit == 0) {
                self.rust[i] += 1;
            }
        }
        self.prev = s;
    }

    /// Devuelve las claves exigidas fuera de tolerancia (±20 % y al menos ±2).
    pub(super) fn report(&self, name: &str, csv_path: &Path) -> Vec<String> {
        let av = csv_path.with_file_name(csv_path.file_name().unwrap().to_string_lossy().replace(".csv", "_av.jsonl"));
        let Ok(text) = std::fs::read_to_string(&av) else { return Vec::new() };
        let mut steam = [0u32; 16];
        for line in text.lines().filter(|l| l.contains("\"sfx\"")) {
            for (i, (_, key, _)) in KEYS.iter().enumerate() {
                steam[i] += line.matches(&format!("\"+{key}\"")).count() as u32;
            }
        }
        let mut bad = Vec::new();
        for (i, (_, key, strict)) in KEYS.iter().enumerate() {
            if steam[i] == 0 && self.rust[i] == 0 {
                continue;
            }
            std::println!("  {name}: sfx {key}: rust {} / steam {}", self.rust[i], steam[i]);
            let tol = (steam[i] as f32 * 0.2).max(2.0);
            if *strict && (self.rust[i] as f32 - steam[i] as f32).abs() > tol {
                bad.push(format!("{key} rust {} steam {}", self.rust[i], steam[i]));
            }
        }
        bad
    }
}
