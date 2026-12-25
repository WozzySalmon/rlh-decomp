"""rel.py: compares a function with the original after filling in the real addresses (percase counted unresolved ones as differences).
relcase(text, show=()) -> ({case: differences}, words). rel.py [CASE|head|all]... FILE"""
import os; os.environ.setdefault('RLH_DATA','/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA)')
import sys,re,struct,subprocess,tempfile,difflib,bisect
R='/root/projects/rlh/rlh-decomp'; _p=sys.path[:]; sys.path[:]=[R+'/scripts']+[p for p in _p if p and 'chat-scratch' not in p]
import match_check as mc
sys.path[:]=_p
sc=mc.sc
from concurrent.futures import ThreadPoolExecutor
_c={}
def syms():
    if 'S' not in _c: _c['S']=sc.Symbols(); _c['O']=mc.Original(sc.ELF)
    return _c['S'],_c['O']
def dis(words,base,opaque):
    with tempfile.NamedTemporaryFile(suffix='.bin') as f:
        f.write(struct.pack('<%dI'%len(words),*words)); f.flush()
        o=subprocess.run(['mips-linux-gnu-objdump','-D','-b','binary','-m','mips:5900','-EL','--adjust-vma=%#x'%base,f.name],capture_output=True,text=True).stdout
    out=[]
    for l in o.split('\n'):
        m=re.match(r'\s*([0-9a-f]+):\s+[0-9a-f]{8}\s+(\S+)\s*(.*?)(?:\s+#.*)?$',l)
        if m: out.append((m[2]+' '+m[3]).strip().replace('\t',' '))
    for i,s in opaque.items(): out[i]=re.sub(r'(0x)?-?[0-9a-f]+(\((\w+)\))?$',lambda m:'STR'+(m[2] or ''),out[i])
    return out
def ours(text,name):
    S,_=syms(); work=tempfile.mkdtemp(); p=f'{work}/{name}.c'; open(p,'w').write(text); obj=f'{work}/match.o'
    b=subprocess.run([R+'/scripts/build.sh',p,obj],capture_output=True,text=True,env=dict(os.environ,MATCH_BUILD='1'),cwd=R)
    if b.returncode: raise SystemExit(b.stderr[-600:])
    own=sc.own_addresses(p); o=mc.Obj(obj); v,z,_=[f for f in o.functions if f[2]==name][0]; F=S.function[name]
    w=o.text_words(v,z); op={}; hi={}
    def where(n): return own.get(n) if n in own else S.address(n)
    rel=[((a-v)//4,k,s) for a,k,s in o.relocs.get('.text',()) if v<=a<v+z]
    for j,(i,k,s) in enumerate(rel):
        a=where(s) if not s.startswith('.') else None
        if s in ('.sdata','.sbss') and k in('R_MIPS_GPREL16','R_MIPS_LITERAL'):
            off=mc.sext16(w[i])+o.gp0; b=o.local_at(s,off)
            if b and where(b[0]) is not None: w[i]=w[i]&0xffff0000|(where(b[0])+off-b[1]-sc.GP)&0xffff; continue
        if k=='R_MIPS_26':
            if a is None and s=='.text': a=F-v+((w[i]&0x3ffffff)<<2); w[i]=w[i]&0xfc000000|(a>>2)&0x3ffffff
            elif a is not None: w[i]=w[i]&0xfc000000|((a+((w[i]&0x3ffffff)<<2))>>2)&0x3ffffff
            else: op[i]=1
        elif a is None: op[i]=1
        elif k=='R_MIPS_HI16':
            lo=next((w[q] for q,kk,ss in rel[j+1:] if kk=='R_MIPS_LO16' and ss==s),0); t=a+((w[i]&0xffff)<<16)+mc.sext16(lo)
            w[i]=w[i]&0xffff0000|((t+0x8000)>>16)&0xffff
        elif k=='R_MIPS_LO16': w[i]=w[i]&0xffff0000|(a+mc.sext16(w[i]))&0xffff
        elif k in('R_MIPS_GPREL16','R_MIPS_LITERAL'): w[i]=w[i]&0xffff0000|(a+mc.sext16(w[i])-sc.GP)&0xffff
    subprocess.run(['rm','-rf',work]); return dis(w,F,op),F
def orig(name,n,strs=(-20000,-19700)):
    S,O=syms(); F=S.function[name]; x=dis(O.words(F,n),F,{})
    for i,l in enumerate(x):
        if l=='lui a0,0x40' or re.match(r'lui \w+,0x40$',l): x[i]=re.sub('0x40$','STR',l)
        m=re.match(r'addiu (\w+),(\w+),(-\d+)$',l)
        if m and strs[0]<=int(m[3])<=strs[1]: x[i]=f'addiu {m[1]},{m[2]},STR'
    return x
def hid(z): return re.sub(r'\b(\d+)\(sp\)','S(sp)',re.sub(r'^((?:b\w*|j) (?:.*,)?)0x[0-9a-f]+$',r'\1T',z))
def percase(text,name,starts,show=(),n=None,exact=False):
    a,F=ours(text,name); b=orig(name,n or _c.setdefault('n'+name,mc.instruction_counts().get(F)))
    h=(lambda z:re.sub(r'^((?:b\w*|j) (?:.*,)?)0x[0-9a-f]+$',r'\1T',z)) if exact else hid
    s=difflib.SequenceMatcher(None,[h(z) for z in a],[h(z) for z in b],False); cnt={}
    for o,i1,i2,j1,j2 in s.get_opcodes():
        if o=='equal': continue
        k=bisect.bisect_right([q for q,_ in starts],j1*4)-1; c=starts[k][1] if k>=0 else 'head'
        cnt[c]=cnt.get(c,0)+max(i2-i1,j2-j1)
        if c in show or 'all' in show:
            print(f'  case {c}: ours {i1*4:x} orig {j1*4:x}')
            for q in range(max(i2-i1,j2-j1)): print('    %-34s %s'%(a[i1+q] if i1+q<i2 else '',b[j1+q] if j1+q<j2 else ''))
    return cnt,len(a)
