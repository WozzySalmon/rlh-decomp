"""helpers.py: each small vector helper once, in maths.h. A file's own copies go when its code stays the same without them."""
sys=__import__('sys'); sys.path.insert(0,__import__('os').path.dirname(__import__('os').path.abspath(__file__)))
from tv import *
from tv import _D,_SN
import glob,json,collections
FN=re.compile(r'((?:/\*(?:(?!\*/).)*\*/[ \t]*\n)?)static __inline__ ([\w \*]+?)(\w+)\(([^)]*)\)\s*\{(.*?)\n?\}[ \t]*\n(\n?)',re.S)
nc=lambda t:re.sub(r'/\*.*?\*/',' ',t,flags=re.S)
def norm(ret,par,body):
    ps=[p.strip() for p in par.split(',')]; names=[re.findall(r'\w+',p)[-1] for p in ps]; types=[re.sub(r'\s+','',re.sub(r'\w+$','',p)) for p in ps]
    b=nc(body)
    # float a = .., b = ..;  ->  one declaration each
    b=re.sub(r'float ([^;]*?);',lambda m:''.join(f'float {x.strip()};' for x in re.split(r',(?![^()]*\))',m[1])),b)
    loc=re.findall(r'\bfloat (\w+)\b',b)
    # float x; ... x = v;   (declared first, set after) -> float x = v;
    for v in loc:
        if re.search(r'float '+v+r';',b): b=re.sub(r'float '+v+r';','',b,count=1); b=re.sub(r'(?<![\w.>])'+v+r' = ','float '+v+' = ',b,count=1)
    for i,p in enumerate(names): b=re.sub(r'(?<![\w.>])'+p+r'\b(?!\s*:)',f'P{i}',b)
    for i,v in enumerate(dict.fromkeys(loc)): b=re.sub(r'(?<![\w.>])'+v+r'\b',f'L{i}',b)
    return re.sub(r'\s+','',ret),','.join(types),re.sub(r'\s+','',b)
C=[ # canonical: (name, params, body lines, comment)
('copy_vec3','RwV3d *to, RwV3d *from','to->x = from->x;|to->y = from->y;|to->z = from->z;'),
('set_vec3','RwV3d *o, float x, float y, float z','o->x = x;|o->y = y;|o->z = z;'),
('add_vec3','RwV3d *o, RwV3d *a, RwV3d *b','float x = a->x + b->x;|float y = a->y + b->y;|float z = a->z + b->z;||o->x = x;|o->y = y;|o->z = z;'),
('sub_vec3','RwV3d *o, RwV3d *a, RwV3d *b','float x = a->x - b->x;|float y = a->y - b->y;|float z = a->z - b->z;||o->x = x;|o->y = y;|o->z = z;'),
('neg_vec3','RwV3d *o, RwV3d *v','float x = -v->x;|float y = -v->y;|float z = -v->z;||o->x = x;|o->y = y;|o->z = z;'),
('scale_vec3','RwV3d *o, RwV3d *v, float s','float x = v->x * s;|float y = v->y * s;|float z = v->z * s;||o->x = x;|o->y = y;|o->z = z;'),
('times_vec3','RwV3d *o, RwV3d *v, float s','float x = s * v->x;|float y = s * v->y;|float z = s * v->z;||o->x = x;|o->y = y;|o->z = z;'),
('add_vec3_each','RwV3d *o, RwV3d *a, RwV3d *b','o->x = a->x + b->x;|o->y = a->y + b->y;|o->z = a->z + b->z;'),
('sub_vec3_each','RwV3d *o, RwV3d *a, RwV3d *b','o->x = a->x - b->x;|o->y = a->y - b->y;|o->z = a->z - b->z;'),
('neg_vec3_each','RwV3d *o, RwV3d *v','o->x = -v->x;|o->y = -v->y;|o->z = -v->z;'),
('scale_vec3_each','RwV3d *o, RwV3d *v, float s','o->x = v->x * s;|o->y = v->y * s;|o->z = v->z * s;'),
('times_vec3_each','RwV3d *o, RwV3d *v, float s','o->x = s * v->x;|o->y = s * v->y;|o->z = s * v->z;'),
('inc_vec3','RwV3d *o, RwV3d *v','o->x += v->x;|o->y += v->y;|o->z += v->z;'),
('dot_vec3','RwV3d *a, RwV3d *b','return a->x * b->x + a->y * b->y + a->z * b->z;'),
]
KEY={norm('float' if n=='dot_vec3' else 'void',p,b.replace('|','\n')):n for n,p,b in C}; NAMES={n for n,_,_ in C}
def header():
    o=['/* The game\'s small inline vector helpers. There are two of several, since the original has both and they compile',' * differently: one works out all three parts and then stores them, the other (_each) stores each as it goes; `scale\' has',' * the factor second, `times\' first. */']
    for n,p,b in C: o.append(f'static __inline__ {"float" if n=="dot_vec3" else "void"} {n}({p})\n{{\n'+'\n'.join('    '+l if l else '' for l in b.split('|'))+'\n}\n')
    return '\n'.join(o)+'\n'
if __name__=='__main__':
    cnt=collections.Counter(); names=collections.defaultdict(collections.Counter); other=collections.Counter()
    for f in sorted(glob.glob(ROOT+'/src/*.c')+glob.glob(ROOT+'/include/*.h')):
        for m in FN.finditer(open(f).read()):
            k=norm(m[2],m[4],m[5])
            if k in KEY: cnt[KEY[k]]+=1; names[KEY[k]][m[3]]+=1
            elif 'RwV3d*' in k[1] and len(k[2])<130: other[k]+=1
    print(sum(cnt.values()),cnt); print(other.most_common(14))
