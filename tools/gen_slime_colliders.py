"""Genera core/src/levels/slime/colliders.rs: CircleCollider2D del cuerpo, BoxCollider2D raiz (puno del Big Slime) y
ArmCollider (solo hurtbox, con posicion y angulo rotados) de Goopy segun los AnimationClip originales (60 muestras/s).
Los Animators usan Write Defaults, asi que los clips sin curvas vuelven al valor de la escena (DEFAULT_*).
Uso: ASSETS=<Assets> python gen_slime_colliders.py <salida.rs>"""
import math, os, re, sys

CLIPS = os.path.join(os.environ["ASSETS"], "AnimationClip")
OUT = sys.argv[1]
HZ = 60.0
INF = float("inf")
P = "anim_level_slime_"

# (indice Rust, clip, familia)
SMALL = [("A_SMALL_PUNCH_START", "small_slime_punch_start"), ("A_SMALL_PUNCH_START_TURN", "small_slime_punch_start_turn"),
         ("A_SMALL_PUNCH_PRE", "small_slime_punch_pre_hold"), ("A_SMALL_PUNCH_HOLD", "small_slime_punch_hold"),
         ("A_SMALL_PUNCH_CLIP", "small_slime_punch"), ("A_SMALL_PUNCH_END", "small_slime_punch_end"),
         ("A_SMALL_TRANSFORM", "small_slime_transform")]
BIG = [("A_BIG_PUNCH_START", "big_slime_punch_start"), ("A_BIG_PUNCH_START_TURN", "big_slime_punch_start_turn"),
       ("A_BIG_PUNCH_PRE", "big_slime_punch_pre_hold"), ("A_BIG_PUNCH_HOLD", "big_slime_punch_hold"),
       ("A_BIG_PUNCH_END", "big_slime_punch_end"), ("A_BIG_PUNCH_BLINK", "big_slime_punch_blink_start"),
       ("A_BIG_PUNCH_BLINK_TURN", "big_slime_punch_blink_start_turn"), ("A_BIG_PUNCH", "big_slime_punch")]
TOMB = [("A_TOMB_MOVE_LEFT", "tombstone_move_left"), ("A_TOMB_MOVE_RIGHT", "tombstone_move_right"),
        ("A_TOMB_SMASH", "tombstone_smash")]
# defecto de escena: circulo (x, y, r), caja raiz (x, y, w, h), ArmCollider (x, y, w, h)
FAM = {"small": ((0, 75, 80), (0, 0, 1, 1), (0, 0, 1, 1)), "big": ((0, 130, 80), (0, 0, 1, 1), (0, 0, 1, 1)),
       "tomb": ((0, 170, 100), (0, 0, 1, 1), (0, 0, 1, 1))}


def load(name):
    txt = open(os.path.join(CLIPS, P + name + ".anim"), encoding="utf-8", errors="ignore").read()
    stop = float(re.search(r"m_StopTime:\s*([\d.eE-]+)", txt).group(1))
    loop = re.search(r"m_LoopTime:\s*(\d)", txt).group(1) == "1"
    fc = re.search(r"m_FloatCurves:(.*?)\n  m_PPtrCurves", txt, re.S)
    cv = {}
    for m in re.finditer(r"- curve:(.*?)attribute:\s*(\S+)\n\s*path:[ \t]*([^\n]*)\n\s*classID:\s*(\d+)", fc.group(1), re.S):
        keys = [tuple(float(x) for x in k) for k in re.findall(
            r"time:\s*([-\d.eE]+)\n\s*value:\s*([-\d.eE]+)\n\s*inSlope:\s*([-\d.eE]+|-?Infinity)\n\s*outSlope:\s*([-\d.eE]+|-?Infinity)", m.group(1))]
        cv[(m.group(3).strip(), m.group(4), m.group(2))] = keys
    rc = re.search(r"m_RotationCurves:(.*?)\n  m_CompressedRotationCurves", txt, re.S)
    rot = None
    if rc:
        for m in re.finditer(r"- curve:(.*?)\n\s*path:[ \t]*([^\n]*)", rc.group(1), re.S):
            if m.group(2).strip() == "ArmCollider":
                qkeys = [tuple(float(x) for x in k) for k in re.findall(
                    r"time:\s*([-\d.eE]+)\n\s*value:\s*\{x:\s*[^,]+,\s*y:\s*[^,]+,\s*z:\s*([-\d.eE]+),\s*w:\s*([-\d.eE]+)\}\n\s*inSlope:\s*\{x:\s*[^,]+,\s*y:\s*[^,]+,\s*z:\s*([-\d.eE]+|-?Infinity),\s*w:\s*([-\d.eE]+|-?Infinity)\}\n\s*outSlope:\s*\{x:\s*[^,]+,\s*y:\s*[^,]+,\s*z:\s*([-\d.eE]+|-?Infinity),\s*w:\s*([-\d.eE]+|-?Infinity)\}",
                    m.group(1))]
                if qkeys:
                    rot = ([(t, z, iz, oz) for t, z, _, iz, _, oz, _ in qkeys],
                           [(t, w, iw, ow) for t, _, w, _, iw, _, ow in qkeys])
    return stop, loop, cv, rot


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


