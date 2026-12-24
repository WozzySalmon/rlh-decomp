"""pri.py: pri(name, text, regs) -> {reg: (hard, refs, length)} from cc1's dumps, in a directory of its own"""
import subprocess,re,os,tempfile,shutil
def pri(n,t):
    d=tempfile.mkdtemp(dir='/dev/shm'); p=f'{d}/{n}.c'; open(p,'w').write(t)
    subprocess.run(['./rtl.sh',p,d,'-dg','-dl'],capture_output=True); 
    try: g=open(f'{d}/{n}.greg').read(); l=open(f'{d}/{n}.lreg').read()
    except OSError: return {}
    finally: shutil.rmtree(d,ignore_errors=True)
    m=re.search(r';; Register dispositions:\n(.*?)\n\n',g,re.S); D={int(a):int(b) for a,b in re.findall(r'(\d+) in (\d+)',m[1])}
    return {int(r):(D.get(int(r)),int(u),int(L)) for r,u,L in re.findall(r'Register (\d+) used (\d+) times across (\d+) insns',l)}
