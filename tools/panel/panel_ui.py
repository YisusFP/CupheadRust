"""Tema oscuro y piezas visuales del panel. No conoce nada del proyecto."""
import re
import tkinter as tk
from tkinter import ttk

COLOR = dict(
    bg='#0f1b2e', bar='#16253d', card='#1b2d49', field='#0d1a2d', line='#2d4670',
    text='#e9eff9', muted='#9db0cc', accent='#ffcf5c', accent_text='#1b2433',
    ok='#6fd39a', warn='#ffcf5c', bad='#ff7b7b', info='#7cc4ff',
    button='#2a4570', hover='#35588c', console='#0a1424')
FONT = 'Segoe UI'
MONO = 'Consolas'

_BAD = re.compile(r'\b(error|failed|fatal|panick?ed|traceback|exception)\b|falló|no se pudo|^Falta\b',re.I)
_WARN = re.compile(r'\b(warning|warn)\b|^Aviso|SIN_ACK|falta instalar|No encontrado',re.I)
_OK = re.compile(r'^✓|test result: ok|^OK\b|\bMATCH\b|disponible$')


def classify(line):
    """Etiqueta de color para una línea de consola: head, ok, warn, bad o None."""
    if line.startswith('▶'):
        return 'head'
    if _OK.search(line):
        return 'ok'
    clean = re.sub(r'\b0 (failed|errors?)\b','',line,flags=re.I)
    if _BAD.search(clean):
        return 'bad'
    if _WARN.search(clean):
        return 'warn'
    return None


def setup_style(win):
    c = COLOR
    win.configure(bg=c['bg'])
    s = ttk.Style(win)
    s.theme_use('clam')
    s.configure('.',font=(FONT,10),background=c['card'],foreground=c['text'],fieldbackground=c['field'],
                bordercolor=c['line'],lightcolor=c['card'],darkcolor=c['card'],troughcolor=c['field'],
                focuscolor=c['accent'])
    s.configure('TFrame',background=c['card'])
    s.configure('Bar.TFrame',background=c['bg'])
    s.configure('TLabel',background=c['card'],foreground=c['text'])
    s.configure('Hint.TLabel',foreground=c['muted'])
    s.configure('Head.TLabel',foreground=c['accent'],font=(FONT,10,'bold'))
    s.configure('Title.TLabel',background=c['bg'],foreground='white',font=(FONT,15,'bold'))
    s.configure('Sub.TLabel',background=c['bg'],foreground=c['muted'],font=(FONT,10))
    s.configure('Task.TLabel',background=c['bar'],foreground=c['accent'])
    s.configure('Strip.TFrame',background=c['bar'])
    s.configure('Bar.TCheckbutton',background=c['bar'],foreground=c['muted'],indicatorbackground=c['field'])
    s.map('Bar.TCheckbutton',background=[('active',c['bar'])],foreground=[('active',c['text'])],
          indicatorbackground=[('selected',c['accent'])])
    s.configure('TButton',width=0,padding=(11,6),background=c['button'],foreground=c['text'],borderwidth=0,relief='flat')
    s.map('TButton',background=[('disabled',c['bar']),('pressed',c['accent']),('active',c['hover'])],
          foreground=[('disabled',c['muted']),('pressed',c['accent_text'])])
    s.configure('Accent.TButton',background=c['accent'],foreground=c['accent_text'],font=(FONT,10,'bold'))
    s.map('Accent.TButton',background=[('disabled',c['bar']),('pressed','#fff0c2'),('active','#ffdc82')],
          foreground=[('disabled',c['muted']),('pressed',c['accent_text']),('active',c['accent_text'])])
    s.configure('Danger.TButton',background='#7a2f3a')
    s.map('Danger.TButton',background=[('disabled',c['bar']),('pressed',c['bad']),('active','#a03a48')],
          foreground=[('disabled',c['muted'])])
    s.configure('Pad.TButton',padding=(0,9),font=(FONT,11,'bold'),anchor='center',width=4)
    s.configure('Tool.TButton',padding=(10,4),background=c['bar'],foreground=c['muted'])
    s.map('Tool.TButton',background=[('active',c['hover'])],foreground=[('active',c['text'])])
    s.configure('TNotebook',background=c['bg'],borderwidth=0,tabmargins=(0,0,0,0),bordercolor=c['line'],
                lightcolor=c['line'],darkcolor=c['line'])
    s.configure('TNotebook.Tab',padding=(15,9),background=c['bar'],foreground=c['muted'],borderwidth=0)
    s.map('TNotebook.Tab',background=[('selected',c['card']),('active',c['button'])],
          foreground=[('selected',c['accent']),('active',c['text'])],
          bordercolor=[('selected',c['line']),('!selected',c['bar'])],
          lightcolor=[('selected',c['card']),('!selected',c['bar'])],
          darkcolor=[('selected',c['card']),('!selected',c['bar'])])
    s.configure('TEntry',padding=6,insertcolor=c['text'],foreground=c['text'])
    s.configure('TSpinbox',padding=5,arrowsize=14,insertcolor=c['text'],foreground=c['text'],
                background=c['button'])
    s.configure('TCheckbutton',background=c['card'],foreground=c['text'],indicatorbackground=c['field'])
    s.map('TCheckbutton',background=[('active',c['card'])],indicatorbackground=[('selected',c['accent'])])
    s.configure('Vertical.TScrollbar',background=c['button'],arrowcolor=c['text'],troughcolor=c['console'],
                bordercolor=c['console'],lightcolor=c['button'],darkcolor=c['button'],gripcount=0)
    s.map('Vertical.TScrollbar',background=[('pressed',c['accent']),('active',c['hover'])],
          lightcolor=[('pressed',c['accent']),('active',c['hover'])],darkcolor=[('pressed',c['accent']),('active',c['hover'])])
    s.configure('Treeview',background=c['console'],fieldbackground=c['console'],foreground=c['text'],
                bordercolor=c['line'],lightcolor=c['console'],darkcolor=c['console'],rowheight=22,font=(FONT,9))
    s.map('Treeview',background=[('selected',c['hover'])],foreground=[('selected','#ffffff')])
    s.configure('Treeview.Heading',background=c['bar'],foreground=c['accent'],bordercolor=c['line'],
                lightcolor=c['bar'],darkcolor=c['bar'],relief='flat',font=(FONT,9,'bold'))
    s.map('Treeview.Heading',background=[('active',c['button'])])
    s.configure('Horizontal.TProgressbar',background=c['accent'],troughcolor=c['field'],bordercolor=c['bar'],
                thickness=6)


