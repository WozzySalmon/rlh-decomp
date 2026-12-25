"""rv.py: for each file left, every subset of the functions it calls declared as returning a value where the header says void"""
from dsw import *
import itertools,glob
R='/root/projects/rlh/rlh-decomp/'
H={}
for f in glob.glob(R+'include/*.h'):
    for m in re.finditer(r'^(?:extern )?(\w[\w ]*?)\s*(\**)(\w+)\(([^;{]*)\)\s*(?:AT\w*\([^)]*\))?;',open(f).read(),re.M): H.setdefault(m.group(3),(m.group(1)+m.group(2),m.group(4),f))
F={'shadow_receivers_instance':'src','creature_chase_check':'near','broken_door_make_panel':'near','bolt_spawn':'src','movie_subtitle_draw_text_line':'src'}
for n,w in F.items():
    p=R+('src/' if w=='src' else 'research/lead/nearstart/')+n+'.c'; t=open(p).read()
    if n=='bolt_spawn': t=open('w/bs22.c').read()
    body=t[t.rindex(n+'('):]
    calls=[c for c in dict.fromkeys(re.findall(r'\b([a-zA-Z_]\w+)\(',body)) if c in H and c!=n]
    vo=[c for c in calls if H[c][0]=='void']; print(n,'calls',{c:H[c][0] for c in calls})
    V={(n,'base'):t}
    for k in range(1,min(len(vo),3)+1):
        for s in itertools.combinations(vo,k):
            x=t
            i=x.rindex(n+'(')
            b=x[i:]
            for c in s: b=re.sub(r'\b'+c+r'\(',f'((void *(*)({H[c][1]})){c})(',b)
            V[(n,'_'.join(str(vo.index(c)) for c in s))]=x[:i]+b
    # and the other way: values declared, the callee void is impossible
    dsweep(V,5)
