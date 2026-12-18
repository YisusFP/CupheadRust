import unittest
from unittest.mock import patch
import psp_gamepad as g


class GamepadTests(unittest.TestCase):
    def test_buttons(self):
        for key, expected in ((4096,16384),(8192,4096),(16384,32768),(32768,8192),
                              (256,256),(512,512),(16,8),(32,1)):
            self.assertEqual(g.translate(key,0,0,0,0),expected)
        self.assertEqual(g.translate(0,255,255,32767,-32768),0x8260)

    def test_deadzone_and_dpad(self):
        self.assertEqual(g.translate(0,10,0,11999,-11999),0)
        self.assertEqual(g.translate(4,0,0,32767,32767),144)
        self.assertEqual(g.translate(15,0,0,0,0),0)

    def test_neutral_hold_and_disconnect(self):
        b=g.Bridge()
        self.assertIsNone(b.poll(16,1))
        self.assertIsNone(b.poll(0,1.01))
        self.assertEqual(b.poll(16,1.02),b'PAD1FFFF00100064\n')
        self.assertIsNone(b.poll(16,1.06))
        b.pending=False
        self.assertEqual(b.poll(16,1.07),b'PAD1FFFF00100064\n')
        b.pending=False
        self.assertEqual(b.poll(None,1.08),b'PAD1FFFF00000000\n')
        self.assertIsNone(b.poll(32,1.3))
        b.poll(0,1.4)
        self.assertTrue(b.poll(32,1.5))
        self.assertTrue(b.poll(0,1.61))

    def test_heartbeat(self):
        buf=bytearray(8)
        with patch.object(g.time,'monotonic',return_value=100):
            g.enable(buf,True)
            self.assertTrue(g.enabled(buf))
        with patch.object(g.time,'monotonic',return_value=102):
            self.assertFalse(g.enabled(buf))


if __name__=='__main__':
    unittest.main()
