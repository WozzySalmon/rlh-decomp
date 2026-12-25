"""boolsw.py NAME FILE [types]: each int the function uses (local, parameter, field, global, function result) made a type of its own, one at a time, over the preprocessed text"""
import sys; A=sys.argv[1:]; sys.argv=['x']
from dsw import *
import fs
def prep(n,text,cxx=True):
    i=fs.pre(text); i=i[len('extern "C" {\n'):-3]
    i='\n'.join(l for l in i.split('\n') if not l.startswith('#'))
    own=' '.join(re.findall(r'^OWN\([^;]*\);',text,re.M))
    m=re.search(r'\w+ 0x[0-9a-f]+',text)
    return f'/* {m[0]}: x\n{own} */\n'+('#define BUILT_AS_CXX\n' if cxx else '')+i
def split(n,t):
    k=[m.start() for m in re.finditer(r'^\w[\w \*]*\b'+n+r'\([^;]*?\)\s*\{',t,re.M|re.S)][-1]
    return t[:k],t[k:]
def cands(n,t):
    h,b=split(n,t); W=set(re.findall(r'\b[A-Za-z_]\w*\b',b)); out=[]
    TY=r'(?:unsigned int|signed int|int|unsigned|long|unsigned char|signed char|char|short|unsigned short)'
    for m in re.finditer(r'\b'+TY+r'\b(?=\s+\**(\w+)\s*([;,=\[\(\):]))',t):
        name=m[1]; 
        if name not in W or name==n: continue
        # the star forms aren't bools
        if t[m.end():].lstrip().startswith('*'): continue
        inb=m.start()>=len(h); out.append((m.start(),m.end(),name,m[0],'local' if inb else ('func' if m[2]=='(' else 'decl')))
    return out
def variants(n,t,types=('bool',)):
    V={}
    for a,e,name,ty,kind in cands(n,t):
        for nt in types:
            x=t[:a]+nt+t[e:]; V[(n,f'B{kind[0]}_{name}_{a}_{nt.replace(" ","")}')]=x
    return V
if __name__=='__main__':
    n,f=A[:2]; t=prep(n,open(f).read()); V=variants(n,t); V[(n,'Bbase')]=t; print('==',n); dsweep(V,8)
