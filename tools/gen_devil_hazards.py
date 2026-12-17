"""Genera core/src/levels/devil/hazard_cols.rs: colliders animados de las llamas (fire_dancer), la explosion de la
bomba y la cabeza de la arana (fall_loop / fall_splat / pull_up), muestreados de los AnimationClip a 60 Hz.
Uso: ASSETS=<Assets> python gen_devil_hazards.py <salida.rs>"""
import os, re, sys

CLIPS = os.path.join(os.environ["ASSETS"], "AnimationClip")
OUT = sys.argv[1]
HZ = 60.0
INF = float("inf")


def load(name):
    txt = open(os.path.join(CLIPS, "anim_level_devil_" + name + ".anim"), encoding="utf-8", errors="ignore").read()
    stop = float(re.search(r"m_StopTime:\s*([\d.eE-]+)", txt).group(1))
    loop = re.search(r"m_LoopTime:\s*(\d)", txt).group(1) == "1"
    fc = re.search(r"m_FloatCurves:(.*?)\n  m_PPtrCurves", txt, re.S)
    cv = {}
    for m in re.finditer(r"- curve:(.*?)attribute:\s*(\S+)\n\s*path:[ \t]*([^\n]*)\n\s*classID:\s*(\d+)", fc.group(1), re.S):
        keys = [tuple(float(x) for x in k) for k in re.findall(
            r"time:\s*([-\d.eE]+)\n\s*value:\s*([-\d.eE]+)\n\s*inSlope:\s*([-\d.eE]+|-?Infinity)\n\s*outSlope:\s*([-\d.eE]+|-?Infinity)", m.group(1))]
        cv[(m.group(3).strip(), m.group(4), m.group(2))] = keys
    return stop, loop, cv


def ev(keys, t):
    if t <= keys[0][0]:
        return keys[0][1]
    for (t0, v0, _, o0), (t1, v1, i1, _) in zip(keys, keys[1:]):
        if t0 <= t <= t1:
            dt = t1 - t0
            if dt <= 0 or abs(o0) == INF or abs(i1) == INF:
                return v0 if t < t1 else v1
            s = (t - t0) / dt
            return (2*s**3-3*s**2+1)*v0 + (s**3-2*s**2+s)*dt*o0 + (-2*s**3+3*s**2)*v1 + (s**3-s**2)*dt*i1
    return keys[-1][1]


def sample(clip, spec):
    """spec: [(clase, atributo, defecto)] con ruta vacia; devuelve (loop, filas)"""
    stop, loop, cv = load(clip)
    n = max(1, int(round(stop * HZ)) + (0 if loop else 1))
    return loop, [[ev(cv[("", c, a)], k / HZ) if ("", c, a) in cv else d for c, a, d in spec] for k in range(n)]


def emit(f, name, ty, clip, spec, conv):
    loop, rows = sample(clip, spec)
    f.write(f"pub static {name}: Clip<{ty}> = Clip {{ looping: {str(loop).lower()}, rows: &[" + ", ".join(conv(r) for r in rows) + "] };\n\n")


BOX = lambda dx, dy, dw, dh: [("61", "m_Offset.x", dx), ("61", "m_Offset.y", dy), ("61", "m_Size.x", dw), ("61", "m_Size.y", dh)]
CIR = lambda dx, dy, dr: [("58", "m_Offset.x", dx), ("58", "m_Offset.y", dy), ("58", "m_Radius", dr)]
b4 = lambda r: f"B({r[0]:.2f}, {r[1]:.2f}, {r[2]:.2f}, {r[3]:.2f})"
c3 = lambda r: f"K(true, {r[0]:.2f}, {r[1]:.2f}, {r[2]:.2f})"

with open(OUT, "w", encoding="utf-8") as f:
    f.write("// Auto-generado por tools/gen_devil_hazards.py (60 muestras/s). No editar a mano.\n")
    f.write("#[derive(Clone, Copy, Debug)]\npub struct Clip<T: 'static> {\n    pub looping: bool,\n    pub rows: &'static [T],\n}\n\n")
    f.write("impl<T: Copy> Clip<T> {\n    pub fn at(&self, t: f32) -> T {\n        let n = self.rows.len();\n"
            "        let k = (t.max(0.0) * 60.0) as usize;\n        self.rows[if self.looping { k % n } else { k.min(n - 1) }]\n    }\n}\n\n")
    f.write("/// Caja (offset x, y, ancho, alto) local al objeto.\n#[derive(Clone, Copy, Debug)]\npub struct B(pub f32, pub f32, pub f32, pub f32);\n\n")
    f.write("/// Circulo (activo, offset x, y, radio) local al objeto.\n#[derive(Clone, Copy, Debug)]\npub struct K(pub bool, pub f32, pub f32, pub f32);\n\n")
    f.write("/// Cabeza de la arana: circulo (activo, x, y, r) + caja (activa, x, y, ancho, alto), locales a spider_y.\n")
    f.write("#[derive(Clone, Copy, Debug)]\npub struct S(pub K, pub bool, pub B);\n\n")
    # llamas: spinner orbitante (fire_dancer) y central (fire_dancer_pink)
    emit(f, "FIRE_DANCER", "B", "fire_dancer", BOX(9.77, -13.76, 51.07, 86.08), b4)
    emit(f, "FIRE_DANCER_PINK", "B", "fire_dancer_pink", BOX(11.54, -13.32, 48.73, 81.27), b4)
    # explosion de la bomba: Radius/Offset por clip; Enabled solo en el outro
    spec = [("58", "m_Offset.x", 0.0), ("58", "m_Offset.y", 0.0), ("58", "m_Radius", 15.0), ("58", "m_Enabled", 1.0)]
    for n, nm in (("bomb_explosion_intro", "EXPLO_INTRO"), ("bomb_explosion", "EXPLO_LOOP"), ("bomb_explosion_outro", "EXPLO_OUTRO")):
        emit(f, nm, "K", n, spec, lambda r: f"K({'true' if r[3] > 0.5 else 'false'}, {r[0]:.2f}, {r[1]:.2f}, {r[2]:.2f})")
    # arana: circulo Spider_Head (0, 65.48, r 90) y caja apagada (0, 54.9, 254.6 x 98) por defecto
    spec = [("58", "m_Enabled", 1.0), ("58", "m_Offset.x", 0.0), ("58", "m_Offset.y", 65.48), ("58", "m_Radius", 90.0),
            ("61", "m_Enabled", 0.0), ("61", "m_Offset.x", 0.0), ("61", "m_Offset.y", 54.9), ("61", "m_Size.x", 254.6), ("61", "m_Size.y", 98.0)]
    for n, nm in (("spider_fall_loop", "SPIDER_FALL"), ("spider_fall_splat", "SPIDER_SPLAT"), ("spider_pull_up", "SPIDER_UP")):
        stop, loop, cv = load(n)
        cnt = max(1, int(round(stop * HZ)) + (0 if loop else 1))
        out = []
        for k in range(cnt):
            t = k / HZ
            r = [ev(cv[("", c, a)], t) if ("", c, a) in cv else d for c, a, d in spec]
            out.append(f"S(K({'true' if r[0] > 0.5 else 'false'}, {r[1]:.2f}, {r[2]:.2f}, {r[3]:.2f}), {'true' if r[4] > 0.5 else 'false'}, B({r[5]:.2f}, {r[6]:.2f}, {r[7]:.2f}, {r[8]:.2f}))")
        f.write(f"pub static {nm}: Clip<S> = Clip {{ looping: {str(loop).lower()}, rows: &[" + ", ".join(out) + "] };\n\n")
print("ok")
