from pathlib import Path
import csv, json, re
root=Path(__file__).resolve().parents[1]
keys=['clicks','flushes','pixels','last_flush_us','touch_ok','failed','invalid','heap_bytes','min_heap_bytes','largest_bytes']
pat=r'\[STATUS\] Clicks: (\d+) \| Flushes: (\d+) \| Pixels: (\d+) \| Last flush: (\d+) us \| Touch OK: (\d+) \| Failed: (\d+) \| Invalid: (\d+) \| Heap: (\d+) B \| Min heap: (\d+) B \| Largest: (\d+) B'
text=(root/'historical/EXP11_historical_extract.txt').read_text(encoding='utf-8')
hist=[dict(zip(keys,map(int,m))) for m in re.findall(pat,text)]
with (root/'retest/status_reports.csv').open(encoding='utf-8') as f:
    ret=[{k:int(row[k]) for k in keys} for row in csv.DictReader(f)]
with (root/'retest/click_events.csv').open(encoding='utf-8') as f:
    ev=[int(r['click_number']) for r in csv.DictReader(f)]
he=list(map(int,re.findall(r'\[LVGL EVENT\] Click #(\d+)',text)))
def stats(rows,events):
    assert rows and events==list(range(1,len(events)+1))
    assert all(b['touch_ok']>a['touch_ok'] for a,b in zip(rows,rows[1:]))
    assert all(not r['failed'] and not r['invalid'] for r in rows)
    final=rows[-1]; plateau=[]
    for row in reversed(rows):
        if any(row[k]!=final[k] for k in ('clicks','flushes','pixels','heap_bytes')):break
        plateau.append(row)
    return {'reports':len(rows),'click_events':len(events),'final_status':final,'nominal_span_s':(len(rows)-1)*5,'final_idle_plateau_nominal_s':(len(plateau)-1)*5,'heap_min_observed':min(r['heap_bytes'] for r in rows),'heap_max_observed':max(r['heap_bytes'] for r in rows)}
result={'historical':stats(hist,he),'retest':stats(ret,ev),'heap_initialization_delta_bytes':255580-253136,'draw_buffer_bytes':320*20*2,'note':'Report intervals nominal; last flush is not full-frame latency. Retest from screenshot transcription.'}
assert len(hist)==37 and len(ret)==33 and result['retest']['final_idle_plateau_nominal_s']==125
print(json.dumps(result,indent=2))
