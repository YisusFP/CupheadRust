"""La linea de tiempo de abajo: fase, reproduccion, regla y un carril por tipo de evento."""
import time
import tkinter as tk
from tkinter import ttk

from . import lanes
from .poses import FPS
from .theme import COLOR, FONT, LANE_COLOR, blend

GUTTER, RULER, MIN_W, KEY_W = 112, 22, 16, 24
SPAN = 2.0, 120.0
STEPS = 0.1, 0.25, 0.5, 1, 2, 5, 10, 20


class Timeline(ttk.Frame):
    def __init__(self, parent, session):
        super().__init__(parent, style='Bar.TFrame')
        self.session = session
        self.begin, self.span = 0.0, 12.0  # segundos visibles
        self._spots, self._drag, self._last, self._job = [], None, 0.0, None
        bar = ttk.Frame(self, style='Bar.TFrame')
        bar.pack(fill='x', padx=8, pady=(6, 4))
        self.phase = tk.IntVar(value=session.ph)
        self.phase_buttons = []
        for p in range(4):
            b = ttk.Radiobutton(bar, text=f'Fase {p}', value=p, variable=self.phase, style='Phase.Toolbutton',
                                command=lambda: session.set_phase(self.phase.get()), takefocus=False)
            b.pack(side='left', padx=(0, 2))
            self.phase_buttons.append(b)
        ttk.Button(bar, text='⏮', style='Bar.TButton', takefocus=False,
                   command=lambda: session.set_time(0)).pack(side='left', padx=(14, 2))
        self.play = ttk.Button(bar, text='▶  Reproducir', style='Accent.TButton', command=session.toggle_play,
                               takefocus=False)
        self.play.pack(side='left')
        self.clock = ttk.Label(bar, style='Time.TLabel')
        self.clock.pack(side='left', padx=14)
        self.leave = ttk.Button(bar, text='✕  Volver a la edición', command=lambda: session.watch(None),
                                takefocus=False)
        self.hint = ttk.Label(bar, style='Bar.TLabel')
        self.hint.pack(side='right')
        self.canvas = tk.Canvas(self, bg=COLOR['canvas'], highlightthickness=0, height=170)
        self.canvas.pack(fill='both', expand=True)
        for event, fn in (('<Configure>', lambda e: self.redraw()), ('<ButtonPress-1>', self._press),
                          ('<B1-Motion>', self._move), ('<ButtonRelease-1>', self._release), ('<Double-1>', self._jump),
                          ('<Escape>', self._escape), ('<MouseWheel>', lambda e: self._wheel(e, e.delta)),
                          ('<Button-4>', lambda e: self._wheel(e, 1)), ('<Button-5>', lambda e: self._wheel(e, -1))):
            self.canvas.bind(event, fn)
        session.listen(self._told)
        self._told(('level', 'time'))

    # ---- estado

    def _told(self, what):
        s = self.session
        self.phase.set(s.ph)
        used = s.level['boss'].get('n_phases', 1)
        for p, b in enumerate(self.phase_buttons):
            b.state(['!disabled' if (p < used and s.reached(p)) or p == s.ph else 'disabled'])
        self.play.configure(text='⏸  Pausa' if s.playing else '▶  Reproducir')
        self.clock.configure(text=f'{s.t:6.2f} s')
        if s.trace:
            self.hint.configure(text=f'Simulación: cuadro {int(s.frame) + 1} de {len(s.trace)}')
            self.leave.pack(side='right', padx=(10, 0), before=self.hint)
        else:
            self.hint.configure(text=f'La fase se muestra {s.length():g} s y vuelve a empezar')
            self.leave.pack_forget()
        if s.playing and not self._last:
            self._last = time.perf_counter()
            self.after(1000 // FPS, self._tick)
        if 'phase' in what:
            self.begin = 0.0
        if 'time' in what and not self.begin <= s.t <= self.begin + self.span * 0.96:
            self.begin = max(s.t - (0 if s.playing else self.span * 0.5), 0.0) if s.t else 0.0
        self.redraw()

    def _tick(self):
        if not self.session.playing:
            self._last = 0.0
            return
        now = time.perf_counter()
        self.after(1000 // FPS, self._tick)
        last, self._last = self._last, now
        self.session.advance(min(now - last, 0.1))

    # ---- coordenadas

    @staticmethod
    def _least(lane):
        return KEY_W if lane == 'keys' else MIN_W

    def _scale(self):
        return max(self.canvas.winfo_width() - GUTTER - 12, 50) / self.span

    def to_x(self, t):
        return GUTTER + (t - self.begin) * self._scale()

    def to_t(self, x):
        return self.begin + (x - GUTTER) / self._scale()

    # ---- mouse

    def _at(self, x, y):
        return next((s for s in reversed(self._spots) if s[0] <= x <= s[2] and s[1] <= y <= s[3]), None)

    def _press(self, e):
        self.canvas.focus_set()
        spot = self._at(e.x, e.y) if e.y > RULER else None
        if spot:
            self.session.select(spot[4])
            self._drag = [spot[4], spot[5], e.x, False]
        else:
            self._drag = [None, 0, e.x, True]
            self._move(e)

    def _move(self, e):
        if not self._drag:
            return
        ref, at, x, moving = self._drag
        if ref is None:
            self.session.set_time(self.to_t(max(e.x, GUTTER)))
            return
        if not moving and abs(e.x - x) < 4:
            return
        if not moving:
            self._drag[3] = True
            self.session.doc.begin('Mover en el tiempo')
        self.session.drag_time(ref, at + (e.x - x) / self._scale(), at)

    def _release(self, _):
        drag, self._drag = self._drag, None
        if drag and drag[0] and drag[3]:
            self.session.end_drag()

    def _escape(self, _):
        if self._drag and self._drag[0] and self._drag[3]:
            self.session.cancel_drag(self._drag[0])
        self._drag = None

    def _jump(self, e):
        """Doble clic en un evento: el cursor va a su instante."""
        spot = self._at(e.x, e.y)
        if spot:
            self.session.set_time(spot[5])

    def _wheel(self, e, turn):
        """Acerca o aleja alrededor del mouse; con Shift se desplaza."""
        if e.state & 1:
            self.begin = max(self.begin - (1 if turn > 0 else -1) * self.span * 0.1, 0)
        else:
            t = self.to_t(max(e.x, GUTTER))
            self.span = min(max(self.span / 1.2 if turn > 0 else self.span * 1.2, SPAN[0]), SPAN[1])
            self.begin = max(t - (max(e.x, GUTTER) - GUTTER) / self._scale(), 0)
        self.redraw()

    # ---- dibujo

    def redraw(self):
        if not self._job:
            self._job = self.after_idle(self._paint)

    def _paint(self):
        self._job = None
        c, s, w, h = self.canvas, self.session, self.canvas.winfo_width(), self.canvas.winfo_height()
        c.delete('all')
        self._spots = []
        found = lanes.events(s.level, s.ph)
        packed = {n: lanes.rows(found[n], self._least(n) / self._scale()) for n, _ in lanes.LANES}
        deep = {n: 1 + max((r for r, _ in packed[n]), default=0) for n in packed}
        row = min(max((h - RULER) / sum(deep.values()), 9), 22)
        c.create_rectangle(self.to_x(s.length()), RULER, w, h, fill=COLOR['bg'], width=0)
        self._ruler(w, h)
        y = RULER
        for n, name in lanes.LANES:
            for r, e in packed[n]:
                self._event(n, e, y + r * row + 1, y + (r + 1) * row - 1, w)
            y += deep[n] * row
            c.create_line(0, y, w, y, fill=COLOR['grid'])
        c.create_rectangle(0, RULER, GUTTER, h, fill=COLOR['bar'], width=0)  # tapa lo que quedo a la izquierda
        y = RULER
        for n, name in lanes.LANES:
            c.create_text(8, y + deep[n] * row / 2, text=name, anchor='w', fill=LANE_COLOR[n], font=(FONT, 8))
            y += deep[n] * row
        x = self.to_x(s.t)
        if x >= GUTTER:
            c.create_line(x, 0, x, h, fill=COLOR['accent'], width=2)
            c.create_polygon(x - 6, 0, x + 6, 0, x, 9, fill=COLOR['accent'])

    def _ruler(self, w, h):
        c, scale = self.canvas, self._scale()
        step = next((v for v in STEPS if v * scale >= 45), STEPS[-1])
        c.create_rectangle(0, 0, w, RULER, fill=COLOR['bar'], width=0)
        k = int(self.begin / step)
        while (x := self.to_x(k * step)) < w:
            if x >= GUTTER - 1:
                c.create_line(x, RULER, x, h, fill=COLOR['grid'])
                c.create_text(x + 3, RULER / 2 + 2, text=f'{k * step:g}', anchor='w', fill=COLOR['muted'],
                              font=(FONT, 8))
            k += 1
        trace = self.session.trace
        for hit in trace.report['hits'] if trace else ():  # los golpes que recibio el jugador
            if trace.phases[hit] == self.session.ph and (x := self.to_x(trace.times[hit])) >= GUTTER:
                c.create_line(x, RULER - 7, x, RULER, fill=COLOR['bad'], width=2)

    def _event(self, lane, e, y0, y1, w):
        c, color, scale = self.canvas, LANE_COLOR[lane], self._scale()
        wide, chosen = max(e.secs * scale, self._least(lane)), e.ref == self.session.sel
        times = [e.at]
        while e.repeat and times[-1] < self.session.length() and self.to_x(times[-1]) < w and len(times) < 400:
            times.append(times[-1] + e.repeat)
        for t in times[:0:-1]:  # las repeticiones, apagadas
            x = self.to_x(t)
            if GUTTER < x + wide and x < w and e.repeat * scale > 4:
                c.create_rectangle(x, y0 + 2, x + wide, y1 - 2, fill=blend(color, COLOR['canvas'], 0.22), width=0)
        x = self.to_x(e.at)
        if x > w or x + wide < GUTTER:
            return
        c.create_rectangle(x, y0, x + wide, y1, fill=blend(color, COLOR['canvas'], 0.15 if e.dim else 0.85),
                           outline='#ffffff' if chosen else color, width=2 if chosen else 1,
                           dash=(3, 2) if e.dim else ())
        c.create_text(x + 4, (y0 + y1) / 2, text=e.label, anchor='w', font=(FONT, 7, 'bold'),
                      fill=color if e.dim else COLOR['accent_text'])
        self._spots.append((x, y0, x + wide, y1, e.ref, e.at))
