"""Abre el juego de PC (builds/pc/cuphead_demake.exe) con el nivel tal como esta en el editor. Sin ventana propia."""
import re
import shutil
import subprocess
import tempfile
from pathlib import Path

from .. import chlvl
from .schema import LevelError
from .simulate import DIFFICULTIES, HIDE

ROOT = Path(__file__).resolve().parents[2]
BUILD = 'build_pc.bat'  # se corre desde la raiz del repo


def program(root=ROOT):
    return Path(root) / 'builds/pc/cuphead_demake.exe'


def state(root=ROOT):
    """'listo', 'falta' (sin compilar) o 'viejo' (el motor o el juego de PC cambiaron desde que se compilo)."""
    exe = program(root)
    if not exe.exists():
        return 'falta'
    built, root = exe.stat().st_mtime, Path(root)
    sources = [p for p in (root / 'core/src').rglob('*.rs') if 'tests' not in p.parts]
    sources += [p for d in ('shared', 'platforms/pc') for p in (root / d).glob('*') if p.suffix in ('.cpp', '.h')]
    return 'viejo' if any(p.stat().st_mtime > built for p in sources) else 'listo'


class Game:
    """Una partida abierta. Lanzarla no espera: el editor pregunta de vez en cuando con `running` y `problem`."""

    def __init__(self, level, difficulty='regular', name='nivel', command=None, root=ROOT, art=None):
        """Empaca `level`, guardado o no, en un .chlvl temporal y abre el juego. `art`: los bytes de su
        .charte. LevelError si no se puede."""
        if difficulty not in DIFFICULTIES:
            raise LevelError(f'No existe la dificultad {difficulty}')
        exe = program(root)
        if command is None and not exe.exists():
            raise LevelError(f'El juego de PC todavía no está compilado.\n\nCorre {BUILD} en la carpeta del '
                             'proyecto y vuelve a intentarlo.')
        data = chlvl.pack(level)
        here = exe.parent if exe.parent.exists() else None
        # el juego abre el archivo con `fopen`: una ruta temporal con letras raras podria no encontrarse
        self.folder = Path(tempfile.mkdtemp(prefix='jugar_', dir=None if tempfile.gettempdir().isascii() else here))
        self.log = self.folder / 'juego.log'
        source = self.folder / (re.sub(r'[^A-Za-z0-9 _.-]', '_', name) + '.chlvl')
        call = [*(command or [str(exe)]), '--custom', str(source), '--difficulty', difficulty]
        try:
            source.write_bytes(data)
            if art:  # el juego lo busca con el mismo nombre
                source.with_suffix('.charte').write_bytes(art)
            with open(self.log, 'wb') as out:
                self.process = subprocess.Popen(call, cwd=here, stdin=subprocess.DEVNULL, stdout=out,
                                                stderr=subprocess.STDOUT, **HIDE)
        except OSError as e:
            self._clean()
            raise LevelError(f'No se pudo abrir el juego: {e.strerror or e}') from e

    def running(self):
        return self.process.poll() is None

    def problem(self):
        """Lo que salio mal hasta ahora, o None. Con la partida terminada, borra sus archivos temporales."""
        code, said = self.process.poll(), ''
        if self.log.exists():
            said = self.log.read_text(encoding='utf-8', errors='replace')
        if code is not None:
            self._clean()
        if 'SAMPLE_SPEC' in said:  # app_args.cpp y app_enter.cpp: no entendio el archivo y abrio el de muestra
            return f'El juego no pudo leer tu nivel y abrió el de muestra. Compílalo de nuevo con {BUILD}.'
        if code:
            last = said.strip().splitlines()[-1:]
            return ': '.join([f'El juego se cerró con un error (código {code})', *last])
        return None

    def stop(self):
        """Cierra la partida, si sigue abierta."""
        if self.running():
            self.process.terminate()
            try:
                self.process.wait(3)
            except subprocess.TimeoutExpired:
                self.process.kill()
                self.process.wait()
        self._clean()

    def _clean(self):
        shutil.rmtree(self.folder, ignore_errors=True)
