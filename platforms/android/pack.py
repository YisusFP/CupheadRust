from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED
import sys

tmp=Path(sys.argv[1])
with ZipFile(tmp/'app.apk','a',compression=ZIP_DEFLATED) as z:
    z.write(tmp/'dex/classes.dex','classes.dex')
    for lib in ['libmain.so','libSDL2.so']:
        z.write(Path('libs/arm64-v8a')/lib,'lib/arm64-v8a/'+lib)
