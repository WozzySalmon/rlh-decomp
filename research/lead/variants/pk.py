"""pk.py: option lists for the pieces the packet renderers share (all with include/packet.h). Each function returns [texts]."""
import itertools
from oc import ROOT,src
def push(l,h,intlo=False,tag=False,small=False,words=('w_','word'),his=('h_','hi',None),los=('l_','lo',None)):
    o=[]
    if tag: o.append(f'    PACKET_TAG({h});\n')
    for W_ in words:
        for H_ in his:
            for L_ in los+(('int',) if intlo else ()):
                d='        u128 w_;\n' if W_=='w_' else ''
                Ln='l_' if L_=='int' else L_
                if L_=='int': d+='        int l_;\n'
                if L_=='l_': d+='        u64 l_;\n'
                if H_=='h_': d+='        u64 h_;\n'
                a=([f'{Ln} = {l};'] if Ln else [])+([f'{H_} = {h};'] if H_ else [])
                for aa in ([a,a[::-1]] if len(a)==2 else [a]):
                    m=f"MAKE128({W_}, {H_ or '(u64)('+h+')'}, {Ln or ('('+l+')' if intlo else '(u64)('+l+')')});"
                    for w in range(3):
                        b=d+('\n' if d else '')+''.join('        '+x+'\n' for x in aa+[m,f'PACKET_ADD({W_});'])
                        o.append({0:'    {\n'+b+'    }\n',1:'    {\n'+b+'    }\n    DEBUG_STUB();\n',2:'    do {\n'+b+'    } while (0);\n'}[w])
    return list(dict.fromkeys(o))
def _c(s,a,b,inc=False): i=s.index(a); j=s.index(b,i)+(len(b) if inc else 0); return s[i:j]
sb=src('static_bridge'); bl=src('bolt_node_render')
BITS=_c(sb,'    {\n        u64 bits;','    do {\n        unsigned int *gs_word')
AF='    draw_alpha_flag = ((unsigned char *)instance)[0x47] != 0xff;\n'
BITS0='''    if (draw_alpha_flag | draw_state_a)
        draw_state_bits |= 0x40;
    else
        draw_state_bits &= ~0x40ULL;
'''
GS=_c(sb,'    do {\n        unsigned int *gs_word','    } while (0);\n',True)
bits=[AF+BITS,AF+BITS0,AF+BITS+'    DEBUG_STUB();\n']
gs=[GS,GS.replace('    do {\n','    {\n',1).replace('    } while (0);\n','    }\n')]
gs+=[x.replace('((unsigned int)draw_state_bits | instance->draw_type)','(instance->draw_type | (unsigned int)draw_state_bits)') for x in gs]
COL=_c(sb,'    do {\n        float x, y, z, w;','    } while (0);\n    } while (0);\n',True) if '    } while (0);\n    } while (0);\n' in sb else _c(sb,'    do {\n        float x, y, z, w;','\n    } while (0);\n',True)
SCL=_c(sb,'    do {\n        float *data','\n    } while (0);\n',True)
nb=lambda s:s.replace('    do {\n','    {\n',1)[:-len('    } while (0);\n')]+'    }\n'
na=lambda s:s.replace('do { PACKET_ADD(quad); } while (0);','PACKET_ADD(quad);')
col=[COL,nb(COL),na(COL),nb(na(COL))]+[x.replace('        DEBUG_STUB();\n','') for x in (COL,nb(COL),na(COL),nb(na(COL)))]
scl=[SCL,nb(SCL),na(SCL),nb(na(SCL))]
CLIP=_c(sb,'    if ((true_ts_clipper','    draw_word_a = 0;')
DWA=['    draw_word_a = 0;\n    if (draw_mode == 3)\n        draw_word_a = 32;\n','    {\n        int dm = draw_mode;\n\n        draw_word_a = 0;\n        if (dm == 3)\n            draw_word_a = 32;\n    }\n','    if (draw_mode == 3)\n        draw_word_a = 32;\n    else\n        draw_word_a = 0;\n','    do {\n        draw_word_a = 0;\n        if (draw_mode == 3)\n            draw_word_a = 32;\n    } while (0);\n']
LAST='((u64)draw_word_b << 32) | draw_word_a'
modeR=['    mode = instance->draw_flags & 7;\n']
TI=_c(sb,'    do {\n        flags = instance->draw_flags;','    shared = ')
tidx=[TI,nb(TI)]
SH='    shared = (char *)instance->shared_record;\n'; OT='    old_texture = draw_dma_ref;\n'; TX='    texture = (*(int **)(shared + 0x24))[instance->texture_index];\n'
tex=[SH+OT+TX,SH+TX+OT]
RL='((u64)(unsigned int)texture << 32) | 0x50000000'
ind=lambda x:''.join('    '+l+'\n' if l else '\n' for l in x.rstrip('\n').split('\n'))
def ref(**k): return ['    if (old_texture != texture) {\n'+ind(x)+'        draw_dma_ref = texture;\n    }\n' for x in push(RL,'0',**k)]
own=['    owner = **(PacketBuffer ***)((char *)instance + 0x30);\n    buffer = &owner->uses;\n']
P1L='((u64)(unsigned int)buffer[2] << 32) | 0x50000000'; P1H='((u64)(unsigned int)(*(int *)(shared + 0x20) | 0x02000000) << 32) | 0x03000000'
E0=sb[sb.index('    rwsky_dma_open_packet(1, 0);'):sb.index('/* static_node_instance')].rstrip()[:-1]
E1=E0.replace('    rwsky_dma_open_packet(1, 0);','    do { rwsky_dma_open_packet(1, 0); } while (0);')
RB='        rwsky_dma_register_buffer(buffer);'
end=[E0,E1]+[x.replace(RB,'        do { rwsky_dma_register_buffer(buffer); } while (0);') for x in (E0,E1)]
def tail():
    return [('tidx',tidx),('tex',tex),('ref',ref()),('own',own),('p1',push(P1L,P1H)),('p2',push('0xf0000000UL','0')),('end',end)]
def state(): return [('bits',bits),('gs',gs)]
def colour(): return [('fb',push('0','0x6c0103fb01000404ULL',tag=True)),('col',col),('fc',push('0','0x6c0103fc01000404ULL',tag=True)),('scl',scl)]
def modes():
    return [('mode',modeR),('fd',push('0','0x6c0303fd01000404ULL',tag=True)),('clip',[CLIP]),('dwa',DWA),('last',push('mode',LAST,intlo=True))]
DECL='''    char *shared;
    PacketBuffer *owner;
    int *buffer;
    unsigned int flags;
    int texture, old_texture;
'''
