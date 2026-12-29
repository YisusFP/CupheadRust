"""Sonidos y musica del palacio del Rey Dado: el tablero, la pelea final y los nueve minijefes, de una vez.

    set CUPHEAD_UNITY=...\\ExportedProject\\Assets
    python tools/pack_palace_audio.py            (con --header solo escribe palace_sfx.h)

La lista (tools/palace_sounds.json) es `sounds` del AudioManager de cada escena: jefe -> clave -> variantes, cada una con
[archivo, volumen, tono, va en bucle]. Salen assets/audio/sfx_dice_<jefe>_<n>.wav, la musica y platforms/pc/palace_sfx.h.
"""
import json
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from pack_isle2 import ROOT, UNITY

LIST = Path(__file__).with_name('palace_sounds.json')
KIT = ROOT / 'build/dado_kit/datos/palace_sounds.json'
MUSIC = {'casino_1': 'dicepalace/MUS_CasinoCriminals_01', 'casino_2': 'dicepalace/MUS_CasinoCriminals_02',
         'casino_3': 'dicepalace/MUS_CasinoCriminals_03', 'kings_court': 'dicepalace/MUS_TheKingsCourt',
         'king_dice': 'dicepalace/MUS_KingDice'}
# Nombres que el kit trae mal; los buenos salen del guid de cada AudioSource en su escena.
RENAMED = {('chips', 'vox_idle', 2): 'sfx_level_dice_chips_vox_generic_03',
           ('memory', 'dice_palace_memory_monkey_open_to_close', 3): 'sfx_dice_palace_memory_monkey_open_to_close_04',
           ('memory', 'dice_palace_memory_monkey_attack_end', 1): 'sfx_dice_palace_memory_monkey_attack_end_02'}
# Suena en Steam (trazas _av) y no esta en la lista de la escena: el volumen es el de su pareja, `attack_end`.
UNLISTED = {'memory': {'dice_palace_memory_monkey_open_attack':
                       [[f'sfx_dice_palace_memory_monkey_open_attack_0{i}', 0.7, 1, 0] for i in range(1, 5)]}}


def write(path, text):
    with open(path, 'w', encoding='utf8', newline='\n') as out:
        out.write(text)


def make_list():
    bosses = json.loads(KIT.read_text(encoding='utf8'))
    for (boss, key, i), name in RENAMED.items():
        bosses[boss][key][i][0] = name
    for boss, keys in UNLISTED.items():
        bosses[boss].update(keys)
    lines = []
    for boss, keys in bosses.items():
        rows = ',\n'.join(f'    {json.dumps(key)}: {json.dumps(takes)}' for key, takes in keys.items())
        lines.append(f'  {json.dumps(boss)}: {{\n{rows}\n  }}')
    write(LIST, '{\n' + ',\n'.join(lines) + '\n}\n')


def source(name):
    folder = '_CUPHEAD/audio/music' if name.startswith('MUS_') else 'AudioClip'
    path = UNITY / folder / name
    return next((path.with_suffix(e) for e in ('.ogg', '.wav') if path.with_suffix(e).exists()), None)


def convert(job):
    path, dest = job
    subprocess.run(['ffmpeg', '-v', 'error', '-y', '-i', str(path), '-ar', '22050', '-ac', '2', '-c:a', 'pcm_s16le',
                    str(ROOT / 'assets/audio' / (dest + '.wav'))], check=True)


def pack(convert_audio=True):
    if not LIST.exists():
        make_list()
    jobs = [(UNITY / '_CUPHEAD/audio/music' / (song + '.ogg'), 'bgm_' + dest) for dest, song in MUSIC.items()]
    out = ['// Generado por tools/pack_palace_audio.py a partir de tools/palace_sounds.json.', '#pragma once', '',
           'namespace palace_sfx', '{',
           '// `loop`: su AudioSource va en bucle, asi que un Play suena hasta que algo lo corte.',
           'struct Take { unsigned short clip; float volume, pitch; bool loop; };',
           'struct Group { unsigned short first, count; };',
           'struct Bank { const char *name; int clips, keys; const Group *groups; const Take *takes; };', '']
    banks, missing = [], []
    for boss, keys in json.loads(LIST.read_text(encoding='utf8')).items():
        files, takes, groups, ids = {}, [], [], []
        for key, variants in keys.items():
            ids.append(''.join(w[:1].upper() + w[1:] for w in key.replace('dice_palace_', '', 1).split('_')))
            groups.append(f'    {{{len(takes)}, {len(variants)}}}, // {key}')
            for name, volume, pitch, loop in variants:
                clip = files.setdefault(name, len(files))
                takes.append(f"    {{{clip}, {volume:.3f}f, {pitch:.3f}f, {'true' if loop else 'false'}}},")
        assert len(set(ids)) == len(ids) <= 32, boss
        for name, clip in files.items():
            path = source(name)
            jobs.append((path, f'sfx_dice_{boss}_{clip}'))
            if path is None:
                missing.append(f'{boss}: {name}')
        names = [f'    {name}, // {key}, {len(variants)}' for name, (key, variants) in zip(ids, keys.items())]
        out += [f'namespace {boss}', '{', '// Clave del AudioManager y cuantas tomas tiene.', 'enum Key', '{', *names, '};',
                'constexpr Take takes[] = {', *takes, '};', 'constexpr Group groups[] = {', *groups, '};', '}', '']
        banks.append(f'    {{"{boss}", {len(files)}, {len(ids)}, {boss}::groups, {boss}::takes}},')
        print(f'{boss}: {len(files)} clips, {len(ids)} claves', flush=True)
    out += ['// En el orden de LEVEL_KING_DICE a LEVEL_DICE_ROULETTE.', 'constexpr Bank BANKS[] = {', *banks, '};', '}', '']
    write(ROOT / 'platforms/pc/palace_sfx.h', '\n'.join(out))
    if convert_audio:
        if missing:
            sys.exit('No estan en el export:\n' + '\n'.join(missing))
        with ThreadPoolExecutor(max_workers=4) as pool:
            list(pool.map(convert, jobs))
        print(len(jobs), 'WAV')


if __name__ == '__main__':
    pack('--header' not in sys.argv)
