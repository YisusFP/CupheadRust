"""Sound bank for Fiery Frolic. Keep legacy PC indices 0..7."""
from pack_isle2 import ROOT, UNITY, audio

# Unique AudioSources and levels from scene_level_dragon. Meteor spit has no assigned clip.
GROUPS = [
    ('Meteor', [
        ('sfx_level_dragon_meteor_attack_01', 0.500),
        ('sfx_level_dragon_meteor_attack_02', 0.500),
        ('sfx_level_dragon_meteor_attack_03', 0.500),
        ('sfx_level_dragon_meteor_attack_04', 0.500),
    ]),
    ('Ring', [
        ('sfx_level_dragon_peashot_fire_01', 0.500),
        ('sfx_level_dragon_peashot_fire_02', 0.500),
        ('sfx_level_dragon_peashot_fire_03', 0.500),
        ('sfx_level_dragon_peashot_fire_04', 0.500),
        ('sfx_level_dragon_peashot_fire_05', 0.500),
        ('sfx_level_dragon_peashot_fire_06', 0.500),
        ('sfx_level_dragon_peashot_fire_07', 0.500),
        ('sfx_level_dragon_peashot_fire_08', 0.500),
        ('sfx_level_dragon_peashot_fire_09', 0.500),
    ]),
    ('Tail', [
        ('sfx_level_dragon_tail_appear', 0.400),
    ]),
    ('Intro', [
        ('sfx_level_dragon_left_dragon_intro', 0.750),
    ]),
    ('Jump', [
        ('sfx_level_dragon_fire_marcher_B_jump_start_01', 0.650),
        ('sfx_level_dragon_fire_marcher_B_jump_start_02', 0.650),
        ('sfx_level_dragon_fire_marcher_B_jump_start_03', 0.650),
        ('sfx_level_dragon_fire_marcher_B_jump_start_04', 0.650),
        ('sfx_level_dragon_fire_marcher_B_jump_start_05', 0.650),
        ('sfx_level_dragon_fire_marcher_B_jump_start_06', 0.650),
        ('sfx_level_dragon_fire_marcher_B_jump_start_07', 0.650),
        ('sfx_level_dragon_fire_marcher_B_jump_start_08', 0.650),
        ('sfx_level_dragon_fire_marcher_B_jump_start_09', 0.650),
        ('sfx_level_dragon_fire_marcher_B_jump_start_10', 0.650),
        ('sfx_level_dragon_fire_marcher_B_jump_start_11', 0.650),
        ('sfx_level_dragon_fire_marcher_B_jump_start_12', 0.650),
    ]),
    ('Grow', [
        ('sfx_level_dragon_three_dragon_intro_01', 0.750),
    ]),
    ('Head', [
        ('sfx_level_dragon_three_dragon_head_attack_01', 0.550),
        ('sfx_level_dragon_three_dragon_head_attack_02', 0.550),
        ('sfx_level_dragon_three_dragon_head_attack_03', 0.550),
    ]),
    ('Burst', [
        ('sfx_level_dragon_three_dragon_head_b_torch_attack_burst_01', 0.550),
        ('sfx_level_dragon_three_dragon_head_b_torch_attack_burst_02', 0.550),
        ('sfx_level_dragon_three_dragon_head_b_torch_attack_burst_03', 0.550),
    ]),
    ('Dash', [
        ('sfx_level_dragon_dragon_dash', 0.750),
    ]),
    ('Crouch', [
        ('sfx_level_dragon_fire_marcher_B_crouch_start_01', 0.650),
        ('sfx_level_dragon_fire_marcher_B_crouch_start_02', 0.650),
        ('sfx_level_dragon_fire_marcher_B_crouch_start_03', 0.650),
        ('sfx_level_dragon_fire_marcher_B_crouch_start_04', 0.650),
        ('sfx_level_dragon_fire_marcher_B_crouch_start_05', 0.650),
        ('sfx_level_dragon_fire_marcher_B_crouch_start_06', 0.650),
        ('sfx_level_dragon_fire_marcher_B_crouch_start_07', 0.650),
        ('sfx_level_dragon_fire_marcher_B_crouch_start_08', 0.650),
        ('sfx_level_dragon_fire_marcher_B_crouch_start_09', 0.650),
        ('sfx_level_dragon_fire_marcher_B_crouch_start_10', 0.650),
    ]),
    ('FireEnd', [
        ('sfx_level_dragon_left_dragon_fire_end', 0.400),
    ]),
    ('FireLoop', [
        ('sfx_level_dragon_left_dragon_fire_loop', 0.250),
    ]),
    ('FireStart', [
        ('sfx_level_dragon_left_dragon_fire_start', 0.750),
    ]),
    ('SmokeEnd', [
        ('sfx_level_dragon_left_dragon_smoke_end', 0.400),
    ]),
    ('SmokeLoop', [
        ('sfx_level_dragon_left_dragon_smoke_loop', 0.350),
    ]),
    ('SmokeStart', [
        ('sfx_level_dragon_left_dragon_smoke_start', 0.500),
    ]),
    ('Tongue', [
        ('sfx_level_dragon_left_dragon_tongue_intro', 0.700),
    ]),
    ('MeteorFlight', [
        ('sfx_level_dragon_meteor_a_loop', 0.000),
    ]),
    ('Anticipation', [
        ('sfx_level_dragon_meteor_anticipation_loop', 0.100),
    ]),
    ('MeteorStart', [
        ('sfx_level_dragon_meteor_start_01', 0.600),
        ('sfx_level_dragon_meteor_start_02', 0.600),
        ('sfx_level_dragon_meteor_start_03', 0.600),
        ('sfx_level_dragon_meteor_start_04', 0.600),
    ]),
    ('Wings', [
        ('sfx_level_dragon_peashot_idle_loop', 0.200),
    ]),
    ('EyeIn', [
        ('sfx_level_dragon_peashot_in', 0.400),
    ]),
    ('EyeOut', [
        ('sfx_level_dragon_peashot_out', 0.400),
    ]),
    ('TailAttack', [
        ('sfx_level_dragon_tail_attack', 0.400),
    ]),
    ('Death', [
        ('sfx_level_dragon_three_dragon_death_01', 0.750),
    ]),
    ('Torch', [
        ('sfx_level_dragon_three_dragon_head_b_torch_attack_loop_01', 0.550),
        ('sfx_level_dragon_three_dragon_head_b_torch_attack_loop_02', 0.550),
    ]),
    ('ContinueTorch', [
        ('sfx_level_dragon_three_dragon_head_b_torch_continue_one_01', 0.550),
        ('sfx_level_dragon_three_dragon_head_b_torch_continue_one_02', 0.550),
        ('sfx_level_dragon_three_dragon_head_b_torch_continue_one_03', 0.550),
    ]),
    ('TorchEnd', [
        ('sfx_level_dragon_three_dragon_head_b_torch_end_01', 0.550),
        ('sfx_level_dragon_three_dragon_head_b_torch_end_02', 0.550),
        ('sfx_level_dragon_three_dragon_head_b_torch_end_03', 0.550),
    ]),
    ('WarningTwo', [
        ('sfx_level_dragon_three_dragon_head_b_torch_warning_2_start_01', 0.550),
        ('sfx_level_dragon_three_dragon_head_b_torch_warning_2_start_02', 0.550),
        ('sfx_level_dragon_three_dragon_head_b_torch_warning_2_start_03', 0.550),
    ]),
    ('WarningOne', [
        ('sfx_level_dragon_torch_warning_1_start_01', 0.500),
        ('sfx_level_dragon_torch_warning_1_start_02', 0.500),
        ('sfx_level_dragon_torch_warning_1_start_03', 0.500),
    ]),
    ('Thunder', [
        ('sfx_level_dragon_castlethunder_01', 0.600),
        ('sfx_level_dragon_castlethunder_02', 0.800),
        ('sfx_level_dragon_castlethunder_03', 1.000),
        ('sfx_level_dragon_castlethunder_04', 0.800),
        ('sfx_level_dragon_castlethunder_05', 1.000),
        ('sfx_level_dragon_castlethunder_06', 0.500),
        ('sfx_level_dragon_castlethunder_07', 0.700),
        ('sfx_level_dragon_castlethunder_08', 0.650),
    ]),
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
    expected = {p.stem for p in (UNITY / 'AudioClip').glob('sfx_level_dragon*.ogg')}
    if expected != set(clips) or len(set(clips)) != len(clips):
        raise ValueError(f'Check Grim groups: {expected - set(clips)}')
    audio('grim', 'MUS_FieryFrolic_MixB3', clips)
    lines = ['// Generated by tools/pack_grim_audio.py', '#pragma once', 'namespace grim_audio', '{',
             'enum Sound {', *['    ' + key + ',' for key, _ in GROUPS], '    SoundCount', '};',
             f'constexpr int ClipCount = {len(clips)};', 'struct Take { int clip; float volume; };',
             'struct Group { int count; Take takes[12]; };', 'constexpr Group groups[SoundCount] = {',
             *rows, '};', '}', '']
    (ROOT / 'platforms/pc/grim_sfx_table.h').write_text('\n'.join(lines), encoding='utf8')


if __name__ == '__main__':
    pack()
