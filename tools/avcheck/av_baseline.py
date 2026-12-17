"""Lineas base del verificador A/V para build_avcheck.bat (en Windows no hay awk). Hace lo mismo que el bloque
awk de build_avcheck.sh: lee el bloque "Resumen" del log de avcheck, escribe los conteos por categoria y los
compara contra <traza>_avcheck_baseline.txt (o la reescribe).

Uso: python av_baseline.py run|baseline <log> <counts> <baseline> <nombre>
Sale con 1 si alguna categoria empeora (solo en `run`).
"""
import os
import sys


def counts_of(log):
    """'  BX falta   16 grupos   288  (primero: 288)' -> {'BX falta': 288}"""
    out, inside = {}, False
    for line in open(log, encoding="utf-8", errors="ignore"):
        if line.startswith("Resumen"):
            inside = True
            continue
        if not inside:
            continue
        if not line.strip():
            break
        w = line.split()
        if "grupos" in w:
            g = w.index("grupos")
            out[" ".join(w[: g - 1])] = int(w[g + 1])
    return out


def read_counts(path):
    out = {}
    for line in open(path, encoding="utf-8"):
        if "\t" in line:
            k, v = line.rstrip("\n").split("\t")
            out[k] = int(v)
    return out


def write_counts(path, c):
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        for k, v in c.items():
            f.write(f"{k}\t{v}\n")


def main():
    mode, log, counts, base, name = sys.argv[1:6]
    cur = counts_of(log)
    write_counts(counts, cur)
    total = sum(cur.values())
    if mode == "baseline" or not os.path.exists(base):
        write_counts(base, cur)
        print(f"{name}: linea base escrita ({total} divergencias)")
        return 0
    old = read_counts(base)
    bad = False
    for k, v in cur.items():
        if v > old.get(k, 0):
            print(f"  EMPEORA {k}: {old.get(k, 0)} -> {v}")
            bad = True
    if bad:
        print(f"{name}: REGRESION (reporte: {os.path.join(os.path.dirname(counts), name + '_avcheck.txt')})")
        return 1
    print(f"{name}: OK ({total} divergencias, linea base {sum(old.values())})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
