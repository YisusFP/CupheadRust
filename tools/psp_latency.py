"""GameSir transaction timings. Clocks on the PC and PSP are independent."""
import csv
import math
import time
from collections import defaultdict, Counter

FIELDS = 'id mask tipo estado rtt_us psp_us mhz escena nivel sync intento'.split()


class Recorder:
    def __init__(self, stream):
        self.writer = csv.writer(stream)
        self.writer.writerow(FIELDS)
        self.index = 0
        self.pending = None
        self.last = 0

    def expire(self, now, closing=False):
        if self.pending and (closing or now-self.pending[3] >= 100_000_000):
            self.writer.writerow((*self.pending[:3], 'CIERRE' if closing else 'SIN_ACK', *(['']*7)))
            self.pending = None

    def close(self):
        self.expire(time.perf_counter_ns(), True)

    def send(self, sock, packet):
        self.index = (self.index + 1) % 32768
        tag = f'{32768+self.index:04X}'
        mask = packet[8:12].decode()
        kind = 'mantener' if mask == self.last else 'soltar' if mask == '0000' else 'cambio'
        self.last = mask
        data = b'PAD1'+tag.encode()+packet[8:]
        self.expire(time.perf_counter_ns())
        if self.pending:
            return
        self.pending = tag,mask,kind,time.perf_counter_ns()
        sock.sendall(data)

    def ack(self, fields, now):
        if not self.pending or (fields[1],fields[3]) != self.pending[:2]:
            return False
        tag,mask,kind,start = self.pending
        if now < start:
            return False
        self.pending = None
        extra = fields[6:] or ['']*6
        self.writer.writerow((tag,mask,kind,fields[2],(now-start)//1000,*extra))
        return True


def stats(values):
    a = sorted(values)
    if not a:
        return 'sin muestras'
    return ' / '.join(f'{x/1000:.2f}' for x in
                      (sum(a)/len(a),a[math.ceil(.99*len(a))-1],a[-1]))


def report(paths,levels):
    groups = defaultdict(list)
    counts = Counter()
    for p in paths:
        with p.open(encoding='utf-8-sig') as f:
            reader = csv.DictReader(f)
            if reader.fieldnames != FIELDS:
                raise ValueError('Elige un CSV de registros/latencia.')
            for row in reader:
                if not row['estado'] or row['intento'] is None:
                    continue
                counts[row['estado']] += 1
                if row['escena']=='10':
                    key = int(row['nivel']),row['sync'],int(row['mhz'])
                    groups[key].append(row)
    yield 'Sesión completa · '+('   '.join(f'{k} {v}' for k,v in counts.items()) or 'sin órdenes todavía')
    if not groups:
        yield 'Sin datos de combate. Activa GameSir, juega y vuelve a consultar con la nueva versión Live.'
    for (level,sync,cpu),rows in sorted(groups.items()):
        name = levels[level] if 0<=level<len(levels) else str(level)
        hz = '133 (132 reales)' if cpu==132 else str(cpu)
        yield f'\n{name} · {hz} MHz · {"SYNC" if sync=="1" else "FREE"} · {len(rows)} órdenes · {sum(r["estado"]=="EXPIRED" for r in rows)} caducadas'
        yield 'Milisegundos · media / P99 / máximo'
        for kind in ('cambio','soltar','mantener'):
            ok = [r for r in rows if r['tipo']==kind and r['estado']=='OK']
            if ok:
                rtt = stats([int(r['rtt_us']) for r in ok])
                psp = stats([int(r['psp_us']) for r in ok])
                yield f'{kind:8} n={len(ok):5}   ida y vuelta {rtt}   PSP {psp}'
