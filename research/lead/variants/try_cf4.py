import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): from cf1 import *
OLD='            u64 tex = ((u64)tex_a << 32) | tex_b;\n\n'+TX; assert OLD in t
qs=[m for m in re.finditer(r'            quad\.d\[0\] = ([^;]*);\n',t) if m[0]!=TX]; print(len(qs),[m[1][:30] for m in qs])
W={}
for tx in ('bBAC','bABC','b2BAC','b(BAC)','bBCA'):
    for r in (0,1,2):
        for sub in itertools.combinations(range(len(qs)),r):
            x=t
            for q in sorted(sub,reverse=True):
                m=qs[q]; x=x[:m.start()]+'            tex = %s;\n            quad.d[0] = tex;\n'%m[1]+x[m.end():]
            x=x.replace(OLD,'            tex = ((u64)tex_a << 32) | tex_b;\n            quad.d[0] = %s;\n'%TXF[tx]).replace('    PacketQuad quad;\n','    PacketQuad quad;\n    u64 tex;\n',1)
            W[(tx,sub)]=x
            y=t
            for q in sorted(sub,reverse=True):
                m=qs[q]; y=y[:m.start()]+'            tex = %s;\n            quad.d[0] = tex;\n'%m[1]+y[m.end():]
            W[(tx,sub,'t=')]=y.replace(OLD,'            tex = ((u64)tex_a << 32) | tex_b;\n            tex = %s;\n            quad.d[0] = tex;\n'%TXF[tx]).replace('    PacketQuad quad;\n','    PacketQuad quad;\n    u64 tex;\n',1)
R=run(W); print(sorted(R,key=lambda r:(r[0],r[1]))[:4])
