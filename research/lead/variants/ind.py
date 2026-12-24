"""ind.py: indent(text): re-indent the C function bodies of a draft by braces and one-line bodies (macros and comments left alone)"""
import re
def indent(t,start):
    i=t.index(start); out=[]; d=0; pend=0
    for l in t[i:].split('\n'):
        s=l.strip()
        if not s: 
            if out and out[-1]!='' : out.append('')
            continue
        if s.startswith('#'): out.append(s); continue
        c=s.startswith('}')
        lvl=d-(1 if c else 0)+(1 if pend and s!='{' else 0)
        out.append('    '*lvl+s); 
        code=re.sub(r'/\*.*?\*/|"[^"]*"','',s).rstrip()
        d+=code.count('{')-code.count('}')
        pend=bool(re.match(r'(if|for|while)\b.*\)$|else$|\} else$|else if .*\)$',code)) and not code.endswith(';')
    return t[:i]+'\n'.join(out)
