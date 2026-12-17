"""Extrae de Unity las acciones/ataques de un jefe o nivel en fichas separadas (.md).

Cada accion queda en un archivo compacto dentro de tools/specs/<nivel>/ con:
  - C# exacto del ataque/accion + valores de LevelProperties (Normal)
  - Estados/transiciones/eventos del AnimatorController relacionados
  - Curvas de Collider2D / Position de los .anim involucrados
  - Lista de sprites (via tools/cache/sprite_guid.json) y llamadas AudioManager
  - Datos de proyectiles/hijos que instancia

Uso:
  python tools/dump_boss_actions.py <nivel> [--out DIR] [--list]
Ejemplos:
  python tools/dump_boss_actions.py slime
  python tools/dump_boss_actions.py shmup_tutorial
  python tools/dump_boss_actions.py baroness
  python tools/dump_boss_actions.py flying_blimp
"""
import argparse
import glob
import json
import os
import re
import sys

DEFAULT_ASSETS = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets"
TOOLS_DIR = os.path.dirname(os.path.abspath(__file__))
CACHE_DIR = os.path.join(TOOLS_DIR, "cache")
SPECS_DIR = os.path.join(TOOLS_DIR, "specs")

# Alias cortos -> (prefijo C#, nombre en LevelProperties, patron de escena, patron de animator)
ALIASES = {
    "veggies": ("VeggiesLevel", "Veggies", "scene_level_veggies", "animator_level_veggies"),
    "slime": ("SlimeLevel", "Slime", "scene_level_slime", "animator_level_slime"),
    "frogs": ("FrogsLevel", "Frogs", "scene_level_frogs", "animator_level_frogs"),
    "flower": ("FlowerLevel", "Flower", "scene_level_flower", "animator_level_flower"),
    "blimp": ("FlyingBlimpLevel", "FlyingBlimp", "scene_level_flying_blimp", "animator_level_flying_blimp"),
    "flying_blimp": ("FlyingBlimpLevel", "FlyingBlimp", "scene_level_flying_blimp", "animator_level_flying_blimp"),
    "devil": ("DevilLevel", "Devil", "scene_level_devil", "animator_level_devil"),
    "shmup_tutorial": ("ShmupTutorial", "ShmupTutorial", "scene_level_shmup_tutorial", "animator_level_shmup_tutorial"),
    "tutorial": ("TutorialLevel", "Tutorial", "scene_level_tutorial", "animator_level_tutorial"),
    "baroness": ("BaronessLevel", "Baroness", "scene_level_baroness", "animator_level_baroness"),
    "clown": ("ClownLevel", "Clown", "scene_level_clown", "animator_level_clown"),
    "genie": ("FlyingGenieLevel", "FlyingGenie", "scene_level_flying_genie", "animator_level_flying_genie"),
    "bird": ("FlyingBirdLevel", "FlyingBird", "scene_level_flying_bird", "animator_level_flying_bird"),
    "dragon": ("DragonLevel", "Dragon", "scene_level_dragon", "animator_level_dragon"),
    "bee": ("BeeLevel", "Bee", "scene_level_bee", "animator_level_bee"),
    "pirate": ("PirateLevel", "Pirate", "scene_level_pirate", "animator_level_pirate"),
    "mouse": ("MouseLevel", "Mouse", "scene_level_mouse", "animator_level_mouse"),
    "robot": ("RobotLevel", "Robot", "scene_level_robot", "animator_level_robot"),
    "mermaid": ("FlyingMermaidLevel", "FlyingMermaid", "scene_level_flying_mermaid", "animator_level_flying_mermaid"),
    "sally": ("SallyStagePlayLevel", "SallyStagePlay", "scene_level_sally_stage_play", "animator_level_sally_stage_play"),
    "train": ("TrainLevel", "Train", "scene_level_train", "animator_level_train"),
    "mausoleum": ("MausoleumLevel", "Mausoleum", "scene_level_mausoleum", "animator_level_mausoleum"),
}

BOILERPLATE_METHODS = {
    "Awake", "Start", "Update", "FixedUpdate", "LateUpdate", "OnDestroy",
    "OnLevelEnd", "OnEnable", "OnDisable", "LevelInit", "PartialInit",
    "OnDrawGizmos", "OnDrawGizmosSelected", "GetComponent",
}


