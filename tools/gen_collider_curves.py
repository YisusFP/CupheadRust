"""Curvas de colliders animados (CircleCollider2D / BoxCollider2D) de los clips de Hilda Berg.

En el juego los clips de la jefa, la luna, los OVNIs y los proyectiles animan m_Enabled, m_Offset,
m_Radius y m_Size de sus colliders (por ejemplo el cuerpo de Hilda mide r=110 en Idle y el Taurus
enciende un BoxCollider hijo al embestir). Este script lee esos m_FloatCurves de cada .anim y genera
core/src/levels/blimp/colliders_gen.rs con los keyframes (tiempo, valor, pendientes) por estado del
Animator, en el mismo orden que las tablas anim_*_gen.rs. Se evaluan con hermite en colliders.rs.

Uso: python3 gen_collider_curves.py   (ASSETS=<.../ExportedProject/Assets> REPO=<repo>)
"""
import os
import re

ASSETS = os.environ.get("ASSETS", r"C:\Users\alons\Downloads\cuphead-unity-recuperado\ExportedProject\Assets")
from pathlib import Path
REPO = os.environ.get("REPO", str(Path(__file__).resolve().parents[0]))
CLIPS = os.path.join(ASSETS, "AnimationClip")
SRC = os.path.join(REPO, "core", "src", "levels", "blimp")
OUT = os.path.join(SRC, "colliders_gen.rs")

PROPS = {"m_Enabled": 0, "m_Offset.x": 1, "m_Offset.y": 2, "m_Radius": 3, "m_Size.x": 4, "m_Size.y": 5}
# m_PositionCurves de un hijo (localPosition animada, p. ej. TaurusCollider en Taurus_Attack): props 6 (x) y 7 (y)
POS_PROPS = (("x", 6), ("y", 7))
# (nombre Rust, tabla generada, {path del hijo: id de target}) ; "" = collider de la raiz
SPECS = [
    ("LADY", "anim_lady_gen.rs", {"": 0, "TaurusCollider": 1}),
    ("MOON", "anim_moon_gen.rs", {"": 0}),
    ("UFO_A", "anim_ufo_a_gen.rs", {"Beam": 1}),
    ("UFO_B", "anim_ufo_b_gen.rs", {"Beam": 1}),
    ("GEMINI_SHOT", "anim_gemini_shot_gen.rs", {"": 0}),
    ("GEMINI", "anim_gemini_gen.rs", {"": 0}),
    ("SAG_STAR", "anim_star_gen.rs", {"": 0}),
]


def states_of(rs):
    """Clips de la capa 0 (TABLE) en orden de estado."""
    t = open(os.path.join(SRC, rs), encoding="utf-8").read()
    starts = [m.start() for m in re.finditer(r"pub static TABLE\w*: AnimTable", t)]
    seg = t[starts[0] : starts[1] if len(starts) > 1 else len(t)]
    return [None if m.group(2) == "None" else m.group(2) for m in re.finditer(r"^\s+// (.+) \((\S+)\)\s*$", seg, re.M)]


def num(s):
    s = s.strip()
    if s in ("Infinity", "inf"):
        return "f32::INFINITY"
    if s in ("-Infinity", "-inf"):
        return "f32::NEG_INFINITY"
    return "%sf32" % repr(float(s))


def tracks_of(clip, targets):
    if not clip:
        return []
    path = os.path.join(CLIPS, clip + ".anim")
    if not os.path.exists(path):
        return []
    t = open(path, encoding="utf-8", errors="ignore").read()
    if "m_FloatCurves:" not in t:
        return []
    out = position_tracks(t, targets)
    fc = t.split("m_FloatCurves:", 1)[1].split("m_PPtrCurves:", 1)[0]
    for blk in re.split(r"\n  - curve:", fc)[1:]:
        attr = re.search(r"attribute: (\S+)", blk).group(1)
        p = re.search(r"path: ?(.*)", blk).group(1).strip()
        cls = re.search(r"classID: (\d+)", blk).group(1)
        if cls not in ("58", "61") or attr not in PROPS or p not in targets:
            continue
        keys = re.findall(r"time: (\S+)\n\s*value: (\S+)\n\s*inSlope: (\S+)\n\s*outSlope: (\S+)", blk)
        ks = ", ".join("Key { t: %s, v: %s, i: %s, o: %s }" % (num(a), num(b), num(c), num(d)) for a, b, c, d in keys)
        out.append("Track { target: %d, prop: %d, keys: &[%s] }" % (targets[p], PROPS[attr], ks))
    return out


def position_tracks(t, targets):
    """m_PositionCurves de los hijos con collider (la raiz la mueve el codigo, no el clip)."""
    if "m_PositionCurves:" not in t:
        return []
    pc = t.split("m_PositionCurves:", 1)[1].split("m_ScaleCurves:", 1)[0]
    out = []
    vec = r"\{x: (\S+), y: (\S+), z: (\S+)\}"
    for blk in re.split(r"\n  - curve:", pc)[1:]:
        p = re.search(r"\n    path: ?(.*)", blk).group(1).strip()
        if p == "" or p not in targets:
            continue
        keys = re.findall(
            r"time: (\S+)\n\s*value: %s\n\s*inSlope: %s\n\s*outSlope: %s" % (vec, vec, vec), blk
        )
        for axis, prop in POS_PROPS:
            a = 0 if axis == "x" else 1
            ks = ", ".join(
                "Key { t: %s, v: %s, i: %s, o: %s }" % (num(k[0]), num(k[1 + a]), num(k[4 + a]), num(k[7 + a]))
                for k in keys
            )
            out.append("Track { target: %d, prop: %d, keys: &[%s] }" % (targets[p], prop, ks))
    return out


def main():
    lines = [
        "// Generado por tools/gen_collider_curves.py (m_FloatCurves de colliders y m_PositionCurves de hijos). NO editar a mano.",
        "// Un arreglo por Animator con una entrada por estado de la capa 0 (mismo orden que anim_*_gen.rs).",
        "// target: 0 collider de la raiz, 1 hijo (TaurusCollider / Beam). prop: 0 enabled, 1 offset.x,",
        "// 2 offset.y, 3 radius, 4 size.x, 5 size.y, 6/7 localPosition x/y del hijo (m_PositionCurves).",
        "// Pendientes infinitas = escalon.",
        "#![allow(clippy::approx_constant, clippy::excessive_precision, clippy::unreadable_literal)]",
        "use super::colliders::{Key, Track};",
        "",
    ]
    for name, rs, targets in SPECS:
        sts = states_of(rs)
        lines.append("pub static %s: [&[Track]; %d] = [" % (name, len(sts)))
        for clip in sts:
            tr = tracks_of(clip, targets)
            lines.append("    // %s" % clip)
            lines.append("    &[%s]," % ", ".join(tr))
        lines.append("];")
        lines.append("")
    open(OUT, "w", encoding="utf-8").write("\n".join(lines))
    print("ok", OUT)


if __name__ == "__main__":
    main()
