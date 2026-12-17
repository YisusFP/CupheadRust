"""Compare matched PSP runs by scene, profile, actual clock and experimental flags."""
import csv,sys
from collections import defaultdict

def summarize(rows):
    groups=defaultdict(list)
    for row in rows:
        r={k:int(v) for k,v in row.items()}
        groups[r['scene'],r['profile'],r['cpu'],r['bus'],r['flags']].append(r)
    for key,g in sorted(groups.items()):
        n=sum(x['frames'] for x in g)
        dt=sum(x['elapsed_us'] for x in g)
        if not n or not dt:continue
        yield (*key,round(dt/1e6,2),round(1e6*n/dt,2),
               round(sum(x['work_avg_us']*x['frames'] for x in g)/n/1000,3),
               max(x['work_p99_us'] for x in g)/1000,max(x['work_max_us'] for x in g)/1000,
               round(100*sum(x['over_budget'] for x in g)/n,3))

if __name__=='__main__':
    with open(sys.argv[1],newline='') as f:
        out=csv.writer(sys.stdout,lineterminator='\n')
        out.writerow('scene profile cpu bus flags seconds fps work_ms worst_window_p99_ms max_ms over_budget_pct'.split())
        out.writerows(summarize(csv.DictReader(f)))
