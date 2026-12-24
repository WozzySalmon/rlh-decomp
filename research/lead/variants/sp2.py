from sp1 import *
B=HEAD+LIB+F
i=B.index("/* A voice's flag words read as single-bit"); j=B.index('/* x between lowest and highest'); 
B=B[:i]+'''/* One bit of the voice's flag words, which the original loads as the 8-byte words they sit in: bits_84's (the high half of
 * the word at +0x80) and bits_88's. */
#define BIT_84(v, n) ((int)(*(unsigned long long *)&(v)->bits_80 >> (32 + (n))) & 1)
#define BIT_88(v, n) ((int)(*(unsigned long long *)&(v)->bits_88 >> (n)) & 1)
#define CURVE(v) ((int)(*(unsigned long long *)&(v)->bits_80 >> 60) & 3)   /* bits 28-29: how it falls off */

'''+B[j:]
B=rep(B,('BITS(v)->positional == 1','BIT_84(v, 25) == 1'),('BITS(v)->own_range','BIT_84(v, 30)'),('(float)BITS(v)->range','(float)(unsigned char)(v->bits_88 >> 24)'),('BITS(v)->curve','CURVE(v)'),('BITS(v)->directional','BIT_88(v, 8)'),('BITS(v)->panned','(v->bits_88 & 1)'),('BITS(v)->surround','BIT_88(v, 3)'))
if __name__=='__main__': put(N,B,'b')
