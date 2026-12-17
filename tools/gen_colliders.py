"""Generador unico de colliders animados (CircleCollider2D classID 58 / BoxCollider2D classID 61) desde los AnimationClip.
Cada grupo es una lista de clips muestreados a `hz` fotogramas por segundo (curvas Hermite de Unity; pendiente infinita = escalon).
Los clips sin curvas valen el `default` (los Animators usan Write Defaults).
Uso: ASSETS=<ExportedProject/Assets> python3 gen_colliders.py <spec.json> <salida.rs>
spec: {"header": "...", "hz": 24, "prec": 1, "groups": [{"name": "X_COLS", "prefix": "anim_level_x_", "clips": ["idle"],
       "kind": "box"|"circle", "path": "", "default": [x, y, w, h] | [x, y, r], "enabled": false, "default_enabled": true}]}
Tipos de salida (crate::coltab): box -> Col(x,y,w,h) / ColE(on,x,y,w,h); circle -> Cir(x,y,r) / CirE(on,x,y,r)."""
import json, os, re, sys

CLIPS = os.path.join(os.environ["ASSETS"], "AnimationClip")
INF = float("inf")
ATTR = {
    "box": {"m_Offset.x": 0, "m_Offset.y": 1, "m_Size.x": 2, "m_Size.y": 3},
    "circle": {"m_Offset.x": 0, "m_Offset.y": 1, "m_Radius": 2},
}
CLS = {"box": "61", "circle": "58"}


def num(s):
    return float(s.replace("Infinity", "inf"))


def parse(name, kind, path):
    txt = open(os.path.join(CLIPS, name + ".anim"), encoding="utf-8", errors="ignore").read()
    stop = float(re.search(r"m_StopTime:\s*([\d.eE-]+)", txt).group(1))
    fc = re.search(r"m_FloatCurves:(.*?)\n  m_PPtrCurves", txt, re.S)
    curves, enabled = {}, None
    if fc:
        for m in re.finditer(r"- curve:(.*?)attribute:\s*(\S+)\n\s*path:[ \t]*([^\n]*)\n\s*classID:\s*(\d+)", fc.group(1), re.S):
            body, attr, p, cls = m.group(1), m.group(2), m.group(3).strip(), m.group(4)
            if cls != CLS[kind] or p != path:
                continue
            keys = [tuple(num(x) for x in k) for k in re.findall(
                r"time:\s*([-\d.eE]+)\n\s*value:\s*([-\d.eE]+)\n\s*inSlope:\s*([-\d.eE]+|-?Infinity)\n\s*outSlope:\s*([-\d.eE]+|-?Infinity)", body)]
            if attr in ATTR[kind]:
                curves[ATTR[kind][attr]] = keys
            elif attr == "m_Enabled":
                enabled = keys
    return stop, curves, enabled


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


def rows(g, clip, hz, prec):
    kind = g["kind"]
    n_vals = 4 if kind == "box" else 3
    if clip == "-":  # estado sin clip (p. ej. "Off"): un solo fotograma con los valores por defecto
        stop, curves, enabled = 1.0 / hz, {}, None
    else:
        stop, curves, enabled = parse(g["prefix"] + clip, kind, g.get("path", ""))
    out = []
    for k in range(max(1, int(round(stop * hz)))):
        t = k / hz
        vals = [ev(curves[i], t) if i in curves else g["default"][i] for i in range(n_vals)]
        txt = ", ".join("%.*f" % (prec, v) for v in vals)
        if g.get("enabled"):
            on = (ev(enabled, t) > 0.5) if enabled else g.get("default_enabled", True)
            out.append("%s(%s, %s)" % ("ColE" if kind == "box" else "CirE", str(on).lower(), txt))
        else:
            out.append("%s(%s)" % ("Col" if kind == "box" else "Cir", txt))
    return out


def main():
    spec = json.load(open(sys.argv[1], encoding="utf-8"))
    hz, prec = spec.get("hz", 24), spec.get("prec", 1)
    lines = ["// Auto-generado por tools/gen_colliders.py: %s" % spec.get("header", ""),
             "// %s fps; cada fila es un fotograma del clip (crate::coltab::frame lo muestrea)." % hz,
             "#![allow(dead_code)]", "pub use crate::coltab::*;", ""]
    for g in spec["groups"]:
        ty = ("ColE" if g["kind"] == "box" else "CirE") if g.get("enabled") else ("Col" if g["kind"] == "box" else "Cir")
        lines.append("pub const %s: [&[%s]; %d] = [" % (g["name"], ty, len(g["clips"])))
        for c in g["clips"]:
            lines.append("    // %s" % c)
            lines.append("    &[%s]," % ", ".join(rows(g, c, hz, prec)))
        lines += ["];", ""]
    open(sys.argv[2], "w", encoding="utf-8", newline="\n").write("\n".join(lines))
    print("ok", sys.argv[2])


main()