def place_tip(x,y,width,height,screen_w,screen_h,widget_top):
    """Recorta la posición de un tooltip para que quede entero en pantalla; si no cabe abajo, va sobre el control."""
    if y+height>screen_h-4:
        y = widget_top-height-6
    return max(0,min(x,screen_w-width-4)),max(0,min(y,screen_h-height-4))


class Tip:
    """Ayuda emergente al dejar el cursor sobre un control."""
    def __init__(self,widget,text):
        self.widget,self.text,self.tip,self.job = widget,text,None,None
        widget.bind('<Enter>',self.schedule,add='+')
        widget.bind('<Leave>',self.hide,add='+')
        widget.bind('<ButtonPress>',self.hide,add='+')

    def schedule(self,_=None):
        self.hide()
        self.job = self.widget.after(450,self.show)

    def show(self):
        self.job = None
        if self.tip or not self.text:
            return
        self.tip = tk.Toplevel(self.widget)
        self.tip.wm_overrideredirect(True)
        self.tip.wm_geometry('+0+0')
        tk.Label(self.tip,text=self.text,justify='left',wraplength=340,bg=COLOR['console'],fg=COLOR['text'],
                 font=(FONT,9),padx=10,pady=7,bd=1,relief='solid').pack()
        self.tip.update_idletasks()
        x,y = place_tip(self.widget.winfo_rootx()+12,self.widget.winfo_rooty()+self.widget.winfo_height()+6,
                        self.tip.winfo_reqwidth(),self.tip.winfo_reqheight(),
                        self.widget.winfo_screenwidth(),self.widget.winfo_screenheight(),self.widget.winfo_rooty())
        self.tip.wm_geometry(f'+{x}+{y}')

    def hide(self,_=None):
        if self.job:
            self.widget.after_cancel(self.job)
            self.job = None
        if self.tip:
            self.tip.destroy()
            self.tip = None


_WHEEL_BOUND = False


def _wheel(event):
    """Rueda del ratón: desplaza la página bajo el cursor, si la hay."""
    w = event.widget
    while isinstance(w,tk.Misc):
        if isinstance(w,ScrollPage):
            return w.scroll(event)
        w = w.master


