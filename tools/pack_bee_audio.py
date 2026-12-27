"""Honeycomb Herald. Source volumes from scene_level_bee."""
from pack_isle2 import ROOT, UNITY, audio

GROUPS = [
    ('GruntDeath', [
        ('sfx_level_bee_grunt_die_01', 0.550),
        ('sfx_level_bee_grunt_die_02', 0.550),
        ('sfx_level_bee_grunt_die_03', 0.550),
        ('sfx_level_bee_grunt_die_04', 0.550),
    ]),
    ('GuardAttack', [
        ('sfx_level_bee_guard_attack_01', 0.450),
        ('sfx_level_bee_guard_attack_02', 0.450),
        ('sfx_level_bee_guard_attack_03', 0.450),
        ('sfx_level_bee_guard_attack_04', 0.450),
    ]),
    ('BombExplode', [
        ('sfx_level_bee_guard_bomb_explode_01', 1.000),
        ('sfx_level_bee_guard_bomb_explode_02', 1.000),
        ('sfx_level_bee_guard_bomb_explode_03', 1.000),
        ('sfx_level_bee_guard_bomb_explode_04', 1.000),
    ]),
    ('BombWarning', [
        ('sfx_bee_guard_bomb_warning_loop_01', 0.350),
    ]),
    ('GuardLeave', [
        ('sfx_bee_guard_leave_01', 0.250),
        ('sfx_bee_guard_leave_02', 0.250),
        ('sfx_bee_guard_leave_03', 0.250),
        ('sfx_bee_guard_leave_04', 0.250),
    ]),
    ('Honey', [
        ('sfx_bee_honey_glug_sweet_01', 0.100),
        ('sfx_bee_honey_glug_sweet_02', 0.100),
        ('sfx_bee_honey_glug_sweet_03', 0.100),
        ('sfx_bee_honey_glug_sweet_04', 0.100),
        ('sfx_bee_honey_glug_sweet_05', 0.100),
        ('sfx_bee_honey_glug_sweet_06', 0.100),
        ('sfx_bee_honey_glug_sweet_07', 0.100),
        ('sfx_bee_honey_glug_sweet_08', 0.100),
        ('sfx_bee_honey_glug_sweet_09', 0.100),
        ('sfx_bee_honey_glug_sweet_10', 0.100),
        ('sfx_bee_honey_glug_sweet_11', 0.100),
    ]),
    ('Ascend', [
        ('sfx_bee_queen_chain_head_ascend_01', 0.850),
        ('sfx_bee_queen_chain_head_ascend_02', 0.850),
        ('sfx_bee_queen_chain_head_ascend_03', 0.850),
        ('sfx_bee_queen_chain_head_ascend_04', 0.850),
    ]),
    ('Descend', [
        ('sfx_level_bee_queen_chain_head_decend_01', 0.850),
        ('sfx_level_bee_queen_chain_head_decend_02', 0.850),
        ('sfx_level_bee_queen_chain_head_decend_03', 0.850),
        ('sfx_level_bee_queen_chain_head_decend_04', 0.850),
    ]),
    ('Spit', [
        ('sfx_level_bee_queen_chain_head_spit_attack_01', 1.000),
        ('sfx_level_bee_queen_chain_head_spit_attack_02', 1.000),
        ('sfx_level_bee_queen_chain_head_spit_attack_03', 1.000),
        ('sfx_level_bee_queen_chain_head_spit_attack_04', 1.000),
    ]),
    ('SpitStart', [
        ('sfx_level_bee_queen_chain_head_spit_start_01', 0.000),
        ('sfx_level_bee_queen_chain_head_spit_start_02', 0.000),
        ('sfx_level_bee_queen_chain_head_spit_start_03', 0.000),
        ('sfx_level_bee_queen_chain_head_spit_start_04', 0.000),
    ]),
    ('Cutlery', [
        ('sfx_bee_queen_intro_cutlery_01', 0.450),
        ('sfx_bee_queen_intro_cutlery_02', 0.450),
        ('sfx_bee_queen_intro_cutlery_03', 0.450),
        ('sfx_bee_queen_intro_cutlery_04', 0.450),
    ]),
    ('Snap', [
        ('sfx_bee_queen_intro_finger_click_01', 0.650),
    ]),
    ('DeathStart', [
        ('sfx_level_bee_airplane_death_start_01', 0.650),
    ]),
    ('PlaneDeath', [
        ('sfx_level_bee_airplane_death_01', 0.650),
        ('sfx_level_bee_airplane_death_02', 0.650),
        ('sfx_level_bee_airplane_death_03', 0.650),
        ('sfx_level_bee_airplane_death_04', 0.650),
        ('sfx_level_bee_airplane_death_05', 0.650),
        ('sfx_level_bee_airplane_death_06', 0.650),
        ('sfx_level_bee_airplane_death_07', 0.650),
        ('sfx_level_bee_airplane_death_08', 0.650),
        ('sfx_level_bee_airplane_death_09', 0.650),
        ('sfx_level_bee_airplane_death_10', 0.650),
        ('sfx_level_bee_airplane_death_11', 0.650),
        ('sfx_level_bee_airplane_death_12', 0.650),
    ]),
    ('DeathHead', [
        ('sfx_level_bee_airplane_death_head_01', 0.650),
        ('sfx_level_bee_airplane_death_head_02', 0.650),
        ('sfx_level_bee_airplane_death_head_03', 0.650),
        ('sfx_level_bee_airplane_death_head_04', 0.650),
        ('sfx_level_bee_airplane_death_head_05', 0.650),
        ('sfx_level_bee_airplane_death_head_06', 0.650),
        ('sfx_level_bee_airplane_death_head_07', 0.650),
        ('sfx_level_bee_airplane_death_head_08', 0.650),
        ('sfx_level_bee_airplane_death_head_09', 0.650),
        ('sfx_level_bee_airplane_death_head_10', 0.650),
        ('sfx_level_bee_airplane_death_head_11', 0.650),
        ('sfx_level_bee_airplane_death_head_12', 0.650),
    ]),
    ('FlyDown', [
        ('sfx_bee_airplane_fly_down', 0.750),
    ]),
    ('Pylon', [
        ('sfx_bee_airplane_pylon_01', 1.000),
        ('sfx_bee_airplane_pylon_02', 1.000),
        ('sfx_bee_airplane_pylon_03', 1.000),
        ('sfx_bee_airplane_pylon_04', 1.000),
    ]),
    ('SawStart', [
        ('sfx_bee_airplane_saw_start', 0.950),
    ]),
    ('SawLoop', [
        ('sfx_bee_airplane_saw_loop', 0.100),
    ]),
    ('SawEnd', [
        ('sfx_bee_airplane_saw_end', 0.750),
    ]),
    ('Antic', [
        ('sfx_bee_queen_spell_antic_01', 0.650),
        ('sfx_bee_queen_spell_antic_04', 0.650),
        ('sfx_bee_queen_spell_antic_05', 0.650),
        ('sfx_bee_queen_spell_antic_06', 0.650),
        ('sfx_bee_queen_spell_antic_07', 0.650),
        ('sfx_bee_queen_spell_antic_08', 0.650),
    ]),
    ('Cast', [
        ('sfx_bee_queen_spell_cast_01', 0.650),
    ]),
    ('Toss', [
        ('sfx_bee_queen_spell_toss_01', 0.750),
    ]),
    ('AttackStart', [
        ('sfx_level_bee_queen_spell_attack_start_01', 0.550),
        ('sfx_level_bee_queen_spell_attack_start_02', 0.550),
        ('sfx_level_bee_queen_spell_attack_start_03', 0.550),
        ('sfx_level_bee_queen_spell_attack_start_04', 0.550),
        ('sfx_level_bee_queen_spell_attack_start_05', 0.550),
        ('sfx_level_bee_queen_spell_attack_start_06', 0.550),
    ]),
    ('AttackLoop', [
        ('sfx_level_bee_queen_attack_loop_01', 0.000),
        ('sfx_level_bee_queen_attack_loop_02', 0.000),
        ('sfx_level_bee_queen_attack_loop_03', 0.000),
    ]),
    ('AttackEnd', [
        ('sfx_level_bee_queen_spell_attack_end_01', 0.250),
        ('sfx_level_bee_queen_spell_attack_end_02', 0.250),
        ('sfx_level_bee_queen_spell_attack_end_03', 0.250),
        ('sfx_level_bee_queen_spell_attack_end_04', 0.250),
        ('sfx_level_bee_queen_spell_attack_end_05', 0.250),
        ('sfx_level_bee_queen_spell_attack_end_06', 0.250),
    ]),
    ('GuardFly', [
        ('sfx_level_bee_guard_flying_loop_01', 0.550),
    ]),
    ('GuardSpawn', [
        ('sfx_level_bee_guard_spawn_01', 0.300),
    ]),
    ('GuardDeath', [
        ('sfx_level_bee_guard_death_voc_01', 0.750),
        ('sfx_level_bee_guard_death_voc_02', 0.750),
        ('sfx_level_bee_guard_death_voc_03', 0.750),
        ('sfx_level_bee_guard_death_voc_04', 0.750),
        ('sfx_level_bee_guard_death_voc_05', 0.750),
        ('sfx_level_bee_guard_death_voc_06', 0.750),
    ]),
    ('IntroVocal', [
        ('sfx_level_bee_queen_intro_vocal_01', 0.650),
    ]),
    ('AscendVoice', [
        ('sfx_level_bee_queen_chain_head_ascend_vocal_01', 0.750),
        ('sfx_level_bee_queen_chain_head_ascend_vocal_02', 0.750),
        ('sfx_level_bee_queen_chain_head_ascend_vocal_03', 0.750),
        ('sfx_level_bee_queen_chain_head_ascend_vocal_04', 0.750),
    ]),
    ('Warning', [
        ('sfx_level_bee_queen_warning_01', 0.550),
        ('sfx_level_bee_queen_warning_02', 0.550),
        ('sfx_level_bee_queen_warning_03', 0.550),
        ('sfx_level_bee_queen_warning_04', 0.550),
    ]),
    ('SpitDelay', [
        ('sfx_level_bee_queen_chain_head_spit_delay_01', 0.400),
        ('sfx_level_bee_queen_chain_head_spit_delay_02', 0.400),
        ('sfx_level_bee_queen_chain_head_spit_delay_03', 0.400),
    ]),
    ('TriangleLoop', [
        ('sfx_level_bee_triangle_loop_01', 0.150),
    ]),
    ('FollowerLoop', [
        ('sfx_level_bee_follower_loop_01', 0.150),
        ('sfx_level_bee_follower_loop_02', 0.150),
    ]),
    ('Shake', [
        ('sfx_level_bee_spell_warning_shake_loop_01', 0.150),
    ]),
    ('TriangleShoot', [
        ('sfx_level_bee_triangle_shoot_01', 0.800),
        ('sfx_level_bee_triangle_shoot_02', 0.800),
        ('sfx_level_bee_triangle_shoot_03', 0.800),
        ('sfx_level_bee_triangle_shoot_04', 0.800),
        ('sfx_level_bee_triangle_shoot_05', 0.800),
        ('sfx_level_bee_triangle_shoot_06', 0.800),
    ]),
    ('TriangleSpawn', [
        ('sfx_level_bee_triangle_spawn_01', 0.650),
        ('sfx_level_bee_triangle_spawn_02', 0.650),
        ('sfx_level_bee_triangle_spawn_03', 0.650),
        ('sfx_level_bee_triangle_spawn_04', 0.650),
    ]),
    ('BulletTurn', [
        ('sfx_level_bee_spit_bullet_turn_01', 0.150),
        ('sfx_level_bee_spit_bullet_turn_02', 0.150),
        ('sfx_level_bee_spit_bullet_turn_03', 0.150),
        ('sfx_level_bee_spit_bullet_turn_04', 0.150),
    ]),
    ('SawContinue', [
        ('sfx_level_bee_airplane_saw_continue_01', 0.450),
    ]),
    ('PlaneIdle', [
        ('sfx_level_bee_airplane_idle_loop_01', 0.150),
    ]),
]

