from pathlib import Path
import re, json, statistics

def analyze(paths):
    lines=[l for p in paths for l in p.read_text(encoding="utf-8").splitlines()]
    seen=set(); samples=[]; intervals=[]; by_page={}; prev=None
    for l in lines:
        if l.startswith(("[POWER] ","[SAMPLING] ","[RESET] ")):
            prev=None
        m=re.match(r"\[SAMPLE\] Time: (\d+) ms \| ID: (\d+) \|",l)
        if not m: continue
        t,i=map(int,m.groups()); key=(t,i)
        if key in seen: continue
        seen.add(key); samples.append((t,i))
        if prev and i==prev[1]+1 and 0<t-prev[0]<=2000: intervals.append(t-prev[0])
        prev=(t,i)
        u=re.search(r"Page: (\w+) \| (?:Update: |Model: \d+ us \| UI: )(\d+) us",l)
        if u: by_page.setdefault(u[1],[]).append(int(u[2]))
    statuses=[l for l in lines if l.startswith("[STATUS] ")]
    mem=[l for l in lines if l.startswith("[LVGL MEM] ")]
    gaps=[{"previous_id":a[1],"next_id":b[1],"missing_ids":b[1]-a[1]-1,"elapsed_ms":b[0]-a[0]} for a,b in zip(samples,samples[1:]) if b[1]>a[1]+1]
    def stats(x):
        return {"count":len(x),"mean":round(statistics.mean(x),6),"min":min(x),"max":max(x),"population_sd":round(statistics.pstdev(x),6)} if x else {"count":0}
    return {"unique_samples":len(samples),"first_sample":samples[0],"last_sample":samples[-1],"forward_id_gaps":gaps,"interval_ms":stats(intervals),"ui_update_us":{k:stats(v) for k,v in sorted(by_page.items())},"status_records":len(statuses),"navigation_records":sum(l.startswith("[NAV] Event:") for l in lines),"last_status":statuses[-1],"last_memory":mem[-1],"last_events":next(l for l in reversed(lines) if l.startswith("[EVENTS] "))}

if __name__=="__main__":
    root=Path(__file__).resolve().parents[1]; out={}
    for n in (15,16,17,18):
        paths=sorted((root/"historical").glob(f"EXP{n}_*.txt"))
        paths=[p for p in paths if "build_upload" not in p.name]
        if paths: out[str(n)]=analyze(paths)
    print(json.dumps(out,indent=2))
