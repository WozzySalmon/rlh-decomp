import re,sys
def ins(f):
    t=open(f).read(); return re.split(r'\n(?=\((?:insn|jump_insn|call_insn|note|barrier|code_label)[:/ ])',t)
D=sys.argv[1]
for f in sys.argv[3:]:
    L=ins(D+'/a.cc.'+f); idx=[i for i,x in enumerate(L) if '"path_spline_nearest"' in x]
    i=idx[int(sys.argv[2])]; print('=====',f); n=i
    while not ('camera_path_end_toward' in L[n] or 'code_label' in L[n][:12]): n-=1
    for x in L[n:i+1]:
        if x.startswith('(note'): continue
        x=re.sub(r'\s+',' ',x); print(x[:150])
