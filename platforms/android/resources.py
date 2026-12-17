from pathlib import Path
import hashlib,zipfile
root=Path(__file__).resolve().parents[2]
out=root/'builds/android'
(out/'package').mkdir(parents=True,exist_ok=True)
items=sorted(f for f in (root/'assets').rglob('*') if f.is_file() and f.suffix.lower() in {'.png','.wav','.qoi'})
assert (root/'assets/hud_atlas.png') in items
tmp=out/'recursos.zip.tmp'
rows=[]
with zipfile.ZipFile(tmp,'w',allowZip64=True) as z:
    for f in items:
        name=f.relative_to(root/'assets').as_posix()
        data=f.read_bytes()
        rows.append(f"{hashlib.sha256(data).hexdigest()} {len(data)} {name}\n")
        z.writestr(name,data,compress_type=zipfile.ZIP_STORED)
tmp.replace(out/'recursos.zip')
(out/'package/files.txt').write_bytes(''.join(rows).encode())
print(len(rows),sum(f.stat().st_size for f in items))
