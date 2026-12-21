import tempfile
from unittest.mock import patch
import threading
import unittest
from contextlib import ExitStack
from pathlib import Path
import socket
import psp_live as live


class TestLive(unittest.TestCase):
    @patch.object(live.psp_gamepad, 'enabled', return_value=True)
    @patch.object(live.psp_gamepad, 'Controller')
    def test_stream(self, controller, _enabled):
        controller.return_value.read.side_effect = iter([0,0x8020]+[0]*200)
        received = []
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
                    if shell.recv(512)!=live.command('ldstart','host0:/CupheadLive.prx'):
                        return
                    sockets[2].sendall(b'CH1,1,500000,2,1,30,500')
                    sockets[2].sendall(b'000,17000,30,100,0,0,0,333,4000,1990,4096\n')
                    sockets[2].sendall(b'CHS,77835,1225020918,1,21274,21274,7,0,0,0,0,1,20220,5528,2,2357,')
                    sockets[2].sendall(b'1964,4,0,0,14369,548,18746,14,0,0,20,1,0,22,0,0,assets/rg_ui_atlas_16.gu,0,9,0,0,0,0,99,100,200,300,400,500,600\n')
                    sockets[2].sendall(b'CHW,1,99,0,1,30,27,130,9,\nCHW,1,99,0,1,30,27,130,9,')
                    sockets[2].sendall(b'120,8,33000,1590,91000,7530,801,123456,12,300,600\nCHPAD,READY\n')
                    sockets[2].settimeout(3)
                    stream = peers.enter_context(sockets[2].makefile('rb'))
                    if stream.readline()==b'PAD1000000000001\n':
                        sockets[2].sendall(b'CHPAD,0000,OK,0000,1,0000\n')
                    received.append(stream.readline())
                    sockets[2].sendall(b'CHPAD,8001,OK,8020,100,8020,345,132,10,0,0,1\n')
                    received.append(stream.readline())
                    sockets[2].sendall(b'CHPAD,8002,OK,0000,0,0000,123,333,10,0,0,2\n')
                    sockets[2].shutdown(socket.SHUT_WR)

            t = threading.Thread(target=send,daemon=True)
            t.start()
            live.monitor(stack,directory,port)
            weapons=next((directory/'armas').glob('*.csv')).read_text().splitlines()
            self.assertEqual(weapons[0].split(','),live.WEAPON_FIELDS)
            self.assertEqual(weapons[1:],['1,99,0,1,30,27,130,9,120,8,33000,1590,91000,7530,801,123456,12,300,600'])
            timings=next((directory/'latencia').glob('*.csv')).read_text()
            self.assertIn(',345,132,10,0,0,1',timings)
            self.assertIn(',123,333,10,0,0,2',timings)
            self.assertEqual(received,[b'PAD1800180200064\n',b'PAD1800200000000\n'])
            self.assertIn('1,500000,2,1,30,500000', next(directory.glob('*.csv')).read_text())

            self.assertEqual((directory/'pad.ack').read_text(),'CHPAD,0000,OK,0000,1,0000')
            lines=next((directory/'detalle').glob('*.csv')).read_text().splitlines()
            self.assertEqual(lines[0].split(','),live.SLOW_FIELDS)
            self.assertEqual(len(lines),2)
            line=lines[1].replace('slow,','CHS,')
            self.assertIsNone(live.slow_sample(line)[1])
            msg=live.slow_sample(line.replace('21274','43000'))[1]
            self.assertIn('43.00 ms',msg)
            self.assertIn('assets/rg_ui_atlas_16.gu',msg)
            self.assertIsNone(live.slow_sample(line[:-3]))
            legacy=','.join(line.split(',')[:live.SLOW_LEGACY])
            self.assertEqual(live.slow_sample(legacy)[0][live.SLOW_LEGACY:],['0']*7)
            self.assertIn('99 MHz dibujo',live.slow_sample(line.replace('21274','43000'))[1])
            self.assertIsNone(live.slow_sample(line.replace('21274','oops')))

    def test_weapon_status(self):
        row = 'CHW,1,99,0,1,30,27,130,9,120,8,33000,1590,91000,7530,-801,123456'
        msg = live.weapon_status(live.weapon_sample(row))
        self.assertIn('Spread 4.0',msg)
        self.assertIn('1.10 ms/tick',msg)
        self.assertIsNone(live.weapon_sample(row.replace(',30,',',0,')))
        self.assertIsNone(live.weapon_sample(row.replace(',120,',',131,')))
        self.assertIsNone(live.weapon_sample(row.replace('99','xx')))

    def test_spread_metrics(self):
        row = 'CHW,1,99,0,1,30,27,130,9,120,8,33000,1590,91000,7530,-801,123456'
        self.assertIsNone(live.weapon_sample(row+',0,33,0'))
        self.assertIsNone(live.weapon_sample(row+',3,33'))
        self.assertIn('suelo 25.0 us',live.weapon_status(live.weapon_sample(row+',12,300,600')))
        self.assertNotIn('suelo',live.weapon_status(live.weapon_sample(row+',0,0,0')))

    def test_pad(self):
        packet=live.psp_pad.packet
        self.assertEqual(packet(12,'x+right',120),b'PAD1000C40200078\n')
        self.assertEqual(packet(1,'release'),b'PAD1000100000000\n')
        for keys,ms in [('up+down',30),('home',100),('x',1001),('x',-1)]:
            self.assertRaises(ValueError,packet,1,keys,ms)

    def test_shot(self):
        from PIL import Image
        import struct
        self.assertEqual(live.psp_pad.packet(5,'shot'),b'PAD1000500000005\n')
        with tempfile.TemporaryDirectory() as root:
            base=Path(root)/'registros'/'test'
            host=Path(root)/'host'
            host.mkdir()
            raw=host/'shot_ABCD.raw'
            raw.write_bytes(b'x')
            self.assertRaises(ValueError,live.save_shot,base,'ABCD',1,2)
            raw.write_bytes(struct.pack('<HHH',31,2016,63488)*(480*272//3))
            path=live.save_shot(base,'ABCD',1,2)
            with Image.open(path) as im:
                self.assertEqual(im.size,(480,272))
                self.assertEqual([im.getpixel((x,0)) for x in range(3)],
                                 [(255,0,0),(0,255,0),(0,0,255)])
            self.assertFalse(raw.exists())

    def test_rec(self):
        import struct
        import psp_rec
        self.assertEqual(live.psp_pad.packet(1,'rec'),b'PAD1000100000008\n')
        self.assertEqual(live.psp_pad.packet(2,'rec_debug'),b'PAD1000200000009\n')
        self.assertEqual(live.psp_pad.packet(3,'rec_light'),b'PAD100030000000A\n')
        self.assertEqual(live.psp_pad.packet(4,'rec_stop'),b'PAD100040000000B\n')
        with tempfile.TemporaryDirectory() as root:
            crec=Path(root)/'rec_0001.crec'
            mp4=Path(root)/'out'/'clip.mp4'
            px=struct.pack('<HHH',31,2016,63488)*(480*272//3)
            with crec.open('wb') as f:
                f.write(struct.pack('<4s3I',b'CREC',480,272,1))
                for seq,ts in enumerate((1000,34000,67000)):
                    f.write(struct.pack('<4I',seq,ts,0,len(px)))
                    f.write(px)
            res=psp_rec.convert(crec,mp4,dump_png=True)
            self.assertEqual(res['frames'],3)
            self.assertEqual(res['written'],3 if res['ffmpeg'] else 0)
            self.assertTrue(res['csv'].is_file())
            self.assertTrue((res['png_dir']/'00002.png').is_file())
            if res['ffmpeg']:
                self.assertTrue(res['mp4'].is_file())
                self.assertFalse(crec.exists())

    def test_pixels(self):
        from PIL import Image
        from psp_pixels import compare
        with tempfile.TemporaryDirectory() as root:
            a,b,out=[Path(root)/s for s in ('a','b','out')]
            a.mkdir()
            b.mkdir()
            im=Image.new('RGB',(480,272))
            for path in (a,b):
                im.save(path/'00001.png')
            im.save(a/'00002.png')
            im.putpixel((23,8),(3,5,15))
            im.save(b/'00002.png')
            rows=compare(a,b,out,[1,2,3])
            self.assertEqual([r['status'] for r in rows],['equal','different','missing_AB'])
            self.assertEqual(rows[1]['pixels'],1)
            self.assertEqual(rows[1]['left'],23)
            self.assertEqual(rows[1]['max_channel'],15)

    def test_take(self):
        self.assertEqual(live.psp_pad.packet(1,'record'),b'PAD1000100000002\n')
        self.assertEqual(live.psp_pad.packet(2,'play'),b'PAD1000200000003\n')
        with tempfile.TemporaryDirectory() as root:
            base=Path(root)/'registros'/'test'
            base.parent.mkdir()
            host=Path(root)/'host'
            host.mkdir()
            part=host/'live_take.part'
            part.write_bytes(b'CLR1'+bytes(26))
            archived=live.archive_take(base)
            self.assertEqual(archived.read_bytes(),(host/'live_take.bin').read_bytes())
            part.write_bytes(b'bad')
            self.assertRaises(ValueError,live.archive_take,base)
            self.assertEqual(archived.read_bytes(),(host/'live_take.bin').read_bytes())

    def test_publish(self):
        with tempfile.TemporaryDirectory() as tmp:
            host=Path(tmp)
            source=host/'built.prx'
            source.write_bytes(b'\x7fELF'+bytes(64))
            live.publish(host,source)
            source.write_bytes(b'broken')
            with self.assertRaises(ValueError):
                live.publish(host,source)
            self.assertEqual((host/'CupheadLive.prx').read_bytes(),b'\x7fELF'+bytes(64))

    def test_heap(self):
        audit=live.Audit()
        for i in range(1,5):
            values, message=live.sample(f'CH2,{i},500000,2,0,0,5200000,0,0,0,0,0,0,333,2300,1824,0,18,{i},0,{100*i},5000,3,9999,500,1,180,0')
            flags=audit.observe(values)
            self.assertIn('Liberar',message)
            self.assertNotIn('FPS',message)
            self.assertEqual(bool(flags),i==4)
        self.assertIn('heap',flags[0])
        values[0]+=1
        values[26]=1
        self.assertIn('slots',audit.observe(values)[0])

    def test_report(self):
        import contextlib
        import io
        from psp_audit import report
        with tempfile.TemporaryDirectory() as root:
            path=Path(root)/'test.csv'
            path.write_text(','.join(live.FIELDS)+'\n'
                '1,500000,2,0,30,500000,17000,0,0,0,0,0,333,2300,1824,0,10,1,0,1000,5000,3,9999,500,1,180,2\n'
                '2,5700000,2,0,0,5200000,0,0,0,0,0,0,333,2300,1824,0,18,1,0,900,5100,3,9999,500,1,180,0\n')
            with contextlib.redirect_stdout(io.StringIO()) as output:
                report(path)
            from psp_compare import summary, stats
            groups=summary(path)
            self.assertEqual(list(groups),[(2,333,0)])
            self.assertEqual(stats(groups[2,333,0]),(.5,60,17,0,0))
            self.assertIn('60.00 FPS',output.getvalue())
            self.assertIn('5200.00 ms',output.getvalue())
            self.assertIn('Goopy 1 900 500 1',output.getvalue())

    def test_invalid(self):
        for text in ('CH1,', 'CH1'+',0'*16, 'bad', 'CH1'+',-1'*16):
            self.assertIsNone(live.sample(text))

class DrawReportTest(unittest.TestCase):
    def test_median_per_frame_by_clock(self):
        import psp_draw_report as rep
        base={'level':'7','frames':'2','draw_us':'20000','rust_us':'6000','gu_wait_us':'2000','draw_calls':'120',
              'prof_prep_us':'200','prof_world_us':'18000','prof_prim_us':'9000','prof_hud_us':'400',
              'prof_tail_us':'0','prof_panel_us':'0'}
        rows=[dict(base,mhz='99'),dict(base,mhz='99',draw_us='24000'),dict(base,mhz='0'),dict(base,mhz='65',level='3')]
        out=rep.report(rows,7)
        self.assertEqual(list(out),[99])
        self.assertEqual(out[99]['n'],2)
        self.assertEqual(out[99]['draw_us'],11000)
        self.assertEqual(out[99]['prof_prim_us'],4500)


if __name__=='__main__':
    unittest.main()
