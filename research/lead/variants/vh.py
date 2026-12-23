"""vh.py: text helpers for tryv.py scripts: the inline vector helpers and the ways to splice them into a file."""
from tryv import *
COPY='''static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

'''
def bin_(name,op,tmp=False):
    if tmp: return f'''static __inline__ void {name}(RwV3d *dst, RwV3d *a, RwV3d *b)
{{
    float x = a->x {op} b->x;
    float y = a->y {op} b->y;
    float z = a->z {op} b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}}

'''
    return f'''static __inline__ void {name}(RwV3d *dst, RwV3d *a, RwV3d *b)
{{
    dst->x = a->x {op} b->x;
    dst->y = a->y {op} b->y;
    dst->z = a->z {op} b->z;
}}

'''
ADD=bin_('add_vec3','+'); SUB=bin_('sub_vec3','-'); ADDT=bin_('add_vec3','+',1); SUBT=bin_('sub_vec3','-',1)
SCALE='''static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
}

'''
SCALET='''static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    float x = k * v->x;
    float y = k * v->y;
    float z = k * v->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

'''
NEG='''static __inline__ void neg_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = -src->x;
    dst->y = -src->y;
    dst->z = -src->z;
}

'''
NEGT='''static __inline__ void neg_vec3(RwV3d *dst, RwV3d *src)
{
    float x = -src->x;
    float y = -src->y;
    float z = -src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

'''
def put(t,sig,h):
    i=t.index(sig); return t[:i]+h+t[i:]
def cut(t,a,b,new,start=0):
    i=t.index(a,start); j=t.index(b,i); return t[:i]+new+t[j:]
def arms(att,dst,row,own,ind='    ',fn='copy_vec3'):
    return f'{ind}if ({att})\n{ind}    {fn}({dst}, &((RwMatrix *)path_point_position({att}))->{row});\n{ind}else\n{ind}    {fn}({dst}, {own});\n'
SET='''static __inline__ void set_vec3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

'''

DT='''/* o = b - a, worked out in a vector of its own. */
static __inline__ void direction_to(RwV3d *o, RwV3d *a, RwV3d *b)
{
    RwV3d d;

    sub_vec3(&d, b, a);
    copy_vec3(o, &d);
}

'''
ADDSC='''/* o += v x k. */
static __inline__ void add_scaled(RwV3d *o, RwV3d *v, float k)
{
    RwV3d p;

    scale_vec3(&p, v, k);
    add_vec3(o, o, &p);
}

'''
SETSC='''/* o = v x k, worked out in a vector of its own. */
static __inline__ void set_scaled(RwV3d *o, RwV3d *v, float k)
{
    RwV3d p;

    scale_vec3(&p, v, k);
    copy_vec3(o, &p);
}

'''
DC='''/* The distance between two points, each copied first. */
static __inline__ float point_distance(RwV3d *p, RwV3d *q)
{
    RwV3d a;
    RwV3d b;

    copy_vec3(&a, p);
    copy_vec3(&b, q);
    return vec3_distance_inline(&a, &b);
}

'''
INC='''static __inline__ void inc_vec3(RwV3d *dst, RwV3d *v)
{
    dst->x += v->x;
    dst->y += v->y;
    dst->z += v->z;
}

'''

SCALEADD='''/* o = v x k + w. */
static __inline__ void scale_add(RwV3d *o, RwV3d *v, float k, RwV3d *w)
{
    RwV3d p;

    scale_vec3(&p, v, k);
    add_vec3(o, &p, w);
}

'''

FACE='''/* Sets the creature's three axes from the way it faces. */
'''
PTAL='''/* o = p + v x k. */
static __inline__ void point_along(RwV3d *o, RwV3d *p, RwV3d *v, float k)
{
    RwV3d d;

    scale_vec3(&d, v, k);
    add_vec3(o, p, &d);
}

'''
SADD2='''/* o = v x k + w, worked out in a vector of its own. */
static __inline__ void set_scale_add(RwV3d *o, RwV3d *v, float k, RwV3d *w)
{
    RwV3d r;
    RwV3d p;

    scale_vec3(&p, v, k);
    add_vec3(&r, &p, w);
    copy_vec3(o, &r);
}

'''

PADT='/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame\'s slots, the actor\'s fields). */\ntypedef struct { RwV3d v; float unused; } PaddedVec;\n\n'
def pad(c,names,a=0,z=None):
    """The locals NAMES declared as 16-byte vectors in c[a:z]."""
    z=len(c) if z is None else z; s=c[a:z]
    for x in names:
        s=re.sub(r'\bRwV3d %s;'%x,f'PaddedVec {x};',s); s=re.sub(r'&%s\b(?![\.\[])'%x,f'&{x}.v',s); s=re.sub(r'(?<![\w>.])%s\.(?=[xyz]\b)'%x,f'{x}.v.',s)
    return c[:a]+s+c[z:]
def after_includes(t,h):
    i=t.rindex('#include'); j=t.index('\n',i)+1; return t[:j]+'\n'+h+t[j:].lstrip('\n')
