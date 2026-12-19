"""PSPLink launcher. Use an isolated host0; never replace CupheadLive."""
from pathlib import Path
from contextlib import ExitStack
import argparse
import datetime
import select
import shutil
import socket
import struct
import subprocess
import time
import lz4.block

ROOT = Path(__file__).resolve().parents[2]
PORT = 17300


def prepare(host, bank):
    raw = (ROOT/'builds/psp/assets/tree.lz4').read_bytes()
    src = bank.read_bytes()
    if raw[:8] != struct.pack('<4sI', b'DLZ1', 78) or src[:8] != struct.pack('<4sI', b'DLZ2', 78):
        raise ValueError('Banco incorrecto')
    sums = []
    for i in range(78):
        pos = 8+88*i
        w, h = struct.unpack_from('<HH', raw, pos+72)
        off, size = struct.unpack_from('<II', raw, pos+80)
        a, b = struct.unpack_from('<II', src, pos+80)
        if raw[pos:pos+80] != src[pos:pos+80] or raw[off:off+1024] != src[a:a+1024]:
            raise ValueError(i)
        ref = lz4.block.decompress(raw[off+1024:off+size], uncompressed_size=w*h)
        n = (w*h+16383)//16384
        j = a+1024+2*n
        data = b''
        for k in range(n):
            count, = struct.unpack_from('<H', src, a+1024+2*k)
            data += lz4.block.decompress(src[j:j+count], uncompressed_size=16384, dict=data[-65536:])
            j += count
        if j != a+b or data != ref or len(data) != w*h:
            raise ValueError(i)
        value = 2166136261
        for byte in ref:
            value = ((value ^ byte)*16777619) & 0xffffffff
        sums.append(value)
    host.mkdir(exist_ok=True)
    (host/'pages.bin').write_bytes(struct.pack('<78I', *sums))
    (host/'tree_chunks.lz4').write_bytes(src)
    print('78 pages verified', flush=True)


def command(*args):
    return b''.join(x.encode('ascii')+b'\0' for x in args)+b'\1'


def monitor(stack, module):
    streams = [stack.enter_context(socket.create_connection(('127.0.0.1', PORT+i), 5))
               for i in [2, 3, 0]]
    shell = streams[-1]
    time.sleep(.4)
    shell.sendall(command('cd', 'host0:/'))
    reply = b''
    sent = False
    pending = b''
    while True:
        for sock in select.select(streams, [], [], 1)[0]:
            data = sock.recv(8192)
            if not data:
                return
            if sock is shell:
                reply = (reply+data)[-4096:]
                print(repr(data), flush=True)
                if not sent and b'host0:' in reply.lower() and b'\xff\xfd' in reply:
                    sent = True
                    shell.sendall(command('ldstart', 'host0:/'+module))
            else:
                pending += data
                while b'\n' in pending:
                    line, pending = pending.split(b'\n', 1)
                    print(line.decode('ascii', 'replace'), flush=True)
                    if line.strip() in (b'BENCH OK', b'BENCH FAILED'):
                        shell.sendall(command('exit'))
                        time.sleep(2)
                        return


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('mode', choices=['prepare','CPU','ME','AV','Wake'])
    ap.add_argument('--lab', type=Path, default=ROOT.parents[1]/'LabME')
    args = ap.parse_args()
    console = args.lab.parent/'ConsolaPSP'
    host = args.lab/'host'
    if args.mode == 'prepare':
        prepare(host, console/'host/tree_chunks.lz4')
        return
    module = 'Bench'+args.mode+'.prx'
    shutil.copyfile(args.lab/'build'/module, host/module)
    exe = console/'pspsh-windows/psplinkusb-windows/usbhostfs_pc.exe'
    print(datetime.datetime.now(), module, 'waiting for PSPLink', flush=True)
    with ExitStack() as stack:
        proc = stack.enter_context(subprocess.Popen([exe, '-b', str(PORT)], cwd=host,
                                   stdin=subprocess.PIPE, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE))
        stack.callback(proc.terminate)
        for line in proc.stderr:
            if b'Connected to device' in line:
                return monitor(stack, module)
            if b'waiting for device' not in line:
                print(repr(line), flush=True)


if __name__ == '__main__':
    main()
