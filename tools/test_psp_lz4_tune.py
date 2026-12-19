"""Run with python tools/test_psp_lz4_tune.py."""
import random
import tempfile
from pathlib import Path
import unittest

from psp_lz4_tune import BLOCK, ENTRY, lz4, matches, priorities, rewrite, struct, tune


class TuneTests(unittest.TestCase):
    def test_lengths_and_dictionary(self):
        history = random.Random(42).randbytes(65536)
        for n in (14, 15, 16, 269, 270, 271, 4095):
            for length in (4, 8, 19, 274, 2048):
                raw = b"a"*n + history[-4096:-4096+length] + b"x"*15
                data = rewrite(raw, [(n, n+4096, length)], 3)
                self.assertEqual(list(matches(data)), [(n, n+4096, length)])
                for cutoff in (3, 4, 8):
                    part = rewrite(raw, list(matches(data)), cutoff)
                    self.assertEqual(lz4.block.decompress(part, uncompressed_size=len(raw),
                                                          dict=history), raw)

    def test_trace(self):
        with tempfile.TemporaryDirectory() as temp:
            path = Path(temp) / "trace.csv"
            path.write_text("level,kind,tex_copy_us,texture\n"
                            + "6,slow,3000,page\n" * 15
                            + "7,slow,3000,other\n6,slow,2999,other\n6,frame,9000,other\n")
            self.assertEqual(priorities(path, "6"), {b"page": 4})

    def test_bank(self):
        raw = (random.Random(5).randbytes(64) + b"1234") * 512
        payload = bytes(range(256))*4 + lz4.block.compress(raw, store_size=False)
        header = struct.pack("<4s4HI", b"GU01", 0, 0, 68, 512, 0)
        source = (struct.pack("<4sI", b"DLZ1", 1)
                  + ENTRY.pack(b"test", header, 8+ENTRY.size, len(payload)) + payload)
        result = tune(source)
        self.assertEqual(result[:4], b"DLZ2")
        _, h, pos, size = ENTRY.unpack_from(result, 8)
        self.assertEqual(h, header)
        self.assertEqual(pos+size, len(result))
        self.assertEqual(result[pos:pos+1024], payload[:1024])
        lengths = struct.unpack_from("<3H", result, pos+1024)
        cursor = pos+1030
        decoded = b""
        for length in lengths:
            decoded += lz4.block.decompress(result[cursor:cursor+length],
                                            uncompressed_size=BLOCK, dict=decoded)
            cursor += length
        self.assertEqual(decoded, raw)
        self.assertEqual(cursor, len(result))
        with self.assertRaises(ValueError):
            tune(source, limit=1024)


if __name__ == "__main__":
    unittest.main()
