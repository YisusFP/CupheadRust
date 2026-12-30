"""Genera una tabla Rust (core/src/.../<salida>.rs) con el AnimatorController de Unity: estados, clip de cada uno
(duracion, bucle, velocidad), transiciones (condiciones, Has Exit Time, tiempo de salida), transiciones desde Any State
y eventos de animacion (m_Events). El motor generico es core/src/animctl.rs.
Uso: ASSETS=<ExportedProject/Assets> python3 gen_animator.py <controller sin .controller> <salida.rs> [--prefix X]
Ejemplo: ASSETS=... python3 gen_animator.py animator_level_frogs_short frogs_short_anim.rs"""
import os, re, sys

ASSETS = os.environ["ASSETS"]
CTRL_DIR = os.path.join(ASSETS, "AnimatorController")
CLIP_DIR = os.path.join(ASSETS, "AnimationClip")


def ident(name):
    s = re.sub(r"[^0-9A-Za-z]+", "_", name).strip("_").upper()
    return ("_" + s) if s[:1].isdigit() else s


def clip_index():
    """guid -> nombre de clip (.anim). Se cachea en disco: recorrer miles de .meta tarda."""
    import json, tempfile
    cache = os.path.join(os.path.expanduser("~"), ".clip_index_%d.json" % len(os.listdir(CLIP_DIR)))
    if os.path.exists(cache):
        return json.load(open(cache))
    out = {}
    for f in os.listdir(CLIP_DIR):
        if f.endswith(".anim.meta"):
            with open(os.path.join(CLIP_DIR, f), encoding="utf-8", errors="ignore") as fh:
                m = re.search(r"guid:\s*(\w+)", fh.read())
            if m:
                out[m.group(1)] = f[: -len(".anim.meta")]
    json.dump(out, open(cache, "w"))
    return out


def load_clip(name):
    txt = open(os.path.join(CLIP_DIR, name + ".anim"), encoding="utf-8", errors="ignore").read()
    stop = float(re.search(r"m_StopTime:\s*([-\d.eE]+)", txt).group(1))
    loop = re.search(r"m_LoopTime:\s*(\d)", txt).group(1) == "1"
    ev = re.search(r"m_Events:(.*)", txt, re.S)
    events = re.findall(r"- time:\s*([-\d.eE]+)\n\s*functionName:\s*(\w+)", ev.group(1)) if ev else []
    return stop, loop, [(float(t), fn) for t, fn in events]


DEFAULTS = []


def parse_controller(path):
    txt = open(path, encoding="utf-8", errors="ignore").read()
    blocks = {}
    for m in re.finditer(r"--- !u!(\d+) &(-?\d+)[^\n]*\n(.*?)(?=\n--- !u!|\Z)", txt, re.S):
        blocks[int(m.group(2))] = (int(m.group(1)), m.group(3))
    params = []
    pm = re.search(r"m_AnimatorParameters:(.*?)(?=\n  m_AnimatorLayers)", txt, re.S)
    if pm:
        for p in re.finditer(r"- m_Name:\s*([^\n]+?)\s*\n\s*m_Type:\s*(\d+)\n\s*m_DefaultFloat:\s*\S+\n\s*m_DefaultInt:\s*(-?\d+)\n\s*m_DefaultBool:\s*(\d)", pm.group(1)):
            params.append((p.group(1), int(p.group(2))))  # 1 float, 3 int, 4 bool, 9 trigger
            DEFAULTS.append((int(p.group(2)), int(p.group(3)), int(p.group(4))))
    return blocks, params


