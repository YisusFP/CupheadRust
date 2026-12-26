"""Grim Matchstick: una pista por cada SpriteRenderer de scene_level_dragon, y sus prefabs.

Los primeros clips van en el orden de `anim::Clip` del core (GrimClip en ffi_core.h), para que render_grim_boss.h los
encuentre por el numero que da la vista.
"""
import numpy as np
from PIL import Image
from pack_isle2 import Atlas, load_sprite

SKIES = {'Sky': 1521, 'NightSky': 2944}  # ScrollingSprite: ancho de la vuelta
SPIRE_BANDS = (-392, -60, 180, 270, 392)  # cortes en y de pantalla (hacia abajo); la torre es angosta y la roca ancha


class GrimAtlas(Atlas):
    def piece(self, name, image, ox, oy, half=False):
        """Guarda un recorte ya colocado respecto del pivote; `half` lo deja a la mitad (se dibuja al doble)."""
        box = image.getchannel('A').point(lambda v: 255 if v > 11 else 0).getbbox()  # sin el ruido de la compresion
        if not box:
            return self.sprite('(vacio)')
        image, ox, oy = image.crop(box), ox + box[0], oy + box[1]
        if half:
            # medio pixel de margen par, para que al doble caiga en su sitio
            canvas = Image.new('RGBA', (image.width + ox % 2 + 2, image.height + oy % 2 + 2))
            canvas.alpha_composite(image, (ox % 2, oy % 2))
            ox, oy = (ox - ox % 2) // 2, (oy - oy % 2) // 2
            image = canvas.resize((canvas.width // 2, canvas.height // 2), Image.Resampling.BOX)
        self.images[name] = dict(name=name, img=image, w=image.width, h=image.height, ox=ox, oy=oy)
        return self.images[name]

    def on_screen(self, src, x=0, y=0, w=672, h=392):
        """El trozo de un sprite (con su `transform` en x, y) que la camara puede llegar a ver."""
        left, top = x + src['ox'], src['oy'] - y
        box = (max(0, -w - left), max(0, -h - top), min(src['w'], w - left), min(src['h'], h - top))
        return src['img'].crop(box), src['ox'] + box[0], src['oy'] + box[1]

    def trim(self, x, y, *keys, w=672):
        """Quita de unos clips lo que nunca entra en pantalla con el actor en (x, y), su lugar mas adentro."""
        for key, start, count, _, _ in self.anims:
            if key in keys:
                for i in range(start, start + count):
                    src = self.items[i]
                    name = src['name'] + '|'
                    if src['name'] != '(vacio)' and not src['name'].endswith('|'):
                        self.items[i] = self.images.get(name) or self.piece(name, *self.on_screen(src, x, y, w))

    def push(self, key, frames, fps, loop=True):
        self.anims.append((key, len(self.items), len(frames), fps, loop))
        self.items.extend(frames)

    def spire(self, key, prefix):
        """La torre partida en franjas: asi sus 180 cuadros caben sin saltarse ninguno."""
        for band, (top, bottom) in enumerate(zip(SPIRE_BANDS, SPIRE_BANDS[1:])):
            frames = []
            for i in range(1, 181):
                src = self.sprite(f'{prefix}_{i:04}')
                from_top, to = top - 45 - src['oy'], bottom - 45 - src['oy']  # `Spire` esta en y = -45
                from_top, to = max(0, from_top), min(src['h'], to)
                cut = src['img'].crop((0, from_top, src['w'], max(from_top, to)))
                frames.append(self.piece(f'{prefix}_{i:04}{"abcd"[band]}', cut, src['ox'], src['oy'] + from_top))
            self.push(key + 'ABCD'[band], frames, 12)
        self.images = {k: v for k, v in self.images.items() if k[-1] in 'abcd' or not k.startswith(prefix)}

    def rain(self, key, *sheets):
        """Los dos tonos de una cortina de lluvia, juntos y a media resolucion: son trazos borrosos."""
        frames = []
        for i in range(1, 8):
            canvas = Image.new('RGBA', (1344, 784))
            for sheet in sheets:
                cut, ox, oy = self.on_screen(self.sprite(f'dragon_ph3_rain_{sheet}_{i:04}'))
                canvas.alpha_composite(cut, (672 + ox, 392 + oy))
            frames.append(self.piece(f'{key}{i}', canvas, -672, -392, half=True))
        self.push(key, frames, 24)

    def bolt(self, key, names):
        """`Lightning` esta en (150, 0) y volteado en x."""
        frames = []
        for name in names:
            src = self.sprite(name)
            mirrored = dict(src, img=src['img'].transpose(Image.Transpose.FLIP_LEFT_RIGHT), ox=-src['ox'] - src['w'])
            cut, ox, oy = self.on_screen(mirrored, 150)
            frames.append(self.piece(name + 'm', cut, ox, oy, half=True))
        self.push(key, frames, 24)

    def wide(self, key, name, half=False):
        """Un fondo que se repite, en dos mitades si no cabe en una pagina."""
        src = self.sprite(name)
        loop = next((w for sky, w in SKIES.items() if key.startswith(sky)), 0)
        if loop:
            # Ni una columna de mas ni de menos, y opaca: si no, queda una raya entre copia y copia.
            image = np.asarray(src['img'])[:, :loop]
            image = Image.fromarray(np.pad(image, ((0, src['h'] % 2), (0, loop - image.shape[1]), (0, 0)), mode='edge'))
            image.putalpha(255)
            if half:
                image = image.resize((loop // 2, image.height // 2), Image.Resampling.BOX)
            src = dict(src, name=name + '|', img=image, w=image.width, h=image.height,
                       ox=src['ox'] // (1 + half), oy=src['oy'] // (1 + half))
            self.images[src['name']] = src
        elif half:
            src = self.piece(name + '/2', src['img'], src['ox'], src['oy'], half=True)
        if src['w'] <= 2000:
            self.push(key + 'A', [src], 12)
            self.push(key + 'B', [self.sprite('(vacio)')], 12)
        else:
            self.split(key, src['name'])


a = GrimAtlas('grim', r'([abc]_|(hi|lo)_attack_._)?dragon|meteor|cloud_[abc]_|dark_dragon|cigar_fire')
a.blanks = True
a.clips('anim_level_dragon_', [
    ('Intro', 'dragon_intro', ''), ('Idle', 'dragon_idle', ''),
    ('PeashotIn', 'dragon_peashot_in', ''), ('PeashotIdle', 'dragon_peashot_idle', ''),
    ('PeashotOut', 'dragon_peashot_out', ''),
    ('MeteorStart', 'dragon_meteor_start', ''), ('MeteorLoop', 'dragon_meteor_anticipation_loop', ''),
    ('MeteorEnd', 'dragon_meteor_anticipation_end', ''), ('MeteorAttack', 'dragon_meteor_attack', ''),
    ('MeteorBack', 'dragon_meteor_attack_back', ''), ('MeteorOut', 'dragon_meteor_attack_end', ''),
    ('SideFly', 'left_dragon_intro_loop', ''), ('SideLand', 'left_dragon_intro', ''),
    ('SideMain', 'left_dragon_main', ''), ('SideBurn', 'left_dragon_death', ''),
])


def head(letter, first):
    # heads_idle (35 cuadros) y heads_idle_start (el que falta) corren uno tras otro
    return [f'{letter}_dragon_phase3_idle_head_{(first - 1 + i) % 36 + 1:04}' for i in range(36)]


a.add('Heads', head('b', 14), 24)
a.clip('HeadsBurn', 'anim_level_dragon_three_dragon_death', '')
a.add('HeadTop', head('a', 2), 24)
a.add('HeadLow', head('c', 26), 24)
a.clips('anim_level_dragon_', [
    ('Zinger', 'peashot_zinger', 'Charge'), ('EyeRings', 'peashot_zinger', 'Charge/EyeRings'),
    ('EyeSmokeA', 'peashot_smoke_fx', ''), ('EyeSmokeB', 'peashot_smoke_fx_b', ''),
    ('Dash', 'dragon_dash', ''), ('Tail', 'tail_idle', ''),
    ('Meteor', 'meteor_a', ''), ('MeteorSmoke', 'meteor_smoke_a', ''),
    ('Ring', 'peashot_orange', ''), ('PinkRing', 'peashot_pink', ''),
    # LeftSideDragon: TopLayer, BottomLayer, Tongue, Fire y Smoke
    ('LandTop', 'left_dragon_intro', 'TopLayer'), ('MainTop', 'left_dragon_main', 'TopLayer'),
    ('BurnTop', 'left_dragon_death', 'TopLayer'), ('BurnBack', 'left_dragon_death', 'BottomLayer'),
    ('TongueIn', 'left_dragon_tongue_intro', 'Tongue'), ('Tongue', 'left_dragon_tongue_main', 'Tongue'),
    ('FireStart', 'left_dragon_fire_start', 'Fire'), ('FireLoop', 'left_dragon_fire_loop', 'Fire'),
    ('FireEnd', 'left_dragon_fire_end', 'Fire'),
    ('SmokeStart', 'left_dragon_smoke_start', 'Smoke'), ('SmokeLoop', 'left_dragon_smoke_loop', 'Smoke'),
    ('SmokeEnd', 'left_dragon_smoke_end', 'Smoke'),
    ('Leader', 'fire_marcher_idle_Leader', 'Sprite'), ('MarcherA', 'fire_marcher_A_idle', 'Sprite'),
    ('MarcherB', 'fire_marcher_B_idle', 'Sprite'), ('MarcherC', 'fire_marcher_C_idle', 'Sprite'),
    ('CrouchStart', 'fire_marcher_B_crouch_start', 'JumpSprite'),
    ('CrouchLoop', 'fire_marcher_B_crouch_loop', 'JumpSprite'),
    ('CrouchEnd', 'fire_marcher_B_crouch_end', 'JumpSprite'), ('JumpStart', 'fire_marcher_B_jump_start', 'JumpSprite'),
    ('JumpLoop', 'fire_marcher_B_jump_loop', 'JumpSprite'),
    ('Body', 'three_dragon_idle', 'BottomLayer'),
    ('LowShotUp', 'three_dragon_head_c_high_attack', 'MidLayer'),
    ('LowShotDown', 'three_dragon_head_c_low_attack', 'MidLayer'),
    ('TopShotUp', 'three_dragon_head_a_high_attack', 'TopLayer'),
    ('TopShotDown', 'three_dragon_head_a_low_attack', 'TopLayer'),
    # la cabeza de en medio, en el orden de TorchStep
    ('WarnOneIn', 'three_dragon_head_b_torch_warning_1_start', ''), ('WarnOne', 'three_dragon_head_b_torch_warning_1', ''),
    ('BlowOneIn', 'three_dragon_head_b_torch_continue_one', ''), ('BlowOne', 'three_dragon_head_b_torch_attack_one', ''),
    ('WarnTwoIn', 'three_dragon_head_b_torch_warning_2_start', ''), ('WarnTwo', 'three_dragon_head_b_torch_warning_2', ''),
    ('BlowTwoIn', 'three_dragon_head_b_torch_continue_two', ''), ('BlowTwo', 'three_dragon_head_b_torch_attack_two', ''),
    ('TorchOut', 'three_dragon_head_b_torch_end', ''),
    ('FlameStart', 'torch_start', ''), ('Flame', 'torch_loop', ''), ('FlameEnd', 'torch_end', ''),
    ('Spittle', 'fireorb_spittle', ''),
    ('OrbStart', 'fireorb_start', ''), ('Orb', 'fireorb_loop', ''), ('OrbPop', 'fireorb_explode', ''),
])
a.clip('Spark', 'anim_level_dice_palace_cigar_bullet', '')  # Dragon_Potion_Bullet usa el sprite del puro
for letter in 'abc':
    for key, clip in (('Up', 'idle_up'), ('On', 'on'), ('Off', 'off'), ('Down', 'idle_down')):
        name = f'anim_level_dragon_cloud_platform_{letter}_{clip}'
        a.clip(f'Cloud{letter.upper()}{key}', name, '')
        if key != 'Up':
            a.clip(f'Cloud{letter.upper()}{key}Top', name, 'Top')
a.trim(276, -25, 'Intro', 'Idle', 'PeashotIn', 'PeashotIdle', 'PeashotOut', 'MeteorStart', 'MeteorLoop', 'MeteorEnd',
       'MeteorAttack', 'MeteorBack', 'MeteorOut')
a.trim(-350, -62, 'SideFly', 'SideLand', 'SideMain', 'SideBurn', 'Heads', 'HeadsBurn', 'HeadTop', 'HeadLow',
       'LandTop', 'MainTop', 'BurnTop', 'BurnBack', 'Body', 'LowShotUp', 'LowShotDown', 'TopShotUp', 'TopShotDown',
       'WarnOneIn', 'WarnOne', 'BlowOneIn', 'BlowOne', 'WarnTwoIn', 'WarnTwo', 'BlowTwoIn', 'BlowTwo', 'TorchOut')
a.trim(355, 45, 'FlameStart', 'Flame', 'FlameEnd')
a.trim(0, -465, 'Tail', w=2000)
a.emit()

# Le salen las otras dos cabezas (`Three_Intro`). Va en el banco del fondo porque en el otro no cabe.
a.clip('Grow', 'anim_level_dragon_three_dragon_intro', '')
a.trim(-350, -62, 'Grow')
# Capas que se desplazan (ScrollingSprite). Las de noche traen sus dos versiones de relampago detras.
for key, name in (('Sky', 'background_sky_0001'), ('Far5', 'background_clouds_5'), ('Far4', 'background_clouds_4'),
                  ('Far3', 'background_clouds_3'), ('Far2', 'background_clouds_2'), ('Far1', 'background_clouds_1'),
                  ('Near3', 'foreground_clouds_0003'), ('Near2', 'foreground_clouds_0002'),
                  ('Near1', 'foreground_clouds_0001')):
    a.wide(key, 'dragon_' + name)
for key, name in (('NightSky', 'background_sky'), ('NightFar4', 'background_clouds_2'),
                  ('NightFar5', 'background_clouds_1'), ('NightNear3', 'foreground_clouds_0003'),
                  ('NightNear2', 'foreground_clouds_0002'), ('NightNear1', 'foreground_clouds_0001')):
    for flash, suffix in (('', 'night'), ('FlashOne', 'flash-1'), ('FlashTwo', 'flash-2')):
        a.wide(key + flash, f'dragon_{name}_{suffix}', half=bool(flash))  # duran un cuadro
a.spire('Spire', 'dragon_spire')
a.spire('DarkSpire', 'dark_dragon_spire')
a.rain('RainBack', 'small_white', 'small_black')
a.rain('RainFront', 'big_white', 'big_black')
a.rain('RainNear', 'blurs_white')
for letter, count in zip('ABCDEFGHIJ', (1, 1, 1, 4, 2, 2, 3, 1, 11, 8)):
    stem = 'dragon_ph3_lightning_' + letter.lower()
    a.bolt('Bolt' + letter, [stem] if count == 1 else [f'{stem}_{i:04}' for i in range(1, count + 1)])
# Tarjeta de derrota: una cara por fase (`DragonLevel.BossPortrait`). 100 pixeles por unidad.
faces = ['death_card_mugshot_dragon' + x for x in ('1', '2flame', '3Hydra')]
for name in faces:
    img, x, _, _, top = load_sprite(name, a.textures, a.sheets, 100)
    a.images[name] = dict(name=name, img=img, w=img.width, h=img.height, ox=round(x * 100), oy=-round(top * 100))
a.add('Portrait', faces)
a.emit(True)
