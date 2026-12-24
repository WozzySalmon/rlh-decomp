from vh import *
from itertools import product
V16='/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame\'s slots, the actor\'s fields). */\ntypedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;\n\n'
VO='''/* A vector by value: a copy of one. */
static __inline__ PaddedVec vec_of(RwV3d *v)
{
    PaddedVec r;

    copy_vec3(&r.v, v);
    return r;
}

'''
def ind(s,n=4): return ''.join(' '*n+l+'\n' if l else '\n' for l in s.rstrip('\n').split('\n'))
