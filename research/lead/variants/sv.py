"""sv.py MODULE TAG: writes variant TAG of MODULE.V to w/<tag>/NAME.c and shows its differences"""
import sys,importlib,io,contextlib,os,subprocess
mod,tag=sys.argv[1:3]; ctx=sys.argv[3] if len(sys.argv)>3 else '2'
with contextlib.redirect_stdout(io.StringIO()): M=importlib.import_module(mod)
k=next(k for k in M.V if k[1]==tag); d='w/sv_'+tag.replace('.','_')[:60]; os.makedirs(d,exist_ok=True); open(f'{d}/{k[0]}.c','w').write(M.V[k])
print(f'{d}/{k[0]}.c'); print(subprocess.run([sys.executable,'dif.py',k[0],f'{d}/{k[0]}.c',ctx],capture_output=True,text=True).stdout)
