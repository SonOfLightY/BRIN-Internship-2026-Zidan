from pathlib import Path
import csv, re, json, statistics
R=Path(__file__).resolve().parents[1]
def read(name):
    with (R/'retest'/name).open(encoding='utf-8',newline='') as f:return list(csv.DictReader(f))
def lines(n):return (R/'historical'/f'EXP{n}_historical_extract.txt').read_text(encoding='utf-8').splitlines()
def count(s,tag):return sum(tag in l for l in s)
def status(s):
    return [dict(zip(['flushes','pixels','last_flush_us','touch_ok','failed','invalid','heap','min_heap','largest'],map(int,m.groups()))) for l in s if (m:=re.search(r'Flushes: (\d+) \| Pixels: (\d+) \| Last flush: (\d+) us \| Touch OK: (\d+) \| Failed: (\d+) \| Invalid: (\d+) \| Heap: (\d+) B \| Min heap: (\d+) B \| Largest: (\d+) B',l))]
def ints(r):return {k:int(v) if v.isdigit() else v for k,v in r.items()}
def stats(a):return {'count':len(a),'mean':statistics.mean(a),'min':min(a),'max':max(a),'sample_sd':statistics.stdev(a) if len(a)>1 else 0}
result={'historical':{},'retest':{}}
for n in (12,13,14):
    s=lines(n);st=status(s);assert st and all(x['failed']==x['invalid']==0 for x in st)
    result['historical'][str(n)]={'status_reports':len(st),'last_status':st[-1],'click_events':count(s,'[LVGL EVENT] Click #')}
s=lines(13); sliders=[(int(m[1]),int(m[2]),m[3]) for l in s if (m:=re.search(r'\[SLIDER\] Event: (\d+) \| Signal: (\d+)% \| Power: (ON|OFF)',l))]
result['historical']['13'].update(slider_events=len(sliders),slider_on=sum(x[2]=='ON' for x in sliders),slider_off=sum(x[2]=='OFF' for x in sliders),switch_events=count(s,'[SWITCH] Event:'))
s=lines(14);samples=[];intervals=[];prev=None
for l in s:
    if '[CONTROL]' in l:prev=None
    m=re.search(r'\[SAMPLE\] Time: (\d+) ms \| ID: (\d+) \| Signal: (\d+)% \| History: (\d+)/60 \| State: (.+?) \| Update: (\d+) us',l)
    if not m:continue
    t,i,v,h,u=map(int,[m[1],m[2],m[3],m[4],m[6]]);assert h==min(i,60) and 0<=v<=100
    if prev and i==prev[1]+1:intervals.append(t-prev[0])
    samples.append((t,i,v,h,u));prev=(t,i)
result['historical']['14'].update(samples=len(samples),sampling_interval_ms=stats(intervals),ui_update_us=stats([x[4] for x in samples]),last_sample_id=samples[-1][1],pause_events=count(s,'[CONTROL] PAUSE'),resume_events=count(s,'[CONTROL] RESUME'),reset_events=count(s,'[CONTROL] RESET'))
r=read('EXP12_status_reports.csv');end=ints(r[-1]);idle=[x for x in r if x['monitor_segment']=='C'];assert len(idle)==25 and all(x['clicks']=='11' and x['flushes']=='123' and x['pixels']=='491830' and x['heap']=='253096' for x in idle);assert [int(x['click_id']) for x in read('EXP12_click_events.csv')]==list(range(1,12));result['retest']['12']={'visible_status_reports':len(r),'last_status':end,'click_events':11,'nominal_contiguous_idle_s':(len(idle)-1)*5}
r=read('EXP13_slider_events.csv');assert [int(x['event_id']) for x in r]==list(range(1,68));v=[int(x['signal_preset_percent']) for x in r];assert min(v)==0 and max(v)==100
st=read('EXP13_status_reports.csv');idle=[x for x in st if x['clicks']=='5'];assert len(idle)==8 and all(x['flushes']=='494' and x['heap']=='253056' for x in idle)
result['retest']['13']={'visible_status_reports':len(st),'last_status':ints(st[-1]),'slider_events':len(r),'slider_on':sum(x['power']=='ON' for x in r),'slider_off':sum(x['power']=='OFF' for x in r),'slider_min':min(v),'slider_max':max(v),'switch_events':2,'click_events':5,'nominal_contiguous_idle_s':(len(idle)-1)*5}
for n in (12,13):assert all(x['failed']==x['invalid']=='0' for x in read(f'EXP{n}_status_reports.csv'))
r=read('EXP14_checkpoints.csv');assert all(int(x['history_count'])==min(int(x['samples']),60) for x in r);assert r[3]['samples']=='0' and r[3]['state']=='PAUSED';result['retest']['14']={'checkpoints':len(r),'last_photographed_state':ints(r[-1]),'last_visible_memory_status':ints(read('EXP14_memory_checkpoints.csv')[-1]),'complete_sampling_timing_not_available':True}
print(json.dumps(result,indent=2))