# Alternate recordings not assigned to the fight.
RESERVE = [
    'sfx_bee_airplane_death',
    'sfx_level_bee_airplane_pylon_01',
    'sfx_level_bee_airplane_pylon_02',
    'sfx_level_bee_airplane_pylon_03',
    'sfx_level_bee_airplane_pylon_04',
    'sfx_level_bee_airplane_pylon_05',
    'sfx_level_bee_airplane_pylon_06',
    'sfx_level_bee_queen_spell_fly_down_01',
    'sfx_level_bee_queen_spell_start_01',
    'sfx_level_bee_queen_spell_start_02',
    'sfx_level_bee_queen_spell_start_03',
    'sfx_level_bee_queen_spell_start_04',
    'sfx_level_bee_queen_spell_start_05',
    'sfx_level_bee_queen_spell_start_06',
    'sfx_level_bee_spell_warning_shake_vocal_01',
    'sfx_level_bee_spell_warning_shake_vocal_02',
    'sfx_level_bee_spell_warning_shake_vocal_03',
    'sfx_level_bee_spell_warning_shake_vocal_04',
]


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
    expected = {p.stem for p in (UNITY / 'AudioClip').glob('sfx_*bee_*.ogg')}
    if expected != set(clips) or len(set(clips)) != len(clips):
        raise ValueError(f'Check Bee groups: {expected - set(clips)}')
    audio('bee', 'MUS_HoneyCombHerald_MixB1', clips)
    lines = ['// Generated by tools/pack_bee_audio.py', '#pragma once', 'namespace bee_audio', '{',
             'enum Sound {', *['    ' + key + ',' for key, _ in GROUPS], '    SoundCount', '};',
             f'constexpr int ClipCount = {len(clips)};', 'struct Take { int clip; float volume; };',
             'struct Group { int count; Take takes[12]; };', 'constexpr Group groups[SoundCount] = {',
             *rows, '};', '}', '']
    (ROOT / 'platforms/pc/bee_sfx_table.h').write_text('\n'.join(lines), encoding='utf8')


if __name__ == '__main__':
    pack()
