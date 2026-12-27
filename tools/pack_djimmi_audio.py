"""Sound bank for Pyramid Peril. Keep legacy PC indices 0..7."""
from pack_isle2 import ROOT, UNITY, audio

# Unique AudioSources and levels from scene_level_flying_genie, including borrowed clips.
GROUPS = [
    ('Chest', [
        ('sfx_level_genie_chest_attack_open', 1.000),
    ]),
    ('Skull', [
        ('sfx_genie_skull_release', 1.000),
    ]),
    ('Sword', [
        ('sfx_level_genie_sword_attack_01', 0.220),
        ('sfx_level_genie_sword_attack_02', 0.220),
        ('sfx_level_genie_sword_attack_03', 0.220),
    ]),
    ('TombIn', [
        ('sfx_genie_sarcophagus_enter', 0.700),
    ]),
    ('Mummy', [
        ('sfx_level_genie_mummy_attack_01', 0.650),
        ('sfx_level_genie_mummy_attack_02', 0.650),
        ('sfx_level_genie_mummy_attack_03', 0.650),
        ('sfx_level_genie_mummy_attack_04', 0.650),
        ('sfx_level_genie_mummy_attack_05', 0.650),
        ('sfx_level_genie_mummy_attack_06', 0.650),
        ('sfx_level_genie_mummy_attack_07', 0.650),
        ('sfx_level_genie_mummy_attack_08', 0.650),
        ('sfx_level_genie_mummy_attack_09', 0.650),
    ]),
    ('Hand', [
        ('sfx_genie_puppet_hand_enter', 1.000),
    ]),
    ('WarningShot', [
        ('sfx_level_genie_puppet_warningshot', 0.600),
    ]),
    ('Pyramid', [
        ('sfx_genie_pyramid_attack_1', 0.500),
        ('sfx_genie_pyramid_attack_2', 0.500),
        ('sfx_genie_pyramid_attack_3', 0.500),
    ]),
    ('Entrance', [
        ('sfx_genie_entrance', 1.000),
    ]),
    ('PillarCrack', [
        ('sfx_genie_pillar_attack_destructable_loop', 0.160),
    ]),
    ('PillarBreak', [
        ('sfx_genie_pillar_attack_destruction', 0.400),
    ]),
    ('PillarHum', [
        ('sfx_genie_pillar_attack_main_loop', 0.150),
    ]),
    ('PuppetExit', [
        ('sfx_genie_puppet_exit', 1.000),
    ]),
    ('Run', [
        ('sfx_genie_puppet_run_1', 0.500),
        ('sfx_genie_puppet_run_2', 0.500),
        ('sfx_genie_puppet_run_3', 0.500),
        ('sfx_genie_puppet_run_4', 0.500),
        ('sfx_genie_puppet_run_5', 0.500),
    ]),
    ('Return', [
        ('sfx_genie_return', 0.900),
    ]),
    ('TombOut', [
        ('sfx_genie_sarcophagus_exit', 0.700),
    ]),
    ('Eye', [
        ('sfx_genie_sarcophagus_eye_plop_1', 0.700),
    ]),
    ('SkullShot', [
        ('sfx_level_mermaid_phase3_ghostshoot_01', 0.650),
        ('sfx_level_mermaid_phase3_ghostshoot_02', 0.650),
        ('sfx_level_mermaid_phase3_ghostshoot_03', 0.650),
    ]),
    ('Intake', [
        ('sfx_level_genie_intro_intake_voice', 0.000),
    ]),
    ('Effort', [
        ('sfx_level_genie_voice_effort_01', 0.800),
        ('sfx_level_genie_voice_effort_02', 0.800),
    ]),
    ('Excited', [
        ('sfx_level_genie_voice_excited_01', 0.800),
        ('sfx_level_genie_voice_excited_02', 0.800),
    ]),
    ('Laugh', [
        ('sfx_level_genie_voice_laugh_01', 1.000),
        ('sfx_level_genie_voice_laugh_02', 1.000),
        ('sfx_level_genie_voice_laugh_03', 1.000),
        ('sfx_level_genie_voice_laugh_04', 1.000),
    ]),
    ('Meditate', [
        ('sfx_level_genie_voice_meditate_01', 0.800),
        ('sfx_level_genie_voice_meditate_02', 0.800),
    ]),
    ('GiantVoice', [
        ('sfx_level_genie_big_voice_phase3_laugh', 0.900),
    ]),
    ('Escape', [
        ('sfx_level_genie_chest_jewel_escape', 1.000),
    ]),
    ('Magic', [
        ('sfx_level_genie_chest_magic_loop', 0.711),
    ]),
    ('QuietMagic', [
        ('sfx_genie_chest_magic_loop_nojingle', 0.550),
    ]),
    ('MagicEnd', [
        ('sfx_level_genie_chest_magic_loop_end', 1.000),
    ]),
    ('QuietEnd', [
        ('sfx_level_genie_chest_magic_loop_nojingle_end', 0.800),
    ]),
    ('MummyDeath', [
        ('sfx_level_genie_mummy_death_01', 0.850),
        ('sfx_level_genie_mummy_death_02', 0.850),
        ('sfx_level_genie_mummy_death_03', 0.850),
        ('sfx_level_genie_mummy_death_04', 0.850),
        ('sfx_level_genie_mummy_death_05', 0.850),
        ('sfx_level_genie_mummy_death_06', 0.850),
        ('sfx_level_genie_mummy_death_07', 0.850),
        ('sfx_level_genie_mummy_death_08', 0.850),
        ('sfx_level_genie_mummy_death_09', 0.850),
        ('sfx_level_genie_mummy_death_10', 0.850),
    ]),
    ('GoopIn', [
        ('sfx_level_genie_goop_enter', 1.000),
    ]),
    ('GoopAttack', [
        ('sfx_level_genie_goop_attack_01', 1.000),
        ('sfx_level_genie_goop_attack_02', 1.000),
        ('sfx_level_genie_goop_attack_03', 1.000),
        ('sfx_level_genie_goop_attack_04', 1.000),
    ]),
    ('GoopOut', [
        ('sfx_level_genie_goop_exit', 1.000),
    ]),
    ('Mind', [
        ('sfx_level_veggies_Carrot_MindMeld_BeamFire_01', 0.800),
        ('sfx_level_veggies_Carrot_MindMeld_BeamFire_02', 0.800),
    ]),
    ('SwordSpawn', [
        ('sfx_level_genie_sword_spawn_01', 0.150),
        ('sfx_level_genie_sword_spawn_02', 0.160),
        ('sfx_level_genie_sword_spawn_03', 0.180),
        ('sfx_level_genie_sword_spawn_04', 0.170),
    ]),
    ('Scarab', [
        ('sfx_level_genie_scarab_release', 0.700),
    ]),
    ('Echo', [
        ('sfx_level_genie_voice_laughverb_01', 1.000),
        ('sfx_level_genie_voice_laughverb_02', 1.000),
    ]),
    ('GoopPre', [
        ('sfx_level_bee_airplane_death_01', 0.600),
        ('sfx_level_bee_airplane_death_03', 0.600),
        ('sfx_level_bee_airplane_death_05', 0.600),
        ('sfx_level_bee_airplane_death_06', 0.600),
        ('sfx_level_bee_airplane_death_08', 0.600),
    ]),
    ('PuppetShot', [
        ('sfx_level_flying_bird_laser_fire', 0.700),
    ]),
    ('Disappear', [
        ('sfx_level_genie_teleport_disappear', 0.800),
    ]),
    ('TinyDeath', [
        ('sfx_level_genie_puppetsmall_death', 1.000),
    ]),
    ('Mobile', [
        ('sfx_level_genie_puppetsmall_enter_mobile', 1.000),
    ]),
    ('TinyIn', [
        ('sfx_level_genie_puppetsmall_enter_puppetsmall', 1.000),
    ]),
    ('Dance', [
        ('sfx_level_genie_puppetsmall_move_01', 0.100),
        ('sfx_level_genie_puppetsmall_move_02', 0.100),
    ]),
    ('TinyShot', [
        ('sfx_level_genie_puppetsmall_shoot_01', 0.600),
        ('sfx_level_genie_puppetsmall_shoot_02', 0.600),
    ]),
    ('Warning', [
        ('sfx_level_genie_puppet_shoot_warning', 0.380),
    ]),
]

