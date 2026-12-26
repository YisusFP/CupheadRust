"""Voces de la tetera en un solo WAV: en la PSP abrir 28 archivos sueltos costaba unos 3 s de carga.

  python3 tools/pack_house_voices.py <carpeta AudioClip de Unity>

Escribe assets/audio/sfx_ek_voices.wav, los efectos de la pocion y de la voz del caliz, y shared/house_voices.h.
"""
import subprocess
import sys
import wave
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
RATE = 22050
# En el orden de HOUSE_VOICE_* (ek_mckellen, ek_mckellen2, ek_laugh, ...), como en AudioManager.
GROUPS = [("McKellen", [1, 2, 3]), ("McKellen", [4, 5, 6]), ("Laugh", [1, 2]), ("Laugh", [3, 4]),
          ("ExcitedBurst", [1, 2, 3, 4, 5, 6, 7, 8]), ("ExcitedBurst", [9, 10, 11, 12, 13, 15, 17])]
LOOSE = [("sfx_genie_puppet_hand_enter", "sfx_potion_poof", 1.2), ("sfx_frogs_ball_platform_ball_launch_04", "sfx_potion_reveal", 1),
         ("sfx_anim_player_powerup_01", "sfx_player_powerup", 1), ("sfx_level_platform_pole_guy_death_03", "sfx_maus_lid_pop", 1)]
# Una distinta por pagina del dialogo del caliz.
SPEECH = [f"sfx_level_mausoluem_queen_ghost_speech_{i:02d}" for i in (1, 2, 5, 6, 7, 8)]


def read(path, pitch=1.0):
    pcm = subprocess.run(["ffmpeg", "-v", "error", "-i", str(path), "-ac", "2", "-af",
                          f"aresample=44100,asetrate={round(44100 * pitch)},aresample={RATE}", "-f", "s16le", "-"],
                         check=True, capture_output=True).stdout
    a = np.frombuffer(pcm, "<i2").reshape(-1, 2)
    loud = np.flatnonzero(np.abs(a).max(axis=1) > 130)
    return a[:min(len(a), loud[-1] + RATE // 20)]


def write(name, pcm):
    with wave.open(str(ROOT / f"assets/audio/{name}.wav"), "wb") as f:
        f.setparams((2, 2, RATE, 0, "NONE", ""))
        f.writeframes(pcm.astype("<i2").tobytes())


def main():
    src = Path(sys.argv[1])
    (ROOT / "assets/audio").mkdir(parents=True, exist_ok=True)
    groups, names = [], []
    for name, ids in GROUPS:
        groups.append((len(names), len(ids)))
        names += [f"sfx_EK_{name}_{i:03d}" for i in ids]

    def reel(target, sources):
        clips = [read(src / f"{n}.ogg") for n in sources]
        write(target, np.concatenate(clips))
        return [(sum(map(len, clips[:k])), len(c)) for k, c in enumerate(clips)]
    rows, speech = reel("sfx_ek_voices", names), reel("sfx_maus_speech", SPEECH)
    for source, name, pitch in LOOSE:
        write(name, read(src / f"{source}.ogg", pitch))
    out = ["#pragma once", "// Generado por tools/pack_house_voices.py: tramos de sfx_ek_voices.wav en muestras.", "#include <cstdint>", "",
           f"static const int HOUSE_VOICE_CLIPS = {len(rows)};",
           f"static const uint32_t HOUSE_VOICE_SPAN[{len(rows)}][2] = {{"]
    out += [f"    {{{a}, {n}}}," for a, n in rows]
    out += ["};", "// Primera y cuantas, por grupo HOUSE_VOICE_*.", f"static const uint8_t HOUSE_VOICE_GROUP[{len(GROUPS)}][2] = {{"
            + ", ".join(f"{{{a}, {n}}}" for a, n in groups) + "};", "", "// sfx_maus_speech.wav",
            f"static const uint32_t CHALICE_SPEECH_SPAN[{len(speech)}][2] = {{" + ", ".join(f"{{{a}, {n}}}" for a, n in speech) + "};", ""]
    (ROOT / "shared/house_voices.h").write_text("\n".join(out))
    print(f"{len(rows)} voces de la tetera y {len(speech)} del caliz")


if __name__ == "__main__":
    main()