def transition(body, blocks_states, params):
    dst = re.search(r"m_DstState:\s*\{fileID:\s*(-?\d+)", body)
    conds = []
    for c in re.finditer(r"m_ConditionMode:\s*(\d+)\n\s*m_ConditionEvent:\s*([^\n]+?)\s*\n\s*m_EventTreshold:\s*([-\d.eE]+)", body):
        names = [p[0] for p in params]
        if c.group(2) in names:
            conds.append((names.index(c.group(2)), int(c.group(1)), float(c.group(3))))
    has_exit = re.search(r"m_HasExitTime:\s*(\d+)", body)
    exit_t = re.search(r"m_ExitTime:\s*([-\d.eE]+)", body)
    can_self = re.search(r"m_CanTransitionToSelf:\s*(\d+)", body)
    return {
        "dst": int(dst.group(1)) if dst and int(dst.group(1)) != 0 else None,
        "conds": conds,
        "has_exit": bool(has_exit and has_exit.group(1) == "1"),
        "exit": float(exit_t.group(1)) if exit_t else 1.0,
        "self_ok": not can_self or can_self.group(1) == "1",
    }


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    ctrl, out = args[0], args[1]
    blocks, params = parse_controller(os.path.join(CTRL_DIR, ctrl + ".controller"))
    clips = clip_index()
    sids = [bid for bid, (cls, _) in blocks.items() if cls == 1102]
    # orden estable: el de aparicion en el archivo
    sids = [bid for bid in blocks if blocks[bid][0] == 1102]
    order = {bid: i for i, bid in enumerate(sids)}
    states = []
    ev_names = []
    for bid in sids:
        body = blocks[bid][1]
        name = re.search(r"m_Name:\s*(.+)", body).group(1).strip()
        speed = float(re.search(r"m_Speed:\s*([-\d.eE]+)", body).group(1))
        g = re.search(r"m_Motion:.*guid:\s*(\w+)", body)
        clip = clips.get(g.group(1)) if g else None
        stop, loop, events = load_clip(clip) if clip else (0.0, False, [])
        for _, fn in events:
            if fn not in ev_names:
                ev_names.append(fn)
        tm = re.search(r"m_Transitions:(.*?)(?=\n  m_[A-Za-z])", body, re.S)
        tids = [int(x) for x in re.findall(r"fileID:\s*(-?\d+)", tm.group(1))] if tm else []
        trans = [transition(blocks[t][1], sids, params) for t in tids if t in blocks]
        states.append({"name": name, "speed": speed, "clip": clip, "len": stop, "loop": loop, "events": events, "trans": trans})
    # Capas: cada maquina de estados (1107) en el orden de m_AnimatorLayers
    txt = open(os.path.join(CTRL_DIR, ctrl + ".controller"), encoding="utf-8", errors="ignore").read()
    lm = re.search(r"m_AnimatorLayers:(.*)", txt, re.S)
    layer_sms = [int(x) for x in re.findall(r"m_StateMachine:\s*\{fileID:\s*(-?\d+)", lm.group(1))] if lm else []
    layer_sms = [x for x in layer_sms if x in blocks] or [bid for bid in blocks if blocks[bid][0] == 1107][:1]
    layers = []  # dict(states=[indices globales], any=[...], default=indice local)
    for sm in layer_sms:
        body = blocks[sm][1]
        cs = re.search(r"m_ChildStates:(.*?)(?=\n  m_[A-Za-z])", body, re.S)
        mine = [int(x) for x in re.findall(r"m_State:\s*\{fileID:\s*(-?\d+)", cs.group(1))] if cs else []
        mine = [x for x in sids if x in mine] or sids
        am = re.search(r"m_AnyStateTransitions:(.*?)(?=\n  m_[A-Za-z])", body, re.S)
        any_tr = [transition(blocks[int(t)][1], sids, params) for t in re.findall(r"fileID:\s*(-?\d+)", am.group(1)) if int(t) in blocks] if am else []
        dm = re.search(r"m_DefaultState:\s*\{fileID:\s*(-?\d+)", body)
        d = int(dm.group(1)) if dm else 0
        layers.append({"ids": mine, "any": any_tr, "default": mine.index(d) if d in mine else 0})
    loc = {}  # id global del estado -> indice local en su capa
    for L in layers:
        for i, bid in enumerate(L["ids"]):
            loc[bid] = i
    lines = ["// Generado por tools/gen_animator.py desde %s.controller. NO editar a mano." % ctrl,
             "// Estados (S_*), parametros (P_*) y eventos de animacion (EV_*); el motor es crate::animctl.",
             "// Capas: TABLE es la capa 0; las demas son TABLE_L1, TABLE_L2... con sus estados S_L<n>_*.",
             "#![allow(dead_code)]", "use crate::animctl::*;", ""]
    for li, L in enumerate(layers):
        for bid in L["ids"]:
            nm = states[order[bid]]["name"]
            lines.append("pub const S%s_%s: u8 = %d;" % ("" if li == 0 else "_L%d" % li, ident(nm), loc[bid]))
    lines.append("")
    for i, (pn, pt) in enumerate(params):
        lines.append("pub const P_%s: u8 = %d; // %s" % (ident(pn), i, {1: "float", 3: "int", 4: "bool", 9: "trigger"}.get(pt, "?")))
    lines.append("")
    inits = ["    a.set_int(%d, %d);" % (i, d[1]) for i, d in enumerate(DEFAULTS) if d[0] == 3 and d[1] != 0 and i < 8]
    inits += ["    a.set_bool(%d, true);" % i for i, d in enumerate(DEFAULTS) if d[0] == 4 and d[2]]
    lines.append("/// Valores por defecto de los parametros (m_DefaultInt / m_DefaultBool del controller).")
    lines.append("pub fn init_params(%s: &mut Animator) {" % ("a" if inits else "_a"))
    lines += inits + ["}", ""]
    for i, e in enumerate(ev_names):
        lines.append("pub const EV_%s: u8 = %d;" % (ident(e), i))
    lines.append("")

    def fmt_tr(t):
        dst = loc.get(t["dst"]) if t["dst"] is not None else None
        if dst is None:
            return None  # transicion a Exit: sin efecto en el motor
        cs = ", ".join("Cond { p: %d, mode: %d, v: %rf32 }" % (p, m, v) for p, m, v in t["conds"])
        return "Tr { to: %d, has_exit: %s, exit: %rf32, self_ok: %s, conds: &[%s] }" % (
            dst, str(t["has_exit"]).lower(), t["exit"], str(t["self_ok"]).lower(), cs)

    for li, L in enumerate(layers):
        lines.append("pub static TABLE%s: AnimTable = AnimTable {" % ("" if li == 0 else "_L%d" % li))
        lines.append("    default: %d," % L["default"])
        lines.append("    any: &[%s]," % ", ".join(x for x in (fmt_tr(t) for t in L["any"]) if x))
        lines.append("    states: &[")
        for bid in L["ids"]:
            s = states[order[bid]]
            trs = ", ".join(x for x in (fmt_tr(t) for t in s["trans"]) if x)
            evs = ", ".join("Ev { t: %rf32, id: %d }" % (t, ev_names.index(fn)) for t, fn in s["events"])
            lines.append("        // %s (%s)" % (s["name"], s["clip"]))
            lines.append("        State { len: %rf32, looped: %s, speed: %rf32, trans: &[%s], events: &[%s] }," % (
                s["len"], str(s["loop"]).lower(), s["speed"], trs, evs))
        lines.append("    ],")
        lines.append("};")
        lines.append("")
    any_tr = [t for L in layers for t in L["any"]]
    open(out, "w", encoding="utf-8", newline="\n").write("\n".join(lines) + "\n")
    print("ok", ctrl, len(states), "estados", len(params), "parametros", len(any_tr), "any")


if __name__ == "__main__":
    main()
