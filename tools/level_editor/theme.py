"""Colores del editor (los del panel de herramientas) y como se pinta cada estilo de figura."""
from tkinter import ttk

COLOR = dict(bg='#0f1b2e', bar='#16253d', card='#1b2d49', field='#0d1a2d', line='#2d4670', text='#e9eff9',
             muted='#9db0cc', accent='#ffcf5c', accent_text='#1b2433', ok='#6fd39a', warn='#ffcf5c', bad='#ff7b7b',
             button='#2a4570', hover='#35588c', canvas='#0a1424', arena='#101f36', grid='#182a45', axis='#27415f')
FONT = 'Segoe UI'
GREEN, RED, ORANGE, YELLOW = '#5fd68b', '#ff5d5d', '#ff9f43', '#ffd84d'
BLUE, CYAN, PINK, PURPLE, GRAY = '#6fa8ff', '#5fd9e8', '#ff7ac6', '#b79bff', '#8fa3c0'


def blend(color, over, k):
    """`color` con opacidad `k` sobre `over` (tkinter no tiene transparencia)."""
    a, b = (tuple(int(c[i:i + 2], 16) for i in (1, 3, 5)) for c in (color, over))
    return '#' + ''.join(f'{round(y + (x - y) * k):02x}' for x, y in zip(a, b))


def style(line, fill=0.0, width=2, dash=None):
    return dict(line=line, fill=blend(line, COLOR['arena'], fill) if fill else '', width=width, dash=dash)


STYLES = {
    'arena': dict(line=COLOR['line'], fill=COLOR['arena'], width=1, dash=None),
    'ground': style('#c9d6ea', width=3), 'pit': style(RED, width=4),
    'body': style(GRAY, 0.10, dash=(6, 4)), 'body_hurt': style(GREEN, 0.12),
    'hurt': style(GREEN, 0.28), 'hazard': style(RED, 0.28), 'both': style(ORANGE, 0.30),
    'hurt_gated': style(YELLOW, 0.10, dash=(5, 4)), 'hazard_gated': style(YELLOW, 0.10, dash=(5, 4)),
    'both_gated': style(YELLOW, 0.10, dash=(5, 4)), 'off': style(GRAY, width=1, dash=(2, 4)),
    'key': style(CYAN, 1), 'key_box': style(CYAN, width=2, dash=(3, 3)),
    'plat': style(BLUE, 0.55), 'route': style('#5c7aa8', width=1, dash=(4, 4)),
    'beam': style(PURPLE, 0.75), 'beam_warn': style(PURPLE, 0.12, width=1, dash=(6, 3)),
    'minion': style('#d9a066', 0.45), 'minion_pink': style(PINK, 0.35), 'spawn': style('#d9a066', dash=(4, 4)),
    'switch': style(PINK, 0.45, width=3), 'move': style(YELLOW, 1), 'jump': style(YELLOW, width=2, dash=(3, 4)),
    'start': style('#ffffff', 1), 'shot': style('#ffffff', 0.25), 'size': style('#ffffff', 1),
    'switch_off': style('#7d4a66', 0.2, dash=(3, 3)), 'proj': style('#ffffff', 0.55), 'proj_pink': style(PINK, 0.75),
    'bullet': style(CYAN, 0.8, width=1), 'player_real': style(CYAN, 0.18), 'player_hit': style(RED, 0.45, width=3),
    'path': style('#7fe0a8', width=1, dash=(6, 5)), 'path_on': style('#7fe0a8', 1, width=2),
    'plane': style('#ffffff', 0.12),
    'player': style('#c9d6ea', 0.10, width=1, dash=(2, 2)),
    'reach_jump': style('#7fe0a8', width=2, dash=(4, 4)), 'reach_dash': style('#7cc4ff', width=2, dash=(4, 4)),
    'reach_parry': style(PINK, width=2, dash=(2, 4)), 'reach_limit': style('#7fe0a8', width=1, dash=(1, 3)),
    'reach_none': dict(line='#ff9f8a'), 'label': dict(line='#ffffff'), 'note': dict(line=COLOR['muted'])}
