import csv
import struct
import tempfile
import unittest
from pathlib import Path
import panel


class PanelTests(unittest.TestCase):
    def test_take(self):
        fields = (0x31524c43, 0, 1, 0, 1, 0)
        checksum = 2166136261
        for value in (*fields,5):
            checksum = (checksum ^ value)*16777619 & 0xffffffff
        data = struct.pack('<7IH',*fields,checksum,5)
        self.assertIn('1 ticks',panel.check_take(data))
        for invalid in (data[:20],data[:-1],data[:-1]+b'\x01'):
            with self.assertRaises(ValueError):
                panel.check_take(invalid)

    def test_combat_only(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder)/'session.csv'
            with path.open('w',newline='') as f:
                w = csv.writer(f)
                w.writerow(panel.psp_live.FIELDS)
                for scene,frames in [(4,10),(10,30),(10,60)]:
                    row = [0]*len(panel.psp_live.FIELDS)
                    row[4:7] = frames,500000,17000
                    row[16] = scene
                    w.writerow(row)
                w.writerow([1,2])
            result = list(panel.session(path))
            self.assertEqual(len(result),2)
            self.assertIn('90.0 FPS',result[1])
            self.assertIn('17.00 ms',result[1])

    def test_bad_report(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder)/'wrong.csv'
            path.write_text('name,value\n')
            with self.assertRaises(ValueError):
                list(panel.session(path))


if __name__=='__main__':
    unittest.main()