def load_sprite_cache():
    p = os.path.join(CACHE_DIR, "sprite_guid.json")
    if os.path.exists(p):
        with open(p, encoding="utf-8") as f:
            return json.load(f)
    return {}


def load_clip_index(assets_dir):
    # Reutiliza ~/.clip_index_*.json si ya existe; si no, crea tools/cache/clip_guid.json
    home_hits = sorted(glob.glob(os.path.join(os.path.expanduser("~"), ".clip_index_*.json")))
    if home_hits:
        with open(home_hits[-1], encoding="utf-8") as f:
            return json.load(f)
    cache_p = os.path.join(CACHE_DIR, "clip_guid.json")
    if os.path.exists(cache_p):
        with open(cache_p, encoding="utf-8") as f:
            return json.load(f)
    clip_dir = os.path.join(assets_dir, "AnimationClip")
    out = {}
    for fname in os.listdir(clip_dir):
        if fname.endswith(".anim.meta"):
            with open(os.path.join(clip_dir, fname), encoding="utf-8", errors="ignore") as fh:
                m = re.search(r"guid:\s*([0-9a-fA-F]+)", fh.read(256))
            if m:
                out[m.group(1).lower()] = fname[:-len(".anim.meta")]
    os.makedirs(CACHE_DIR, exist_ok=True)
    with open(cache_p, "w", encoding="utf-8") as f:
        json.dump(out, f)
    return out


def match_brace(s, idx):
    depth, in_str, in_chr = 0, False, False
    n = len(s)
    while idx < n:
        c = s[idx]
        if in_str:
            if c == "\\":
                idx += 1
            elif c == '"':
                in_str = False
        elif in_chr:
            if c == "\\":
                idx += 1
            elif c == "'":
                in_chr = False
        elif c == '"':
            in_str = True
        elif c == "'":
            in_chr = True
        elif c == "/" and idx + 1 < n and s[idx + 1] == "/":
            nl = s.find("\n", idx)
            idx = n if nl < 0 else nl
        elif c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return idx
        idx += 1
    return n - 1


def extract_level_properties(assets_dir, prop_name):
    lp_path = os.path.join(assets_dir, "Scripts", "Assembly-CSharp", "LevelProperties.cs")
    if not os.path.exists(lp_path):
        return "", {}
    src = open(lp_path, encoding="utf-8", errors="ignore").read()
    m = re.search(rf"public\s+(?:static\s+)?class\s+{re.escape(prop_name)}\b[^{{]*\{{", src)
    if not m:
        return "", {}
    start = src.find("{", m.start())
    end = match_brace(src, start)
    block = src[m.start():end + 1]
    # Extrae bloque GetMode(Level.Mode mode) o Normal
    gm = re.search(rf"public\s+static\s+(?:{re.escape(prop_name)}|Properties)\s+GetMode\s*\([^)]*\)\s*\{{", block)
    normal_txt = ""
    if gm:
        gs = block.find("{", gm.start())
        ge = match_brace(block, gs)
        gblk = block[gm.start():ge + 1]
        nm = re.search(r"case\s+Level\.Mode\.Normal:\s*(.*?)(?=case\s+Level\.Mode\.|default:|\Z)", gblk, re.S)
        normal_txt = nm.group(1).strip() if nm else gblk
    # Mapa rapido de nombres de campos/valores en Normal
    prop_hints = {}
    for line in normal_txt.splitlines():
        line_s = line.strip()
        if line_s and not line_s.startswith("//"):
            for ident in re.findall(r"\b[A-Za-z_]\w*\b", line_s):
                if len(ident) > 3:
                    prop_hints.setdefault(ident, line_s)
    return normal_txt, prop_hints