class ScrollPage(ttk.Frame):
    """Página de pestaña con barra vertical que aparece solo cuando el contenido no cabe."""
    def __init__(self,parent):
        super().__init__(parent)
        self.canvas = tk.Canvas(self,bg=COLOR['card'],highlightthickness=0,bd=0,height=10)
        self.bar = ttk.Scrollbar(self,orient='vertical',command=self.canvas.yview)
        self.canvas.configure(yscrollcommand=self._set)
        self.canvas.pack(side='left',fill='both',expand=True)
        self.body = ttk.Frame(self.canvas,padding=(16,6,16,14))
        self.window = self.canvas.create_window(0,0,anchor='nw',window=self.body)
        self.body.bind('<Configure>',lambda e:self.canvas.configure(scrollregion=self.canvas.bbox('all')))
        self.canvas.bind('<Configure>',lambda e:self.canvas.itemconfigure(self.window,width=e.width))
        global _WHEEL_BOUND
        if not _WHEEL_BOUND:
            _WHEEL_BOUND = True
            self.bind_all('<MouseWheel>',_wheel)

    def _set(self,lo,hi):
        self.bar.set(lo,hi)
        if float(lo)<=0 and float(hi)>=1:
            self.bar.pack_forget()
        elif not self.bar.winfo_ismapped():
            self.bar.pack(side='right',fill='y',before=self.canvas)

    def scroll(self,event):
        if self.bar.winfo_ismapped():
            self.canvas.yview_scroll(int(-event.delta/120) or (-1 if event.delta>0 else 1),'units')


class SortTable(tk.Frame):
    """Tabla ttk.Treeview de tema oscuro; al pulsar un encabezado ordena por esa columna (otra pulsación invierte)."""
    def __init__(self,parent,columns,key,height=7):
        super().__init__(parent,bg=COLOR['card'])
        self.ids = [c for c,_ in columns]
        self.key = key
        self.rows = []
        self.sorted = (None,False)
        self.tree = ttk.Treeview(self,columns=self.ids,show='headings',height=height,selectmode='browse')
        bar = ttk.Scrollbar(self,orient='vertical',command=self.tree.yview)
        self.tree.configure(yscrollcommand=bar.set)
        self.tree.pack(side='left',fill='both',expand=True)
        bar.pack(side='right',fill='y')
        for cid,title in columns:
            self.tree.heading(cid,text=title,command=lambda c=cid:self.sort(c))
            self.tree.column(cid,width=max(58,len(title)*9),anchor='w' if cid in ('level','verdict') else 'e',stretch=True)
        self.titles = dict(columns)
        self.tree.tag_configure('bad',foreground=COLOR['bad'])
        self.tree.tag_configure('warn',foreground=COLOR['warn'])

    def load(self,rows):
        self.rows = list(rows)
        self.sorted = (None,False)
        self.draw()

    def sort(self,column):
        reverse = self.sorted==(column,False)
        self.sorted = (column,reverse)
        self.rows.sort(key=lambda r:self.key(r.get(column)),reverse=reverse)
        self.draw()

    def draw(self):
        self.tree.delete(*self.tree.get_children())
        for cid,title in self.titles.items():
            mark = ' ' + ('▼' if self.sorted[1] else '▲') if self.sorted[0]==cid else ''
            self.tree.heading(cid,text=title+mark)
        for r in self.rows:
            verdict = r.get('verdict','')
            tag = 'bad' if verdict=='DIVERGED' else 'warn' if verdict=='INTERRUPTED' else ''
            self.tree.insert('','end',values=[r.get(c,'') for c in self.ids],tags=(tag,) if tag else ())


def button(parent,text,command,tip=None,kind=None):
    b = ttk.Button(parent,text=text,command=command,style=(kind or '')+'.TButton' if kind else 'TButton')
    b.pack(side='left',padx=(0,6))
    if tip:
        Tip(b,tip)
    return b


def hint(parent,text):
    lab = ttk.Label(parent,text=text,style='Hint.TLabel',justify='left',wraplength=720)
    lab.pack(anchor='w',fill='x',pady=(1,5))
    lab.bind('<Configure>',lambda e:lab.configure(wraplength=max(240,e.width-6)))
    return lab


def heading(parent,text):
    ttk.Label(parent,text=text.upper(),style='Head.TLabel').pack(anchor='w',pady=(12,1))


