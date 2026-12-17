"""Recorta un tramo de un archivo *_av.jsonl de GoldenMasterMod para auditar 1 ataque concreto.

Muestra solo los cuadros donde cambian los sprites (`sp`), los colliders (`bx`) o hay `sfx`.

Uso:
  python tools/slice_av_attack.py <traza_av.jsonl> --from 900 --to 1100 [--filter Taurus]
"""
import argparse
import json


def fmt_bx(item):
    return f"{item['o']}[{item['t']},{item.get('tag','')}]={item['b']}"


def fmt_sp(item):
    return f"{item['o']}:{item['s']}(fx={item.get('fx',0)},b={item['b']})"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("jsonl", help="Ruta al *_av.jsonl")
    ap.add_argument("--from", dest="f_from", type=int, required=True)
    ap.add_argument("--to", dest="f_to", type=int, required=True)
    ap.add_argument("--filter", default="", help="Subcadena opcional para filtrar objetos (ej. Slime, Taurus)")
    args = ap.parse_args()

    flt = args.filter.lower()
    prev_bx = None
    prev_sp = None

    with open(args.jsonl, encoding="utf-8") as fh:
        for line in fh:
            row = json.loads(line)
            f = row.get("f", -1)
            if f < args.f_from or f > args.f_to:
                continue
            bx = [x for x in row.get("bx", []) if not flt or flt in x["o"].lower()] if "bx" in row else None
            sp = [x for x in row.get("sp", []) if not flt or flt in x["o"].lower()] if "sp" in row else None
            sfx = row.get("sfx")

            parts = []
            if sfx:
                parts.append("SFX=" + ", ".join(sfx))
            if bx is not None and bx != prev_bx:
                parts.append("BX: " + " | ".join(fmt_bx(x) for x in bx))
                prev_bx = bx
            if sp is not None and sp != prev_sp:
                parts.append("SP: " + " | ".join(fmt_sp(x) for x in sp))
                prev_sp = sp
            if parts:
                print(f"f{f}: " + " ; ".join(parts))


if __name__ == "__main__":
    main()
