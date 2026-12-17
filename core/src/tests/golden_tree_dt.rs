//! deltaTime de cada Update de Steam para los enemigos del arbol (la traza solo graba el FixedUpdate): avance de los
//! Animator de BossCapture y frame_count de `_ev.csv`, y cuantos Update y cuadros en pausa toca cada tick.
use super::*;

impl Audit {
    /// deltaTime de los Update (avance del tiempo normalizado por la duracion del clip, en Animator que siguen en el
    /// mismo estado y dentro de la primera vuelta si el clip no tiene bucle) y frame_count de cada FixedUpdate.
    pub(super) fn load_dt(&mut self, trace_path: &Path, stem: &str) {
        // Animator de los enemigos y de cada tronco (sus filas sinteticas "<handler> #<puesto>")
        let mut keys: Vec<String> = names().iter().map(|s| s.to_string()).collect();
        for (h, d) in LOG_HANDLERS.iter().enumerate() {
            keys.extend((0..d.order.len()).map(|r| tlogs::key(h, r)));
        }
        let names = keys;
        let max_f = self.rows.keys().map(|k| k.0).max().unwrap_or(0);
        for f in 0..max_f {
            // el Animator que sigue en el mismo estado con menos tiempo acumulado: su tiempo en f32 es el mas fino (los
            // troncos llevan minutos en bucle y su paso sale cuantizado a ~1e-5 s)
            let mut v: Vec<(f32, f32)> = Vec::new();
            for nm in &names {
                let (Some((_, _, c0, n0)), Some((_, _, c1, n1))) = (self.a(f, nm), self.a(f + 1, nm)) else { continue };
                let l = clip_len(c0);
                // los clips de los troncos van en bucle: su normalizedTime sigue creciendo
                let looped = crate::levels::tree::enemies::log_anim::clip_len(c0).is_some();
                if c0 == c1 && l > 0.0 && n1 >= n0 && (l == 1.0 || looped || *n1 < 1.0) {
                    v.push((n0 * l, (n1 - n0) * l));
                }
            }
            if let Some(&(_, d)) = v.iter().min_by(|a, b| a.0.total_cmp(&b.0)) {
                self.update_dt.insert(f, d);
            }
        }
        if let Ok(ev) = std::fs::read_to_string(trace_path.with_file_name(format!("{stem}_ev.csv"))) {
            for line in ev.lines().filter(|l| l.starts_with("tick")) {
                let mut c = line.split(',');
                let (_, Some(Ok(next)), Some(Ok(fc))) =
                    (c.next(), c.next().map(str::parse::<u32>), c.next().map(str::parse::<u32>))
                else {
                    continue;
                };
                if next > 0 {
                    self.frame_of.insert(next - 1, fc);
                }
            }
        }
    }

    pub(super) fn set_dt(&self, frame: u32, paused: bool) {
        let v = match (self.update_dt.get(&frame), self.frame_of.get(&frame), self.frame_of.get(&(frame + 1))) {
            (Some(&d), _, _) if d == 0.0 && paused => (0, 0.0), // pausa del parry: los componentes no corren
            // frame_count salta en un reinicio del nivel (carga de escena): un solo Update
            (Some(&d), Some(&a), Some(&b)) if b >= a && b - a <= 3 => ((b - a) as i32, d),
            (Some(&d), _, _) => (1, d),
            _ => (-1, 0.0),
        };
        crate::levels::tree::enemies::UPDATES.with(|c| c.set(v));
        crate::levels::tree::enemies::LOG_TICK.with(|c| c.set(frame));
        // pausa del parry: los cuadros de render de este tick (las corrutinas siguen con Delta 0)
        let pf = match (paused && v == (0, 0.0), self.frame_of.get(&frame), self.frame_of.get(&(frame + 1))) {
            // cuadros de render sin FixedUpdate (Time.timeScale 0: menu de pausa o carga): tras el Update del tick, las
            // corrutinas siguen con Delta 0 (151004 f5356: 226 cuadros; el WaitForSeconds de shoot_cr arranca en ellos)
            (false, Some(&a), Some(&b)) if b > a + 3 && v.0 >= 0 => (b - a - 1) as i32,
            (false, _, _) => {
                if v.0 >= 0 {
                    0
                } else {
                    -1
                }
            }
            (true, Some(&a), Some(&b)) if b >= a && b - a <= 3 => (b - a) as i32,
            (true, _, _) => 1,
        };
        crate::levels::tree::enemies::PAUSE_FRAMES.with(|c| c.set(pf));
        if self.active {
            let (c_act, c_kill) = self.carry.replace((-1, 0));
            let act = self.beetle_act.get(&frame).map_or(c_act, |&i| i as i32);
            let kill = self.beetle_kill.get(&frame).copied().unwrap_or(0) | c_kill;
            crate::levels::tree::enemies::BEETLE_SYNC.with(|c| c.set(Some((act, kill))));
            crate::levels::tree::enemies::LOG_DAMAGE.with(|c| c.set(Some(self.logs.damage(frame))));
            self.ladybug_tick(frame);
        }
    }
}
