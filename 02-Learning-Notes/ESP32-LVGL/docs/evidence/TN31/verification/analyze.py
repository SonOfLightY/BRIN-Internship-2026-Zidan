from pathlib import Path
import re,csv,statistics,json,collections
P=Path(__file__).resolve().parent.parent; H=P/'historical'; V=P/'verification'
def load(n): return (H/f'EXP{n}_historical_extract.txt').read_text(encoding='utf-8')
def stats(x): return dict(n=len(x),mean=statistics.mean(x),median=statistics.median(x),minimum=min(x),maximum=max(x),sample_sd=statistics.stdev(x))
s=load('07'); rows=[m.group(1).split(',') for m in re.finditer(r'^\d+: (DATA,.*)$',s,re.M)]; assert len(rows)==300
out={}; sequences=[]
for mode in ('FULL','PARTIAL','DIRTY'):
 r=[a for a in rows if a[1]==mode]; assert [int(a[2]) for a in r]==list(range(1,101)); sequences.append([a[2:6] for a in r]); v=[int(a[7])/1000 for a in r]; out[mode]=stats(v)|{'fields':sum(int(a[6]) for a in r),'heap':sorted({int(a[8]) for a in r}),'largest':sorted({int(a[9]) for a in r})}
assert sequences[0]==sequences[1]==sequences[2]
assert out['FULL']['fields']==600 and out['PARTIAL']['fields']==600 and out['DIRTY']['fields']==157
for mode in out:
 out[mode]['speedup']=out['FULL']['mean']/out[mode]['mean'];out[mode]['reduction_pct']=100*(1-out[mode]['mean']/out['FULL']['mean'])
with (V/'benchmark_samples.csv').open('w',newline='') as f:
 w=csv.writer(f);w.writerow(['type','mode','sample','state','rssi','progress','fields','render_us','free_heap','largest_block']);w.writerows(rows)
stability=re.findall(r'\[STABILITY\] Elapsed: (\d+) s \| Updates: (\d+) \| Fields: (\d+) \| Render: ([\d.]+) ms \| Heap: (\d+) B \| Min heap: (\d+) B \| Largest: (\d+) B',s); assert len(stability)==14 and int(stability[-1][0])==140
with (V/'stability_reports.csv').open('w',newline='') as f:
 w=csv.writer(f);w.writerow(['elapsed_s','updates','fields','render_ms','heap_bytes','min_heap_bytes','largest_bytes']);w.writerows(stability)
a=load('05'); b=load('06'); av=[float(x) for x in re.findall(r'Render: ([\d.]+) ms',a)];bv=[float(x) for x in re.findall(r'Render time: ([\d.]+) ms',b)]; assert len(av)==79 and len(bv)==35 and b.count('Fit: PASS')==70
result={'benchmark':out,'stability_reports':len(stability),'stability_last_s':int(stability[-1][0]),'hmi':stats(av),'hmi_states':dict(collections.Counter(re.findall(r'State: (\w+)',a))),'typography':stats(bv),'fits_pass':b.count('Fit: PASS')}
(V/'results.json').write_text(json.dumps(result,indent=2));print(json.dumps(result,indent=2));print('PASS: 300 samples, matched state/RSSI/progress sequences, 157 DIRTY fields, 14 stability reports, 79 HMI records, 35 typography records and 70 fitting PASS records')
