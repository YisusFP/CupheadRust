"""El lienzo de la arena: dibuja las figuras de `scene`, y el mouse las elige y las arrastra."""
import sys
import tkinter as tk

from . import scene, schema
from .painter import NEED, Image, photo
from .puppets import corners
from .theme import COLOR, FONT, STYLES

ZOOMS = 0.05, 12.0
ALT = 0x20000 if sys.platform == 'win32' else 0x8  # en Windows 0x8 es Bloq Num
DOT = 5


class ArenaView(tk.Canvas):
    def __init__(self, parent, session, on_status=lambda text: None):
        super().__init__(parent, bg=COLOR['canvas'], highlightthickness=0, takefocus=True)
        self.session, self.status = session, on_status
        self.x, self.y, self.zoom = 0.0, 0.0, 1.0  # punto del mundo en el centro, y pixeles por unidad
        self._shapes, self._drag, self._pan, self._clicked, self._job = [], None, None, None, None
        self._photo, self._photo_on = None, False
        self._framed = True  # sigue encuadrada hasta que se acerque o se desplace a mano
        for event, fn in (('<Configure>', self._resized), ('<ButtonPress-1>', self._press), ('<B1-Motion>', self._move),
                          ('<ButtonRelease-1>', self._release), ('<Double-Button-1>', self._double),
                          ('<Motion>', self._hover), ('<Escape>', self._escape),
                          ('<Button-4>', lambda e: self._wheel(e, 1)), ('<Button-5>', lambda e: self._wheel(e, -1)),
                          ('<MouseWheel>', lambda e: self._wheel(e, e.delta)), ('<Key-f>', lambda e: self.fit())):
            self.bind(event, fn)
        for button in (2, 3):
            self.bind(f'<ButtonPress-{button}>', self._pan_start)
            self.bind(f'<B{button}-Motion>', self._pan_move)
        for key, dx, dy in (('Left', -1, 0), ('Right', 1, 0), ('Up', 0, 1), ('Down', 0, -1)):
            self.bind(f'<{key}>', lambda e, dx=dx, dy=dy: session.nudge(dx, dy))
            self.bind(f'<Shift-{key}>', lambda e, dx=dx, dy=dy: session.nudge(dx * session.grid, dy * session.grid))
        session.listen(lambda what: self.redraw())

    # ---- coordenadas

    def to_screen(self, x, y):
        return (self.winfo_width() / 2 + (x - self.x) * self.zoom, self.winfo_height() / 2 - (y - self.y) * self.zoom)

    def to_world(self, sx, sy):
        return (self.x + (sx - self.winfo_width() / 2) / self.zoom, self.y - (sy - self.winfo_height() / 2) / self.zoom)

    def fit(self):
        """Encuadra la arena completa."""
        a = self.session.level['arena']
        w, h = max(a['max_x'] - a['min_x'], 1) * 1.12, max(a['ceiling_y'] - a['ground_y'], 1) * 1.2
        self.x, self.y = (a['min_x'] + a['max_x']) / 2, (a['ground_y'] + a['ceiling_y']) / 2
        self.zoom = min(max(min(self.winfo_width() / w, self.winfo_height() / h), ZOOMS[0]), ZOOMS[1])
        self._framed = True
        self.redraw()

    def _resized(self, _):
        if self._framed:
            self.fit()
        self.redraw()

    def _wheel(self, e, turn):
        self._framed = False
        x, y = self.to_world(e.x, e.y)
        self.zoom = min(max(self.zoom * (1.15 if turn > 0 else 1 / 1.15), ZOOMS[0]), ZOOMS[1])
        nx, ny = self.to_world(e.x, e.y)  # el punto bajo el mouse no se mueve
        self.x, self.y = self.x + x - nx, self.y + y - ny
        self.redraw()

    def _pan_start(self, e):
        self._framed = False
        self._pan = e.x, e.y, self.x, self.y

    def _pan_move(self, e):
        if self._pan:
            sx, sy, x, y = self._pan
            self.x, self.y = x - (e.x - sx) / self.zoom, y + (e.y - sy) / self.zoom
            self.redraw()

    # ---- mouse

    def _press(self, e):
        self.focus_set()
        x, y = self.to_world(e.x, e.y)
        s, px = self.session, 1 / self.zoom
        if e.state & ALT:  # lo que esta debajo
            shape = scene.pick(self._shapes, x, y, px, s.sel, deeper=True)
            if shape:
                s.select(shape.ref)
            return
        # lo elegido en otra parte (lista, linea de tiempo, Alt+clic) se puede arrastrar aunque algo lo tape
        shape = scene.pick(self._shapes, x, y, px, s.sel if s.sel != self._clicked else None)
        self._drag = [shape, x, y, e.x, e.y, False]

    def _move(self, e):
        if not self._drag or not self._drag[0]:
            return
        shape, x, y, sx, sy, moving = self._drag
        if not moving and abs(e.x - sx) + abs(e.y - sy) < 4:
            return  # todavia es un clic
        if not moving:
            self._drag[5] = True
            self.session.begin_drag(shape)
        wx, wy = self.to_world(e.x, e.y)
        self.session.drag_to(shape, wx - x, wy - y)
        self._hover(e)

    def _release(self, e):
        drag, self._drag = self._drag, None
        if drag and drag[5]:
            self.session.end_drag()
            self._clicked = self.session.sel
        elif drag:
            top = scene.pick(self._shapes, drag[1], drag[2], 1 / self.zoom)
            if top is None or top.ref != scene.PLAYER:
                self._clicked = top.ref if top else ('arena',)
                self.session.select(self._clicked)

    def _double(self, e):
        """Con una ruta elegida, agrega o quita puntos."""
        self._drag = None
        try:
            self.session.toggle_point(*self.to_world(e.x, e.y), 9 / self.zoom)
        except schema.LevelError as err:
            self.status(str(err))

    def _escape(self, _):
        if self._drag and self._drag[5]:
            self._drag = None
            self.session.cancel_drag()

    def _hover(self, e):
        x, y = self.to_world(e.x, e.y)
        self.status(f'x {x:.0f}   y {y:.0f}')
        if not self._drag:
            over = scene.pick(self._shapes, x, y, 1 / self.zoom)
            self.configure(cursor='' if not over else 'fleur' if over.kind != 'dot' else 'hand2')

    # ---- dibujo

    def redraw(self):
        """Pide un repintado; varios cambios seguidos se pintan una sola vez."""
        if not self._job:
            self._job = self.after_idle(self._paint)

    def _paint(self):
        self._job = None
        self.delete('all')
        self._shapes = self.session.shapes()
        sel = self.session.sel
        dressed = self._photo_on = self._draw_sprites()
        self._draw(self._shapes[0], False, fill=not dressed)
        self._draw_grid()
        solid = [s for s in self._shapes[1:] if s.kind in ('box', 'circle', 'poly')]
        for s in () if dressed else solid:  # primero los rellenos y luego los bordes: ninguna tapa el contorno de otra
            self._draw(s, s.ref == sel, outline=False)
        for s in solid:
            self._draw(s, s.ref == sel, fill=False)
        for s in sorted((s for s in self._shapes[1:] if s not in solid), key=lambda s: ('text', 'dot').count(s.kind)):
            self._draw(s, s.ref == sel)
        if self.session.trace:
            self.create_rectangle(1, 1, self.winfo_width() - 2, self.winfo_height() - 2, width=2,
                                  outline=COLOR['accent'])
            self.create_text(14, 12, text='SIMULACIÓN · motor Rust', anchor='nw', fill=COLOR['accent'],
                             font=(FONT, 10, 'bold'))

    def _draw(self, s, chosen, fill=True, outline=True):
        st = STYLES[s.style]
        pts = [c for i in range(0, len(s.pts) // 2 * 2, 2) for c in self.to_screen(s.pts[i], s.pts[i + 1])]
        line, width = ('#ffffff', st.get('width', 1) + 1) if chosen else (st['line'], st.get('width', 1))
        if s.kind == 'text':
            if self._photo_on:  # sobre un dibujo claro no se leeria
                self.create_text(pts[0] + 1, pts[1] + 1, text=s.text, fill=COLOR['canvas'], anchor='nw', font=(FONT, 8))
                line = '#ffffff'
            self.create_text(*pts, text=s.text, fill=line, anchor='nw', font=(FONT, 8))
        elif s.kind == 'dot':
            x, y = pts
            draw = self.create_rectangle if s.part in ('size', 'tip') else self.create_oval
            r = DOT + chosen
            draw(x - r, y - r, x + r, y + r, fill=st['line'], outline='#ffffff' if chosen else COLOR['canvas'], width=2)
        elif s.kind in ('line', 'arrow'):
            self.create_line(*pts, fill=line, width=width, dash=st['dash'] or (), arrowshape=(12, 14, 5),
                             arrow='last' if s.kind == 'arrow' else 'none')
        else:
            if s.kind == 'circle':
                r = s.pts[2] * self.zoom
                pts = [pts[0] - r, pts[1] - r, pts[0] + r, pts[1] + r]
            draw = {'box': self.create_rectangle, 'circle': self.create_oval, 'poly': self.create_polygon}[s.kind]
            draw(*pts, fill=st['fill'] if fill else '', outline=line if outline else '', width=width if outline else 0,
                 dash=(st['dash'] or ()) if outline else ())

    def _draw_sprites(self):
        """Los dibujos del arte.json, detras de todas las formas. True si se pudieron pintar."""
        s, w, h = self.session, self.winfo_width(), self.winfo_height()
        drawn = s.drawn()
        if not drawn or w < 2 or h < 2:
            return False
        if not s.file.painter:  # sin Pillow: el contorno de cada pieza
            for d in drawn:
                pts = [c for p in corners(s.file.art, d) for c in self.to_screen(*p)]
                self.create_polygon(*pts, fill='', outline=COLOR['line'])
            self.create_text(14, h - 14, text=NEED, anchor='sw', fill=COLOR['warn'], font=(FONT, 9))
            return False
        less = 2 if s.playing else 1  # al reproducir, a la mitad: lo que importa es que se mueva parejo
        base = Image.new('RGB', (w // less or 1, h // less or 1), COLOR['canvas'])
        img = s.file.painter.paint(base, drawn, self.x, self.y, self.zoom / less)
        self._photo = photo(img if less == 1 else img.resize((w, h)))
        self.create_image(0, 0, image=self._photo, anchor='nw')
        return True

    def _draw_grid(self):
        step = self.session.grid
        while step * self.zoom < 9:
            step *= 5
        a, w, h = self.session.level['arena'], self.winfo_width(), self.winfo_height()
        (x0, y1), (x1, y0) = self.to_world(0, 0), self.to_world(w, h)
        x0, x1 = max(x0, a['min_x']), min(x1, a['max_x'])
        y0, y1 = max(y0, a['ground_y']), min(y1, a['ceiling_y'])
        if not self.session.snap or self._photo_on or x0 >= x1 or y0 >= y1:
            return
        for k in range(int(x0 // step) + 1, int(x1 // step) + 1):
            (sx, top), (_, low) = self.to_screen(k * step, y1), self.to_screen(k * step, y0)
            self.create_line(sx, top, sx, low, fill=COLOR['grid' if k else 'axis'])
        for k in range(int(y0 // step) + 1, int(y1 // step) + 1):
            (left, sy), (right, _) = self.to_screen(x0, k * step), self.to_screen(x1, k * step)
            self.create_line(left, sy, right, sy, fill=COLOR['grid' if k else 'axis'])
