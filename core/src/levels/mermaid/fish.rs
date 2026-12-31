//! `FlyingMermaidLevelMermaid.fish_cr`: la sirena se hunde, cambia de pez, dispara (abanico o teledirigido) y lo lanza.
use super::queen::Y;
use super::util::{count, num, snap, token};
use super::*;
use crate::math::atan2f;
const UNDER_FISH: f32 = -600.0;
const SPREAD_ROOT: (f32, f32) = (-100.0, -159.0);
/// `Fish_Launch` entero.
const LAUNCH: f32 = 1.75;
const LAUNCH_ROOT: (f32, f32) = (-165.0, -87.0);

impl MermaidState {
    fn fish_attack_string(&self) -> &'static str {
        let p = self.props();
        if self.queen.fish == 1 {
            if p.homer_shots > 1 { "S,S" } else { "S" }
        } else {
            p.spread_strings[self.queen.spread_i as usize % p.spread_strings.len()]
        }
    }

    /// `fish_cr`. Fases: 0 Tuckdown_Start, 1 baja, 2 cambio de pez, 3 sube y primera espera, 4 Attack_Start,
    /// 5 Attack, 6 ultimo Attack, 7 antes de volar, 8 Fish_Launch.
    pub(super) fn queen_fish(&mut self, state: &mut GameState, player: (f32, f32), dt: f32) {
        if self.transforming {
            self.shift_queen(dt);
        }
        let p = self.props();
        let q = &mut self.queen;
        let done = expired(&mut q.t, dt);
        match q.phase {
            1 => q.y = Y + (UNDER_FISH - Y) * (1.0 - q.t).clamp(0.0, 1.0),
            3 if q.y < Y => q.y = (q.y + (Y - UNDER_FISH) * dt / 0.25).min(Y),
            // `LaunchFish` es el evento de Fish_Launch a .333 s
            8 if q.left == 0 && q.t <= LAUNCH - 0.333 => {
                q.left = 1;
                let at = (q.x + LAUNCH_ROOT.0, q.y + LAUNCH_ROOT.1);
                let fish = f32::from(q.fish);
                self.shoot(Kind::Fish, false, at, (-p.fish_speed, 300.0), fish);
            }
            _ => {}
        }
        if !done {
            return;
        }
        let q = &mut self.queen;
        match q.phase {
            0 => (q.phase, q.t) = (1, 1.0),
            1 => {
                // 84 cuadros desde que empieza a bajar hasta que asoma, en siete de los ocho de Steam (al otro lo alargo un
                // parry de 11 cuadros)
                (q.phase, q.t, q.y) = (2, 0.4, UNDER_FISH);
                q.fish_i = (q.fish_i + 1) % 2;
                q.fish = (q.fish_order + q.fish_i) % 2;
                // indices: se avanza antes de leer
                if q.fish == 0 {
                    q.spread_i = (q.spread_i + 1) % p.spread_strings.len() as u8;
                }
            }
            2 => (q.phase, q.t) = (3, p.fish_first + 0.4),
            3 => (q.phase, q.t) = (4, 1.0 / 6.0),
            4 => {
                let list = self.fish_attack_string();
                let item = token(list, self.queen.i as usize);
                if self.queen.fish == 0 {
                    self.fire_spread(num(&item[1..]) as usize);
                } else {
                    self.fire_homer(state, player);
                }
                let q = &mut self.queen;
                q.i += 1;
                if (q.i as usize) < count(list) {
                    let delay = if q.fish == 0 { p.spread_delay } else { p.homer_delay };
                    // Attack (.125) + Attack_Repeat (.167) + reposo redondeado a vueltas de .375
                    (q.phase, q.t) = (5, 0.29 + snap(delay, 0.375));
                } else {
                    // Attack (.217) y la espera sobre el bucle de .125: 142 cuadros en Regular (`224337` f1288..1430)
                    (q.phase, q.t) = (7, 0.24 + snap(p.fish_fly_delay, 0.125));
                }
            }
            5 => (q.phase, q.t) = (4, 1.0 / 6.0),
            7 => (q.phase, q.t, q.left) = (8, LAUNCH, 0),
            _ => self.end_or_transform(),
        }
    }

    /// `fishSpreadshot`: grupo "S<vel>,N<n>,<min>-<max>".
    fn fire_spread(&mut self, group: usize) {
        let p = self.props();
        let g = p.spread_groups[group.saturating_sub(1) % p.spread_groups.len()];
        let speed = num(&token(g, 0)[1..]);
        let n = num(&token(g, 1)[1..]) as usize;
        let range = token(g, 2);
        let (a, b) = range.split_once('-').unwrap_or(("180", "180"));
        let (a, b) = (num(a), num(b));
        let at = (self.queen.x + SPREAD_ROOT.0, self.queen.y + SPREAD_ROOT.1);
        for j in 0..n {
            let deg = a + (b - a) * j as f32 / (n as f32 - 1.0).max(1.0);
            let (ux, uy) = rotate(1.0, 0.0, deg);
            let pink = token(p.spread_pink, self.queen.pink_i as usize).starts_with('P');
            self.queen.pink_i = ((self.queen.pink_i as usize + 1) % count(p.spread_pink)) as u8;
            self.shoot(Kind::Spread, pink, at, (ux * speed, uy * speed), (j % 2) as f32);
        }
    }

    /// `fishHomer`: apunta al jugador con +-15 grados; si ya paso de la raiz, sale hacia arriba.
    fn fire_homer(&mut self, state: &mut GameState, player: (f32, f32)) {
        let at = (self.queen.x + SPREAD_ROOT.0, self.queen.y + SPREAD_ROOT.1);
        let mut deg = atan2f(player.1 - at.1, player.0 - at.0) * (180.0 / core::f32::consts::PI)
            + rand_range(&mut state.rng, -15.0, 15.0);
        if player.0 > at.0 {
            deg = 90.0;
        }
        let dir = rotate(1.0, 0.0, deg);
        self.shoot(Kind::Homer, false, at, dir, deg);
    }
}
