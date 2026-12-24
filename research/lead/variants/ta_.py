from oc import *
n='bolt_node_render'; t=src(n); V.clear()
def cut(a,b_,s=None):
    s=s or t; i=s.index(a); j=s.index(b_,i); return s[i:j]
G0=cut('    gs_word = &draw_gs_quad[1];','    PUSH_QUAD(gs_word - 1);')+'    PUSH_QUAD(gs_word - 1);\n'
C0=cut('        {\n            unsigned char c0;','        __asm__ volatile("mul.s $f5,%5,%7')
F0_=cut('    flags = instance->draw_flags;','    if (old_ref != ref) {')
E0=cut('    {\n        u128 *cursor;','    do { rwsky_dma_open_packet(1, 0); } while (0);')
Q='((unsigned int)draw_state_bits | instance->draw_type)'; Q2='(draw_state_bits | instance->draw_type)'
GS={'0':G0}
for i,q in enumerate((Q,Q2,'(instance->draw_type | (unsigned int)draw_state_bits)','(*(unsigned int *)&draw_state_bits | instance->draw_type)')):
    GS[f'a{i}']=f'    draw_gs_quad[1] &= ~(0x7ff << 15);\n    draw_gs_quad[1] |= ({q} & 0x7ff) << 15;\n    PUSH_QUAD(draw_gs_quad);\n'
    GS[f'b{i}']=f'    draw_gs_quad[1] = (draw_gs_quad[1] & ~(0x7ff << 15));\n    draw_gs_quad[1] = draw_gs_quad[1] | (({q} & 0x7ff) << 15);\n    PUSH_QUAD(draw_gs_quad);\n'
    GS[f'c{i}']=f'    gs_word = &draw_gs_quad[1];\n    *gs_word &= ~(0x7ff << 15);\n    *gs_word |= ({q} & 0x7ff) << 15;\n    PUSH_QUAD(draw_gs_quad);\n'
    GS[f'd{i}']=f'    {{\n        unsigned int *gs = draw_gs_quad;\n\n        gs[1] &= ~(0x7ff << 15);\n        gs[1] |= ({q} & 0x7ff) << 15;\n        PUSH_QUAD(gs);\n    }}\n'
    GS[f'e{i}']=f'    gs_word = &draw_gs_quad[1];\n    do {{ *gs_word &= ~(0x7ff << 15); }} while (0);\n    *gs_word |= ({q} & 0x7ff) << 15;\n    PUSH_QUAD(gs_word - 1);\n'
    GS[f'f{i}']=f'    gs_word = &draw_gs_quad[1];\n    {{\n        unsigned int state = {q};\n\n        *gs_word &= ~(0x7ff << 15);\n        *gs_word |= (state & 0x7ff) << 15;\n    }}\n    PUSH_QUAD(gs_word - 1);\n'
    GS[f'g{i}']=f'    gs_word = &draw_gs_quad[1];\n    {{\n        unsigned int word = *gs_word;\n\n        word &= 0xfc007fff;\n        *gs_word = word;\n        word |= ({q} & 0x7ff) << 15;\n        *gs_word = word;\n    }}\n    PUSH_QUAD(gs_word - 1);\n'
B_='((unsigned char *)instance)'
CS={'0':C0}
for i,(o) in enumerate(itertools.permutations((0x44,0x45,0x46,0x47))):
    nm_={0x44:'va',0x45:'vb',0x46:'vc',0x47:'vd'}
    CS[f'a{i}']='        k = 0.0039215689f;\n        ka = 0.0019700117f;\n'+''.join(f'        {nm_[x]} = {B_}[0x{x:x}];\n' for x in o)
    CS[f'b{i}']=''.join(f'        {nm_[x]} = {B_}[0x{x:x}];\n' for x in o)+'        k = 0.0039215689f;\n        ka = 0.0019700117f;\n'
f='instance->draw_flags'
FS={'0':F0_}
TI=['((flags & 0x10) >> 2) | ((flags & 8) >> 2) | ((flags & 0x20) >> 5)','((flags & 8) >> 2) | ((flags & 0x10) >> 2) | ((flags & 0x20) >> 5)','(((flags & 8) | (flags & 0x10)) >> 2) | ((flags & 0x20) >> 5)','((flags & 0x18) >> 2) | ((flags & 0x20) >> 5)','((flags & 0x20) >> 5) | ((flags & 8) >> 2) | ((flags & 0x10) >> 2)']
TI+=[x.replace('flags',f) for x in TI]
for i,x in enumerate(TI):
    for w in range(3):
        s=('    flags = instance->draw_flags;\n' if i<5 else '')+f'    instance->texture_index = {x};\n'
        if w==1: s='    do {\n'+s+'    } while (0);\n'
        if w==2: s+='    DEBUG_STUB();\n'
        FS[f'a{i}{w}']=s+'    shared = (char *)instance->shared_record;\n    ref = (*(int **)(shared + 0x24))[instance->texture_index];\n    old_ref = draw_dma_ref;\n'
for k,g in GS.items(): V[n,'G'+k]=t.replace(G0,g)
for k,g in CS.items(): V[n,'C'+k]=t.replace(C0,g)
for k,g in FS.items(): V[n,'F'+k]=t.replace(F0_,g)
if __name__=='__main__':
    for L in 'GCF': 
        W0={k:x for k,x in V.items() if k[1][0]==L}; hsweep(W0,4); asweep(W0,4)