def parse_cs_methods(cs_path):
    src = open(cs_path, encoding="utf-8", errors="ignore").read()
    cls_m = re.search(r"public\s+(?:abstract\s+)?class\s+(\w+)(?:\s*:\s*([^{]+))?", src)
    cls_name = cls_m.group(1) if cls_m else os.path.splitext(os.path.basename(cs_path))[0]
    base_cls = cls_m.group(2).strip() if cls_m and cls_m.group(2) else ""
    fields = []
    for fm in re.finditer(r"^\t(?:private|public|protected)\s+(?:const\s+|static\s+|readonly\s+)*[\w.<>\[\]]+\s+[^;{=]+(?:=\s*[^;]+)?;", src, re.M):
        ln = fm.group(0).strip()
        if "event " not in ln:
            fields.append(ln)

    pat = re.compile(
        r"^[ \t]+(?:(?:public|private|protected|internal|override|virtual|static|new)\s+)*"
        r"(IEnumerator|void|bool|float|int|string|[\w.<>\[\]]+)\s+(\w+)\s*\(([^)]*)\)\s*\{",
        re.M,
    )
    methods = []
    for m in pat.finditer(src):
        ret, name, params = m.group(1), m.group(2), m.group(3).strip()
        if name in ("if", "for", "while", "switch", "catch", "lock", "using"):
            continue
        brace_i = m.end() - 1
        end_i = match_brace(src, brace_i)
        body = src[m.start():end_i + 1]
        line_no = src.count("\n", 0, m.start()) + 1
        methods.append({
            "class": cls_name,
            "base": base_cls,
            "file": os.path.basename(cs_path),
            "line": line_no,
            "ret": ret,
            "name": name,
            "params": params,
            "body": body,
        })
    return cls_name, base_cls, fields, methods


def parse_controller(ctrl_path, clip_idx):
    txt = open(ctrl_path, encoding="utf-8", errors="ignore").read()
    blocks = {}
    for m in re.finditer(r"--- !u!(\d+) &(-?\d+)[^\n]*\n(.*?)(?=\n--- !u!|\Z)", txt, re.S):
        blocks[int(m.group(2))] = (int(m.group(1)), m.group(3))

    params = []
    pm = re.search(r"m_AnimatorParameters:(.*?)(?=\n  m_AnimatorLayers)", txt, re.S)
    if pm:
        for p in re.finditer(r"- m_Name:\s*([^\n]+?)\s*\n\s*m_Type:\s*(\d+)", pm.group(1)):
            params.append((p.group(1).strip(), int(p.group(2))))

    states = {}
    for bid, (cls, body) in blocks.items():
        if cls != 1102:
            continue
        nm = re.search(r"m_Name:\s*(.+)", body)
        if not nm:
            continue
        mot = re.search(r"m_Motion:\s*\{fileID:\s*\d+,\s*guid:\s*([0-9a-fA-F]+)", body)
        clip_name = clip_idx.get(mot.group(1).lower(), mot.group(1)) if mot else None
        spd = re.search(r"m_Speed:\s*([-\d.eE]+)", body)
        tm = re.search(r"m_Transitions:(.*?)(?=\n  m_[A-Za-z])", body, re.S)
        tids = [int(x) for x in re.findall(r"fileID:\s*(-?\d+)", tm.group(1))] if tm else []
        states[bid] = {
            "name": nm.group(1).strip(),
            "clip": clip_name,
            "speed": float(spd.group(1)) if spd else 1.0,
            "tids": tids,
        }

    transitions = []
    for bid, st in states.items():
        for tid in st["tids"]:
            cls, body = blocks.get(tid, (0, ""))
            if cls != 1101:
                continue
            dst = re.search(r"m_DstState:\s*\{fileID:\s*(-?\d+)", body)
            dst_name = states.get(int(dst.group(1)), {}).get("name", "?") if dst else "?"
            conds = []
            for c in re.finditer(r"m_ConditionMode:\s*(\d+)\n\s*m_ConditionEvent:\s*([^\n]+?)\s*\n\s*m_EventTreshold:\s*([-\d.eE]+)", body):
                conds.append(f"{c.group(2).strip()}({c.group(1)}:{c.group(3)})")
            has_exit = re.search(r"m_HasExitTime:\s*(\d+)", body)
            exit_t = re.search(r"m_ExitTime:\s*([-\d.eE]+)", body)
            transitions.append({
                "src": st["name"],
                "dst": dst_name,
                "conds": conds,
                "has_exit": bool(has_exit and has_exit.group(1) == "1"),
                "exit_time": float(exit_t.group(1)) if exit_t else 1.0,
            })

    return {
        "name": os.path.splitext(os.path.basename(ctrl_path))[0],
        "params": params,
        "states": list(states.values()),
        "transitions": transitions,
    }


