"""Report synchronized combat from a CupheadLive log, including partial replays."""
import csv
import math
import sys
from collections import defaultdict
from pathlib import Path

from psp_audit_replays import read


def report(path):
    windows = defaultdict(list)
    frames = defaultdict(int)
    slow = defaultdict(list)
    for line in path.read_text(errors='replace').splitlines():
        row = line.split(',')
        if row[0] == 'CH2' and row[17] in ('10', '23'):
            frames[row[18]] += int(row[5])
            end = int(row[2])
            windows[row[18]].append((end-int(row[6]), end))
        elif row[0] == 'CHS':
            slow[row[34]].append((int(row[2])+int(row[5])/2, int(row[5])))
    for rec in read(path):
        if rec['sync'] != '1':
            continue
        a = rec['attempt']
        n = rec['frames'] = frames[a]
        spans = windows[a]
        times = sorted(dt for mid, dt in slow[a]
                       if any(lo <= mid < hi for lo, hi in spans))
        # Only the upper tail (>16666 us) is transmitted. Index from the top
        # of all n frames. Never infer a value inside the unreported region.
        valid = (0 < len(times) <= n and not rec['lost']
                 and len(set(slow[a])) == len(slow[a]))
        for k in (950, 990, 999):
            rank = math.ceil(n*k/1000)
            rec[{950:'p95_ms', 990:'p99_ms', 999:'p999_ms'}[k]] = (times[rank-n-1]/1000
                                     if valid and rank > n-len(times) else None)
        rec['long25'] = sum(t >= 25000 for t in times)
        rec['miss_est'] = sum(max(0, round(t*59.94/1e6)-1) for t in times)
        rec['miss_min'] = round(rec['miss_est']*60/rec['seconds'], 2)
        rec['gap_est'] = round(sum(hi-lo for lo, hi in spans)*59.94/1e6-n)
        yield rec


if __name__ == '__main__':
    rows = list(report(Path(sys.argv[1])))
    if rows:
        writer = csv.DictWriter(sys.stdout, fieldnames=rows[0], lineterminator='\n')
        writer.writeheader()
        writer.writerows(rows)