# No animation or script plays these three sources in the export.
RESERVE = ['sfx_genie_pyramid_loop', 'sfx_level_genie_voice_lure_01', 'sfx_level_genie_voice_lure_02']


def pack():
    clips = [takes[0][0] for _, takes in GROUPS]
    rows = []
    for i, (event, takes) in enumerate(GROUPS):
        items = []
        for j, (name, volume) in enumerate(takes):
            index = i if not j else len(clips)
            if j:
                clips.append(name)
            items.append(f'{{{index}, {volume:.3f}f}}')
        rows.append('    {' + str(len(items)) + ', {' + ', '.join(items) + '}}, // ' + event)
    clips.extend(RESERVE)
    expected = {p.stem for p in (UNITY / 'AudioClip').glob('sfx_*genie*.ogg')}
    if not expected.issubset(clips) or len(set(clips)) != len(clips):
        raise ValueError(f'Check Genie groups: {expected - set(clips)}')
    audio('djimmi', 'MUS_Genie_A', clips)
    lines = ['// Generated by tools/pack_djimmi_audio.py', '#pragma once', 'namespace djinni', '{',
             'enum Sound {', *['    ' + key + ',' for key, _ in GROUPS], '    SoundCount', '};',
             f'constexpr int ClipCount = {len(clips)};', 'struct Take { int clip; float volume; };',
             'struct Group { int count; Take takes[10]; };', 'constexpr Group groups[SoundCount] = {',
             *rows, '};', '}', '']
    (ROOT / 'platforms/pc/djimmi_sfx_table.h').write_text('\n'.join(lines), encoding='utf8')


if __name__ == '__main__':
    pack()