def parse_anim_clip(assets_dir, clip_name, sprite_cache):
    p = os.path.join(assets_dir, "AnimationClip", clip_name + ".anim")
    if not os.path.exists(p):
        return None
    txt = open(p, encoding="utf-8", errors="ignore").read()
    stop_m = re.search(r"m_StopTime:\s*([-\d.eE]+)", txt)
    loop_m = re.search(r"m_LoopTime:\s*(\d)", txt)
    rate_m = re.search(r"m_SampleRate:\s*([-\d.eE]+)", txt)
    stop = float(stop_m.group(1)) if stop_m else 0.0
    loop = bool(loop_m and loop_m.group(1) == "1")
    rate = float(rate_m.group(1)) if rate_m else 24.0

    # Events
    events = []
    if "m_Events:" in txt:
        ev_blk = txt.split("m_Events:", 1)[1]
        for em in re.finditer(r"- time:\s*([-\d.eE]+)\n\s*functionName:\s*(\S+)(?:\n\s*data:[ \t]*([^\n]*))?", ev_blk):
            d = em.group(3).strip() if em.group(3) else ""
            events.append((float(em.group(1)), em.group(2), d))

    # Collider/Float curves
    curves = []
    if "m_FloatCurves:" in txt:
        fc = txt.split("m_FloatCurves:", 1)[1].split("m_PPtrCurves:", 1)[0]
        for blk in re.split(r"\n  - curve:", fc)[1:]:
            attr_m = re.search(r"attribute:[ \t]*(\S+)", blk)
            path_m = re.search(r"\n[ \t]*path:[ \t]*([^\n]*)", blk)
            cls_m = re.search(r"classID:[ \t]*(\d+)", blk)
            if not attr_m or not cls_m:
                continue
            attr = attr_m.group(1)
            path = path_m.group(1).strip() if path_m else ""
            cls = cls_m.group(1)
            if cls in ("58", "61") or attr in ("m_Enabled", "m_Offset.x", "m_Offset.y", "m_Radius", "m_Size.x", "m_Size.y"):
                keys = re.findall(r"time:\s*(\S+)\n\s*value:\s*(\S+)", blk)
                if keys:
                    curves.append((path or "<root>", f"cid={cls}:{attr}", [(float(t), float(v)) for t, v in keys]))

    if "m_PositionCurves:" in txt:
        pc = txt.split("m_PositionCurves:", 1)[1].split("m_ScaleCurves:", 1)[0]
        vec = r"\{x:\s*(\S+),\s*y:\s*(\S+),\s*z:\s*(\S+)\}"
        for blk in re.split(r"\n  - curve:", pc)[1:]:
            path_m = re.search(r"\n[ \t]*path:[ \t]*([^\n]*)", blk)
            path = path_m.group(1).strip() if path_m else ""
            keys = re.findall(rf"time:\s*(\S+)\n\s*value:\s*{vec}", blk)
            if keys:
                curves.append((path or "<root>", "localPosition", [(float(t), f"({x},{y})") for t, x, y, _ in keys]))

    # Sprites
    sprites = []
    for g in re.findall(r"guid:\s*([0-9a-fA-F]+)", txt):
        gl = g.lower()
        name = sprite_cache.get(gl)
        if name and (not sprites or sprites[-1] != name):
            sprites.append(name)

    return {
        "clip": clip_name,
        "stop": stop,
        "loop": loop,
        "fps": rate,
        "events": events,
        "curves": curves,
        "sprites": sprites,
    }


def summarize_sprites(sprites):
    if not sprites:
        return "ninguno"
    if len(sprites) <= 6:
        return f"{len(sprites)} cuadros: " + ", ".join(sprites)
    return f"{len(sprites)} cuadros: {sprites[0]} .. {sprites[-1]}"


