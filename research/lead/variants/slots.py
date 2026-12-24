"""slots.py NAME:TAG [cc1]: the compiler's stack-slot list each time it changes level (gdb)."""
import subprocess,sys,os,re
from tryv import *
n,tag=sys.argv[1].split(':'); D=f'{ROOT}/compilers/ee-gcc2.9-991111/lib/gcc-lib/ee'; D+='/'+os.listdir(D)[0]
d=f'{S}/{n}/{tag}'; t=open(f'{d}/{n}.c').read(); cxx=bool(CXX.search(t))
subprocess.run([D+'/cpp','-lang-c',f'-I{ROOT}/include','-D__GNUC__=2','-D__GNUC_MINOR__=9','-D__mips__','-D__R5900__','-DMATCH_BUILD',f'{d}/{n}.c','-o',f'{d}/x.i'],check=True)
f=f'{d}/x.i'
if cxx: s=open(f).read(); f=f'{d}/x.cc'; open(f,'w').write('extern "C" {\n'+s+'\n}\n')
open(f'{d}/g.py','w').write('''
import gdb
def u(a): return int(gdb.parse_and_eval('*(unsigned*)%d'%a))
def lst():
    p=u(0x0828fa90); o=[]
    while p:
        w=[u(p+4*i) for i in range(10)]; o.append(w); p=w[0]
    return o
def show(tag):
    print('##',tag,'lvl',u(0x0828fa88),'off',u(0x0828facc),' '.join('[%s]'%' '.join('%x'%x for x in w[3:10]) for w in lst()))
class B(gdb.Breakpoint):
    def __init__(s,a,k): super().__init__('*%d'%a); s.k=k
    def stop(s):
        sp=int(gdb.parse_and_eval('(unsigned)$esp'))
        if s.k=='assign': show('assign size %d keep %d'%(u(sp+8),u(sp+12)))
        else: show(s.k)
        return False
B(0x08064590,'assign'); B(0x08064e90,'pop'); B(0x08064da4,'free'); 
gdb.execute('run'); gdb.execute('quit')
''')
fl='-fno-exceptions -fno-rtti' if cxx else ''
r=subprocess.run(['gdb','-q','-batch','-ex','set confirm off','-x',f'{d}/g.py','--args',D+('/cc1plus' if cxx else '/cc1'),'-quiet','-O2','-G8',*fl.split(),f,'-o','/dev/null'],capture_output=True,text=True)
o=[l for l in r.stdout.split('\n') if l.startswith('##')]; print(len(o)); print('\n'.join(o[-int(sys.argv[2]) if len(sys.argv)>2 else 0:])); print(r.stderr[-300:])
