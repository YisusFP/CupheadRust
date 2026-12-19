"""Export combat windows and replay checks from a CupheadLive session.

python tools/psp_export_replays.py path/to/session.log out.csv
Expects session.csv and detalle/session.csv next to the log.
"""
import argparse
import csv
from pathlib import Path


def rows(path):
    with path.open(encoding="utf-8-sig", newline="") as stream:
        return list(csv.DictReader(stream))


def export(log, output):
    samples = rows(log.with_suffix(".csv"))
    events = rows(log.parent / "detalle" / log.with_suffix(".csv").name)
    lines = log.read_text(errors="replace").splitlines()
    if any(s.startswith(("CHT,DIVERGED,", "CHT,INTERRUPTED,")) for s in lines):
        raise ValueError("Sesión con repeticiones incompletas")
    signatures = [line.split(",")[2:] for line in lines if line.startswith("CHT,MATCH,")]
    plays = [line.split(",")[2:4] for line in lines if line.startswith("CHT,PLAY,")]
    if plays != [row[:2] for row in signatures]:
        raise ValueError("Los inicios y las firmas no coinciden")
    attempts = {}
    if not events:
        raise ValueError("Sin registros de detalle")
    for row in samples:
        if row["escena"] in ("10", "23"):
            attempts.setdefault(row["intento"], []).append(row)
    if not attempts or len(attempts) != len(signatures):
        raise ValueError("Se requiere una sesión completa con un MATCH por intento")
    data = []
    for (attempt, group), (choice, seed, ticks, signature) in zip(attempts.items(), signatures):
        clocks = {int(r["mhz"]) for r in group}
        levels = {r["nivel"] for r in group}
        if len(clocks) != 1 or len(levels) != 1:
            raise ValueError(f"Frecuencia o nivel variable en intento {attempt}")
        begin = int(group[0]["reloj_us"]) - int(group[0]["intervalo_us"])
        end = int(group[-1]["reloj_us"])
        if end <= begin:
            raise ValueError("Reloj discontinuo")
        slow = [r for r in events if r["attempt"] == attempt and r["kind"] == "slow"
                and begin <= int(r["start_us"]) + int(r["max_us"])/2 < end]
        duration = sum(int(r["intervalo_us"]) for r in group) / 1e6
        frames = sum(int(r["cuadros"]) for r in group)
        low = sum(int(r["intervalo_us"]) for r in group
                  if int(r["cuadros"])*1000000 < 60*int(r["intervalo_us"])) / 1e6
        stalls = sum(int(r["max_us"]) > 50000 for r in slow)
        data.append(dict(session=log.stem, attempt=attempt, choice=choice, level=levels.pop(),
                         seed=seed, ticks=ticks, signature=signature, cpu_mhz=clocks.pop(),
                         frames=frames, seconds=round(duration, 4), fps=round(frames/duration, 2),
                         below60_s=round(low, 2), over50ms=stalls,
                         over50ms_per_min=round(60*stalls/duration, 2),
                         peak_ms=round(max(int(r["max_us"]) for r in group)/1000, 2),
                         misses=sum(int(r["fallos_cache"]) for r in group),
                         errors=sum(int(r["errores"]) for r in group),
                         overwritten=sum(int(r["overwritten"]) for r in slow)))
    with output.open("x", encoding="utf8", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=list(data[0]), lineterminator="\n")
        writer.writeheader()
        writer.writerows(data)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    export(args.log, args.output)
