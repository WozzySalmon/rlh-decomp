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
