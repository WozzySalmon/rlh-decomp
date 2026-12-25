import sys,random,time
from cc40 import *
seed=int(sys.argv[1]); T=float(sys.argv[2]); random.seed(seed); R=random.random; C=random.choice
def neg(c): return '!('+c+')' if not c.startswith('!(') or R()<.5 else c[2:-1]
class G:
    def __init__(s): s.lab=0; s.end=set(); s.decl=set(); s.fn=''
    def lbl(s): s.lab+=1; return f'L{s.lab}'
    def atom(s,k):
        F=s.fvar
        if k=='chase': return C([f'{F} < 0',f'!({F} >= 0)',f'({F} & 0x80000000)',f'(int){F} < 0'])
        if k=='reach': return C([f'({F} & 0x1f)',f'({F} & 0x1f) != 0',f'({F} & 0x1f)'])
        if k=='on': return f'({s.D} & 1)'
        if k=='route': return C([f'({s.D} & 0x10)',f'({s.D} & 0x10) != 0'])
        if k=='follow':
            c='actor_follow_route_to_actor(self, target)'
            x=R()
            if x<.6: return c
            if x<.8: s.decl.add('int r;'); return f'(r = {c})'
            return c+' != 0'
    def test(s,k,yes,no,tail):
        """statement: if cond k then yes else no; yes/no functions giving code; tail: is it last"""
        c=s.atom(k); x=R()
        if x<.45: return f'if ({c}) {{ {yes()} }} else {{ {no()} }}'
        if x<.9: return f'if ({neg(c)}) {{ {no()} }} else {{ {yes()} }}'
        s.decl.add('int q;'); 
        return f'q = {c}; if (q) {{ {yes()} }} else {{ {no()} }}' if R()<.5 else f'switch ({c}) {{ case 0: {no()} break; default: {yes()} break; }}'
    def leaf(s,a):
        body={'idle':['actor_start_idle(self);','creature->state = CREATURE_STATE_IDLE;','creature->target = 0;'],'mark':[f'{s.D} = ({s.D} | 0x10) & ~1u;'],'give':[f'{s.D} = 0;','creature->state = CREATURE_STATE_IDLE;'],'none':[]}[a]
        x=R(); e=''
        if x<s.ret: e=' return 0;'
        elif x<s.ret+s.go: e=' goto out;'; s.end.add('out')
        elif x<s.ret+s.go+s.br: e=' break;'; s.end.add('loop')
        if R()<s.wrap: body=['do { '+' '.join(body)+' } while (0);']
        return ' '.join(body)+e
    def shared(s,a):
        """a leaf reached from several places: copy or goto one copy"""
        if a in s.placed and R()<s.gotoshare: return f'goto {s.placed[a]};'
        if a not in s.placed and s.gotoshare>0 and R()<.8:
            l=s.lbl(); s.placed[a]=l; return f'{l}: {s.leaf(a)}'
        return s.leaf(a)
    def tree(s):
        def idle(): return s.shared('idle')
        def give(): return s.shared('give')
        def route():
            x=R()
            if x<.4:
                c=f'{s.atom("route")} && {s.atom("follow")}'; k=lambda: s.leaf('none')
                return C([f'if ({neg(c)}) {{ {s.leaf("give")} }} else {{ {k()} }}',f'if ({c}) {{ {k()} }} else {{ {s.leaf("give")} }}',f'if (!{s.atom("route")} || !{s.atom("follow")}) {{ {s.leaf("give")} }}'])
            return s.test('route',lambda: s.test('follow',lambda:s.leaf('none'),give,1),give,1)
        def on(): return s.test('on',lambda:s.leaf('mark'),route,1)
        x=R()
        if x<.45:
            c=f'{s.atom("chase")} && {s.atom("reach")}'
            y=R()
            if y<.3: return f'if ({neg(c)}) {{ {s.leaf("idle")} }} else {{ {on()} }}'
            if y<.6: return f'if ({c}) {{ {on()} }} else {{ {s.leaf("idle")} }}'
            return f'if (!({s.atom("chase")}) || !{s.atom("reach")}) {{ {s.leaf("idle")} }} else {{ {on()} }}'
        return s.test('chase',lambda:s.test('reach',on,idle,1),idle,1)
    def make(s):
        s.fvar=C(['flags','flags','info->flags','f']); s.D=FL; s.placed={}
        s.ret=C([0,0,.3,.6,1]); s.go=C([0,0,0,.3]); s.br=C([0,0,0,.3,.6]); s.wrap=C([0,0,.2]); s.gotoshare=C([0,0,.7,1])
        b=s.tree()
        pre='flags = info->flags; '
        if s.fvar=='info->flags': pre=''
        if s.fvar=='f': pre=''; s.decl.add(C(['int f = info->flags;','unsigned int f = info->flags;','long f = info->flags;','AiInfo *i2 = info; int f = i2->flags;']))
        if 'loop' in s.end or R()<.15: b='do { '+b+' } while (0);'
        d=' '.join(sorted(s.decl)); out=' out: ;' if 'out' in s.end else ''
        return f'    {{ {d} {pre}{b}{out} }}\n'
def build(): 
    g=G(); return g.make()
def text(b): return t[:k0]+b+t[j:]
from collections import Counter
seen={}; st=time.time(); best=[]; N=0
while time.time()-st<T:
    V={}
    for i in range(700):
        b=build(); V[(n,f'r{seed}_{N}')]=text(b); N+=1
    with ThreadPoolExecutor(10) as ex: hs=list(ex.map(lambda kv:cc(*kv),V.items()))
    new={}
    for k,h in hs:
        if not h.startswith('ERR') and h not in seen: seen[h]=1; new[h]=k
    with ThreadPoolExecutor(10) as ex:
        for k,s,w in ex.map(lambda k:ds(k,V[k]),new.values()): best.append((s,w,V[k]))
    best.sort(key=lambda r:r[0]); best=best[:8]
    if best and best[0][0]==0: break
print('seed',seed,N,'programs',len(seen),'distinct'); 
for s,w,x in best[:5]: print(s,w,x[k0:x.index('    return 0;\n}',k0)].strip()[:900])
open(f'w/cc43_{seed}.c','w').write(best[0][2])
