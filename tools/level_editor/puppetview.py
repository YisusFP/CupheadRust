"""El dibujo de un titere en su ventana: pinta la pose, su esqueleto, y el mouse mueve, gira o cambia el pivote."""
import math
import tkinter as tk
from tkinter import ttk

from . import puppets
from .painter import Image, Painter, photo
from .theme import COLOR, CYAN, YELLOW


class PuppetView(tk.Canvas):
    """`owner` es la ventana: `doc`, `rig`, `part`, `mode`, `pose()`, `pick(pieza)` y `put(valores, seguido)`."""

    def __init__(self, parent, owner):
        super().__init__(parent, bg=COLOR['arena'], highlightthickness=0, width=640, height=480)
        self.owner, self.x, self.y, self.zoom, self.bones = owner, 0.0, 0.0, 1.0, True
        self._photo = self._painter = self._drag = self._pan = None
        for event, fn in (('<ButtonPress-1>', self._press), ('<B1-Motion>', self._move), ('<Configure>', self._sized),
                          ('<ButtonRelease-1>', lambda e: owner.settle()),
                          ('<MouseWheel>', lambda e: self._wheel(e, e.delta)),
                          ('<Button-4>', lambda e: self._wheel(e, 1)), ('<Button-5>', lambda e: self._wheel(e, -1))):
            self.bind(event, fn)
        for b in (2, 3):
            self.bind(f'<ButtonPress-{b}>', lambda e: setattr(self, '_pan', (e.x, e.y, self.x, self.y)))
            self.bind(f'<B{b}-Motion>', self._pan_to)

    # ---- camara

    def to_screen(self, x, y):
        return self.winfo_width() / 2 + (x - self.x) * self.zoom, self.winfo_height() / 2 - (y - self.y) * self.zoom

    def to_world(self, sx, sy):
        return self.x + (sx - self.winfo_width() / 2) / self.zoom, self.y - (sy - self.winfo_height() / 2) / self.zoom

    def fit(self):
        """Encuadra el titere completo."""
        doc, rig = self.owner.doc, self.owner.rig
        drawn = puppets.draw(doc.art, doc.art.rig_ids[rig], self.owner.pose())
        pts = [p for d in drawn for p in puppets.corners(doc.art, d)] or [(-50, -50), (50, 50)]
        (x0, x1), (y0, y1) = ((min(v), max(v)) for v in zip(*pts))
        self.x, self.y = (x0 + x1) / 2, (y0 + y1) / 2
        w, h = max(self.winfo_width(), 50), max(self.winfo_height(), 50)
        self.zoom = min(0.75 * w / max(x1 - x0, 1), 0.75 * h / max(y1 - y0, 1), 6)

    def _sized(self, _):
        self.fit()
        self.redraw()

    def _wheel(self, e, turn):
        x, y = self.to_world(e.x, e.y)
        self.zoom = min(max(self.zoom * (1.15 if turn > 0 else 1 / 1.15), 0.05), 20)
        nx, ny = self.to_world(e.x, e.y)
        self.x, self.y = self.x + x - nx, self.y + y - ny
        self.redraw()

    def _pan_to(self, e):
        sx, sy, x, y = self._pan
        self.x, self.y = x - (e.x - sx) / self.zoom, y + (e.y - sy) / self.zoom
        self.redraw()

    # ---- dibujo

    def _world(self):
        doc = self.owner.doc
        return [m for m, _ in puppets.place(doc.art, doc.art.rig_ids[self.owner.rig], self.owner.pose())]

    def redraw(self):
        self.delete('all')
        o, w, h = self.owner, self.winfo_width(), self.winfo_height()
        art, r = o.doc.art, o.doc.art.rig_ids[o.rig]
        drawn = sorted(puppets.draw(art, r, o.pose()), key=lambda d: d.z)
        if Image and w > 1 and h > 1:
            self._painter = self._painter or Painter(art)
            self._painter.art = art
            img = self._painter.paint(Image.new('RGB', (w, h), COLOR['arena']), drawn, self.x, self.y, self.zoom)
            self._photo = photo(img)
            self.create_image(0, 0, image=self._photo, anchor='nw')
        else:
            for d in drawn:
                self.create_polygon(*(c for p in puppets.corners(art, d) for c in self.to_screen(*p)), fill='',
                                    outline=COLOR['muted'])
        ox, oy = self.to_screen(0, 0)
        self.create_line(ox - 12, oy, ox + 12, oy, fill=COLOR['muted'])
        self.create_line(ox, oy - 12, ox, oy + 12, fill=COLOR['muted'])
        world, first = self._world(), art.rigs[r][0]
        names = list(art.part_ids[r])
        at = [self.to_screen(*m[4:]) for m in world]
        for i, p in enumerate(at if self.bones else ()):
            parent = art.parts[first + i][0]
            if parent < i:
                self.create_line(*at[parent], *p, fill=CYAN, dash=(3, 3))
            self.create_oval(p[0] - 3, p[1] - 3, p[0] + 3, p[1] + 3, fill=CYAN, outline='')
        if o.part in names:
            i = names.index(o.part)
            for d in drawn:
                if d.part == i:
                    pts = [c for p in puppets.corners(art, d) for c in self.to_screen(*p)]
                    self.create_polygon(*pts, fill='', outline=YELLOW, width=2)
            x, y = at[i]
            self.create_oval(x - 6, y - 6, x + 6, y + 6, fill=YELLOW, outline='#000000')
            self.create_text(x + 10, y - 10, text=o.part, fill=YELLOW, anchor='sw')

    # ---- mouse

    def _under(self, x, y):
        """La pieza de mas adelante cuyo dibujo se ve en ese punto."""
        art, r = self.owner.doc.art, self.owner.doc.art.rig_ids[self.owner.rig]
        for d in sorted(puppets.draw(art, r, self.owner.pose()), key=lambda d: -d.z):
            u, v = self._pixel(d, x, y)
            s = art.sprites[d.sprite]
            if 0 <= u < s['w'] and 0 <= v < s['h']:
                if not Image or self._painter.pixel(d.sprite, u, v) > 40:
                    return list(art.part_ids[r])[d.part]
        return None

    def _pixel(self, d, x, y):
        """El pixel del dibujo que cae en ese punto del mundo."""
        s, back = self.owner.doc.art.sprites[d.sprite], puppets.invert(d.at)
        if back is None:
            return -1, -1
        u, v = puppets.apply(back, x, y)
        return u / s['scale'] + s['pivot'][0], s['pivot'][1] - v / s['scale']

    def _press(self, e):
        self.focus_set()
        o, (x, y) = self.owner, self.to_world(e.x, e.y)
        found = self._under(x, y)
        if o.mode.get() == 'mover' or not o.part:  # girar y cambiar el pivote actuan sobre la elegida
            o.pick(found or o.part)
        self._drag = None
        if o.part and (found or o.mode.get() != 'mover') and o.can_move():
            i = o.index()
            world, first = self._world(), o.doc.art.rigs[o.doc.art.rig_ids[o.rig]][0]
            up = o.doc.art.parts[first + i][0]
            back = puppets.invert(world[up] if up < i else puppets.IDENTITY) or puppets.IDENTITY
            self._drag = x, y, back, world[i], list(o.pose()[i])
        if self._drag and o.mode.get() == 'pivote':
            self._move(e)

    def _move(self, e):
        if not self._drag:
            return
        (x0, y0, back, here, was), o = self._drag, self.owner
        x, y = self.to_world(e.x, e.y)
        if o.mode.get() == 'pivote':
            art = o.doc.art
            drawn = next((d for d in puppets.draw(art, art.rig_ids[o.rig], o.pose()) if d.part == o.index()), None)
            if drawn:
                o.move_pivot(*self._pixel(drawn._replace(at=here) if e.type == tk.EventType.ButtonPress else drawn, x, y))
            return
        (ax, ay), (bx, by) = puppets.apply(back, x0, y0), puppets.apply(back, x, y)
        if o.mode.get() == 'mover':
            o.put({'x': was[0] + bx - ax, 'y': was[1] + by - ay}, True)
            return
        turn = math.degrees(math.atan2(by - was[1], bx - was[0]) - math.atan2(ay - was[1], ax - was[0]))
        o.put({'rot': was[2] + (turn + 180) % 360 - 180}, True)


def choose_sprite(win, art, title, label):
    """Pregunta por un dibujo de sprites/. Devuelve su nombre, o None."""
    top, out = tk.Toplevel(win, bg=COLOR['card'], padx=14, pady=12), []
    top.title(title)
    top.transient(win)
    ttk.Label(top, text=label, style='Head.TLabel').pack(anchor='w')
    box = tk.Listbox(top, height=16, width=34, bg=COLOR['field'], fg=COLOR['text'], highlightthickness=0,
                     selectbackground=COLOR['hover'])
    box.insert('end', *art.files)
    box.pack(fill='both', expand=True, pady=8)

    def done(_=None):
        if box.curselection():
            out.append(box.get(box.curselection()[0]))
            top.destroy()
    box.bind('<Double-Button-1>', done)
    ttk.Button(top, text='Elegir', command=done, style='Accent.TButton').pack(anchor='e')
    top.grab_set()
    win.wait_window(top)
    return out[0] if out else None
