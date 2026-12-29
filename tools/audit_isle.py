"""Auditoría de solo lectura sobre el replay asistido. Ver MAPA.md."""
import argparse
import csv
import json
import os
import re
import subprocess
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TRACES = ROOT / "core/src/tests/traces"
LIMITS = Path(__file__).with_suffix(".csv")
TEST = "tests::golden_master::replay_golden_master_traces"
ACTORS = ("Slime/Sprite", "BigSlime/Sprite", "Tombstone/Sprite")
# IDs de render_veggies.cpp. Se compara el clip lógico, no el sprite de cada cel.
VEG = [
    {0:"potato_idle", 1:"potato_shoot", 5:"potato_death"},
    {0:"onion_in_idle", 3:"onion_in_idle", 4:"onion_in", 6:"onion_sad_start",
     1:"onion_sad_cry_attack", 2:"onion_sad_cry_break", 5:"onion_die", 7:"onion_bashful"},
    {0:"carrot_idle", 3:"carrot_attack_start", 1:"carrot_attack_idle",
     6:"carrot_attack_end", 4:"carrot_in", 5:"carrot_death"},
]


def slime_atlas():
    # El mismo ID puede contener familias distintas. SLIME_IDLE, por ejemplo,
    # usa sprites slime_intro. Leer las tablas que usa draw_slime_anim.
    text = (ROOT / "shared/slime_atlas.h").read_text(encoding="utf-8")
    defs, sprites = re.split(r"\w+(?: const)? SpriteFrame SLIME_FRAMES\[", text)
    clips = re.findall(r"\{\s*(\d+),\s*(\d+),\s*([\d.]+)f,\s*(true|false)\s*\}", defs)
    names = re.findall(r"\},?\s*// (\w+)", sprites.split("};", 1)[0])
    if not clips or any(int(i)+int(n)>len(names) for i,n,_,_ in clips):
        raise ValueError("Formato de slime_atlas.h desconocido")
    return [(names[int(i):int(i)+int(n)], float(fps), loop=="true") for i,n,fps,loop in clips]


def slime_family(phase, sprite):
    base = re.sub(r"^(?:lg_)?slime_(?:tomb_)?", "", sprite)
    base = re.sub(r"_\d+[a-z]?$", "", base)
    if "punch" in base:
        base = "punch"
    elif base in ("lt_move", "rt_move"):
        base = "move"
    elif base in ("lt_trans", "rt_trans", "trans"):
        base = "turn"
    elif base == "up_down_trans":
        base = "apex"
    return f"{phase}/{base.removesuffix('_turn')}"


def slime_samples(path):
    for line in path.open(encoding="utf-8-sig"):
        row = json.loads(line)
        objects = {o["o"]: o["s"] for o in row.get("sp", [])}
        # Los actores de fases futuras ya están en la escena, fuera de cámara.
        for phase, actor in enumerate(ACTORS):
            if actor not in objects:
                continue
            sprite = objects[actor]
            yield row["f"], slime_family(phase, sprite), sprite
            break


def veg_family(clip):
    if clip.startswith("onion_sad_"):
        return "onion_cry"
    return {"potato_leave":"potato_death", "onion_in":"onion_intro", "onion_in_idle":"onion_idle",
            "onion_die":"onion_death", "onion_death_leave":"onion_death",
            "onion_bashful_leave":"onion_bashful"}.get(clip, clip)


def veg_sprites(path):
    for line in path.open(encoding="utf-8-sig"):
        row = json.loads(line)
        for obj in row.get("sp", []):
            if obj["o"] in ("Veggies_Potato","Veggies_Onion","Veggies_Carrot"):
                sprite = obj["s"]
                family = re.sub(r"_\d+$", "", sprite.removeprefix("veggie_"))
                yield row["f"], veg_family(family), sprite


def veg_samples(path):
    for r in csv.reader(path.open(encoding="utf-8-sig")):
        if len(r) >= 9 and r[1] == "A" and r[2] in ("Veggies_Potato","Veggies_Onion","Veggies_Carrot"):
            yield int(r[0]), r[8].removeprefix("anim_level_veggies_"), r[8]


