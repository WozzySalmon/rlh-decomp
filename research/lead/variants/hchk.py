"""hchk.py [-g REGEX] HEADER...: match_check every src file that includes a header, by way of others too; with -g only
those whose text has REGEX (the names that changed), which is much quicker"""
import sys,re,glob,subprocess,concurrent.futures as cf,os
ROOT='/root/projects/rlh/rlh-decomp'; env=dict(os.environ,RLH_DATA='/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA)')
a=sys.argv[1:]; rx=''
if a[0]=='-g': rx=a[1]; a=a[2:]
hs=set(a); ch=True
while ch:
    ch=False
    for f in glob.glob(ROOT+'/include/*.h'):
        b=os.path.basename(f)
        if b not in hs and any(f'"{h}"' in open(f).read() for h in hs): hs.add(b); ch=True
fs=sorted(f for f in glob.glob(ROOT+'/src/*.c') if any(f'"{h}"' in open(f).read() for h in hs) and re.search(rx,open(f).read()))
def one(f):
    o=subprocess.run([sys.executable,'scripts/match_check.py','src/'+os.path.basename(f)],cwd=ROOT,env=env,capture_output=True,text=True).stdout
    return os.path.basename(f),re.sub(r'^.*?: ','',o.strip().splitlines()[-1]) if o.strip() else 'NONE'
with cf.ThreadPoolExecutor(20) as p: r=list(p.map(one,fs))
bad=[x for x in r if ': MATCH' not in x[1]]
print(len(r),'files,',len(r)-len(bad),'match'); print(*(f'{a}: {b[-90:]}' for a,b in bad),sep='\n')
