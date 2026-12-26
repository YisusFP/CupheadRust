"""Unity export -> PC PNG pages, SpriteAnimDef and stereo PC audio for Isle II."""
import json
import os
import re
import subprocess
from pathlib import Path
from PIL import Image
from atlas_packer import pack_items_multipage
from unity_extract import UNITY_ASSETS, build_guid_map, load_sprite
from pack_slime_atlas import parse_pptr_curves, eval_pptr

ROOT = Path(__file__).resolve().parents[1]
BLANK = '(vacio)'
UNITY = Path(UNITY_ASSETS)


def audio(boss, music, effects):
    out = ROOT / 'assets/audio'
    out.mkdir(exist_ok=True)
    jobs = [(UNITY / '_CUPHEAD/audio/music' / (music + '.ogg'), 'bgm_' + boss)]
    for i, name in enumerate(effects):
        jobs.append((UNITY / 'AudioClip' / (name + '.ogg'), f'sfx_{boss}_{i}'))
    for source, name in jobs:
        subprocess.run(['ffmpeg', '-v', 'error', '-y', '-i', str(source), '-ar', '22050',
                        '-ac', '2', '-c:a', 'pcm_s16le', str(out / (name + '.wav'))], check=True)
    print(boss, len(jobs), 'WAV')


class Atlas:
    def __init__(self, boss, prefixes):
        self.boss = boss
        self.items, self.anims = [], []
        self.sheets, self.images = {}, {}
        self.names = {}
        cache = os.environ.get('ISLE2_GUID_INDEX')
        if cache:
            self.names.update(json.loads(Path(cache).read_text()))
        # The index is optional. Limit uncached scans to sprite families of this scene.
        self.prefixes = prefixes
        self.scanned = False
        self.blanks = False  # True: un cuadro sin sprite se queda vacio en vez de repetir el anterior
        self.half = r'genie_bg_\d+'  # sprites que se guardan a media resolucion
        self.groups = []  # (nombre, primer clip): paginas QOI que se cargan y liberan por fase
        self.extra = []  # lineas sueltas para el header (tablas de curvas y mascaras)
        self.textures = build_guid_map()

    def resolve(self, guid):
        if guid not in self.names and not self.scanned:
            for f in os.listdir(UNITY / 'Sprite'):
                if f.endswith('.asset.meta') and re.match(self.prefixes, f, re.I):
                    with (UNITY / 'Sprite' / f).open('rb') as stream:
                        key = re.search(rb'guid: (\w+)', stream.read(256))[1].decode()
                    self.names[key] = f[:-11]
            self.scanned = True
        return self.names[guid]

    def sprite(self, name):
        if name == BLANK:
            return dict(name=BLANK, img=Image.new('RGBA', (1, 1)), w=1, h=1, ox=0, oy=0)
        if name not in self.images:
            if len(self.sheets) > 12:
                self.sheets.clear()
            scale = 0.5 if re.fullmatch(self.half, name) else 1.0
            img, x, _, _, top = load_sprite(name, self.textures, self.sheets, scale)
            x, top = x*scale, top*scale
            self.images[name] = dict(name=name, img=img, w=img.width, h=img.height,
                                     ox=round(x), oy=-round(top))
        return self.images[name]

    def add(self, key, names, fps=12, loop=True):
        frames = [self.sprite(n) for n in names]
        assert frames, key
        self.anims.append((key, len(self.items), len(frames), fps, loop))
        self.items.extend(frames)
        a = frames[0]
        print(key, len(frames), a['name'], a['w'], a['h'], a['ox'], a['oy'])

    def group(self, name):
        self.groups.append((name, len(self.anims)))

    def curve(self, name, path):
        """Curva de posicion de un hijo: un punto por cuadro del clip."""
        src = (UNITY / 'AnimationClip' / (name + '.anim')).read_text(encoding='utf8')
        block = src.split('m_PositionCurves:')[1].split('  m_ScaleCurves')[0]
        for part in block.split('  - curve:')[1:]:
            if re.search(r'^    path: ?(.*)$', part, re.M)[1].strip() == path:
                keys = [tuple(map(float, k)) for k in
                        re.findall(r'time: (\S+)\s+value: \{x: (\S+), y: (\S+), z', part)]
                fps = float(re.search(r'm_SampleRate: ([\d.]+)', src)[1])
                stop = float(re.search(r'm_StopTime: ([\d.]+)', src)[1])
                return [next(k[1:] for k in reversed(keys) if k[0] <= i / fps + 1e-4 or k is keys[0])
                        for i in range(round(stop * fps))]
        raise KeyError(path)

    def moved(self, first, points):
        """Mete en el pivote de los clips desde `first` la curva de posicion de su objeto."""
        for _, start, count, *_ in self.anims[first:]:
            for i in range(count):
                x, y = points[i % len(points)]
                a = self.items[start + i]
                self.items[start + i] = dict(a, ox=a['ox'] + round(x), oy=a['oy'] - round(y))

    def clip(self, key, name, track=0, stride=1):
        src = (UNITY / 'AnimationClip' / (name + '.anim')).read_text(encoding='utf8')
        curves = parse_pptr_curves(src.split('m_PPtrCurves:')[-1].split('  m_SampleRate')[0])
        curve = list(curves.values())[track] if isinstance(track, int) else curves[track]
        fps = float(re.search(r'm_SampleRate: ([\d.]+)', src)[1])
        stop = float(re.search(r'm_StopTime: ([\d.]+)', src)[1])
        loop = 'm_LoopTime: 1' in src
        first = next((g for _, fid, g in curve if fid), None)
        names = []
        for i in range(max(1, round(stop * fps))):
            fid, guid = eval_pptr(curve, i / fps)
            if fid:
                first = guid
            names.append(self.resolve(first) if fid or not self.blanks else BLANK)
        self.add(key, names[::stride], fps/stride, loop)

    def clips(self, prefix, entries):
        for key, name, *track in entries:
            self.clip(key, prefix + name, *track)

    def split(self, key, name):
        src = self.sprite(name)
        w, h = src['w'], src['h']
        for suffix, left, right in [('A', 0, w//2), ('B', w//2, w)]:
            image = src['img'].crop((left, 0, right, h))
            self.images[key+suffix] = dict(name=key+suffix, img=image, w=image.width, h=h,
                                           ox=left + src['ox'], oy=src['oy'])
            self.add(key+suffix, [key+suffix])

    def layer(self, key, sprites, w=1440, h=820):
        image = Image.new('RGBA', (w, h))
        for name, x, y in sprites:
            a = self.sprite(name)
            image.alpha_composite(a['img'], (w//2 + x + a['ox'], h//2 - y + a['oy']))
        self.images[key] = dict(name=key, img=image, w=w, h=h, ox=-w//2, oy=-h//2)
        self.add(key, [key])

    def pack_groups(self):
        """Paginas por grupo; un sprite que sale en varios grupos va al primero, que siempre esta cargado."""
        ends = [first for _, first in self.groups[1:]] + [len(self.anims)]
        home, unique = {}, {}
        for g, ((_, first), end) in enumerate(zip(self.groups, ends)):
            for _, start, count, *_ in self.anims[first:end]:
                for a in self.items[start:start + count]:
                    home[a['name']] = g if home.get(a['name'], g) == g else 0
                    unique[a['name']] = a
        pages, counts = [], []
        for g in range(len(self.groups)):
            mine = [a for name, a in unique.items() if home[name] == g]
            packed = pack_items_multipage(mine, 2048) if mine else []
            for a in mine:
                a['page'] += len(pages)
            pages += packed
            counts.append(len(packed))
            print('grupo', self.groups[g][0], len(mine), 'sprites', len(packed), 'paginas')
        for a in self.items:
            a.update({k: unique[a['name']][k] for k in ('page', 'ax', 'ay')})
        return pages, counts

    def emit(self, bg=False):
        stem = self.boss + ('_bg' if bg else '') + '_atlas'
        pages, counts = self.pack_groups() if self.groups else (pack_items_multipage(self.items, 2048), [])
        assert (len(pages) <= 64 if counts else len(pages) <= 32) and len(self.items) < 65536
        for i, page in enumerate(pages):
            page.save(ROOT / 'assets' / f'{stem}_{i}.png', compress_level=2)
        if counts:
            names = [str(ROOT / 'assets' / f'{stem}_{i}.png') for i in range(len(pages))]
            subprocess.run([os.environ.get('PNG2QOI', str(ROOT / 'tools/png2qoi.exe')), *names], check=True)
            for name in names:
                os.remove(name)
        ns = self.boss + ('_bg' if bg else '_art')
        lines = ['#pragma once', '#include "atlas_types.h"', f'// tools/pack_{self.boss}_atlas.py',
                 'namespace ' + ns + ' {', f'constexpr int pages = {len(pages)};',
                 'enum Clip { ' + ', '.join(a[0] for a in self.anims) + ' };',
                 'static constexpr SpriteAnimDef clips[] = {']
        for key, start, count, fps, loop in self.anims:
            lines.append(f'    {{{start}, {count}, {fps:.5f}f, {str(loop).lower()}}}, // {key}')
        lines += ['};', 'static constexpr SpriteFrame frames[] = {']
        for a in self.items:
            m = a.get('margin', 0)  # pixeles de la imagen que rodean al dibujo sin ser parte de el
            box = (a['page'], a['ax'] + m, a['ay'] + m, a['w'] - 2 * m, a['h'] - 2 * m, a['ox'] + m, a['oy'] + m)
            lines.append('    {{ {}, {}, {}, {}, {}, {}, {} }}, // {}'.format(*box, a['name']))
        lines.append('};')
        if counts:
            firsts = [sum(counts[:i]) for i in range(len(counts))]
            of_clip = [sum(i >= first for _, first in self.groups) - 1 for i in range(len(self.anims))]
            lines += ['enum Group { ' + ', '.join(g for g, _ in self.groups) + ', GROUPS };',
                      f'static constexpr int group_first[] = {{{", ".join(map(str, firsts))}}};',
                      f'static constexpr int group_count[] = {{{", ".join(map(str, counts))}}};',
                      f'static constexpr uint8_t clip_group[] = {{{", ".join(map(str, of_clip))}}};']
        lines += [*self.extra, '}', '']
        (ROOT / 'shared' / (stem + '.h')).write_text('\n'.join(lines), encoding='utf8')
        print(stem, len(pages), 'pages')
        self.items.clear()
        self.anims.clear()
        self.groups.clear()
        self.extra.clear()
        self.images.clear()
        self.sheets.clear()
