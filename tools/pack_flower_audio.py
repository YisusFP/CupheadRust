"""Convierte los AudioClip de Cagney Carnation a assets/audio/flw_<clave>_NN.wav (22050 Hz, estereo, 16 bit)
y genera shared/flower_sfx_table.h. El bit k de FlowerView.sfx indexa ONESHOTS (bits 0..22 = EV_* de
anim_man_gen.rs; bit 24 = SFXF_EXPLODE de shots.rs, que cae en la ranura 24). Bucles: LOOPS.
Uso: UNITY_ASSETS=<ExportedProject/Assets> OUT=<assets/audio> HDR=<flower_sfx_table.h> python3 pack_flower_audio.py"""
import os, subprocess
CLIPS = os.path.join(os.environ["UNITY_ASSETS"], "AudioClip")
OUT, HDR = os.environ["OUT"], os.environ["HDR"]
N = 25
# bit -> (clave, [clips], volumen)
ONE = {
    1: ("intro_yell", ["sfx_flower_intro_yell"], 1.0),
    2: ("laser_start", ["sfx_flower_top_laser_attack_start"], 1.0),
    5: ("laser_end", ["sfx_flower_top_laser_attack_end"], 1.0),
    7: ("pod_start", ["sfx_flower_pot_hands_start"], 1.0),
    8: ("pod_open", ["sfx_flower_pot_hands_open"], 1.0),
    11: ("pod_end", ["sfx_flower_pot_hands_end"], 1.0),
    13: ("gat_start", ["sfx_flower_gattling_start"], 1.0),
    15: ("gat_end", ["sfx_flower_gattling_end"], 1.0),
    16: ("transition", ["sfx_flower_man_phaseOneTwo_transition"], 1.0),
    17: ("vinegrow", ["sfx_flower_intro_vinegrow"], 1.0),
    19: ("spit_start", ["sfx_flower_spit_start"], 1.0),
    20: ("spit_shot", ["sfx_flower_phase2_spit_projectile"], 1.0),
    24: ("cloud_poof", ["sfx_flower_bullet_seed_poof"], 1.0),
}
LOOPS = [("laser_hold", ["sfx_flower_top_laser_attack_hold_loop"], 1.0),
         ("gat_loop", ["sfx_flower_gattling_loop"], 1.0)]
def conv(key, stems):
    for i, s in enumerate(stems, 1):
        subprocess.run(["ffmpeg", "-y", "-loglevel", "error", "-i", os.path.join(CLIPS, s + ".ogg"), "-ar", "22050", "-ac", "2",
                        "-c:a", "pcm_s16le", os.path.join(OUT, "flw_%s_%02d.wav" % (key, i))], check=True)
rows = []
for k in range(N):
    if k in ONE:
        key, stems, vol = ONE[k]; conv(key, stems); rows.append('    {"%s", %d, %.2ff},' % (key, len(stems), vol))
    else:
        rows.append('    {"", 0, 0.0f},')
lrows = []
for key, stems, vol in LOOPS:
    conv(key, stems); lrows.append('    {"%s", %d, %.2ff},' % (key, len(stems), vol))
open(HDR, "w").write("#pragma once\n// Generado por tools/pack_flower_audio.py\nstruct FlowerSfxDef { const char *name; int count; float vol; };\n"
  "static const FlowerSfxDef FLOWER_ONESHOTS[%d] = {\n%s\n};\nstatic const FlowerSfxDef FLOWER_LOOPS[%d] = {\n%s\n};\n" % (N, "\n".join(rows), len(LOOPS), "\n".join(lrows)))
print("ok")
