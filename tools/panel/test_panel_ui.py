import csv
import hashlib
import struct
import sys
import tempfile
import threading
import time
import unittest
from pathlib import Path
import panel_core
import panel_ui


def display_available():
    try:
        import tkinter
        tkinter.Tk().destroy()
        return True
    except Exception:
        return False


class ConsoleColorTests(unittest.TestCase):
    def test_classify(self):
        cases = {
            '▶ 12:00:00   Monitor':'head',
            '✓ Listo · 1.2 s':'ok',
            'test result: ok. 383 passed; 0 failed':'ok',
            'error[E0432]: unresolved import':'bad',
            'Falta   C:\\x\\adb.exe':'bad',
            'OK   C:\\x\\prx':'ok',
            'PIL   falta instalar':'warn',
            'git   No encontrado':'warn',
            'Aviso · algo falló':'bad',
            'warning: unused variable':'warn',
            '12 passed; 0 failed':None,
            'Orden recibida · ping   ACK,OK,1':None,
        }
        for line,tag in cases.items():
            self.assertEqual(panel_ui.classify(line),tag,line)


class CoreTests(unittest.TestCase):
    def test_ago(self):
        self.assertEqual(panel_core.ago(5),'hace 5 s')
        self.assertEqual(panel_core.ago(600),'hace 10 min')
        self.assertEqual(panel_core.ago(7200),'hace 2 h')
        self.assertEqual(panel_core.ago(3*86400),'hace 3 d')

    def test_cancel_stops_process(self):
        panel_core.CANCEL.clear()
        seen = []
        errors = []

        def work():
            try:
                panel_core.command([sys.executable,'-c','import time\nprint("listo",flush=True)\ntime.sleep(30)'],seen.append)
            except RuntimeError as e:
                errors.append(str(e))
        t = threading.Thread(target=work)
        t.start()
        for _ in range(100):
            if seen:
                break
            time.sleep(0.05)
        began = time.time()
        panel_core.cancel()
        t.join(10)
        panel_core.CANCEL.clear()
        self.assertFalse(t.is_alive())
        self.assertLess(time.time()-began,8)
        self.assertEqual(errors,['Tarea cancelada.'])
        self.assertEqual(seen[0],'listo')

    def test_cancelled_before_start_does_not_launch(self):
        panel_core.CANCEL.set()
        try:
            with self.assertRaises(RuntimeError):
                panel_core.command([sys.executable,'-c','print(1)'],lambda m:None)
        finally:
            panel_core.CANCEL.clear()

    def test_environment_keys(self):
        info = panel_core.environment()
        for key in ('monitor','session','age','take','take_error','prx'):
            self.assertIn(key,info)


def take(choice,keys=(5,)):
    head = (0x31524c43,choice,1,0,len(keys),0)
    h = 2166136261
    for x in (*head,*keys):
        h = (h^x)*16777619 & 0xffffffff
    return struct.pack('<7I',*head,h)+struct.pack(f'<{len(keys)}H',*keys)


def ch2(**values):
    row = [0]*len(panel_core.psp_live.FIELDS)
    for key,value in values.items():
        row[panel_core.psp_live.FIELDS.index(key)] = value
    return row


class TakeNameTests(unittest.TestCase):
    def test_fights_index_not_levels_order(self):
        # fights[] de main.cpp: 1 = Goopy, 5 = Diablo; psp_live.LEVELS tiene Diablo en 1.
        self.assertTrue(panel_core.check_take(take(5)).startswith('Diablo · 1 ticks · 0.02 s · '))
        self.assertTrue(panel_core.check_take(take(1)).startswith('Goopy · '))
        self.assertTrue(panel_core.check_take(take(7)).startswith('Árbol · '))
        self.assertTrue(panel_core.check_take(take(0)).startswith('Verduras · '))

    def test_unknown_index(self):
        self.assertEqual(panel_core.fight_name(99),'Nivel 99')

    def test_fights_cover_main_cpp(self):
        main = Path(panel_core.ROOT/'platforms/psp/main.cpp')
        if main.is_file():
            text = main.read_text(encoding='utf8',errors='replace')
            block = text[text.index('fights[]={'):].split('};')[0]
            self.assertEqual(block.count('game_init')+block.count('psp_core_init'),len(panel_core.FIGHTS))


