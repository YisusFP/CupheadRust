"""Audio de Hilda Berg y del avion: convierte los AudioClip de cada key del AudioManager a
assets/audio/blp_<clave>_NN.wav (22050 Hz, estereo, 16 bit) y genera shared/blimp_sfx_table.h.

Las keys, sus tomas y el volumen de cada AudioSource se leen de la escena (AudioManagerComponent de
scene_level_flying_blimp.unity) y de GameObject/Plane_Audio.prefab, asi que salen 1:1 del juego.
El bit k de BlimpView.sfx / BlimpView.loops es la fila k de BLIMP_SFX (orden de core/src/levels/blimp/consts.rs).

Uso: python3 pack_blimp_audio.py   (ASSETS=<.../ExportedProject/Assets> REPO=<repo> para otras rutas)
"""
import os
import re
import subprocess

ASSETS = os.environ.get("ASSETS", r"C:\Users\alons\Downloads\cuphead-unity-recuperado\ExportedProject\Assets")
from pathlib import Path
REPO = os.environ.get("REPO", str(Path(__file__).resolve().parents[0]))
SCENE = os.path.join(ASSETS, "_CUPHEAD", "Scenes", "Levels", "scene_level_flying_blimp.unity")
PLANE = os.path.join(ASSETS, "GameObject", "Plane_Audio.prefab")
OUT = os.path.join(REPO, "assets", "audio")
HDR = os.path.join(REPO, "shared", "blimp_sfx_table.h")

# bit -> (nombre corto, key del AudioManager). Debe coincidir con SFX_* de consts.rs.
BITS = {
    0: ("intro", "level_flying_blimp_intro"),
    1: ("pedal", "level_flying_blimp_pedal_loop"),
    2: ("inhale", "level_flying_blimp_inhale"),
    3: ("exhale", "level_flying_blimp_exhale"),
    4: ("const_loop", "level_flying_blimp_lady_constellation_loop"),
    5: ("const_transform", "level_flying_blimp_lady_constellation_transform"),
    6: ("const_end", "level_flying_blimp_lady_constellation_transform_end"),
    7: ("tornado", "level_flying_blimp_tornado"),
    8: ("fire_ha", "level_flying_blimp_fire"),
    9: ("cannon_fire", "level_flying_blimp_cannon_ship_fire"),
    10: ("cannon_death", "level_flying_blimp_cannon_ship_death"),
    11: ("taurus_atk", "level_flying_blimp_taurus_attack"),
    12: ("taurus_idle", "level_flying_blimp_taurus_idle"),
    13: ("sag_anticipation", "level_flying_blimp_sagittarius_anticipation"),
    14: ("sag_attack", "level_flying_blimp_sagittarius_attack"),
    15: ("gemini_attack", "level_flying_blimp_gemini_attack"),
    16: ("sphere_reappear", "level_flying_blimp_gemini_sphere_reappear"),
    17: ("sphere_leave", "level_flying_blimp_gemini_sphere_leave"),
    18: ("wheel_start", "level_flying_blimp_wheel_start"),
    19: ("wheel_loop", "level_flying_blimp_gemini_sphere_attack"),
    20: ("wheel_end", "level_flying_blimp_wheel_end"),
    21: ("moon_transform", "level_flying_blimp_transform_moon"),
    22: ("moon_anticipation", "level_flying_blimp_moon_anticipation"),
    23: ("moon_extend", "level_flying_blimp_moon_face_extend"),
    24: ("moon_gears_idle", "level_flying_blimp_moon_gears_idle"),
    26: ("ufo_laser", "level_flying_blimp_moon_ufo_fire_laser"),
    27: ("plane_hit", "player_plane_hit"),
    28: ("plane_shrink", "player_plane_shrink"),
    29: ("plane_parry", "player_plane_parry"),
    30: ("plane_expand", "player_plane_expand"),
}
# Sonidos del avion que maneja el render por estado (disparo sostenido y motor).
EXTRA = [
    ("plane_engine", "player_plane_engine"),
    ("plane_fire_loop", "player_plane_weapon_fire_loop_cuphead"),
    ("plane_fire_end", "player_plane_weapon_fire_loop_end_cuphead"),
    # PlaneSuperBomb: StartSuper (AbstractPlaneSuper), EndIntroAnimation (PlayLoop) y Fire (Stop + Play).
    ("super_beam_start", "player_super_beam_start"),
    ("bomb_ticktock", "player_plane_bomb_ticktock_loop"),
    ("bomb_explosion", "player_plane_bomb_explosion"),
]
EXTRA_ENUM = ["BLIMP_PLANE_ENGINE", "BLIMP_PLANE_FIRE_LOOP", "BLIMP_PLANE_FIRE_END", "BLIMP_PLANE_SUPER_START",
              "BLIMP_PLANE_TICKTOCK", "BLIMP_PLANE_BOMB_EXPLOSION"]
