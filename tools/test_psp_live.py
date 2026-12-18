import tempfile
import threading
import unittest
from contextlib import ExitStack
from pathlib import Path
import socket
import psp_live as live


class TestLive(unittest.TestCase):
    def test_stream(self):
        with ExitStack() as stack:
            directory = Path(stack.enter_context(tempfile.TemporaryDirectory()))
            servers = {}
            for i in (0,2,3):
                s = stack.enter_context(socket.socket())
                s.bind(('127.0.0.1', 0 if not i else port+i))
                if not i:
                    port = s.getsockname()[1]
                s.listen()
                s.settimeout(5)
                servers[i] = s

            def send():
                with ExitStack() as peers:
                    sockets = {i:peers.enter_context(s.accept()[0]) for i,s in servers.items()}
                    shell = sockets[0]
                    shell.settimeout(5)
                    if shell.recv(512)!=live.command('cd',live.GAME):
                        return
                    shell.sendall(b'\xff\xfb'+live.GAME.encode()+b'/\xfe\xff\xfd0x00000000\xfe')
                    if shell.recv(512)!=live.command('ldstart',live.GAME+'/CupheadLive.prx'):
                        return
                    sockets[2].sendall(b'CH1,1,500000,2,1,30,500')
                    sockets[2].sendall(b'000,17000,30,100,0,0,0,333,4000,1990,4096\n')
                    sockets[2].shutdown(socket.SHUT_WR)

            t = threading.Thread(target=send,daemon=True)
            t.start()
            with self.assertRaises(ConnectionError):
                live.monitor(stack,directory,port)
            self.assertIn('1,500000,2,1,30,500000', next(directory.glob('*.csv')).read_text())

    def test_invalid(self):
        for text in ('CH1,', 'CH1'+',0'*16, 'bad', 'CH1'+',-1'*16):
            self.assertIsNone(live.sample(text))


if __name__=='__main__':
    unittest.main()
