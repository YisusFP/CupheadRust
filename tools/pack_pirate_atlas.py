"""Atlas de Captain Brineybeard para PC (assets/pirate_atlas_*.png y assets/pirate_bg_atlas_*.png).

Los clips salen de los .anim (tiempos y cuadros en blanco tal cual). Casi todas las texturas traen menos pixeles de
los que ocupan en pantalla: se guardan asi y `clip_scale` dice cuanto ampliarlas al dibujar.
"""
from statistics import median

from PIL import Image

from pack_isle2 import Atlas
from unity_extract import load_sprite

PREFIXES = r'(pirate|dogfish|whistleFX|yellow_pirate)'


class PirateAtlas(Atlas):
    def sprite(self, name):
        if name == '(vacio)':
            return super().sprite(name)
        if name not in self.images:
            if len(self.sheets) > 12:
                self.sheets.clear()
            img, x0, x1, _, y1 = load_sprite(name, self.textures, self.sheets, 1.0, False)
            # El agua mide 1023-1025 px: con 1020 entran dos cuadros por fila de la pagina
            ratio = img.width / (x1 - x0)
            if name.startswith('pirate_Water') and img.width > 1020:
                ratio = 1020 / (x1 - x0)
                img = img.resize((1020, img.height), Image.Resampling.LANCZOS)
            self.images[name] = dict(name=name, img=img, w=img.width, h=img.height, x0=x0, y1=y1,
                                     ratio=ratio, ox=0, oy=0)
        return self.images[name]

    def emit_scaled(self, bg=False):
        """Un solo factor textura/pantalla por clip: la mediana de sus cuadros (el recorte da 1 px de ruido)."""
        scales = []
        for _, start, count, *_ in self.anims:
            frames = self.items[start:start + count]
            ratios = [a['ratio'] for a in frames if 'ratio' in a]
            ratio = median(ratios) if ratios else 1.0
            for near in (1.0, 0.8):
                if abs(ratio - near) < 0.03:
                    ratio = near
            for i, a in enumerate(frames):
                if 'ratio' in a:
                    self.items[start + i] = dict(a, ox=round(a['x0'] * ratio), oy=-round(a['y1'] * ratio))
                else:
                    self.items[start + i] = dict(a, ox=0, oy=0)
            scales.append(1 / ratio)
        self.extra.append('static constexpr float clip_scale[] = {' +
                          ', '.join(f'{s:.5f}f' for s in scales) + '};')
        self.emit(bg)

    def play(self, key, name, path=0, fps=None, loop=None):
        """`clip` sobre los .anim del pirata; `fps` corrige los que el export dejo a la mitad de velocidad."""
        self.clip(key, 'anim_level_pirate_' + name, path)
        key, start, count, rate, loops = self.anims.pop()
        self.anims.append((key, start, count, fps or rate, loops if loop is None else loop))