# Sonidos del jugador: fila i = bit i de BlimpView.psfx (core/src/plane/sfx.rs, PSFX_*). Keys de Plane_Audio.prefab.
PLAYER = [
    ("shoot_hit", "player_shoot_hit_cuphead"),            # BasicProjectile.OnCollisionDie
    ("peashot_miss", "player_weapon_peashot_miss"),
    ("ex_chomp", "player_plane_weapon_ex_chomp"),         # PlaneWeaponPeashotExProjectile.OnDealDamage
    ("special_fire", "player_plane_weapon_special_fire"), # PlanePlayerWeaponManager.ex_cr
    ("up_ex", "player_plane_up_ex"),                      # PlanePlayerAnimationController.ex_cr (Up)
    ("up_ex_end", "player_plane_up_ex_end"),
    ("plane_hit", "player_plane_hit"),                    # PlanePlayerAudioController
    ("crack1", "player_damage_crack_level1"),
    ("crack2", "player_damage_crack_level2"),
    ("crack3", "player_damage_crack_level3"),
    ("crack4", "player_damage_crack_level4"),
    ("plane_parry", "player_plane_parry"),                # evento SoundPlaneParry
    ("parry", "player_parry"),                            # AbstractParryEffect.hit_cr
    ("parry_power", "player_parry_power_up"),             # PlayerStatsManager.OnParry
    ("parry_power_full", "player_parry_power_up_full"),
    ("power_increment", "player_parry_power_increment_cuphead"),  # LevelHUDPlayerSuper
    ("boss_death", "level_explosion_boss_death"),         # LevelBossDeathExploder.go_cr
]


def load_docs(path):
    t = open(path, encoding="utf-8", errors="ignore").read()
    pat = r"--- !u!\d+ &(-?\d+)[^\n]*\n(.*?)(?=\n--- !u!|\Z)"
    return {m.group(1): m.group(2) for m in re.finditer(pat, t, re.S)}


class ClipNames(dict):
    """guid -> archivo de AudioClip. Se resuelve por el nombre del GameObject del AudioSource (los objetos se
    llaman como su clip), leyendo solo ese .meta; si no coincide, una sola vez se indexa AudioClip/ y se guarda
    en tools/cache/audio_guid.json (G: es un disco lento)."""

    def __init__(self):
        super().__init__()
        self.dir = os.path.join(ASSETS, "AudioClip")
        self.cache = os.path.join(os.path.dirname(os.path.abspath(__file__)), "cache", "audio_guid.json")
        self.full = False

    def _meta_guid(self, f):
        try:
            with open(os.path.join(self.dir, f + ".meta"), encoding="utf-8", errors="ignore") as fh:
                m = re.search(r"guid: (\w+)", fh.read(200))
            return m.group(1) if m else None
        except OSError:
            return None

    def resolve(self, guid, hint):
        if guid in self:
            return self[guid]
        for ext in (".ogg", ".wav", ".mp3"):
            if hint and self._meta_guid(hint + ext) == guid:
                self[guid] = hint + ext
                return self[guid]
        if not self.full:
            import json

            if os.path.exists(self.cache):
                self.update(json.load(open(self.cache)))
            if guid not in self:
                for f in os.listdir(self.dir):
                    if not f.endswith(".meta"):
                        g = self._meta_guid(f)
                        if g:
                            self[g] = f
                os.makedirs(os.path.dirname(self.cache), exist_ok=True)
                json.dump(dict(self), open(self.cache, "w"))
            self.full = True
        return self.get(guid)


