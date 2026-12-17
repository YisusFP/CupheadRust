"""Volcado de transiciones de un AnimatorController de Unity (para replicar estados)."""
import os
import re
import sys

UNITY_ASSETS = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets"


def parse(path):
    with open(path, "r", encoding="utf-8", errors="ignore") as f:
        txt = f.read()
    blocks = {}
    for m in re.finditer(r"--- !u!(\d+) &(-?\d+)[^\n]*\n(.*?)(?=\n--- !u!|\Z)", txt, re.S):
        blocks[int(m.group(2))] = (int(m.group(1)), m.group(3))
    states = {}
    for bid, (cls, body) in blocks.items():
        if cls != 1102:  # AnimatorState
            continue
        nm = re.search(r"m_Name:\s*(.+)", body)
        if not nm:
            continue
        tl = []
        tm = re.search(r"m_Transitions:(.*?)(?=\n  m_[A-Za-z])", body, re.S)
        tl = [int(x) for x in re.findall(r"fileID:\s*(-?\d+)", tm.group(1))] if tm else []
        states[bid] = {"name": nm.group(1).strip(), "trans": tl}
    out = []
    for bid, st in states.items():
        for tid in st["trans"]:
            cls, body = blocks.get(tid, (0, ""))
            if cls != 1101:  # AnimatorStateTransition
                continue
            dest = re.search(r"m_DstState:\s*\{fileID:\s*(-?\d+)", body)
            dest_name = states.get(int(dest.group(1)), {}).get("name", "?") if dest else "<exit>"
            has_exit = re.search(r"m_HasExitTime:\s*(\d+)", body)
            exit_time = re.search(r"m_ExitTime:\s*([\d.]+)", body)
            conds = re.findall(r"m_ConditionMode:\s*(\d+)\n\s*m_ConditionEvent:\s*(\S+)\n\s*m_EventTreshold:\s*([-\d.]+)", body)
            cinfo = ", ".join(("If " if c[0] == "1" else "IfNot ") + c[1] for c in conds) if conds else "-"
            out.append(f"{st['name']:22s} -> {dest_name:22s} exitTime={has_exit.group(1) if has_exit else '?'} "
                       f"at={exit_time.group(1) if exit_time else '?'} cond=[{cinfo}]")
    return sorted(out)


if __name__ == "__main__":
    for path in sys.argv[1:]:
        print("=== " + os.path.basename(path))
        for line in parse(path):
            print("  " + line)
