"""python -m tools.level_editor [nivel.json|nivel.chlvl]  (tambien: python tools/level_editor ...)"""
import sys
from pathlib import Path

if not __package__:  # abierto por ruta: la raiz del repo no esta en sys.path
    sys.path.insert(0, str(Path(__file__).resolve().parents[2]))

from tools.level_editor.app import main  # noqa: E402

if __name__ == '__main__':
    sys.exit(main())
