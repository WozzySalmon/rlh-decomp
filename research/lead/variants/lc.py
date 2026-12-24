"""lc.py: loops(name,text): for each loop the loop pass saw, its real insn count and what it moved"""
import subprocess,re,tempfile,shutil
def loops(n,t):
    d=tempfile.mkdtemp(dir='/dev/shm'); p=f'{d}/{n}.c'; open(p,'w').write(t)
    subprocess.run(['./rtl.sh',p,d,'-dL'],capture_output=True)
    try: x=open(f'{d}/{n}.loop').read()
    except OSError: return []
    finally: shutil.rmtree(d,ignore_errors=True)
    r=[]
    for l in x.split('\n'):
        m=re.match(r'Loop from (\d+) to (\d+): (\d+) real',l)
        if m: r.append([int(m[3]),[]])
        m=re.match(r'Insn (\d+): regno (\d+) \(life (\d+)\).*?(moved|not desirable)',l)
        if m and r: r[-1][1].append((int(m[2]),int(m[3]),m[4][:3]))
    return r
