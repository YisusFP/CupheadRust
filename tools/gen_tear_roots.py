"""Genera core/src/levels/devil/tear_roots.rs: posicion local de Tear_Left_Root / Tear_Right_Root en el clip
head_devil_cry_idle (el original los anima: las lagrimas nacen donde esten en ese instante). 60 muestras/s."""
import os, re, sys
txt = open(os.path.join(os.environ["ASSETS"], "AnimationClip", "anim_level_devil_head_devil_cry_idle.anim"),
           encoding="utf-8", errors="ignore").read()
stop = float(re.search(r"m_StopTime:\s*([\d.eE-]+)", txt).group(1))
sec = re.search(r"m_PositionCurves:(.*?)\n  m_[A-Z]", txt, re.S).group(1)
INF = float("inf")
num = r"([-\d.eE]+|-?Infinity)"
curves = {}
for c in re.finditer(r"- curve:(.*?)path:[ \t]*([^\n]*)", sec, re.S):
    keys = re.findall(r"time: " + num + r"\n\s*value: \{x: " + num + r", y: " + num + r", z: [^}]*\}\n\s*inSlope: \{x: " + num
                      + r", y: " + num + r", z: [^}]*\}\n\s*outSlope: \{x: " + num + r", y: " + num, c.group(1))
    curves[c.group(2).strip()] = [tuple(float(v) for v in k) for k in keys]


def ev(keys, t, axis):
    if t <= keys[0][0]:
        return keys[0][1 + axis]
    for k0, k1 in zip(keys, keys[1:]):
        if k0[0] <= t <= k1[0]:
            dt = k1[0] - k0[0]
            v0, v1 = k0[1 + axis], k1[1 + axis]
            o0, i1 = k0[5 + axis], k1[3 + axis]
            if dt <= 0 or abs(o0) == INF or abs(i1) == INF:
                return v0 if t < k1[0] else v1
            s = (t - k0[0]) / dt
            return (2*s**3-3*s**2+1)*v0 + (s**3-2*s**2+s)*dt*o0 + (-2*s**3+3*s**2)*v1 + (s**3-s**2)*dt*i1
    return keys[-1][1 + axis]


n = int(round(stop * 60))
L, R = curves["Tear_Left_Root"], curves["Tear_Right_Root"]
with open(sys.argv[1], "w", encoding="utf-8") as f:
    f.write("// Auto-generado por tools/gen_tear_roots.py. (izq x, izq y, der x, der y) locales a la cabeza, 60 Hz, clip en bucle.\n")
    f.write(f"pub const TEAR_ROOT_ROWS: [(f32, f32, f32, f32); {n}] = [\n")
    for k in range(n):
        t = k / 60.0
        f.write(f"    ({ev(L,t,0):.2f}, {ev(L,t,1):.2f}, {ev(R,t,0):.2f}, {ev(R,t,1):.2f}),\n")
    f.write("];\n")
print("ok", n, L[0], R[2])
