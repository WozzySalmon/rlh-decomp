"""cl2.clean(text): readable names for the search's variables, unused ones dropped, bodies re-indented"""
import re
from fmt import fmt
def clean(f,names=None):
    i=f.index('\n{\n'); head,body=f[:i],f[i:]
    nm={'w_':'out','h_':'high','l_':'low','word2':'packed','hi2':'count','lo2':'value','lo3':'address','hi3':'state'}; nm.update(names or {})
    for a,b in nm.items(): body=re.sub(r'\b%s\b'%a,b,body)
    def used(v): return len(re.findall(r'\b%s\b'%v,re.sub(r'/\*.*?\*/','',body,flags=re.S)))
    o=[]
    for l in body.split('\n'):
        m=re.match(r'^(    )(u64|u128|int|unsigned int|float) (\w+(?:, \w+)*);$',l)
        if m:
            k=[v for v in m[3].split(', ') if used(v)>1]
            if not k: continue
            l=f'{m[1]}{m[2]} {", ".join(k)};'
        o.append(l)
    body='\n'.join(o)
    body=re.sub(r'\(u64\)\((\w+)\)',lambda m:m[1]+('ULL' if m[1].isdigit() and 0 else ''),body) if 0 else body
    return fmt(head+body)