def actors():
    a = PirateAtlas('pirate', PREFIXES)
    a.blanks = True
    # Paginas por fase (platforms/pc/phase_assets.cpp): cubierta siempre, bichos o fase final segun toque
    a.group('Deck')
    # Pirata
    for key, name in [('Idle', 'idle'), ('IdleB', 'idle_B'), ('IdleBP', 'idle_BP'), ('IdleP', 'idle_P'),
                      ('Laugh', 'laugh'), ('WhistleStart', 'whistle_start'), ('WhistleLoop', 'whistle_loop_1'),
                      ('WhistleEnd', 'whistle_end')]:
        a.play(key, name)
    for key, name in [('GunStart', 'gun_start'), ('Gun', 'gun_idle'), ('Shoot', 'gun_shoot'), ('GunEnd', 'gun_end')]:
        a.play(key, name, '')
        a.play(key + 'Top', name, 'Gun_Top')
    a.play('Knockout', 'death', 'Death', loop=False)
    a.play('Fall', 'fall_idle')
    a.play('FallSplash', 'fall_splash_a', fps=24, loop=False)
    # Barco
    a.play('BoatIdle', 'boat_idle')
    a.play('BoatBlink', 'boat_blink')
    a.play('Cannon', 'boat_cannon', loop=False)
    a.play('EasyDeath', 'boat_easy_death')
    a.play('Cannonball', 'boat_cannonball_idle_a')
    a.play('SmokeA', 'boat_cannon_dust_a', loop=False)
    a.play('SmokeB', 'boat_cannon_dust_b', loop=False)
    # Pistola y silbato
    for letter in 'abc':
        up = letter.upper()
        a.play('Pink' + up, 'gun_bullet_idle_' + letter)
        a.play('Pink' + up + 'Die', 'gun_bullet_die_' + letter, loop=False)
        a.play('Pea' + up, 'gun_yellow_bullet_idle_' + letter)
        a.play('Pea' + up + 'Die', 'gun_yellow_bullet_die_' + letter, loop=False)
        a.play('Whistle' + up, 'whistle_effect_' + letter, loop=False)
    a.play('MuzzleA', 'gun_muzzle_a', loop=False)
    a.play('MuzzleB', 'gun_muzzle_b', loop=False)
    # Barril
    a.play('Barrel', 'barrel_idle')
    a.play('BarrelFall', 'barrel_fall', loop=False)
    a.play('BarrelSmash', 'barrel_smash', loop=False)
    a.play('BarrelDown', 'barrel_smash_loop')
    a.play('BarrelUp', 'barrel_up', loop=False)
    a.play('BarrelRise', 'barrel_up_loop')
    a.play('BarrelSafe', 'barrel_safe')
    a.play('BarrelReady', 'barrel_safe_trans', loop=False)
    for letter in 'ab':
        a.play('Dust' + letter.upper(), 'barrel_dust_' + letter, loop=False)
        a.play('Chips' + letter.upper(), 'barrel_particles_' + letter, loop=False)
    # Tarjeta de derrota (`PirateLevel.BossPortrait`: el capitan y el barco), a 100 pixeles por unidad
    faces = ['death_card_mugshot_pirate', 'death_card_mugshot_pirateboat']
    for name in faces:
        img, x, _, _, top = load_sprite(name, a.textures, a.sheets, 100)
        a.images[name] = dict(name=name, img=img, w=img.width, h=img.height, x0=x * 100, y1=top * 100, ratio=1.0,
                              ox=0, oy=0)
    a.add('Portrait', faces)
    a.group('Creatures')
    # Tiburon
    a.play('Fin', 'shark_fin', 'Fin')
    a.play('Bite', 'shark_attack', 'Shark', loop=False)
    a.play('BiteEnd', 'shark_exit_transition', 'Shark', loop=False)
    a.play('Leave', 'shark_exit_normal', 'Shark')
    a.play('LeaveHurt', 'shark_exit_hurt', 'Shark')
    a.play('SharkSplash', 'shark_splash', 'Splash', loop=False)
    # Pulpo
    a.play('SquidEnter', 'squid_enter', loop=False)
    a.play('SquidStart', 'squid_attack', loop=False)
    a.play('SquidAttack', 'squid_attack_loop')
    a.play('SquidDie', 'squid_die', loop=False)
    a.play('SquidExit', 'squid_exit', loop=False)
    a.play('SquidSplashA', 'squid_splash_a', loop=False)
    a.play('SquidSplashB', 'squid_splash_b', loop=False)
    a.play('Blob', 'ink_projectile_shoot_a')
    a.play('BlobDie', 'ink_projectile_die_a', loop=False)  # nadie cambia su `Variant`: siempre la a
    # Perros
    a.play('DogJump', 'dogfish_jump', loop=False)
    a.play('DogSlide', 'dogfish_slide')
    a.play('DogDead', 'dogfish_death')
    a.play('DogBoom', 'dogfish_death_explosion_a', loop=False)
    a.play('DogSplashA', 'dogfish_splash_a', loop=False)
    a.play('DogSplashB', 'dogfish_splash_b', loop=False)
    a.play('Scope', 'fish_scope_in', loop=False)
    # Tinta en pantalla (los eventos de fin van a 24 cuadros por segundo)
    for letter in 'abc':
        a.play('SplatLarge' + letter.upper(), 'ink_large_' + letter, fps=24, loop=False)
    for letter in 'ab':
        a.play('SplatSmall' + letter.upper(), 'ink_small_' + letter, fps=24, loop=False)
    a.add('InkScreen', ['pirate_squid_ink_screen_0001'])
    # La transformacion y la fase final
    a.group('Final')
    a.play('WinceStart', 'boat_transform_wince_start')
    a.play('Wince', 'boat_transform_wince')
    a.play('Transform', 'boat_transform_start', '', loop=False)
    first = len(a.anims)
    a.play('TransformSplash', 'boat_transform_start', 'Splash', loop=False)
    a.moved(first, a.curve('anim_level_pirate_boat_transform_start', 'Splash'))
    a.play('Whale', 'boat_transform_idle', '')
    a.play('Jaw', 'boat_transform_idle', 'Bottom')
    a.play('Uvula', 'boat_uvula_idle', 'Ully')
    a.play('UvulaShoot', 'boat_uvula_shoot', 'Ully', loop=False)
    a.play('BeamCharge', 'boat_transform_beam_start', loop=False)
    a.play('BeamDelay', 'boat_transform_beam_delay')
    a.play('BeamOpen', 'boat_transform_beam_start_shoot', loop=False)
    a.play('BeamHold', 'boat_transform_beam_shoot')
    a.play('BeamClose', 'boat_transform_beam_end', loop=False)
    a.play('WhaleDeath', 'boat_transform_death')
    a.play('BeamGrow', 'ship_beam_start', loop=False)
    a.play('Beam', 'ship_beam_loop')
    a.play('BeamFade', 'ship_beam_end', loop=False)
    a.play('BubbleGrow', 'boat_transformed_projectile_start', 'Projectile', loop=False)
    a.play('Bubble', 'boat_transformed_projectile_loop', 'Projectile')
    a.play('BubbleDie', 'boat_transformed_projectile_death', 'Projectile', loop=False)
    a.emit_scaled()


def scenery():
    a = PirateAtlas('pirate', PREFIXES)
    a.blanks = True
    a.group('Scenery')
    for letter in 'ABCD':
        a.add('Cloud' + letter, ['pirate_clouds_' + letter])
    a.add('DockBack', ['pirateDockA'])
    a.add('DockFront', ['pirateDockB'])
    a.add('Mast', ['pirate_boatMast'])
    a.play('Rail', 'boat_rail')
    a.play('Sail', 'boat_sail')
    a.play('SailFast', 'boat_sail_fast')
    for letter in 'abcd':
        a.play('Water' + letter.upper(), 'water_' + letter)
    a.emit_scaled(bg=True)


if __name__ == '__main__':
    actors()
    scenery()
