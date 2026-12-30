"""Animator de Cuphead y Mugman a pie: aplana animator_player.controller (Running, Duck, Locked, Ex, Hit y Dash son
submaquinas de la capa base) en una sola tabla para core/src/player/animator.rs. Se quitan los estados y las
transiciones de Ms. Chalice, los de la entrada del nivel y los que el juego nunca usa (Dash.Ground, Hit.Hit_Ground).
Uso: ASSETS=<ExportedProject/Assets> python3 gen_player_animator.py <salida.rs> [<clips.json>]
clips.json lleva la secuencia de sprites de cada clip (Cuphead y Mugman); la usa tools/pack_player_pc.py."""
import json
import os
import re
import sys
import zlib

import gen_animator as ga

STATES = """Idle Jump Shoot_Hold Look_Up Shoot_Up_Hold Parry Shoot_Fire Shoot_Up_Fire ParryAttack Running.Run
Running.Turn_Run Duck.Duck_Turn Duck.Duck_Shoot_Hold Duck.Duck_Idle Duck.Duck_In Duck.Duck_Out Duck.Duck_Shoot_Fire
Locked.Shoot_D_Up_Hold Locked.Shoot_Up_Hold Locked.Locked_D_Up Locked.Locked_Down Locked.Locked_D_Down
Locked.Shoot_D_Down_Hold Locked.Shoot_Down_Hold Locked.Locked_Up Locked.Start Locked.Shoot_Forward_Hold
Locked.Locked_Forward Locked.Shoot_D_Down_Fire Locked.Shoot_Down_Fire Locked.Shoot_Forward_Fire Locked.Shoot_Up_Fire
Locked.Shoot_D_Up_Fire Ex.Forward_Ground Ex.Up_Ground Ex.Diagonal_Up_Ground Ex.Down_Ground Ex.Diagonal_Down_Ground
Ex.Forward_Air Ex.Up_Air Ex.Diagonal_Up_Air Ex.Down_Air Ex.Diagonal_Down_Air Hit.Hit_Air Dash.Air
Dash.Air_Loop""".split()
# Clips que solo pone una capa (ShootRun y ShootRunDiagonal) o el codigo del nivel.
LAYER_CLIPS = ["anim_player_" + n for n in ("run_shoot_forward", "run_shoot_diagonal_up", "run_shoot_turnaround",
               "run_shoot_diagonal_turnaround", "intro_scared", "intro_cuphead", "intro_mugman", "intro_B_cuphead",
               "intro_B_mugman", "powerup", "powerup_super")]
INTS = ["MoveX", "MoveY", "LookX", "LookY"]
BITS = ["Grounded", "Shooting", "Locked", "Dashing", "Turning", "HasParryCharm", "HasParryAttack", "OnParry", "OnFire"]


def sprites(clip):
    """{Cuphead|Mugman: [(t, nombre)]}, duracion y eventos del clip."""
    txt = open(os.path.join(ga.CLIP_DIR, clip + ".anim"), encoding="utf-8", errors="ignore").read()
    stop, loop, events = ga.load_clip(clip)
    out = {}
    for m in re.finditer(r"- curve:\n(.*?)\n    attribute: m_Sprite\n    path: ?([^\n]*)\n", txt, re.S):
        keys = re.findall(r"- time: ([-\d.eE]+)\n\s+value: \{fileID: -?\d+, guid: (\w+)", m.group(1))
        out[m.group(2).split("/")[-1]] = [(float(t), g) for t, g in keys]
    return out, stop, loop, events


def flat_states(path):
    """Ruta -> (id, cuerpo) con los estados de la capa base, y el resto de bloques."""
    blocks, params = ga.parse_controller(path)
    names = {bid: re.search(r"m_Name:\s*(.*)", b).group(1).strip() for bid, (c, b) in blocks.items() if c in (1102, 1107)}
    root = next(bid for bid, (c, _) in blocks.items() if c == 1107 and names[bid] == "Base Layer")
    out = {}

    def walk(sm, prefix):
        body = blocks[sm][1]
        for sid in re.findall(r"m_State:\s*\{fileID:\s*(-?\d+)", body):
            out[prefix + names[int(sid)]] = int(sid)
        for child in re.findall(r"m_StateMachine:\s*\{fileID:\s*(-?\d+)", body):
            walk(int(child), prefix + names[int(child)] + ".")

    walk(root, "")
    return blocks, params, out