def row(parent):
    f = ttk.Frame(parent)
    f.pack(fill='x',pady=3)
    return f


class Chip(tk.Frame):
    """Punto de color y texto corto para el encabezado. Estados: ok, warn, bad o gris."""
    def __init__(self,parent,text):
        super().__init__(parent,bg=COLOR['bar'],padx=10,pady=5)
        self.dot = tk.Canvas(self,width=10,height=10,bg=COLOR['bar'],highlightthickness=0)
        self.dot.pack(side='left')
        self.oval = self.dot.create_oval(1,1,9,9,fill=COLOR['muted'],outline='')
        self.label = tk.Label(self,text=text,bg=COLOR['bar'],fg=COLOR['text'],font=(FONT,9))
        self.label.pack(side='left',padx=(7,0))

    def set(self,state,text=None):
        self.dot.itemconfig(self.oval,fill=COLOR.get(state,COLOR['muted']))
        if text is not None and text!=self.label.cget('text'):
            self.label.config(text=text)


class LogView(tk.Frame):
    """Consola de solo lectura con colores por tipo de mensaje y seguimiento automático."""
    LIMIT = 6000

    def __init__(self,parent):
        super().__init__(parent,bg=COLOR['console'])
        self.text = tk.Text(self,bg=COLOR['console'],fg='#d6ebec',insertbackground='white',font=(MONO,10),
                            wrap='word',borderwidth=0,padx=12,pady=8,selectbackground='#2e5b8f',highlightthickness=0)
        bar = ttk.Scrollbar(self,command=self.text.yview)
        self.text.configure(yscrollcommand=bar.set)
        bar.pack(side='right',fill='y')
        self.text.pack(side='left',fill='both',expand=True)
        for tag in ('ok','warn','bad','dim'):
            self.text.tag_configure(tag,foreground=COLOR[{'dim':'muted'}.get(tag,tag)])
        self.text.tag_configure('head',foreground=COLOR['info'],font=(MONO,10,'bold'),spacing1=9)
        self.follow = tk.BooleanVar(value=True)
        self.text.bind('<Key>',self._guard)

    @staticmethod
    def _guard(event):
        if event.state&4 and event.keysym.lower() in ('c','a'):
            return None
        return None if event.keysym in ('Left','Right','Up','Down','Prior','Next','Home','End') else 'break'

    def add(self,line,tag=None):
        tag = tag or classify(line)
        self.text.insert('end',line+'\n',(tag,) if tag else ())
        extra = int(self.text.index('end-1c').split('.')[0])-self.LIMIT
        if extra>0:
            self.text.delete('1.0',f'{extra+500}.0')
        if self.follow.get():
            self.text.see('end')

    def clear(self):
        self.text.delete('1.0','end')

    def contents(self):
        return self.text.get('1.0','end')

    def selection_or_all(self):
        try:
            return self.text.get('sel.first','sel.last')
        except tk.TclError:
            return self.contents()


def build_pad(parent,press):
    """Mando de la PSP: gatillos, cruz, Select/Start y cuatro botones. press(clave) envía el toque."""
    box = ttk.Frame(parent)
    for col,width in ((3,26),(6,26)):
        box.grid_columnconfigure(col,minsize=width)

    def key(r,c,text,name,tip,span=1,style='Pad.TButton'):
        b = ttk.Button(box,text=text,style=style,command=lambda:press(name))
        b.grid(row=r,column=c,columnspan=span,padx=2,pady=2,sticky='ew')
        Tip(b,tip)
    key(0,0,'L','l','Gatillo L',3)
    key(0,7,'R','r','Gatillo R',3)
    key(1,1,'↑','up','Cruz arriba')
    key(2,0,'←','left','Cruz izquierda')
    key(2,2,'→','right','Cruz derecha')
    key(3,1,'↓','down','Cruz abajo')
    key(2,4,'Select','select','Select',style='Tool.TButton')
    key(2,5,'Start','start','Start',style='Tool.TButton')
    key(3,4,'Ajustes PSP\n(L+R+Start)','l+r+start','Abre el menú Ajustes PSP del juego (L + R + Start).',span=2,style='Tool.TButton')
    key(1,8,'△','triangle','Triángulo')
    key(2,7,'□','square','Cuadrado')
    key(2,9,'O','circle','Círculo')
    key(3,8,'X','x','Cruz (X)')
    return box