def write(out, name, columns, rows):
    with (out / name).open("w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(columns.split())
        w.writerows(rows)


def compare_boss(name, frames, atlas, events):
    slime = name.startswith("trace_slime_")
    ref = TRACES / (Path(name).stem + ("_av.jsonl" if slime else "_boss.csv"))
    if not ref.exists():
        ref = TRACES / (Path(name).stem + "_av.jsonl")
    if not ref.exists():
        return None
    sampled = ref.suffix == ".jsonl"
    samples = slime_samples(ref) if slime else veg_sprites(ref) if sampled else veg_samples(ref)
    previous = None
    count = hits = changes = aligned = 0
    for frame, expected, raw in samples:
        if frame not in frames:
            raise ValueError(f"{name} f{frame}: falta el cuadro en Rust")
        phase, anim, time = frames[frame]
        if slime:
            names, fps, loop = atlas[anim]
            step = max(0, int(time * fps))
            sprite = names[step % len(names) if loop else min(step, len(names)-1)]
            actual = slime_family(phase, sprite)
        else:
            actual = VEG[phase].get(anim, f"?{phase}/{anim}") if phase < len(VEG) else f"?{phase}/{anim}"
            # render_veggies.cpp oculta la cebolla y mantiene solo la tierra.
            if not sampled and phase == 1 and anim == 5 and time >= 2.583:
                actual = "onion_die_dirt"
            if sampled:
                actual = veg_family(actual)
        count += 1
        hits += actual == expected
        pair = expected, actual
        if previous and previous[0] != expected:
            changes += 1
            aligned += actual == expected and previous[1] == previous[0]
        if pair != previous:
            events.append((name, frame, expected, actual, raw, phase, anim, int(actual == expected)))
        previous = pair
    if not count:
        raise ValueError(f"{ref}: sin muestras")
    return name, "sprite" if sampled else "clip", hits, count, aligned, changes


def run(out):
    out.mkdir(parents=True, exist_ok=True)
    log = out / "replay.log"
    with log.open("wb") as f:
        code = subprocess.call(["cargo","test","--offline","--release","--lib",TEST,
                                "--","--exact","--nocapture"], cwd=ROOT/"core",
                               env=dict(os.environ, CUPHEAD_AUDIT="1"), stdout=f, stderr=subprocess.STDOUT)
    if code:
        raise SystemExit(f"Falló el replay. Consulta {log}")
    frames, shots, misses = defaultdict(dict), {}, []
    totals = Counter()
    for line in log.open(encoding="utf-8", errors="replace"):
        if line.startswith("GM_BOSS "):
            _, name, frame, phase, anim, time = line.split()
            frames[name][int(frame)] = int(phase), int(anim), float(time)
        elif line.startswith("GM_SHOT "):
            _, name, frame, kind, reason, x, y = line.split()
            misses.append((name,frame,kind,reason,x,y))
            totals[name,kind] += 1
        elif line.strip().startswith("auditoria trace_"):
            _, name, kind, ratio, missing, offset, reused, *_ = line.split()
            hits, count = map(int, ratio.split("=")[1].split("/"))
            shots[name,kind] = hits, count, *(int(v.split("=")[1]) for v in (missing,offset,reused))
    if not shots or not frames:
        raise SystemExit("No se ejecutó la auditoría o faltan las capturas")
    for key, (hits, count, *errors) in shots.items():
        if totals[key] != count-hits or sum(errors) != count-hits:
            raise ValueError(f"{key}: detalle de proyectiles incompleto")
    atlas = slime_atlas()
    events, bosses, skipped = [], {}, []
    for name in sorted(frames):
        row = compare_boss(name,frames[name],atlas,events)
        if row:
            bosses[name] = row[1:]
        else:
            skipped.append(name)
    header = "traza fuente iguales muestras cambios_alineados cambios_steam"
    write(out,"jefes.csv",header,((k,*v) for k,v in bosses.items()))
    write(out,"cambios.csv","traza cuadro steam rust original fase id coincide",events)
    write(out,"proyectiles.csv","traza tipo unicos total ausentes desplazados reutilizados",
          ((*k,*v) for k,v in sorted(shots.items())))
    write(out,"desvios.csv","traza cuadro tipo motivo x_steam y_steam",misses)
    print(len(bosses),"capturas de jefes con referencia,",len(shots),"grupos de proyectiles. Sin referencia:",skipped)
    problems = []
    for name, source, *values in list(csv.reader(LIMITS.open(encoding="utf-8")))[1:]:
        hits, count, aligned, changes = map(int,values)
        kind,a,b,c,d = bosses.get(name,("",-1,-1,-1,-1))
        if kind != source or a<hits or b!=count or c<aligned or d!=changes:
            problems.append(name)
    protected = set(re.findall(r'\("(trace_\w+.csv)", "(\w+)", \d+, \d+\)',
                    (ROOT/"core/src/tests/golden_shots_live.rs").read_text(encoding="utf-8")))
    if not protected or protected-shots.keys() or problems:
        raise SystemExit(f"Revisar jefes {problems}, proyectiles ausentes {protected-shots.keys()}")


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("output", type=Path)
    run(cli.parse_args().output.resolve())
