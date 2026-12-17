"""Volcado de depuracion: frames, fps, loop y eventos de los clips del nivel Slime."""
import os
import re
import glob

UNITY_ASSETS = r"G:\Codex_Projects\2026-10-05\que\work\cuphead-unity-pruebas\Assets"
SPRITE_DIR = os.path.join(UNITY_ASSETS, "Sprite")
CLIP_DIR = os.path.join(UNITY_ASSETS, "AnimationClip")
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "slime_anims.txt")


def build_sprite_guid_map(keyword="slime"):
    """El directorio Sprite tiene ~173k metadatos; solo se leen los del nivel."""
    guid_to_name = {}
    for meta in glob.glob(os.path.join(SPRITE_DIR, "*.asset.meta")):
        base = os.path.basename(meta)
        if keyword not in base:
            continue
        with open(meta, "r", encoding="utf-8", errors="ignore") as f:
            head = f.read(400)
        m = re.search(r"guid:\s*([0-9a-fA-F]+)", head)
        if m:
            guid_to_name[m.group(1)] = base[:-10]
    return guid_to_name


def main():
    guid_map = build_sprite_guid_map()
    lines = []
    for path in sorted(glob.glob(os.path.join(CLIP_DIR, "*slime*.anim"))):
        with open(path, "r", encoding="utf-8", errors="ignore") as f:
            txt = f.read()
        name = re.search(r"m_Name:\s*(\S+)", txt).group(1)
        sample = re.search(r"m_SampleRate:\s*([\d.]+)", txt)
        stop = re.search(r"m_StopTime:\s*([\d.]+)", txt)
        loop = re.search(r"m_LoopTime:\s*(\d+)", txt)
        pptr = re.search(r"m_PPtrCurves:\n(.*?)\n  m_SampleRate", txt, re.S)
        frames = []
        if pptr:
            for m in re.finditer(r"time:\s*([-\d.eE]+)\n\s*value:\s*\{fileID:\s*(-?\d+), guid:\s*([0-9a-fA-F]+)", pptr.group(1)):
                t = float(m.group(1))
                fid = int(m.group(2))
                guid = m.group(3)
                sname = guid_map.get(guid, f"<unknown:{guid[:8]}>") if int(guid, 16) != 0 else "<null>"
                if fid == 0:
                    sname = "<null>"
                frames.append(f"{t:.5f}:{sname}")
        events = re.findall(r"functionName:\s*(\S+)", txt)
        lines.append(f"{name}")
        lines.append(f"  sample={sample.group(1) if sample else '?'} stop={stop.group(1) if stop else '?'} loop={loop.group(1) if loop else '?'}")
        lines.append("  " + " ".join(frames))
        if events:
            lines.append("  events: " + ", ".join(events))
        lines.append("")
    with open(OUT, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))
    print(f"Wrote {OUT}")


if __name__ == "__main__":
    main()
