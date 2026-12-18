import struct
import unittest
from pathlib import Path
from unittest.mock import patch

from steam_to_live import convert, read, BUTTONS


TRACE = Path(__file__).resolve().parents[1]/'core/src/tests/traces/trace_veggies_20261212_225815.csv'


class SteamTests(unittest.TestCase):
    @unittest.skipUnless(TRACE.exists(), 'Necesita la grabación local de Steam')
    def test_full_take(self):
        data, rows = convert(TRACE)
        self.assertEqual(struct.unpack_from('<7I',data),
                         (0x31524c43,0,0x12345678,0x53540001,2908,0,0xe73bc7f2))
        keys = struct.unpack('<2908H',data[28:])
        self.assertEqual([i for i,k in enumerate(keys) if k&2048],
                         [781,1031,1085,1103,1141,1159,1201,1220,1400,1415,1499,1669,1938,1954,2195,2318])
        for k,r in zip(keys,rows):
            self.assertEqual(((k&3)-1,((k>>2)&3)-1),(int(r['move_x']),int(r['move_y'])))
            self.assertEqual([(k>>j)&1 for j in range(4,11)],[int(r[b]) for b in BUTTONS])

    @unittest.skipUnless(TRACE.exists(), 'Necesita la grabación local de Steam')
    def test_assisted_preserves_buttons(self):
        raw, _ = convert(TRACE)
        timed, _ = convert(TRACE, timed=True, seed=1544721)
        keys = struct.unpack('<2908H',timed[28:])
        self.assertEqual([k & 4095 for k in keys],list(struct.unpack('<2908H',raw[28:])))
        self.assertEqual([i for i,k in enumerate(keys) if k & 4096],[1091,1155,1211,2179])
        self.assertEqual(sum(bool(k & 8192) for k in keys),15)

    def test_bad_take(self):
        m = dict(source='steam',level='veggies',mode='Normal',charm='charm_smoke_dash',
                 weapon='level_weapon_spreadshot',weapon2='level_weapon_bouncer',
                 start_hp='3',super_meter='0',seed='0x12345678')
        rows = [dict.fromkeys(BUTTONS,'0') | dict(frame='0',dt='0.0166666694',paused='0',
                                                  move_x='0',move_y='0')]
        with patch('steam_to_live.read',side_effect=[(m,rows),({},[])]):
            self.assertEqual(convert(TRACE)[0][28:],bytes([5,0]))
        for change in (dict(frame='1'),dict(paused='1'),dict(move_x='2'),dict(dt='0')):
            with patch('steam_to_live.read',side_effect=[(m,[dict(rows[0],**change)]),({},[])]):
                with self.assertRaises(ValueError):
                    convert(TRACE)


if __name__ == '__main__':
    unittest.main()
