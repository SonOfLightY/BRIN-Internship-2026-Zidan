import re, json, statistics, collections
from pathlib import Path
ROOT=Path(__file__).resolve().parent
def load(p):return (ROOT/p).read_text(encoding="utf-8")
def timing(ts):
 d=[b-a for a,b in zip(ts,ts[1:])];return dict(n=len(d),mean_ms=statistics.mean(d),min_ms=min(d),max_ms=max(d),population_sd_ms=statistics.pstdev(d),span_ms=ts[-1]-ts[0],distribution=dict(collections.Counter(d)))
def exp19():
 tx=[int(x) for x in re.findall(r"\[TX\] Seq: (\d+) \| Submit: ESP_OK",load("EXP19/sender.log"))];rx=[tuple(map(int,x)) for x in re.findall(r"\[RX\] Seq: (\d+) \| Received: (\d+) \| Sender uptime: (\d+) ms",load("EXP19/receiver.log"))]; chunks=[]
 for row in rx:
  if not chunks or row[0]<=chunks[-1][-1][0] or row[2]<chunks[-1][-1][2]:chunks.append([])
  chunks[-1].append(row)
 assert tx==list(range(1,101));assert [len(c) for c in chunks]==[23,100];assert [r[0] for r in chunks[-1]]==tx
 return dict(tx_complete=len(tx),rx_total=len(rx),rx_sessions=[len(c) for c in chunks],unique_complete=100,loss_complete=0,timing=timing([r[2] for r in chunks[-1]]))
PAT=r"\[(TX|RX)\] Session: ([0-9A-F]+) \| Seq: (\d+) \| Stage: (\w+) \| CSQ: (\d+) \| Signal: (-?\d+) \| RSSI_EST: (-?\d+) \| GSM: (\d+) \| GPRS: (\d+) \| MQTT: (\d+) \| Uptime: (\d+) ms"
def exp20():
 results=[]
 for name in ("sender-session1.log","sender-session2-extract.txt"):
  t=load("EXP20/"+name);rows=re.findall(PAT,t); assert len(rows)==100 and [int(r[2]) for r in rows]==list(range(1,101));assert t.count("[SUBMIT] ESP_OK")==100
  for _,sid,seq,stage,csq,signal,rssi,gsm,gprs,mqtt,uptime in rows:
   c=int(csq);assert int(signal)==((c*100+15)//31 if c<=31 else -1);assert int(rssi)==(-113+2*c if c<=31 else -32768);assert (int(gsm),int(gprs),int(mqtt))==dict(BOOTING=(0,0,0),SEARCHING=(0,0,0),REGISTERED=(1,0,0),GPRS_READY=(1,1,0),ONLINE=(1,1,1),MQTT_DOWN=(1,1,0))[stage]
  results.append(dict(session=rows[0][1],tx=len(rows),csq_flags_valid=len(rows),stages=dict(collections.Counter(r[3] for r in rows)),timing=timing([int(r[-1]) for r in rows])))
 rx=re.findall(PAT,load("EXP20/receiver-session2-extract.txt"));tx=re.findall(PAT,load("EXP20/sender-session2-extract.txt"));assert [int(r[2]) for r in rx]==list(range(2,101));assert [r[1:] for r in rx]==[r[1:] for r in tx[1:]]
 return dict(sessions=results,rx2_extract_matches=len(rx),rx_final_counters=[100,100],rx_counter_source="screenshots; RX1 full log unavailable, RX2 sequence 1 screenshot only")
def exp21():
 t=load("EXP21/sender.log");r=load("EXP21/receiver.log");tx=re.findall(r"\[TX\] Case: (\d+) \| (\w+) \| Session: ([0-9A-F]+) \| Seq: (\d+) \| Len: (\d+) \| Expect: (\w+) \| Submit: (\w+) \| Uptime: (\d+) ms",t); rx=re.findall(r"\[(ACCEPT|REJECT)\] RX: (\d+) \| (.*)",r);assert len(tx)==len(rx)==123
 reasons=collections.Counter(); accepted=0
 for a,b in zip(tx,rx):
  idx,label,sid,seq,length,expect,submit,uptime=a; kind,j,rest=b;assert idx==j and submit=="ESP_OK"
  if expect=="OK":
   assert kind=="ACCEPT";m=re.fullmatch(r"Session: ([0-9A-F]+) \| Seq: (\d+) \| Stage: (\d+) \| CSQ: (\d+) \| Signal: (-?\d+) \| RSSI_EST: (-?\d+) \| Flags: (\d+) \| Sender uptime: (\d+) ms",rest);assert m; s,q,stage,c,signal,rssi,flags,u=m.groups();assert (s,q,u)==(sid,seq,uptime);c=int(c);assert int(signal)==((c*100+15)//31 if c<=31 else -1);assert int(rssi)==(-113+2*c if c<=31 else -32768);assert int(flags)==[0,0,1,3,7,3][int(stage)];accepted+=1
  else:
   assert kind=="REJECT" and rest==f"Reason: {expect} | Len: {length}";reasons[expect]+=1
 assert accepted==108 and len(reasons)==15 and all(v==1 for v in reasons.values());assert "RX: 123 | Accepted: 108 | Rejected: 15 | Sessions: 2 | Gap: 1 | Queue drops: 0" in r
 return dict(cases=123,accepted=accepted,rejected=15,reason_counts=dict(reasons),gap_intentional=1,queue_drops=0,sessions=2,timing=timing([int(a[-1]) for a in tx]))
if __name__=="__main__":print(json.dumps(dict(EXP19=exp19(),EXP20=exp20(),EXP21=exp21()),indent=2))
