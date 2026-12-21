"""Corre `sim_chlvl` (core/examples), que juega el nivel con el motor real, y lee su traza. Sin ventana."""
import os
import shutil
import subprocess
import tempfile
from pathlib import Path

from .. import chlvl
from .schema import LevelError
from .trace import Trace

CORE = Path(__file__).resolve().parents[2] / 'core'
BUILD = ['cargo', 'build', '--example', 'sim_chlvl', '--offline', '--release']
DIFFICULTIES = {'simple': 'Simple', 'regular': 'Regular', 'expert': 'Expert'}
BOTS = {'basico': 'Juega (esquiva, dispara, hace parry)', 'dispara': 'Dispara sin moverse', 'quieto': 'No hace nada'}
FPS, MAX_SECS = 60, 600
HIDE = {'creationflags': 0x08000000} if os.name == 'nt' else {}  # Windows: sin abrir una consola


def program(core=CORE):
    """Donde deja cargo el simulador."""
    target = Path(os.environ.get('CARGO_TARGET_DIR') or core / 'target')
    return target / 'release/examples' / ('sim_chlvl.exe' if os.name == 'nt' else 'sim_chlvl')


def state(core=CORE):
    """'listo', 'falta' (sin compilar) o 'viejo' (el motor cambio desde que se compilo)."""
    exe = program(core)
    if not exe.exists():
        return 'falta'
    built = exe.stat().st_mtime
    sources = [core / 'Cargo.toml', *(core / 'examples').rglob('*.rs')]
    sources += [p for p in (core / 'src').rglob('*.rs') if 'tests' not in p.parts]
    return 'viejo' if any(p.stat().st_mtime > built for p in sources if p.exists()) else 'listo'


def _call(command, timeout, **kw):
    try:
        done = subprocess.run(command, capture_output=True, text=True, encoding='utf-8', errors='replace',
                              timeout=timeout, **HIDE, **kw)
    except subprocess.TimeoutExpired:
        raise LevelError(f'Tardó más de {timeout} s y se detuvo') from None
    except OSError as e:
        raise LevelError(f'No se pudo ejecutar {command[0]}: {e.strerror or e}') from e
    return done


def build(core=CORE):
    """Compila el simulador (cerca de un minuto la primera vez). LevelError con lo que dijo cargo si falla."""
    if not shutil.which(BUILD[0]):
        raise LevelError('No encuentro cargo. Instala Rust, o compila en otra terminal, dentro de core:\n'
                         + ' '.join(BUILD))
    done = _call(BUILD, 900, cwd=core)
    if done.returncode:
        lines = done.stderr.splitlines()
        first = next((i for i, line in enumerate(lines) if line.startswith('error')), max(len(lines) - 12, 0))
        raise LevelError('No compiló:\n' + '\n'.join(lines[first:first + 12]))
    # cargo no toca el ejecutable si nada de lo que usa cambio: que no vuelva a salir como viejo
    if program(core).exists():
        os.utime(program(core))


def run(level, difficulty='regular', bot='basico', secs=60, command=None):
    """Simula el nivel tal como esta en el editor, guardado o no, y devuelve su `Trace`."""
    data = chlvl.pack(level)
    with tempfile.TemporaryDirectory(prefix='sim_chlvl_') as folder:
        source, out = Path(folder, 'nivel.chlvl'), Path(folder, 'trace.json')
        source.write_bytes(data)
        frames = round(min(max(secs, 1), MAX_SECS) * FPS)
        done = _call([*(command or [str(program())]), str(source), '--difficulty', difficulty, '--bot', bot,
                      '--frames', str(frames), '--out', str(out)], 120)
        if done.returncode or not out.exists():
            why = done.stderr.strip() or f'terminó con el código {done.returncode}'
            raise LevelError(f'El simulador falló: {why}')
        try:
            return Trace.read(out, level)
        except ValueError as e:
            raise e if isinstance(e, LevelError) else LevelError(f'No se entiende la traza: {e}') from e
