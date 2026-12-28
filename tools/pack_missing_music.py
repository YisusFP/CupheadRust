"""Extrae las musicas faltantes de Run & Gun y la del cuarteto barbershop a assets/audio/*.wav (22050 Hz estereo PCM16).

    python tools/pack_missing_music.py [--assets <export de Unity>/Assets]

Bundles de StreamingAssets/AssetBundles:
  - music_mus_funhousefrazzles -> assets/audio/bgm_funhouse.wav
  - music_mus_perilouspiers    -> assets/audio/bgm_harbour.wav
  - music_mus_barbershop       -> assets/audio/bgm_barbershop.wav
"""
import argparse
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TRACKS = [
    ("music_mus_funhousefrazzles", "bgm_funhouse.wav"),
    ("music_mus_perilouspiers", "bgm_harbour.wav"),
    ("music_mus_barbershop", "bgm_barbershop.wav"),
    ("music_mus_inkwellisleone_piano", "bgm_world1_piano.wav"),
    ("music_mus_inkwellisletwo_piano", "bgm_world2_piano.wav"),
    ("music_mus_inkwellislethree_piano", "bgm_world3_piano.wav"),
    ("music_mus_elderkettle_piano", "bgm_house_piano.wav"),
]


def unity_assets():
    out = subprocess.run(["git", "config", "--get", "cuphead.unityRoot"], cwd=ROOT, capture_output=True, text=True).stdout
    return Path(out.strip()) / "Assets"


def convert(src, dst):
    subprocess.run(
        ["ffmpeg", "-v", "error", "-y", "-i", str(src), "-ar", "22050", "-ac", "2", "-c:a", "pcm_s16le",
         "-map_metadata", "-1", "-fflags", "+bitexact", str(dst)],
        check=True,
    )


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--assets", type=Path)
    args = ap.parse_args()
    assets = args.assets or unity_assets()
    out_dir = ROOT / "assets" / "audio"
    out_dir.mkdir(parents=True, exist_ok=True)

    import UnityPy

    for bundle_name, out_name in TRACKS:
        bundle_path = assets / "StreamingAssets" / "AssetBundles" / bundle_name
        clip = next(o.read() for o in UnityPy.load(str(bundle_path)).objects if o.type.name == "AudioClip")
        with tempfile.TemporaryDirectory() as tmp:
            raw = Path(tmp) / "music.wav"
            raw.write_bytes(next(iter(clip.samples.values())))
            dst = out_dir / out_name
            convert(raw, dst)
            print(f"{out_name}: {dst.stat().st_size} bytes")


if __name__ == "__main__":
    main()