LANE_COLOR = {'triggers': '#e9eff9', 'groups': '#8fe0c0', 'moves': YELLOW, 'beams': PURPLE, 'minions': '#d9a066',
              'cues': '#ff9f8a', 'keys': CYAN, 'rides': '#ffb84d', 'waves': '#7fe0a8'}


def setup(win):
    c = COLOR
    win.configure(bg=c['bg'])
    s = ttk.Style(win)
    s.theme_use('clam')
    s.configure('.', font=(FONT, 10), background=c['card'], foreground=c['text'], fieldbackground=c['field'],
                bordercolor=c['line'], lightcolor=c['card'], darkcolor=c['card'], troughcolor=c['field'],
                focuscolor=c['accent'], insertcolor=c['text'], arrowcolor=c['text'])
    s.configure('Bar.TFrame', background=c['bar'])
    s.configure('Bar.TLabel', background=c['bar'], foreground=c['muted'])
    s.configure('Time.TLabel', background=c['bar'], foreground=c['accent'], font=('Consolas', 13, 'bold'))
    s.configure('Head.TLabel', foreground=c['accent'], font=(FONT, 12, 'bold'))
    s.configure('Hint.TLabel', foreground=c['muted'], font=(FONT, 9))
    s.configure('Bad.TLabel', foreground=c['bad'], font=(FONT, 9))
    for name, bg in (('TButton', c['button']), ('Bar.TButton', c['bar'])):
        s.configure(name, padding=(10, 5), width=0, background=bg, borderwidth=0, relief='flat')
        s.map(name, background=[('disabled', c['bar']), ('pressed', c['accent']), ('active', c['hover'])],
              foreground=[('disabled', '#5a6d8a'), ('pressed', c['accent_text'])])
    s.configure('Accent.TButton', background=c['accent'], foreground=c['accent_text'], font=(FONT, 10, 'bold'))
    s.map('Accent.TButton', background=[('active', '#ffdc82')], foreground=[('active', c['accent_text'])])
    s.configure('TMenubutton', padding=(10, 5), background=c['button'], borderwidth=0, relief='flat')
    s.map('TMenubutton', background=[('active', c['hover'])])
    s.configure('Phase.Toolbutton', padding=(10, 5), background=c['bar'], foreground=c['muted'], relief='flat')
    s.map('Phase.Toolbutton', background=[('selected', c['accent']), ('disabled', c['bar']), ('active', c['hover'])],
          foreground=[('disabled', '#46587a'), ('selected', c['accent_text']), ('active', c['text'])])
    for name, bg in (('TCheckbutton', c['card']), ('Bar.TCheckbutton', c['bar'])):
        s.configure(name, background=bg, indicatorbackground=c['field'])
        s.map(name, background=[('active', bg)], indicatorbackground=[('selected', c['accent'])])
    s.configure('TEntry', padding=4)
    s.map('TEntry', bordercolor=[('invalid', c['bad']), ('focus', c['accent'])])
    s.configure('TCombobox', padding=4, background=c['button'], selectbackground=c['field'],
                selectforeground=c['text'])
    s.map('TCombobox', fieldbackground=[('readonly', c['field'])], foreground=[('readonly', c['text'])],
          bordercolor=[('focus', c['accent'])])
    s.configure('TSpinbox', padding=4, background=c['button'], arrowsize=12)
    s.configure('Vertical.TScrollbar', background=c['button'], troughcolor=c['canvas'], bordercolor=c['canvas'],
                gripcount=0)
    s.map('Vertical.TScrollbar', background=[('active', c['hover'])])
    s.configure('Treeview', background=c['field'], fieldbackground=c['field'], foreground=c['text'], rowheight=22,
                font=(FONT, 9), lightcolor=c['field'], darkcolor=c['field'])
    s.map('Treeview', background=[('selected', c['hover'])], foreground=[('selected', '#ffffff')])
    s.configure('TPanedwindow', background=c['bg'])
    win.option_add('*TCombobox*Listbox.background', c['field'])
    win.option_add('*TCombobox*Listbox.foreground', c['text'])
    win.option_add('*TCombobox*Listbox.selectBackground', c['hover'])
    for key, color in (('background', c['card']), ('foreground', c['text']), ('activeBackground', c['hover']),
                       ('activeForeground', '#ffffff'), ('selectColor', c['accent'])):
        win.option_add(f'*Menu.{key}', color)
