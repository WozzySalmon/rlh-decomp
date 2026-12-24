"""gdump.py NAME:TAG passes: cc1plus -d<passes> of a variant into dumps/"""
import sys,subprocess,os
from tryv import *
n,tag=sys.argv[1].split(':'); D=f'{ROOT}/compilers/ee-gcc2.9-991111/lib/gcc-lib/ee'; D+='/'+os.listdir(D)[0]
d=os.path.abspath(f'dumps/{n}.{tag}'); os.makedirs(d,exist_ok=True); t=open(f'{S}/{n}/{tag}/{n}.c').read(); cxx=bool(CXX.search(t))
subprocess.run([D+'/cpp','-lang-c',f'-I{ROOT}/include','-D__GNUC__=2','-D__GNUC_MINOR__=9','-D__mips__','-D__R5900__','-DMATCH_BUILD','-P',f'{S}/{n}/{tag}/{n}.c','-o',d+'/x.i'],check=True)
f='x.i'
if cxx: s=open(d+'/x.i').read(); f='x.cc'; open(d+'/x.cc','w').write('extern "C" {\n'+s+'\n}\n')
subprocess.run([D+('/cc1plus' if cxx else '/cc1'),'-quiet','-O2','-G8','-d'+sys.argv[2]]+(['-fno-exceptions','-fno-rtti'] if cxx else [])+[f,'-o','x.s'],cwd=d); print(os.listdir(d))
