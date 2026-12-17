"""Genera core/src/levels/devil/colliders.rs: colliders del Devil muestreados de los AnimationClip originales
(60 fps; Unity los evalua en continuo, no solo en los fotogramas del sprite).
  - Cabeza gigante (fases 2-4): BoxCollider2D raiz + CollisionChild.
  - Diablo sentado (fase 1): CircleCollider2D del cuerpo.
  - El dragon ya no sale de aqui: tools/gen_devil_dragon_obb.py (cajas que giran con el cuerpo).
Uso: ASSETS=<Assets> python gen_devil_colliders.py <salida.rs>"""
import os, re, sys

CLIPS = os.path.join(os.environ["ASSETS"], "AnimationClip")
OUT = sys.argv[1]
HZ = 60.0
INF = float("inf")


def load(name):
    txt = open(os.path.join(CLIPS, name + ".anim"), encoding="utf-8", errors="ignore").read()
    stop = float(re.search(r"m_StopTime:\s*([\d.eE-]+)", txt).group(1))
    loop = re.search(r"m_LoopTime:\s*(\d)", txt).group(1) == "1"
    fc = re.search(r"m_FloatCurves:(.*?)\n  m_PPtrCurves", txt, re.S)
    curves = {}
    if fc:
        for m in re.finditer(r"- curve:(.*?)attribute:\s*(\S+)\n\s*path:[ \t]*([^\n]*)\n\s*classID:\s*(\d+)", fc.group(1), re.S):
            body, attr, path, cls = m.group(1), m.group(2), m.group(3).strip(), m.group(4)
            keys = [(float(a), float(b), float(c), float(d)) for a, b, c, d in re.findall(
                r"time:\s*([-\d.eE]+)\n\s*value:\s*([-\d.eE]+)\n\s*inSlope:\s*([-\d.eE]+|-?Infinity)\n\s*outSlope:\s*([-\d.eE]+|-?Infinity)", body)]
            curves[(path, cls, attr)] = keys
    return stop, loop, curves


def ev(keys, t):
    if t <= keys[0][0]:
        return keys[0][1]
    for (t0, v0, _, o0), (t1, v1, i1, _) in zip(keys, keys[1:]):
        if t0 <= t <= t1:
            dt = t1 - t0
            if dt <= 0 or abs(o0) == INF or abs(i1) == INF:
                return v0 if t < t1 else v1
            s = (t - t0) / dt
            return ((2*s**3-3*s**2+1)*v0 + (s**3-2*s**2+s)*dt*o0 + (-2*s**3+3*s**2)*v1 + (s**3-s**2)*dt*i1)
    return keys[-1][1]


def sample(name, spec):
    """spec: lista de (path, cls, attr, default). Devuelve (loop, filas[[valores...]])"""
    stop, loop, cv = load(name)
    n = max(1, int(round(stop * HZ)) + (0 if loop else 1))
    rows = []
    for k in range(n):
        t = k / HZ
        rows.append([ev(cv[(p, c, a)], t) if (p, c, a) in cv else d for p, c, a, d in spec])
    return loop, rows


def emit(f, cname, ctype, clips, spec, conv, prefix, defaults=None):
    f.write(f"pub const {cname}: [ClipTable<{ctype}>; {len(clips)}] = [\n")
    for c in clips:
        sp = spec if not defaults or c not in defaults else defaults[c]
        loop, rows = sample(prefix + c, sp)
        f.write(f"    // {c}\n    ClipTable {{ looping: {str(loop).lower()}, rows: &[")
        f.write(", ".join(conv(r) for r in rows))
        f.write("] },\n")
    f.write("];\n\n")


HEAD = ["intro", "idle", "bomb_attack_left", "bomb_attack_right", "spiral_attack", "hurt_trans_a", "grimace_idle",
        "whince_start", "whince", "whince_end", "hurt_trans_b", "cry_idle_start", "cry_idle", "dead"]
# Posiciones de escena: cabeza (-35, 1); CollisionChild cuelga con posicion local (14.15, -3.35).
ROOT = [("", "61", "m_Enabled", 1), ("", "61", "m_Offset.x", -166.0), ("", "61", "m_Offset.y", 26.0),
        ("", "61", "m_Size.x", 90.4), ("", "61", "m_Size.y", 248.03)]
