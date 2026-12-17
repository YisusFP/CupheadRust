"""Genera core/src/levels/frogs/colliders.rs: la BoxCollider2D de cada clip de las ranas,
muestreada a 24 fps (las animaciones originales mueven m_Offset/m_Size por fotograma)."""
import os, re, sys
CLIPS = os.path.join(os.environ["ASSETS"], "AnimationClip")
OUT = sys.argv[1]

SHORT = ["idle", "ragefist_start", "ragefist_anticipate_loop", "ragefist_anticipate_end", "ragefist_attack_loop",
         "ragefist_attack_end", "clap_start", "clap_shoot", "clap_end", "roll_start", "roll_delay", "rolling_start",
         "rolling_loop", "rolling_end", "clap_delay_loop", "intro_init", "intro_start", "intro_loop", "intro_end"]
TALL = ["idle", "fan_start", "fan_attack", "fan_end", "spit_start", "spit_start_buildup", "spit_delay",
        "spit_delay_end", "spit_shoot", "spit_shoot_repeat", "spit_shoot_end", "morph_start", "morph_end",
        "morph_wait_loop", "intro_start", "intro_full"]
SHORT_DEF = (-150.0, 175.0, 200.0, 320.0)
TALL_DEF = (-115.4, 250.0, 284.2, 505.0)
BISON_DEF = (0.0, 70.0, 70.0, 140.0)
ATTR = {"m_Offset.x": 0, "m_Offset.y": 1, "m_Size.x": 2, "m_Size.y": 3}


def parse(name, path_filter=""):
    txt = open(os.path.join(CLIPS, name + ".anim"), encoding="utf-8", errors="ignore").read()
    stop = float(re.search(r"m_StopTime:\s*([\d.eE-]+)", txt).group(1))
    fc = re.search(r"m_FloatCurves:(.*?)\n  m_PPtrCurves", txt, re.S)
    curves = {}
    if fc:
        for m in re.finditer(r"- curve:(.*?)attribute:\s*(\S+)\n\s*path:[ \t]*([^\n]*)\n\s*classID:\s*(\d+)", fc.group(1), re.S):
            body, attr, path, cls = m.group(1), m.group(2), m.group(3).strip(), m.group(4)
            if cls != "61" or attr not in ATTR or path != path_filter:
                continue
            keys = [(float(a), float(b), float(c), float(d)) for a, b, c, d in re.findall(
                r"time:\s*([-\d.eE]+)\n\s*value:\s*([-\d.eE]+)\n\s*inSlope:\s*([-\d.eEInfinity]+)\n\s*outSlope:\s*([-\d.eEInfinity]+)", body)]
            curves[ATTR[attr]] = keys
    return stop, curves


def ev(keys, t):
    if t <= keys[0][0]:
        return keys[0][1]
    for (t0, v0, _, o0), (t1, v1, i1, _) in zip(keys, keys[1:]):
        if t0 <= t <= t1:
            dt = t1 - t0
            if dt <= 0 or "inf" in str(o0).lower() or abs(o0) == float("inf") or abs(i1) == float("inf"):
                return v0 if t < t1 else v1
            s = (t - t0) / dt
            h00, h10, h01, h11 = 2*s**3-3*s**2+1, s**3-2*s**2+s, -2*s**3+3*s**2, s**3-s**2
            return h00*v0 + h10*dt*o0 + h01*v1 + h11*dt*i1
    return keys[-1][1]


def table(name, default, path=""):
    stop, curves = parse(name, path)
    n = max(1, int(round(stop * 24)))
    rows = []
    for k in range(n):
        t = k / 24.0
        rows.append(tuple(ev(curves[i], t) if i in curves else default[i] for i in range(4)))
    return rows


def emit(f, cname, clips, default, prefix, path=""):
    f.write(f"pub const {cname}: [&[Col]; {len(clips)}] = [\n")
    for c in clips:
        rows = table(prefix + c, default, path)
        f.write(f"    // {c}\n    &[")
        f.write(", ".join(f"Col({r[0]:.1f}, {r[1]:.1f}, {r[2]:.1f}, {r[3]:.1f})" for r in rows))
        f.write("],\n")
    f.write("];\n\n")


with open(OUT, "w", encoding="utf-8") as f:
    f.write("// Auto-generado por tools/gen_frogs_colliders.py: BoxCollider2D (offset x, y, tamano x, y) por fotograma\n")
    f.write("// de cada clip (24 fps). Indices = SA_* (rana baja), TA_* (rana alta), llama del bisonte grande.\n")
    f.write("#[derive(Clone, Copy, Debug, PartialEq)]\npub struct Col(pub f32, pub f32, pub f32, pub f32);\n\n")
    emit(f, "SHORT_COLS", SHORT, SHORT_DEF, "anim_level_frogs_short_")
    emit(f, "TALL_COLS", TALL, TALL_DEF, "anim_level_frogs_tall_")
    emit(f, "BISON_FLAME_COLS", ["large", "large_loop"], BISON_DEF, "anim_level_frogs_bison_", "Flame")
print("ok", OUT)