def find_anim_hints(body):
    hints = set()
    for pat in (
        r'SetTrigger\("([^"]+)"\)',
        r'SetBool\("([^"]+)"',
        r'SetInteger\("([^"]+)"',
        r'Play\("([^"]+)"',
        r'WaitForAnimationTo\w+\([^,]+,\s*"([^"]+)"',
        r'WaitForAnimationTo\w+\("([^"]+)"',
    ):
        for m in re.findall(pat, body):
            hints.add(m)
    return hints


GENERIC_TRIGGERS = {"Continue", "OnDeath", "Dead", "Die"}


def match_states_for_action(action_name, anim_hints, controllers):
    tokens = {t.lower() for t in re.findall(r"[A-Za-z]+", action_name) if len(t) >= 3 and t.lower() not in ("start", "stop", "begin", "end")}
    specific_hints = {h for h in anim_hints if h not in GENERIC_TRIGGERS}
    matched = []
    for ctrl in controllers:
        hit_states = set()
        for tr in ctrl["transitions"]:
            cond_match = any(h in c for h in specific_hints for c in tr["conds"])
            state_match = tr["src"] in specific_hints or tr["dst"] in specific_hints
            if cond_match or state_match:
                hit_states.add(tr["src"])
                hit_states.add(tr["dst"])
        for st in ctrl["states"]:
            sn = st["name"]
            if sn in anim_hints:
                hit_states.add(sn)
            elif any(tok in sn.lower() for tok in tokens):
                hit_states.add(sn)
        if hit_states:
            trs = [tr for tr in ctrl["transitions"] if tr["src"] in hit_states and tr["dst"] in hit_states]
            sts = [st for st in ctrl["states"] if st["name"] in hit_states]
            matched.append((ctrl["name"], sts, trs))
    return matched


