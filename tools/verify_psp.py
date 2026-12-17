"""Comprueba un build de PSP frente al manifiesto de distribución sin modificarlo."""
from pathlib import Path
import argparse
import hashlib
import sys
import wave
import struct

ROOT = Path(__file__).resolve().parents[1]


def check_audio(path):
    # Both music and effects in platforms/psp/audio.cpp require this PCM format.
    try:
        with wave.open(str(path), "rb") as wav:
            if (wav.getnchannels(), wav.getframerate(), wav.getsampwidth()) != (2, 22050, 2):
                return "se requiere PCM de 16 bits, 22050 Hz, estereo"
            if not wav.getnframes():
                return "sin muestras"
            wav.setpos(wav.getnframes() - 1)
            if len(wav.readframes(1)) != 4:
                return "datos truncados"
    except (wave.Error, EOFError, struct.error, OSError) as exc:
        return f"WAV ilegible ({type(exc).__name__})"
    return None


def verify(folder, manifest):
    expected = {}
    folder = folder.resolve()
    for line in manifest.read_text(encoding="utf-8-sig").splitlines():
        digest, name = line.split("  ", 1)
        path = (folder / name).resolve()
        if not path.is_relative_to(folder) or path in expected:
            raise ValueError(f"Ruta fuera de la carpeta o duplicada: {name}")
        expected[path] = digest.lower()
    if folder / "EBOOT.PBP" not in expected:
        raise ValueError("Falta EBOOT.PBP en el manifiesto")
    errors = []
    audio_count = 0
    for path, digest in expected.items():
        if not path.is_file():
            errors.append(f"Falta {path}")
            continue
        if path.suffix.lower() == ".wav":
            audio_count += 1
            problem = check_audio(path)
            if problem:
                errors.append(f"{path}: {problem}")
        sha = hashlib.sha256()
        with path.open("rb") as stream:
            for block in iter(lambda: stream.read(1024 * 1024), b""):
                sha.update(block)
        if sha.hexdigest() != digest:
            errors.append(f"SHA-256 distinto en {path}")
    for path in (folder / "assets").rglob("*"):
        if path.is_file() and path.resolve() not in expected:
            errors.append(f"Archivo extra en assets: {path}")
    for error in errors:
        print(error)
    print(f"{len(expected)} entradas, {audio_count} WAV revisados, {len(errors)} diferencias")
    return int(bool(errors))


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--folder", type=Path, default=ROOT / "builds/psp")
    cli.add_argument("--manifest", type=Path, default=ROOT / "installer/manifests/isla1-r14-sha256.txt")
    args = cli.parse_args()
    try:
        sys.exit(verify(args.folder, args.manifest))
    except (OSError, ValueError) as exc:
        sys.exit(f"No se pudo verificar el paquete PSP: {exc}")