CHILD = [("CollisionChild", "61", "m_Enabled", 1), ("CollisionChild", "61", "m_Offset.x", 204.0),
         ("CollisionChild", "61", "m_Offset.y", 26.0), ("CollisionChild", "61", "m_Size.x", 97.8),
         ("CollisionChild", "61", "m_Size.y", 272.6)]


def head_row(r):
    root, ch = r[:5], r[5:]
    on = 1 if (root[0] > 0.5 or ch[0] > 0.5) else 0  # los dos se apagan juntos en los clips
    return (f"G({'true' if root[0] > 0.5 else 'false'}, {root[1]:.2f}, {root[2] + 1.0:.2f}, {root[3]:.2f}, {root[4]:.2f}, "
            f"{'true' if ch[0] > 0.5 else 'false'}, {ch[1] + 14.15:.2f}, {ch[2] + 1.0 - 3.35:.2f}, {ch[3]:.2f}, {ch[4]:.2f})")


SIT = {  # indice = nombre de clip (anim_level_devil_sitting_devil_<x>)
    "idle": "idle", "ram_morph_start": "ram_morph_start", "ram_morph": "ram_morph", "ram_morph_end": "ram_morph_end",
    "spider_morph_start": "spider_morph_start", "spider_morph_loop": "spider_morph_loop",
    "spider_morph_end": "spider_morph_end", "dragon_morph_start": "dragon_morph_start",
    "dragon_morph_end": "dragon_morph_end", "trident_start": "trident_start", "trident_end": "trident_end",
}
CIRCLE = [("", "58", "m_Enabled", 1), ("", "58", "m_Offset.x", -52.8), ("", "58", "m_Offset.y", 119.24),
          ("", "58", "m_Radius", 67.4)]

with open(OUT, "w", encoding="utf-8") as f:
    f.write("// Auto-generado por tools/gen_devil_colliders.py a partir de los AnimationClip del Devil (60 muestras/s).\n")
    f.write("// No editar a mano. Posiciones: cabeza gigante (-35, 1), diablo sentado (6, 42). El dragon va en dragon_obb.rs.\n")
    f.write("#[derive(Clone, Copy, Debug)]\npub struct ClipTable<T: 'static> {\n    pub looping: bool,\n    pub rows: &'static [T],\n}\n\n")
    f.write("pub const HZ: f32 = 60.0;\n\n")
    f.write("impl<T: Copy> ClipTable<T> {\n    pub fn at(&self, t: f32) -> T {\n"
            "        let n = self.rows.len();\n        let k = (t.max(0.0) * HZ) as usize;\n"
            "        self.rows[if self.looping { k % n } else { k.min(n - 1) }]\n    }\n}\n\n")
    f.write("/// Caja raiz + CollisionChild: (activa, x, y, ancho, alto) en mundo, x relativo a p3_head_x (suma p3_head_x).\n")
    f.write("#[derive(Clone, Copy, Debug)]\npub struct G(pub bool, pub f32, pub f32, pub f32, pub f32, pub bool, pub f32, pub f32, pub f32, pub f32);\n\n")
    f.write("/// Circulo del diablo sentado: (activo, x, y, radio) en mundo.\n")
    f.write("#[derive(Clone, Copy, Debug)]\npub struct C(pub bool, pub f32, pub f32, pub f32);\n\n")
    f.write("// Orden: " + ", ".join(HEAD) + "\n")
    emit(f, "HEAD_CLIPS", "G", HEAD, ROOT + CHILD, head_row, "anim_level_devil_head_devil_")
    f.write("// Orden: " + ", ".join(SIT) + "\n")
    default_circle = {"trident_start": CIRCLE}
    emit(f, "SIT_CLIPS", "C", list(SIT), CIRCLE,
         lambda r: f"C({'true' if r[0] > 0.5 else 'false'}, {r[1] + 6.0:.2f}, {r[2] + 42.0:.2f}, {r[3]:.2f})",
         "anim_level_devil_sitting_devil_")
print("ok", OUT)
