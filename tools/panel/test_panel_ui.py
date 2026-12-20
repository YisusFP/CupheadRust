import sys
import threading
import time
import unittest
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


@unittest.skipUnless(display_available(),'sin pantalla')
class WindowTests(unittest.TestCase):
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
