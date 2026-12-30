from pathlib import Path
import csv,hashlib,subprocess,sys
P=Path(__file__).resolve().parent.parent
if len(sys.argv)!=2: raise SystemExit('Usage: python export_native_source.py <path-to-local-repository>')
repo=Path(sys.argv[1]); rows=list(csv.DictReader((P/'source_inventory.tsv').open(encoding='utf-8'),delimiter='\t'))
plan=[]
for r in rows:
 b=subprocess.check_output(['git','-C',str(repo),'show',r['commit']+':'+r['path']]); h=hashlib.sha1(b'blob '+str(len(b)).encode()+b'\0'+b).hexdigest()
 assert h==r['blob_sha1'] and len(b)==int(r['bytes']),r['path']
 dest=P/'source'/r['path']; assert not dest.exists() or dest.read_bytes()==b, 'Would overwrite: '+str(dest)
 plan.append((dest,b))
for dest,b in plan:
 dest.parent.mkdir(parents=True,exist_ok=True);dest.write_bytes(b);print('[PASS]',dest.relative_to(P),hashlib.sha256(b).hexdigest())
print('8/8 exact Git blobs exported; source repository was not modified. Original ZIP manifest describes the original delivery only.')
