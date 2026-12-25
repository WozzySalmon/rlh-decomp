import re
def indent(b):
    """indent C by its braces: 4 a level, case labels one level out, a case's block at the case's own level;
    a statement that goes on over lines is lined up behind its open parenthesis"""
    out=[]; stack=[]; pend=0; par=[]; incom=False; ind=0; prev=''
    for l in b.split('\n'):
        s=l.strip()
        if not s: out.append(''); continue
        d=sum(stack)
        if incom:
            out.append(' '*(ind+1)+s if s.startswith('*') else ' '*(ind+3)+s); incom='*/' not in s; continue
        code=re.sub(r"'(?:\\.|[^'])'",lambda m:'x'*len(m[0]),re.sub(r'/\*.*?\*/',lambda m:' '*len(m[0]),s))
        going=bool(par) or prev=='='
        if going: ind=par[-1] if par else base+4
        elif s.startswith('}'): ind=4*(d-1) if stack[-1] else 4*d-4
        elif re.match(r"(case .*?|default):",s): ind=4*d-4
        elif s.startswith('{'): ind=4*(d+pend); 
        else: ind=4*(d+pend)
        if not going: base=ind
        out.append(' '*ind+s)
        if '/*' in code and '*/' not in code: incom=True; code=code.split('/*')[0]
        for k,ch in enumerate(code):
            if ch=='(' : par.append(ind+k+1)
            elif ch==')': par.pop()
        c=code.strip()
        if not c: continue
        if s.startswith('}') and not going: stack.pop()
        if c.endswith('{'): stack.append(0 if re.match(r"(case .*?|default):",s) or re.match(r'case x+:',c) else 1+(0 if not pend else pend)); pend=0
        elif not par and re.match(r'(\} )?(else )?(if|while|for)\b.*\)$|(\} )?else$',c) or (going and not par and c.endswith(')') and not c.endswith(';')): pend+=1
        elif c.endswith(';'): pend=0
        prev=c[-1] if not par else ''
    return '\n'.join(out)