def main():
    out = sys.argv[1]
    blocks, params, paths = flat_states(os.path.join(ga.CTRL_DIR, "animator_player.controller"))
    pnames = [p[0] for p in params]
    clips = ga.clip_index()
    index = {paths[p]: i for i, p in enumerate(STATES)}
    idle = STATES.index("Idle")
    rows, dump = [], {}
    for p in STATES:
        body = blocks[paths[p]][1]
        g = re.search(r"m_Motion:.*guid:\s*(\w+)", body)
        clip = clips.get(g.group(1)) if g else None
        length = ga.load_clip(clip)[0] if clip else 1.0  # sin clip (Locked.Start): dura 1 s y conserva el dibujo
        tm = re.search(r"m_Transitions:(.*?)(?=\n  m_[A-Za-z])", body, re.S)
        trans = []
        for tid in re.findall(r"fileID:\s*(-?\d+)", tm.group(1)) if tm else []:
            tb = blocks[int(tid)][1]
            t = ga.transition(tb, None, params)
            to = idle if re.search(r"m_IsExit: 1", tb) else index.get(t["dst"])
            conds = [(pnames[c[0]], c[1], int(c[2])) for c in t["conds"]]
            if to is None or any(c[0] not in INTS + BITS for c in conds):
                continue
            assert float(re.search(r"m_TransitionDuration: (\S+)", tb).group(1)) in (0.0, 0.25)
            trans.append((to, t["exit"] if t["has_exit"] else -1.0,
                          float(re.search(r"m_TransitionOffset: (\S+)", tb).group(1)), conds))
        rows.append((p, clip, length, trans))
    lines = ["// Generado por tools/gen_player_animator.py desde animator_player.controller. NO editar a mano.",
             "#![allow(dead_code)]", "use super::{Clip, Cond, Go};", ""]
    for i, p in enumerate(STATES):
        lines.append("pub const %s: u8 = %d;" % (ga.ident(p), i))
    lines.append("")
    for i, p in enumerate(INTS):
        lines.append("pub const P_%s: usize = %d;" % (ga.ident(p), i))
    for i, p in enumerate(BITS):
        lines.append("pub const P_%s: u16 = 1 << %d;" % (ga.ident(p), i))
    lines += ["", "#[rustfmt::skip]", "pub static STATES: [Clip; %d] = [" % len(STATES)]
    for p, clip, length, trans in rows:
        lines.append("    // %s (%s)" % (p, clip))
        lines.append("    Clip { len: %r, go: &[" % round(length, 6))
        for to, ex, off, conds in trans:
            cs = ", ".join("Cond::Bit(P_%s, %s)" % (ga.ident(n), "true" if m == 1 else "false") if n in BITS
                           else "Cond::Int(P_%s, %d, %d)" % (ga.ident(n), m, v) for n, m, v in conds)
            lines.append("        Go { to: %s, exit: %r, offset: %r, conds: &[%s] }," % (ga.ident(STATES[to]), ex, round(off, 6), cs))
        lines.append("    ] },")
    lines += ["];", "", "/// Animator.StringToHash de la ruta de cada estado (columna anim_hash de las trazas).", "#[cfg(test)]",
              "#[rustfmt::skip]", "pub static HASHES: [i32; %d] = [" % len(STATES)]
    lines += ["    %d, // %s" % ((zlib.crc32(("Base Layer." + p).encode()) ^ 1 << 31) - (1 << 31), p) for p in STATES] + ["];"]
    open(out, "w", encoding="utf-8", newline="\n").write("\n".join(lines) + "\n")
    print("ok", len(rows), "estados,", sum(len(r[3]) for r in rows), "transiciones")
    if len(sys.argv) > 2:
        need = set()
        for clip in [r[1] for r in rows if r[1]] + LAYER_CLIPS:
            cur, stop, loop, events = sprites(clip)
            dump[clip] = {"len": stop, "loop": loop, "events": events, "curves": cur}
            need |= {g for c in cur.values() for _, g in c}
        names = {}
        for f in os.listdir(os.path.join(ga.ASSETS, "Sprite")):
            if f.endswith(".asset.meta") and f.startswith(("cuphead_", "mugman_", "player_", "ch_", "mm_")):
                g = re.search(r"guid: (\w+)", open(os.path.join(ga.ASSETS, "Sprite", f)).read())[1]
                if g in need:
                    names[g] = f[:-len(".asset.meta")]
        for clip in dump.values():
            clip["curves"] = {k: [(t, names[g]) for t, g in c] for k, c in clip["curves"].items()
                              if all(g in names for _, g in c)}
        json.dump({"states": [[r[0], r[1]] for r in rows], "clips": dump}, open(sys.argv[2], "w"), indent=1)


if __name__ == "__main__":
    main()
