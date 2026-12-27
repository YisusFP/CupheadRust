//! La traza en `.json`: el reporte y un objeto por cuadro. Coordenadas con un decimal; las listas vacias se omiten.
//!
//! Cada cuadro: `ph` fase, `t` reloj de la fase, `b` jefe [x, y, vida, vulnerable, destello, pausa],
//! `j` jugador [x, y, semiancho, semialto, golpe]. Y listas de filas que empiezan con el indice en la tabla del nivel:
//! `p` proyectiles [i, x, y, r, kind (1 normal, 2 rosa), vx, vy, edad], `h` haces [i, x, y, angulo, largo, ancho, activo, avance],
//! `f` plataformas [i, x, y, semiancho], `m` esbirros [i, x, y, semiancho, semialto, vida, edad],
//! `s` interruptores [i, x, y, r, listo], `c` cajas [i, x, y, semiancho, semialto, circulo, abierta] y
//! `d` balas del jugador [x, y].
use std::fmt::Write as _;

use crate::levels::custom::view::BODY_BOX;
use crate::levels::custom::{MAX_MINIONS, MAX_PROJS};
use crate::sim::{FPS, Frame, PLAYER_HP, Report, Run};

/// Sube si cambia el significado de algo que lee `tools/level_editor/trace.py`.
pub const VERSION: u32 = 1;

/// Con un decimal, y sin el si es entero.
struct N(f32);

impl std::fmt::Display for N {
    fn fmt(&self, f: &mut std::fmt::Formatter) -> std::fmt::Result {
        let v = (self.0 as f64 * 10.0).round() / 10.0 + 0.0; // + 0.0: nunca "-0"
        write!(f, "{v}")
    }
}

fn row(values: &[f32]) -> String {
    let parts: Vec<_> = values.iter().map(|v| N(*v).to_string()).collect();
    format!("[{}]", parts.join(","))
}

/// Agrega al final de una fila un valor en centesimas (un avance de 0 a 1 o una edad en segundos).
fn aged(row: String, v: f32) -> String {
    format!("{},{v:.2}]", &row[..row.len() - 1])
}

fn frame(o: &mut String, f: &Frame) {
    let (v, b, j) = (&f.view, &f.view.boss, f.player);
    let boss = [
        b.x,
        b.y,
        b.hp,
        b.vulnerable as u8 as f32,
        (b.hit_flash > 0.0) as u8 as f32,
        (b.transition > 0.0) as u8 as f32,
    ];
    let _ = write!(o, "{{\"ph\":{},\"t\":{:.3},\"b\":{}", b.phase, b.phase_t, row(&boss));
    let _ = write!(o, ",\"j\":{}", row(&[j.0, j.1, j.2, j.3, f.hit as u8 as f32]));
    let mut list = |name: &str, rows: Vec<String>| {
        if !rows.is_empty() {
            let _ = write!(o, ",\"{name}\":[{}]", rows.join(","));
        }
    };
    let i = |index: u8| index as f32;
    let on = |v: bool| v as u8 as f32;
    let shot =
        |p: &crate::levels::custom::view::ProjView| aged(row(&[i(p.index), p.x, p.y, p.r, i(p.kind), p.vx, p.vy]), p.t);
    list("p", v.projs.as_slice().iter().map(shot).collect());
    let beam = |b: &crate::levels::custom::view::BeamView| {
        aged(row(&[i(b.index), b.x, b.y, b.angle, b.length, b.width, on(b.active)]), b.progress)
    };
    list("h", v.beams.as_slice().iter().map(beam).collect());
    list("f", v.plats.as_slice().iter().map(|p| row(&[i(p.index), p.x, p.top_y, p.half_w])).collect());
    let minion =
        |m: &crate::levels::custom::view::MinionView| aged(row(&[i(m.index), m.x, m.y, m.half_w, m.half_h, m.hp]), m.t);
    list("m", v.minions.as_slice().iter().map(minion).collect());
    list("s", v.switches.as_slice().iter().map(|s| row(&[i(s.index), s.x, s.y, s.r, on(s.ready)])).collect());
    let boxes = v.boxes.as_slice().iter().filter(|c| c.index != BODY_BOX);
    list("c", boxes.map(|c| row(&[i(c.index), c.x, c.y, c.half_w, c.half_h, on(c.circle), on(c.open)])).collect());
    list("d", f.bullets.iter().map(|b| row(&[b.0, b.1])).collect());
    o.push('}');
}

fn report(r: &Report) -> String {
    let c = &r.counts;
    let ko = r.ko.map_or("null".into(), |f| f.to_string());
    format!(
        "{{\"difficulty\":\"{}\",\"bot\":\"{}\",\"frames\":{},\"fired\":{},\"lost\":{},\"full_frames\":{},\"peak\":{},\
         \"peak_frame\":{},\"max_projs\":{MAX_PROJS},\"peak_minions\":{},\"max_minions\":{MAX_MINIONS},\
         \"pink_shots\":{},\"pink_minions\":{},\"switches\":{},\"parries\":{},\"phases\":{:?},\"n_phases\":{},\
         \"ko\":{ko},\"boss_hp\":{},\"boss_max_hp\":{},\"hits\":{:?},\"player_hp\":{PLAYER_HP}}}",
        format!("{:?}", r.difficulty).to_lowercase(),
        r.bot.name(),
        r.frames,
        c.fired,
        c.lost,
        c.full_frames,
        c.peak,
        c.peak_frame,
        c.peak_minions,
        c.pink_shots,
        c.pink_minions,
        c.switches,
        r.parries,
        r.phases,
        r.n_phases,
        N(r.boss_hp),
        N(r.boss_max_hp),
        r.hits,
    )
}

/// El archivo completo, con un cuadro por linea.
pub fn json(run: &Run) -> String {
    let mut o = format!("{{\"version\":{VERSION},\"fps\":{FPS},\"report\":{},\n\"frames\":[\n", report(&run.report));
    for (k, f) in run.frames.iter().enumerate() {
        if k > 0 {
            o.push_str(",\n");
        }
        frame(&mut o, f);
    }
    o.push_str("\n]}\n");
    o
}
