import csv
import io
import tempfile
import unittest
from pathlib import Path
from unittest.mock import Mock, patch

import psp_latency as latency


class LatencyTests(unittest.TestCase):
    def test_percentiles(self):
        self.assertEqual(latency.stats([1000,2000]),'1.50 / 2.00 / 2.00')
        self.assertEqual(latency.stats(range(1000,101000,1000)),'50.50 / 99.00 / 100.00')

    @patch('psp_latency.time.perf_counter_ns')
    def test_late_ack_and_release(self,clock):
        out = io.StringIO()
        rec = latency.Recorder(out)
        sock = Mock()
        clock.return_value = 0
        rec.send(sock,b'PAD1FFFF80200064\n')
        clock.return_value = 110_000_000
        rec.send(sock,b'PAD1FFFF80200064\n')
        old = 'CHPAD,8001,OK,8020,100,8020,456,132,10,0,0,2'.split(',')
        self.assertFalse(rec.ack(old,111_000_000))
        old[1] = '8002'
        self.assertTrue(rec.ack(old,112_000_000))
        self.assertFalse(rec.ack(old,113_000_000))
        rec.send(sock,b'PAD1FFFF00000000\n')
        rec.close()
        rows = list(csv.DictReader(io.StringIO(out.getvalue())))
        self.assertEqual([r['estado'] for r in rows],['SIN_ACK','OK','CIERRE'])
        self.assertEqual([r['tipo'] for r in rows],['cambio','mantener','soltar'])
        self.assertEqual(rows[1]['rtt_us'],'2000')

    def test_report_separates_clocks_and_excludes_loading(self):
        with tempfile.TemporaryDirectory() as root:
            p = Path(root)/'test.csv'
            with p.open('w',newline='') as f:
                w = csv.writer(f)
                w.writerow(latency.FIELDS)
                for cpu,scene,ack,rtt in [(132,10,'OK',5500),(333,10,'OK',3200),
                                          (132,10,'EXPIRED',130000),(333,16,'OK',350000)]:
                    w.writerow([1,'4000','cambio',ack,rtt,600,cpu,scene,0,0,1])
            result = '\n'.join(latency.report([p],['Verduras']))
            self.assertIn('133 (132 reales)',result)
            self.assertIn('333 MHz',result)
            self.assertIn('1 caducadas',result)
            self.assertIn('5.50 / 5.50 / 5.50',result)
            self.assertIn('3.20 / 3.20 / 3.20',result)
            self.assertNotIn('350.00',result)


if __name__=='__main__':
    unittest.main()
