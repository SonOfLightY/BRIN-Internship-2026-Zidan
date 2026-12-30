from pathlib import Path
import argparse, csv, subprocess, hashlib
p=argparse.ArgumentParser();p.add_argument('repository');p.add_argument('output');a=p.parse_args()
repo=Path(a.repository).resolve();out=Path(a.output).resolve()
assert repo!=out and repo not in out.parents, 'Export outside repository'
with (Path(__file__).resolve().parents[1]/'source_inventory.tsv').open(encoding='utf-8') as f:
    rows=list(csv.DictReader(f,delimiter='\t'))
for row in rows:
    data=subprocess.check_output(['git','-C',str(repo),'show',row['source_commit']+':02-Learning-Notes/ESP32-LVGL/'+row['path']])
    assert len(data)==int(row['bytes']) and hashlib.sha1(b'blob '+str(len(data)).encode()+b'\0'+data).hexdigest()==row['git_blob_sha1']
    path=out/row['path'];path.parent.mkdir(parents=True,exist_ok=True)
    if path.exists() and path.read_bytes()!=data:raise SystemExit('Refusing overwrite: '+str(path))
    path.write_bytes(data);print('[PASS]',path)