def action_group_key(method_name):
    # Agrupa foo / start_foo / foo_cr bajo una misma accion
    n = method_name
    if n.endswith("_cr"):
        n = n[:-3]
    for prefix in ("Start", "On", "Fire", "Spawn"):
        if n.startswith(prefix) and len(n) > len(prefix) + 2:
            # No colapsar si es muy generico
            pass
    return n.lower()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("level", help="Nombre/alias del jefe o nivel (ej. slime, shmup_tutorial, baroness, clown)")
    ap.add_argument("--assets", default=os.environ.get("ASSETS", DEFAULT_ASSETS))
    ap.add_argument("--prefix", help="Prefijo de scripts C# (ej. BaronessLevel)")
    ap.add_argument("--props", help="Clase dentro de LevelProperties.cs (ej. Baroness)")
    ap.add_argument("--ctrl", help="Prefijo de AnimatorController (ej. animator_level_baroness)")
    ap.add_argument("--out", help="Carpeta de salida (default: tools/specs/<level>)")
    ap.add_argument("--list", action="store_true", help="Solo lista las acciones detectadas sin escribir archivos")
    args = ap.parse_args()

    key = args.level.lower()
    if key in ALIASES:
        cs_prefix, prop_name, scene_pat, ctrl_prefix = ALIASES[key]
    else:
        camel = "".join(w.capitalize() for w in key.split("_"))
        cs_prefix = args.prefix or (camel + "Level")
        prop_name = args.props or camel
        scene_pat = "scene_level_" + key
        ctrl_prefix = args.ctrl or ("animator_level_" + key)

    if args.prefix:
        cs_prefix = args.prefix
    if args.props:
        prop_name = args.props
    if args.ctrl:
        ctrl_prefix = args.ctrl

    assets_dir = args.assets
    scripts_dir = os.path.join(assets_dir, "Scripts", "Assembly-CSharp")
    ctrl_dir = os.path.join(assets_dir, "AnimatorController")

    cs_files = sorted(glob.glob(os.path.join(scripts_dir, f"{cs_prefix}*.cs")))
    if not cs_files:
        print(f"No encontre scripts {cs_prefix}*.cs en {scripts_dir}", file=sys.stderr)
        sys.exit(1)

    sprite_cache = load_sprite_cache()
    clip_idx = load_clip_index(assets_dir)

    ctrl_files = sorted(glob.glob(os.path.join(ctrl_dir, f"{ctrl_prefix}*.controller")))
    controllers = [parse_controller(cf, clip_idx) for cf in ctrl_files]

    normal_props, prop_hints = extract_level_properties(assets_dir, prop_name)

    parsed_scripts = [parse_cs_methods(cf) for cf in cs_files]
    all_methods = []
    for cls_name, base_cls, fields, methods in parsed_scripts:
        for m in methods:
            all_methods.append(m)

    # Agrupar metodos en acciones (separando callbacks simples *Audio para no generar ruido)
    audio_callbacks = {}
    groups = {}
    order = []
    for m in all_methods:
        if m["name"] in BOILERPLATE_METHODS:
            continue
        sfx = re.findall(r'AudioManager\.(?:Play|PlayLoop|Stop)\w*\(\s*"([^"]+)"', m["body"])
        if m["name"].endswith("Audio") and m["body"].count("\n") <= 12 and sfx:
            audio_callbacks[m["name"]] = sfx
            continue
        gk = f"{m['class']}::{action_group_key(m['name'])}"
        if gk not in groups:
            groups[gk] = []
            order.append(gk)
        groups[gk].append(m)

    if args.list:
        print(f"Nivel '{key}': {len(cs_files)} scripts, {len(controllers)} controllers, {len(order)} acciones")
        for i, gk in enumerate(order, 1):
            ms = ", ".join(m["name"] for m in groups[gk])
            print(f"  {i:02d}. {gk} -> [{ms}]")
        return

    out_dir = args.out or os.path.join(SPECS_DIR, key)
    actions_dir = os.path.join(out_dir, "actions")
    os.makedirs(actions_dir, exist_ok=True)
    for old_f in glob.glob(os.path.join(actions_dir, "*.md")):
        os.remove(old_f)

    # 00_overview.md
    ov = [f"# {prop_name} (`{cs_prefix}*`) — Resumen General\n"]
    ov.append(f"- **Scripts ({len(cs_files)}):** " + ", ".join(os.path.basename(f) for f in cs_files))
    ov.append(f"- **Controllers ({len(controllers)}):** " + ", ".join(c["name"] for c in controllers))
    ov.append(f"- **Escena buscada:** `{scene_pat}.unity`\n")
    if normal_props:
        ov.append("## `LevelProperties` (Normal)\n```csharp")
        ov.append(normal_props)
        ov.append("```\n")
    if audio_callbacks:
        ov.append("## Callbacks de Audio (`AnimationEvents`)\n")
        for fn, keys in sorted(audio_callbacks.items()):
            ov.append(f"- `{fn}` -> " + ", ".join(f"`{k}`" for k in keys))
        ov.append("")
    ov.append("## Clases y Campos Serializados\n")
    for cls_name, base_cls, fields, _ in parsed_scripts:
        ov.append(f"### `{cls_name}` : `{base_cls}`")
        if fields:
            ov.append("```csharp\n" + "\n".join(fields[:40]) + "\n```")
    with open(os.path.join(out_dir, "00_overview.md"), "w", encoding="utf-8") as f:
        f.write("\n".join(ov) + "\n")

    index_lines = [
        f"# Indice de Acciones / Ataques — {prop_name}\n",
        f"Lee primero `00_overview.md` (propiedades y campos). Luego pasa a la IA **solo el archivo de la accion que vas a implementar**:\n",
        "| # | Archivo | Clase | Metodos C# | Audios | Estados Animator |",
        "|---|---|---|---|---|---|",
    ]

    clip_cache = {}
    for idx, gk in enumerate(order, 1):
        ms = groups[gk]
        cls_name = ms[0]["class"]
        base_name = gk.split("::", 1)[1]
        safe_cls = re.sub(rf"^{re.escape(cs_prefix)}", "", cls_name) or cls_name
        slug = re.sub(r"[^0-9A-Za-z_]+", "_", f"{safe_cls}_{base_name}").strip("_").lower()
        fname = f"{idx:02d}_{slug}.md"

        full_code = "\n\n".join(m["body"] for m in ms)
        audios = sorted(set(re.findall(r'AudioManager\.(?:Play|PlayLoop|Stop)\w*\(\s*"([^"]+)"', full_code)))
        anim_hints = find_anim_hints(full_code)
        matched_ctrls = match_states_for_action(base_name, anim_hints, controllers)

        # Propiedades referenciadas en esta accion
        used_props = []
        for pname in sorted(set(re.findall(r"CurrentState\.\w+\.(\w+)", full_code))):
            if pname in prop_hints:
                used_props.append(prop_hints[pname])

        md = [f"# Accion {idx:02d}: `{cls_name}.{ms[0]['name']}`\n"]
        md.append(f"- **Archivo C#:** `{ms[0]['file']}` (linea {ms[0]['line']}, base `{ms[0]['base']}`)")
        md.append(f"- **Metodos incluidos:** " + ", ".join(f"`{m['name']}`" for m in ms))
        if audios:
            md.append(f"- **AudioManager:** " + ", ".join(f"`{a}`" for a in audios))
        if anim_hints:
            md.append(f"- **Parametros/Clips referenciados en C#:** " + ", ".join(f"`{h}`" for h in sorted(anim_hints)))

        if used_props:
            md.append("\n## Propiedades `Normal` usadas\n```csharp\n" + "\n".join(used_props) + "\n```")

        md.append("\n## Codigo C# exacto\n```csharp\n" + full_code + "\n```")

        state_names_summary = []
        if matched_ctrls:
            md.append("\n## Animator, Colliders y Sprites")
            for cname, sts, trs in matched_ctrls:
                md.append(f"\n### Controller `{cname}`")
                for st in sts:
                    state_names_summary.append(st["name"])
                    clip_n = st["clip"]
                    info = None
                    if clip_n:
                        if clip_n not in clip_cache:
                            clip_cache[clip_n] = parse_anim_clip(assets_dir, clip_n, sprite_cache)
                        info = clip_cache[clip_n]
                    if info:
                        md.append(f"- **Estado `{st['name']}`** -> clip `{clip_n}` ({info['stop']:.4f}s, loop={info['loop']}, fps={info['fps']:g}, speed={st['speed']:g})")
                        if info["events"]:
                            evs = []
                            for t, fn, d in info["events"]:
                                sfx_note = f" -> sfx={audio_callbacks[fn]}" if fn in audio_callbacks else ""
                                evs.append(f"{t:.4f}s `{fn}`{f'({d})' if d else ''}{sfx_note}")
                            md.append("  - Eventos: " + ", ".join(evs))
                        for path, attr, keys in info["curves"]:
                            ks = " -> ".join(f"{t:.4f}s:{v}" for t, v in keys[:10])
                            if len(keys) > 10:
                                ks += f" .. (+{len(keys) - 10})"
                            md.append(f"  - Collider `{path}` `{attr}`: {ks}")
                        md.append(f"  - Sprites: {summarize_sprites(info['sprites'])}")
                    else:
                        md.append(f"- **Estado `{st['name']}`** -> clip `{clip_n}` (speed={st['speed']:g})")
                if trs:
                    md.append("- **Transiciones:**")
                    for tr in trs[:20]:
                        cond_s = " && ".join(tr["conds"]) if tr["conds"] else "(sin condicion)"
                        ex_s = f"exit={tr['exit_time']:.4f}" if tr["has_exit"] else "inmediata"
                        md.append(f"  - `{tr['src']}` -> `{tr['dst']}` [{ex_s}] si {cond_s}")

        with open(os.path.join(actions_dir, fname), "w", encoding="utf-8") as f:
            f.write("\n".join(md) + "\n")

        m_list = ", ".join(m["name"] for m in ms)
        a_list = ", ".join(audios[:3]) + ("..." if len(audios) > 3 else "")
        s_list = ", ".join(state_names_summary[:4]) + ("..." if len(state_names_summary) > 4 else "")
        index_lines.append(f"| {idx:02d} | [actions/{fname}](actions/{fname}) | `{safe_cls}` | `{m_list}` | {a_list or '-'} | {s_list or '-'} |")

    with open(os.path.join(out_dir, "INDEX.md"), "w", encoding="utf-8") as f:
        f.write("\n".join(index_lines) + "\n")

    print(f"Generado {out_dir}: 00_overview.md, INDEX.md y {len(order)} acciones en actions/")


if __name__ == "__main__":
    main()
