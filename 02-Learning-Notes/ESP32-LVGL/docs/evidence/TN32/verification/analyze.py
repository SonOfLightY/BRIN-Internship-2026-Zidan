from pathlib import Path
import csv, json, re, statistics as st
R=Path(__file__).resolve().parents[1]
def read(n):
    with (R/n).open(encoding='utf-8',newline='') as f:return list(csv.DictReader(f))
def hist(n):return (R/f'historical/EXP{n:02d}_historical_extract.txt').read_text(encoding='utf-8')
def stats(xs):return {'n':len(xs),'mean':st.mean(xs),'min':min(xs),'max':max(xs),'population_sd':st.pstdev(xs)}
def classify(x,y):
    if 15<=x<153 and 130<=y<195:return 'ON'
    if 167<=x<305 and 130<=y<195:return 'OFF'
    return 'Outside button area'
h8=hist(8); h9=hist(9); h10=hist(10)
sc=[float(x) for x in re.findall(r'Scan duration\s*:\s*([\d.]+) ms',h8)]
assert len(sc)==14 and h8.count('ACK RECEIVED')==14 and len(re.findall(r'Bus errors\s*:\s*0',h8))==14
r9=re.findall(r'Raw X: (\d+) \| Raw Y: (\d+) \| Read: (\d+) us \| Bytes: ([0-9A-F ]+)',h9)
assert len(r9)==18
for x,y,t,b in r9:
    a=bytes.fromhex(b);assert int(x)==((a[1]&15)<<8|a[2]) and int(y)==((a[3]&15)<<8|a[4])
r10=re.findall(r'Raw: \((\d+),(\d+)\) \| Mapped: \((\d+),(\d+)\) \| Read\+map: (\d+) us\n\d+: \[BUTTON\] ([^\n]+)',h10)
assert len(r10)==7
for x,y,mx,my,t,s in r10:
    assert int(mx)==int(y) and int(my)==239-int(x) and classify(int(mx),int(my))==s
n8=read('retest/EXP08_scans.csv');n9=read('retest/EXP09_touch_samples.csv');n10=read('retest/EXP10_button_events.csv')
assert len(n8)==7 and len(n9)==28 and len(n10)==3
assert all(r['address']=='0x15' and r['bus_errors']=='0' for r in n8)
for r in n9:assert int(r['mapped_x_derived'])==int(r['raw_y']) and int(r['mapped_y_derived'])==239-int(r['raw_x'])
for r in n10:
    x,y=int(r['mapped_x']),int(r['mapped_y']);assert x==int(r['raw_y']) and y==239-int(r['raw_x']) and classify(x,y)==r['result']
res={'historical':{'EXP08_scan_ms':stats(sc),'EXP09_read_us_all':stats([int(r[2]) for r in r9]),'EXP09_last_eight_us':stats([int(r[2]) for r in r9[-8:]]),'EXP10_read_map_us':stats([int(r[4]) for r in r10]),'EXP10_correct_mapping':len(r10)},'retest_screenshot_transcription':{'EXP08_scan_ms':stats([float(r['duration_ms']) for r in n8]),'EXP09_read_us':stats([int(r['read_us']) for r in n9]),'EXP10_read_map_us':stats([int(r['read_map_us']) for r in n10]),'EXP10_correct_mapping':len(n10)}}
print(json.dumps(res,indent=2))