class HashTests(unittest.TestCase):
    def test_short_hash_and_cache(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder)/'a.prx'
            path.write_bytes(b'abc'*1000)
            want = hashlib.sha256(b'abc'*1000).hexdigest()[:16].upper()
            self.assertEqual(panel_core.short_hash(path),want)
            real = panel_core.hashlib.sha256
            panel_core.hashlib.sha256 = lambda *a:(_ for _ in ()).throw(AssertionError('recalculó'))
            try:
                self.assertEqual(panel_core.short_hash(path),want)
            finally:
                panel_core.hashlib.sha256 = real
            path.write_bytes(b'abcd')
            self.assertEqual(panel_core.short_hash(path),hashlib.sha256(b'abcd').hexdigest()[:16].upper())
            self.assertIsNone(panel_core.short_hash(Path(folder)/'no.prx'))

    def test_prx_status(self):
        self.assertEqual(panel_core.prx_status('AA','AA')[1],'text')
        self.assertEqual(panel_core.prx_status('AA','BB')[1],'warn')
        self.assertIn('Difieren',panel_core.prx_status('AA','BB')[0])
        self.assertEqual(panel_core.prx_status('AA',None)[1],'warn')
        self.assertEqual(panel_core.prx_status(None,'BB')[1],'warn')
        self.assertEqual(panel_core.prx_status(None,None)[1],'warn')

    def test_python_fallback(self):
        self.assertTrue(panel_core.PY.exists())


class TelemetryTests(unittest.TestCase):
    def lines(self,*rows):
        return [','.join(map(str,r)) for r in rows]

    def test_last_row_with_frames(self):
        a = ch2(nivel=1,mhz=65,cuadros=30,intervalo_us=500000,ram_libre_kib=2300,escena=10)
        b = ch2(nivel=1,mhz=65,cuadros=0,intervalo_us=500000,ram_libre_kib=2250,escena=10)
        t = panel_core.telemetry_from_rows(self.lines(a,b),2)
        self.assertEqual((t['mhz'],t['level'],t['scene'],t['ram']),(65,'Diablo','Combate',2250))
        self.assertAlmostEqual(t['fps'],60.0)
        self.assertEqual(panel_core.telemetry_text(t),'65 MHz · 60.0 FPS · Diablo · Combate · 2250K')

    def test_ignores_garbage_and_empty(self):
        self.assertIsNone(panel_core.telemetry_from_rows(['x,y','','1,2,3'],0))
        self.assertEqual(panel_core.telemetry_text(None),'Sin telemetría')

    def test_menu_level(self):
        t = panel_core.telemetry_from_rows(self.lines(ch2(nivel=999)),0)
        self.assertEqual(t['level'],'Menú')
        self.assertIsNone(t['fps'])

    def test_reads_newest_csv_tail_and_age(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder)/'20261220-000000-000001.csv'
            with path.open('w',newline='') as f:
                w = csv.writer(f)
                w.writerow(panel_core.psp_live.FIELDS)
                for n in range(300):
                    w.writerow(ch2(seq=n,nivel=0,mhz=333,cuadros=30,intervalo_us=500000,ram_libre_kib=3000-n,escena=10))
            now = path.stat().st_mtime+12
            t = panel_core.telemetry(folder,now)
            self.assertEqual(t['mhz'],333)
            self.assertAlmostEqual(t['age'],12,delta=0.01)
            self.assertEqual(t['ram'],3000-299)
            self.assertIsNone(panel_core.telemetry(Path(folder)/'vacia'))