def clip_names():
    return ClipNames()


def keys_of(path, clips):
    """key -> [(archivo del clip, volumen del AudioSource)] del AudioManagerComponent."""
    docs = load_docs(path)
    out = {}
    for body in docs.values():
        if "sounds:" not in body or "key:" not in body:
            continue
        for blk in re.split(r"\n  - sources:", body.split("sounds:", 1)[1])[1:]:
            key = re.search(r"key: (.*)", blk).group(1).strip().lower()
            items = []
            for src in re.findall(r"audio: \{fileID: (-?\d+)\}", blk.split("key:")[0]):
                b = docs.get(src, "")
                g = re.search(r"m_audioClip: \{fileID: \d+, guid: (\w+)", b)
                v = re.search(r"m_Volume: ([\d.]+)", b)
                go = re.search(r"m_GameObject: \{fileID: (-?\d+)\}", b)
                name = re.search(r"m_Name: (.*)", docs.get(go.group(1), "")) if go else None
                f = clips.resolve(g.group(1), name.group(1).strip() if name else None) if g else None
                if f:
                    items.append((f, float(v.group(1)) if v else 1.0))
            out[key] = items
    return out


def convert(name, items):
    for i, (fname, _vol) in enumerate(items, 1):
        dst = os.path.join(OUT, "blp_%s_%02d.wav" % (name, i))
        if os.path.exists(dst) and not os.environ.get("FORCE"):
            continue  # ya convertido (FORCE=1 para rehacerlo)
        subprocess.run(["ffmpeg", "-y", "-loglevel", "error", "-i", os.path.join(ASSETS, "AudioClip", fname),
                        "-ar", "22050", "-ac", "2", "-c:a", "pcm_s16le", dst], check=True)


def main():
    clips = clip_names()
    keys = keys_of(SCENE, clips)
    keys.update(keys_of(PLANE, clips))
    os.makedirs(OUT, exist_ok=True)
    rows = []
    for bit in range(32):
        if bit not in BITS:
            rows.append('    {"", 0, 0.0f},')
            continue
        name, key = BITS[bit]
        items = keys.get(key.lower(), [])
        if not items:
            print("sin clips:", key)
        convert(name, items)
        vol = items[0][1] if items else 0.0
        rows.append('    {"%s", %d, %.3ff}, // %s' % (name, len(items), vol, key))
    extra = []
    for name, key in EXTRA:
        items = keys.get(key.lower(), [])
        convert(name, items)
        extra.append('    {"%s", %d, %.3ff}, // %s' % (name, len(items), items[0][1] if items else 0.0, key))
    player = []
    for name, key in PLAYER:
        items = keys.get(key.lower(), [])
        if not items:
            print("sin clips:", key)
        convert(name, items)
        player.append('    {"%s", %d, %.3ff}, // %s' % (name, len(items), items[0][1] if items else 0.0, key))
    with open(HDR, "w", encoding="utf-8") as h:
        h.write("#pragma once\n// Generado por tools/pack_blimp_audio.py (AudioManagerComponent de la escena y Plane_Audio.prefab)\n")
        h.write("struct BlimpSfxDef { const char *name; int count; float vol; };\n")
        h.write("static const BlimpSfxDef BLIMP_SFX[32] = {\n%s\n};\n" % "\n".join(rows))
        h.write("enum { %s, BLIMP_PLANE_COUNT };\n" % ", ".join(EXTRA_ENUM))
        h.write("static const BlimpSfxDef BLIMP_PLANE_SFX[BLIMP_PLANE_COUNT] = {\n%s\n};\n" % "\n".join(extra))
        h.write("enum { BLIMP_PLAYER_COUNT = %d }; // filas = bits de BlimpView.psfx (core/src/plane/sfx.rs)\n" % len(player))
        h.write("static const BlimpSfxDef BLIMP_PLAYER_SFX[BLIMP_PLAYER_COUNT] = {\n%s\n};\n" % "\n".join(player))
    print("ok:", HDR)


if __name__ == "__main__":
    main()
