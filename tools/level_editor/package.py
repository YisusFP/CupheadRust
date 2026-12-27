"""Un nivel con su arte como paquete: empezar desde una plantilla, revisarlo entero y sacar lo que lee el juego."""
import shutil
from pathlib import Path

from .. import charte, chlvl
from .model import write
from .schema import LevelError

TEMPLATES = Path(__file__).resolve().parents[1] / 'plantillas'


def start(template, folder):
    """Copia una plantilla a `folder` (nueva o vacia) y devuelve la ruta de su nivel.json."""
    folder = Path(folder)
    if folder.exists() and any(folder.iterdir()):
        raise LevelError(f'La carpeta «{folder.name}» ya tiene cosas adentro. Elige otra o crea una nueva.')
    shutil.copytree(TEMPLATES / template, folder, dirs_exist_ok=True)
    return folder / 'nivel.json'


def art_beside(path, level):
    """El `charte.Art` que acompana a un nivel guardado, o None. LevelError si tiene un error."""
    found = charte.beside(path) if path else None
    return charte.load(found, level) if found else None


def check(doc):
    """Como `Document.check`, y ademas lo que el arte viste de mas o de menos."""
    errors, warnings, size = doc.check()
    if errors:
        return errors, warnings, size
    try:
        art = art_beside(doc.path, doc.level)
        warnings += charte.lint(art, chlvl.unpack(chlvl.pack(doc.level))) if art else []
    except (LevelError, OSError) as e:
        errors = [f'arte.json: {e}']
    return errors, warnings, size


def art_bytes(path, level):
    """El .charte del nivel, o None si no tiene arte.json."""
    art = art_beside(path, level)
    return art.pack() if art else None


def export(doc, path):
    """Escribe el .chlvl y, si hay arte, su .charte al lado con el mismo nombre. Devuelve [(ruta, bytes)]."""
    path, art = Path(path), art_bytes(doc.path, doc.level)
    out = [(path, doc.export(path))]
    if art:
        write(path.with_suffix('.charte'), art)
        out.append((path.with_suffix('.charte'), len(art)))
    return out