SPEC = [("", "58", "m_Offset.x", 0), ("", "58", "m_Offset.y", 1), ("", "58", "m_Radius", 2),
        ("", "61", "m_Offset.x", 3), ("", "61", "m_Offset.y", 4), ("", "61", "m_Size.x", 5), ("", "61", "m_Size.y", 6),
        ("ArmCollider", "61", "m_Offset.x", 7), ("ArmCollider", "61", "m_Offset.y", 8),
        ("ArmCollider", "61", "m_Size.x", 9), ("ArmCollider", "61", "m_Size.y", 10)]


def table(clip, fam):
    d = FAM[fam]
    default = [*d[0], *d[1], *d[2]]
    stop, loop, cv, rot = load(clip)
    n = max(1, int(round(stop * HZ)) + (0 if loop else 1))
    rows = []
    for k in range(n):
        t = k / HZ
        r = [ev(cv[(p, c, a)], t) if (p, c, a) in cv else default[i] for p, c, a, i in SPEC]
        ang = 0.0
        if rot:
            z = ev(rot[0], t)
            w = ev(rot[1], t)
            ang = 2.0 * math.atan2(z, w)
            ax, ay = r[7], r[8]
            cs, sn = math.cos(ang), math.sin(ang)
            r[7] = ax * cs - ay * sn
            r[8] = ax * sn + ay * cs
        r.append(ang)
        rows.append(r)
    return loop, rows


with open(OUT, "w", encoding="utf-8") as f:
    f.write("// Auto-generado por tools/gen_slime_colliders.py (60 muestras/s). No editar a mano.\n")
    f.write("// SC = (circulo x, y, r, caja raiz x, y, w, h, ArmCollider x, y, w, h, angulo rad), todo local al origen del slime.\n")
    f.write("#[derive(Clone, Copy, Debug)]\npub struct SC(pub f32, pub f32, pub f32, pub f32, pub f32, pub f32, pub f32, pub f32, pub f32, pub f32, pub f32, pub f32);\n\n")
    f.write("pub struct ClipTable {\n    pub looping: bool,\n    pub rows: &'static [SC],\n}\n\n")
    f.write("impl ClipTable {\n    pub fn at(&self, t: f32) -> SC {\n        let n = self.rows.len();\n"
            "        let k = (t.max(0.0) * 60.0) as usize;\n        self.rows[if self.looping { k % n } else { k.min(n - 1) }]\n    }\n}\n\n")
    for cname, fam, items in (("SMALL", "small", SMALL), ("BIG", "big", BIG), ("TOMB", "tomb", TOMB)):
        f.write(f"/// Orden: {', '.join(i[0] for i in items)}\n")
        f.write(f"pub static {cname}_CLIPS: [ClipTable; {len(items)}] = [\n")
        for ident, clip in items:
            loop, rows = table(clip, fam)
            f.write(f"    // {ident} = {clip}\n    ClipTable {{ looping: {str(loop).lower()}, rows: &[")
            f.write(", ".join("SC(" + ", ".join(f"{v:.4f}" if i == 11 else f"{v:.1f}" for i, v in enumerate(r)) + ")" for r in rows))
            f.write("] },\n")
        f.write("];\n\n")
print("ok")
