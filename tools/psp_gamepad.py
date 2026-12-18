"""Optional XInput bridge for the existing CupheadLive PAD1 channel."""
import ctypes
import mmap
import struct
import sys
import time

STATE = struct.Struct('<IHBBhhhh')
# XInput -> PSP (A jump, X fire, Y dash, B EX, LB swap, RB lock).
BUTTONS = ((1,16),(2,64),(4,128),(8,32),(16,8),(32,1),(256,256),(512,512),
           (4096,16384),(8192,4096),(16384,32768),(32768,8192))
NAMES = ((16,'↑'),(64,'↓'),(128,'←'),(32,'→'),(8,'Start'),(1,'Select'),
         (256,'L'),(512,'R'),(16384,'Cruz'),(4096,'Triángulo'),(32768,'Cuadrado'),(8192,'Círculo'))


def translate(buttons,lt,rt,x,y):
    mask = sum(psp for xi,psp in BUTTONS if buttons & xi)
    if lt>50:
        mask |= 512
    if rt>50:
        mask |= 32768
    if not mask & 0xa0:
        mask |= 128 if x < -12000 else 32 if x > 12000 else 0
    if not mask & 0x50:
        mask |= 64 if y < -12000 else 16 if y > 12000 else 0
    for axis in (0xa0,0x50):
        if mask & axis == axis:
            mask &= ~axis
    return mask


class Controller:
    def __init__(self):
        self.get = None
        self.buffer = ctypes.create_string_buffer(STATE.size)
        if sys.platform=='win32':
            try:
                self.get = ctypes.WinDLL('xinput1_4').XInputGetState
            except OSError:
                pass

    def read(self):
        if self.get and self.get(0,self.buffer)==0:
            return translate(*STATE.unpack(self.buffer.raw)[1:6])
        return None


def channel():
    if sys.platform=='win32':
        return mmap.mmap(-1,8,tagname=r'Local\CupheadLive_XInput1')
    return bytearray(8)


def enable(shared,on):
    shared[:] = struct.pack('<d',time.monotonic() if on else 0.0)


def enabled(shared):
    stamp, = struct.unpack('<d',shared[:])
    return stamp>0 and 0<=time.monotonic()-stamp<1.2


class Bridge:
    """One outstanding packet. Reissue holds, expire on loss of acknowledgement."""
    def __init__(self):
        self.last = 0
        self.sent = 0
        self.pending = False
        self.neutral = False

    def poll(self,value,now):
        if value is None:
            self.neutral = False
            value = 0
        elif not value:
            self.neutral = True
        elif not self.neutral:
            value = 0
        if self.pending and now-self.sent < .1:
            return
        if value==self.last and (not value or now-self.sent < .035):
            return
        self.last,self.sent,self.pending = value,now,True
        return f'PAD1FFFF{value:04X}{100 if value else 0:04X}\n'.encode('ascii')
