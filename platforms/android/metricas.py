"""Descarga el registro local de la aplicación Android y resume cada escena."""
from pathlib import Path
import argparse
import csv
import subprocess
from collections import defaultdict

root = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--adb',default=r'D:\CupheadProyecto\AndroidSDK\platform-tools\adb.exe')
parser.add_argument('--serial')
parser.add_argument('--file',type=Path,help='Analiza un CSV local sin conectar el teléfono')
args = parser.parse_args()
path = args.file
if not path:
    adb = [args.adb] + (['-s',args.serial] if args.serial else [])
    out = root/'builds/android/metricas'
    out.mkdir(parents=True,exist_ok=True)
    remote = '/sdcard/Android/data/io.yisusfp.cupheadrust/files/performance'
    names = subprocess.check_output(adb+['shell','ls','-1t',remote],text=True).splitlines()
    for name in names:
        if name.startswith('perf-') and name.endswith('.csv') and name[5:-4].isdigit():
            path=out/name
            subprocess.run(adb+['pull',remote+'/'+name,str(path)],check=True)
            break
    if not path:
        raise SystemExit('Sin registros en el dispositivo')
groups=defaultdict(list)
with path.open(encoding='utf8') as f:
    for row in csv.DictReader(f):
        if row.get('sin_cuadro_ms') is not None:
            groups[row['escena']].append(row)
print(path)
print('Escena             Seg.     FPS    Pico ms   >25   >50  >100   RAM max MiB')
for scene,rows in groups.items():
    def total(col):
        return sum(float(row[col]) for row in rows)
    def peak(col):
        return max(float(row[col]) for row in rows)
    seconds=total('periodo_ms')/1000
    if seconds<=0:continue
    print(f"{scene:16} {seconds:6.1f} {total('cuadros')/seconds:7.2f} {peak('pico_ms'):10.2f}"
          f" {total('mas25'):5.0f} {total('mas50'):5.0f} {total('mas100'):5.0f} {peak('ram_mib'):12.1f}")

forest=[row for row in groups.get('bosque',[]) if int(row.get('bosque_max') or -1)>=0]
if forest:
    print('Bosque. Mayor cantidad de enemigos muestreados por zona de 1000 unidades')
    print('X jugador    Max    Flores   Spikers    FPS   VSync solicitado')
    peaks={}
    for r in forest:
        zone=int(float(r['x_pico'])//1000)
        if zone not in peaks or int(r['bosque_max'])>int(peaks[zone]['bosque_max']):
            peaks[zone]=r
    for zone,r in sorted(peaks.items()):
        print(f"{r['x_pico']:>9} {r['bosque_max']:>6} {r['flores_pico']:>9} {r['spikers_pico']:>9} {r['fps']:>7} {r['vsync_solicitado']:>5}")
