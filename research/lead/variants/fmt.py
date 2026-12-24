"""fmt.fmt(text): re-indent the function bodies by their braces, one statement a line, no blank line after an opening brace"""
import re
def fmt(t):
    i=t.index('\n{\n')+1; head,body=t[:i],t[i:]
    o=[];d=0;par=0;cont=False
    for l in body.split('\n'):
        s=l.strip()
        # split one-line blocks
        m=re.match(r'^(\{|do \{) (.*;) (\}|\} while \(0\);)$',s)
        parts=[s]
        if m and s.count('{')==1 and not (s.startswith('do {') and m[2].count(';')==1): parts=[m[1]]+[x.strip()+';' for x in m[2].split(';') if x.strip()]+[m[3]]
        for p in parts:
            if not p:
                if o and o[-1].strip().endswith('{'): continue
                if o and o[-1]=='' : continue
                o.append(''); continue
            opens=p.count('{'); closes=p.count('}')
            lead=1 if p.startswith('}') else 0
            ind=d-lead; extra=0
            if par>0: extra=2
            elif o and re.match(r'\s*(if|else|for|while)\b',o[-1]) and not o[-1].rstrip().endswith(('{',';')) and not p.startswith('{'): extra=1
            if p.startswith(('/*','*')) and not p.startswith('/*'): o.append(l); continue
            o.append('    '*(ind+extra)+p if not p.startswith('#') else p)
            d+=opens-closes; par+=p.count('(')-p.count(')')
    r='\n'.join(o)
    r=re.sub(r'(\n\s*(?:u64|u128|float|int|unsigned int|PacketQuad|volatile PacketQuad|RwCamera \*|float \*)[^\n(=]*;)\n(?=\s*(?!u64|u128|float|int |unsigned|Rw|Packet|volatile|\n)\S)',r'\1\n\n',r)
    r=re.sub(r'\n\n\n+','\n\n',r)
    return head+r.rstrip('\n')+'\n'