class SessionTableTests(unittest.TestCase):
    def make(self,folder):
        path = Path(folder)/'20261220-000000-000002.csv'
        rows = [ch2(nivel=1,mhz=66,sync=1,cuadros=30,intervalo_us=500000,max_us=60000,fallos_cache=2,ram_libre_kib=2500,escena=10,intento=1),
                ch2(nivel=1,mhz=66,sync=1,cuadros=30,intervalo_us=500000,max_us=20000,fallos_cache=1,ram_libre_kib=2400,escena=10,intento=1),
                ch2(nivel=0,mhz=333,sync=0,cuadros=60,intervalo_us=500000,max_us=9000,ram_libre_kib=3000,escena=10,intento=2),
                ch2(nivel=0,cuadros=60,intervalo_us=500000,escena=4,intento=2)]
        with path.open('w',newline='') as f:
            w = csv.writer(f)
            w.writerow(panel_core.psp_live.FIELDS)
            w.writerows(rows)
        log = path.with_suffix('.log')
        with log.open('w',encoding='utf8') as f:
            for r in rows[:2]:
                f.write('CH2,'+','.join(map(str,r))+'\n')
            f.write('CHT,DIVERGED,5,1,100,ABCD\n')
            f.write('CH2,'+','.join(map(str,rows[2]))+'\n')
            f.write('CHT,MATCH,0,1,100,ABCD\n')
        return path

    def test_rows_and_verdicts(self):
        with tempfile.TemporaryDirectory() as folder:
            rows = panel_core.session_table(self.make(folder))
        self.assertEqual(len(rows),2)
        a,b = rows
        self.assertEqual((a['level'],a['mhz'],a['sync'],a['seconds'],a['fps']),('Diablo',66,'SYNC',1.0,60.0))
        self.assertEqual((a['peak'],a['over50'],a['fails'],a['ram'],a['verdict']),(60.0,1,3,2400,'DIVERGED'))
        self.assertEqual((b['level'],b['sync'],b['verdict']),('Verduras','FREE','MATCH'))

    def test_no_log_gives_empty_verdict(self):
        with tempfile.TemporaryDirectory() as folder:
            path = self.make(folder)
            path.with_suffix('.log').unlink()
            self.assertEqual({r['verdict'] for r in panel_core.session_table(path)},{''})

    def test_wrong_csv(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder)/'x.csv'
            path.write_text('a,b\n')
            with self.assertRaises(ValueError):
                panel_core.session_table(path)

    def test_sort_key(self):
        values = ['10','9','','abc','Abd',2.5]
        self.assertEqual(sorted(values,key=panel_core.sort_key),[2.5,'9','10','abc','Abd',''])

    def test_perf_diablo(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder)/'perf-diablo.csv'
            path.write_text('clip,detail_frames,base_fallback_frames\ncry_24hz,90,10\ndevil_hd,5,45\n')
            out = list(panel_core.perf_diablo(path))
        self.assertIn('devil_hd',out[1])
        self.assertIn('10.0% detalle',out[1])
        self.assertIn('TOTAL 95 con detalle · 55 alternativos',out[-1])
        with self.assertRaises(ValueError):
            list(panel_core.perf_diablo(None))

    def test_place_tip(self):
        self.assertEqual(panel_ui.place_tip(1900,100,300,50,1920,1080,80),(1616,100))
        self.assertEqual(panel_ui.place_tip(10,1070,300,50,1920,1080,1000),(10,944))
        self.assertEqual(panel_ui.place_tip(-5,-5,100,40,800,600,0),(0,0))


@unittest.skipUnless(display_available(),'sin pantalla')
class WindowTests(unittest.TestCase):
    def test_sort_table_orders_by_column(self):
        import tkinter
        root = tkinter.Tk()
        try:
            panel_ui.setup_style(root)
            t = panel_ui.SortTable(root,panel_core.TABLE,panel_core.sort_key)
            t.load([{'attempt':n,'fps':f,'level':'x','verdict':v} for n,f,v in ((1,59.9,''),(2,9.5,'DIVERGED'),(3,120.0,'MATCH'))])
            first = lambda:[t.tree.item(i)['values'][0] for i in t.tree.get_children()]
            self.assertEqual(first(),[1,2,3])
            t.sort('fps')
            self.assertEqual(first(),[2,1,3])
            t.sort('fps')
            self.assertEqual(first(),[3,1,2])
            self.assertIn('▼',t.tree.heading('fps')['text'])
        finally:
            root.destroy()

    def test_panel_opens_and_tabs_fit(self):
        import panel
        old = sys.argv[:]
        sys.argv.append('--test')
        try:
            panel.panel()
        finally:
            sys.argv[:] = old


if __name__=='__main__':
    unittest.main()
