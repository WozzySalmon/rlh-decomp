"""fast scoring for rs.py: preprocess once, run cc1plus only, compare the two cases' assembly text with what the original must have been"""
import subprocess,re,os,tempfile,difflib
R='/root/projects/rlh/rlh-decomp'; D=R+'/compilers/ee-gcc2.9-991111/lib/gcc-lib/ee/2.9-ee-991111'
E54='lw $2,8($18)|li $4,-1|la $6,journal_goals|li $5,1|slt $4,$4,$2|addu $3,$2,15|movn $3,$2,$4|andi $20,$19,0x40|sll $2,$2,1|sra $3,$3,4|addu $2,$2,1|sll $3,$3,2|sll $5,$5,$2|addu $3,$3,$6|slt $19,$23,$21|lw $2,0($3)|or $2,$2,$5|sw $2,0($3)|lw $16,112($sp)|j|lw $9,0($22)'.split('|')
E55='lw $4,8($18)|li $3,-1|la $5,journal_goals|li $6,1|slt $3,$3,$4|addu $2,$4,15|movn $2,$4,$3|andi $20,$19,0x40|sra $2,$2,4|sll $4,$4,1|sll $2,$2,2|sll $4,$6,$4|slt $19,$23,$21|addu $2,$2,$5|sw $6,journal_state_flag|lw $3,0($2)|or $3,$3,$4|sw $3,0($2)|j|lw $9,0($22)'.split('|')
def pre(text):
    with tempfile.TemporaryDirectory() as d:
        open(d+'/a.c','w').write(text)
        subprocess.run([D+'/cpp','-lang-c','-I'+R+'/include','-D__GNUC__=2','-D__GNUC_MINOR__=9','-D__mips__','-D__R5900__','-DMATCH_BUILD',d+'/a.c','-o',d+'/a.i'],check=True)
        return 'extern "C" {\n'+open(d+'/a.i').read()+'\n}\n'
def cc(itext,extra=()):
    d='/dev/shm/fs%d'%os.getpid(); os.makedirs(d,exist_ok=True); open(d+'/a.cc','w').write(itext)
    try: r=subprocess.run([D+'/cc1plus','a.cc','-O2','-G8','-quiet','-fno-exceptions','-fno-rtti',*extra,'-o','a.s'],cwd=d,capture_output=True,text=True,timeout=3)
    except subprocess.TimeoutExpired: return None
    if r.returncode: return None
    return open(d+'/a.s').read()
def lines(s):
    out=[]
    for l in s.split('\n'):
        l=l.split('#')[0].strip()
        if not l or l.startswith('.'): continue
        out.append(re.sub(r'\s+',' ',l))
    return out
def segs(L):
    """the stretches of code holding journal_goals: from the label before to the jump after (and its slot)"""
    out=[]
    for i,l in enumerate(L):
        if re.match(r'la \$\d+,journal_goals',l):
            a=i
            while a and not L[a-1].endswith(':'): a-=1
            b=i
            while b<len(L)-1 and not re.match(r'(j|b) ',L[b]) : b+=1
            out.append(['j' if re.match(r'(j|b) ',x) else x for x in L[a:b+2]])
    return out
def dist(a,b):
    t=0
    for o,i1,i2,j1,j2 in difflib.SequenceMatcher(None,a,b,False).get_opcodes():
        if o!='equal': t+=max(i2-i1,j2-j1)
    return t
def score_s(s):
    if s is None: return 9999
    g=segs(lines(s))
    g=[[x for x in y if not x.endswith(':')] for y in g]
    if len(g)!=2: return 900+abs(len(g)-2)
    return min(dist(g[0],E55)+dist(g[1],E54),dist(g[0],E54)+dist(g[1],E55))
def cc1(itext,cxx=False):
    """the compiler's text for a preprocessed file, as C (strip(pre(text))) or as C++ (pre(text))"""
    d='/dev/shm/su%d'%os.getpid(); os.makedirs(d,exist_ok=True); f='a.cc' if cxx else 'a.i'; open(d+'/'+f,'w').write(itext)
    try: r=subprocess.run([D+('/cc1plus' if cxx else '/cc1'),f,'-O2','-G8','-quiet',*(['-fno-exceptions','-fno-rtti'] if cxx else []),'-o','a.s'],cwd=d,capture_output=True,timeout=4)
    except subprocess.TimeoutExpired: return None
    return open(d+'/a.s').read() if r.returncode==0 else None
SN=R+'/compilers/ee-gcc2.9-991111b/lib/gcc-lib/ee/2.9-ee-991111'; WB=R+'/compilers/wibo'
def cc1(itext,cxx=False,extra=()):
    """the game's compiler (SN) under wibo: its text for a preprocessed file, as C (strip(pre(text))) or as C++ (pre(text))"""
    d='/dev/shm/su%d'%os.getpid(); os.makedirs(d,exist_ok=True); f='a.cc' if cxx else 'a.i'; open(d+'/'+f,'w').write(itext)
    try: r=subprocess.run([WB,SN+('/cc1plus.exe' if cxx else '/cc1.exe'),f,'-O2','-G8','-quiet',*(['-fno-exceptions','-fno-rtti'] if cxx else []),*extra,'-o','a.s'],cwd=d,capture_output=True,timeout=6)
    except subprocess.TimeoutExpired: return None
    return open(d+'/a.s').read() if r.returncode==0 else None
def cc(itext,extra=()): return cc1(itext,True,extra)
strip=lambda i:i[len('extern "C" {\n'):-3]
norm=lambda s:[re.sub(r'\$L\w+','L',l) for l in lines(s)]
if __name__=='__main__':
    import time
    p=pre(open('SR.c').read()); t=time.time(); s=cc(p); print('cc1plus',time.time()-t); L=lines(s); print([len(x) for x in segs(L)]); print(score_s(s))
    for x in segs(L): print(x)
