/* The float test's kernel: the EE FPU and VU0 operations the game uses, on
 * edge-case and random operands, results written as raw bit patterns.
 *
 * It runs unchanged on a real PS2 (main.c) and in the R5900 interpreter
 * (compare.py), so it must stay pure: no system calls, no library calls,
 * no globals, nothing but its two buffers. Each operation is one inline
 * asm block, so the instructions are exactly the ones named.
 *
 * kernel(out, in) writes the results to out and, when in is not null, the
 * operands to in (only the interpreter asks for them); it returns the
 * number of words written to out. The layout: a header (magic, version,
 * section count), then per section its tag, its case count, the words per
 * case of results and of operands, then the results. */

typedef unsigned int u32;

#define VERSION 1
#define N_EDGE 40
#define N_RANDOM 4096        /* random cases per FPU operation */
#define N_VEC 1024           /* random cases per VU0 operation */

/* Bit patterns at the edges of the PS2's float rules: zeros, denormals,
 * the normal minimum, ones and their neighbours, the largest exponent
 * (an ordinary number on the PS2, infinity or NaN in IEEE), powers of two
 * around the rounding place, and integers at the conversion limits. */
static u32 edge(int k)
{
    static const u32 table[N_EDGE] = {
        0x00000000, 0x80000000, 0x00000001, 0x007FFFFF,
        0x00800000, 0x00800001, 0x00FFFFFF, 0x01000000,
        0x3F800000, 0xBF800000, 0x3F800001, 0x3F7FFFFF,
        0x3FFFFFFF, 0x40000000, 0x3F000000, 0x3EAAAAAB,
        0x40490FDB, 0x33800000, 0x34000000, 0x33FFFFFF,
        0x4B000000, 0x4B000001, 0x4B7FFFFF, 0x4B800000,
        0x4EFFFFFF, 0x4F000000, 0xCF000000, 0xCF000001,
        0x7F7FFFFF, 0xFF7FFFFF, 0x7F800000, 0xFF800000,
        0x7FC00000, 0x7FFFFFFF, 0xFFFFFFFF, 0x7F000000,
        0x7EFFFFFF, 0x5F800000, 0x1F800000, 0x20000000,
    };
    return table[k];
}

static u32 next(u32 *s)
{
    u32 x = *s;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *s = x;
    return x;
}

/* A random operand: a quarter edges (random sign), a quarter any bits, the
 * rest ordinary numbers with exponents within 2^±24 of 1. */
static u32 operand(u32 *s)
{
    u32 r = next(s), m = next(s);
    switch (r & 3) {
    case 0:
        return edge((r >> 2) % N_EDGE) ^ (m & 0x80000000);
    case 1:
        return m;
    default:
        return (m & 0x807FFFFF) | ((103 + (r >> 2) % 49) << 23);
    }
}

/* b near a in exponent (0 to 26 below it), so an add's alignment and guard
 * bit are exercised. */
static u32 near(u32 *s, u32 a)
{
    u32 r = next(s), m = next(s);
    int e = (int)((a >> 23) & 0xFF) - (int)(r % 27);
    if (e < 1)
        e = 1;
    return (m & 0x807FFFFF) | ((u32)e << 23);
}

#define FPU2(name, insn) \
    static u32 name(u32 a, u32 b) \
    { \
        u32 r; \
        __asm__ __volatile__("mtc1 %1, $f0\n\tmtc1 %2, $f1\n\tnop\n\t" insn " $f2, $f0, $f1\n\tnop\n\tmfc1 %0, $f2" \
                             : "=r"(r) : "r"(a), "r"(b) : "$f0", "$f1", "$f2"); \
        return r; \
    }
FPU2(fpu_add, "add.s")
FPU2(fpu_sub, "sub.s")
FPU2(fpu_mul, "mul.s")
FPU2(fpu_div, "div.s")

#define FPU1(name, insn) \
    static u32 name(u32 a) \
    { \
        u32 r; \
        __asm__ __volatile__("mtc1 %1, $f0\n\tnop\n\t" insn " $f2, $f0\n\tnop\n\tmfc1 %0, $f2" \
                             : "=r"(r) : "r"(a) : "$f0", "$f2"); \
        return r; \
    }
FPU1(fpu_sqrt, "sqrt.s")
FPU1(fpu_abs, "abs.s")
FPU1(fpu_neg, "neg.s")
FPU1(fpu_cvt_w_s, "cvt.w.s")
FPU1(fpu_cvt_s_w, "cvt.s.w")

#define FPUC(name, insn) \
    static u32 name(u32 a, u32 b) \
    { \
        u32 r; \
        __asm__ __volatile__("mtc1 %1, $f0\n\tmtc1 %2, $f1\n\tnop\n\tli %0, 0\n\t" insn " $f0, $f1\n\tnop\n\t" \
                             "bc1f 1f\n\tnop\n\tli %0, 1\n1:" \
                             : "=&r"(r) : "r"(a), "r"(b) : "$f0", "$f1"); \
        return r; \
    }
FPUC(fpu_lt, "c.lt.s")
FPUC(fpu_le, "c.le.s")
FPUC(fpu_eq, "c.eq.s")

/* The VU0 cases: vectors in 16-byte blocks; a, b, c, d in, r out (and Q
 * in r[3] where the case reads it). */
typedef struct { u32 w[4]; } __attribute__((aligned(16))) Vec;

static void vu_add(Vec *r, Vec *a, Vec *b, Vec *c, Vec *d)
{
    __asm__ __volatile__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyzw $vf3, $vf1, $vf2\n\tvnop\n\tsqc2 $vf3, %0"
                         : "=m"(*r) : "m"(*a), "m"(*b));
}
static void vu_sub(Vec *r, Vec *a, Vec *b, Vec *c, Vec *d)
{
    __asm__ __volatile__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyzw $vf3, $vf1, $vf2\n\tvnop\n\tsqc2 $vf3, %0"
                         : "=m"(*r) : "m"(*a), "m"(*b));
}
static void vu_mul(Vec *r, Vec *a, Vec *b, Vec *c, Vec *d)
{
    __asm__ __volatile__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvmul.xyzw $vf3, $vf1, $vf2\n\tvnop\n\tsqc2 $vf3, %0"
                         : "=m"(*r) : "m"(*a), "m"(*b));
}
/* The matrix-times-vector pattern: ACC = a * v.x, ACC += b * v.y, r = ACC + c * v.z. */
static void vu_transform(Vec *r, Vec *a, Vec *b, Vec *c, Vec *v)
{
    __asm__ __volatile__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tlqc2 $vf3, %3\n\tlqc2 $vf4, %4\n\t"
                         "vmulax.xyzw $ACC, $vf1, $vf4x\n\t"
                         "vmadday.xyzw $ACC, $vf2, $vf4y\n\t"
                         "vmaddz.xyzw $vf5, $vf3, $vf4z\n\tvnop\n\tsqc2 $vf5, %0"
                         : "=m"(*r) : "m"(*a), "m"(*b), "m"(*c), "m"(*v));
}
/* The length pattern (maths.h vu0_vec3_length): the squares, their sum,
 * its root by vsqrt; r = the summed vector, with Q in w. */
static void vu_length(Vec *r, Vec *a, Vec *b, Vec *c, Vec *d)
{
    __asm__ __volatile__("lqc2 $vf5, %1\n\t"
                         "vmul.xyz $vf4, $vf5, $vf5\n\t"
                         "vaddy.x $vf4, $vf4, $vf4\n\t"
                         "vaddz.x $vf4, $vf4, $vf4\n\t"
                         "vsqrt $Q, $vf4x\n\tvwaitq\n\t"
                         "sqc2 $vf4, %0\n\t"
                         "cfc2 $8, $vi22\n\tsw $8, 12+%0"
                         : "+m"(*r) : "m"(*a) : "$8");
}
/* The normalize pattern (camera_actor.h camera_vu0_normalize): vrsqrt of
 * the summed squares, the vector times Q. */
static void vu_normalize(Vec *r, Vec *a, Vec *b, Vec *c, Vec *d)
{
    __asm__ __volatile__("lqc2 $vf5, %1\n\t"
                         "vmul.xyz $vf4, $vf5, $vf5\n\t"
                         "vaddy.x $vf4, $vf4, $vf4\n\t"
                         "vaddz.x $vf4, $vf4, $vf4\n\t"
                         "vrsqrt $Q, $vf0w, $vf4x\n\tvwaitq\n\t"
                         "vmulq.xyz $vf5, $vf5, $Q\n\tvnop\n\t"
                         "sqc2 $vf5, %0\n\t"
                         "cfc2 $8, $vi22\n\tsw $8, 12+%0"
                         : "+m"(*r) : "m"(*a) : "$8");
}
/* Q = a.x / b.y (vdiv), a.x / sqrt(b.y) (vrsqrt), sqrt(b.y) (vsqrt): r.x. */
static void vu_div(Vec *r, Vec *a, Vec *b, Vec *c, Vec *d)
{
    __asm__ __volatile__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvdiv $Q, $vf1x, $vf2y\n\tvwaitq\n\t"
                         "cfc2 $8, $vi22\n\tsw $8, %0"
                         : "+m"(*r) : "m"(*a), "m"(*b) : "$8");
}
static void vu_rsqrt(Vec *r, Vec *a, Vec *b, Vec *c, Vec *d)
{
    __asm__ __volatile__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvrsqrt $Q, $vf1x, $vf2y\n\tvwaitq\n\t"
                         "cfc2 $8, $vi22\n\tsw $8, %0"
                         : "+m"(*r) : "m"(*a), "m"(*b) : "$8");
}
static void vu_sqrt(Vec *r, Vec *a, Vec *b, Vec *c, Vec *d)
{
    __asm__ __volatile__("lqc2 $vf2, %1\n\tvsqrt $Q, $vf2y\n\tvwaitq\n\t"
                         "cfc2 $8, $vi22\n\tsw $8, %0"
                         : "+m"(*r) : "m"(*b) : "$8");
}
static void vu_itof0(Vec *r, Vec *a, Vec *b, Vec *c, Vec *d)
{
    __asm__ __volatile__("lqc2 $vf1, %1\n\tvitof0.xyzw $vf3, $vf1\n\tvnop\n\tsqc2 $vf3, %0"
                         : "=m"(*r) : "m"(*a));
}
static void vu_ftoi0(Vec *r, Vec *a, Vec *b, Vec *c, Vec *d)
{
    __asm__ __volatile__("lqc2 $vf1, %1\n\tvftoi0.xyzw $vf3, $vf1\n\tvnop\n\tsqc2 $vf3, %0"
                         : "=m"(*r) : "m"(*a));
}

#define TAG(a, b, c, d) ((u32)(a) | (u32)(b) << 8 | (u32)(c) << 16 | (u32)(d) << 24)

/* A section's header; returns where its results start. */
static u32 *section(u32 **p, u32 *count, u32 tag, u32 n, u32 rwords, u32 iwords)
{
    u32 *q = *p;
    q[0] = tag;
    q[1] = n;
    q[2] = rwords;
    q[3] = iwords;
    *p = q + 4 + n * rwords;
    (*count)++;
    return q + 4;
}

typedef u32 (*Fn2)(u32, u32);
typedef u32 (*Fn1)(u32);
typedef void (*FnV)(Vec *, Vec *, Vec *, Vec *, Vec *);

int kernel(u32 *out, u32 *in)
{
    static const u32 tag2[] = { TAG('a','d','d','s'), TAG('s','u','b','s'), TAG('m','u','l','s'), TAG('d','i','v','s'),
                                TAG('c','l','t','s'), TAG('c','l','e','s'), TAG('c','e','q','s') };
    static const Fn2 fn2[] = { fpu_add, fpu_sub, fpu_mul, fpu_div, fpu_lt, fpu_le, fpu_eq };
    static const u32 tag1[] = { TAG('s','q','r','t'), TAG('a','b','s','s'), TAG('n','e','g','s'), TAG('c','v','w','s'),
                                TAG('c','v','s','w') };
    static const Fn1 fn1[] = { fpu_sqrt, fpu_abs, fpu_neg, fpu_cvt_w_s, fpu_cvt_s_w };
    static const u32 tagv[] = { TAG('v','a','d','d'), TAG('v','s','u','b'), TAG('v','m','u','l'), TAG('v','x','f','m'),
                                TAG('v','l','e','n'), TAG('v','n','r','m'), TAG('v','d','i','v'), TAG('v','r','s','q'),
                                TAG('v','s','q','r'), TAG('v','i','t','f'), TAG('v','f','t','i') };
    static const FnV fnv[] = { vu_add, vu_sub, vu_mul, vu_transform, vu_length, vu_normalize, vu_div, vu_rsqrt,
                               vu_sqrt, vu_itof0, vu_ftoi0 };
    u32 *p = out + 3, *ip = in, count = 0, seed, i, j, k, n;
    Vec a, b, c, d, r;

    out[0] = TAG('R','L','H','F');
    out[1] = VERSION;

    /* The FPU's two-operand operations: every pair of edges, then random
     * pairs, every other one near in exponent. */
    for (k = 0; k < sizeof fn2 / sizeof fn2[0]; k++) {
        u32 *res;
        n = N_EDGE * N_EDGE + N_RANDOM;
        res = section(&p, &count, tag2[k], n, 1, 2);
        seed = 0x2545F491u + k;
        for (i = 0; i < n; i++) {
            u32 x, y;
            if (i < N_EDGE * N_EDGE) {
                x = edge(i / N_EDGE);
                y = edge(i % N_EDGE);
            } else {
                x = operand(&seed);
                y = (i & 1) ? near(&seed, x) ^ (next(&seed) & 0x80000000) : operand(&seed);
            }
            res[i] = fn2[k](x, y);
            if (ip) {
                *ip++ = x;
                *ip++ = y;
            }
        }
    }

    /* The one-operand ones: every edge, then random operands (integers for
     * cvt.s.w are any bits, so they cover the whole range). */
    for (k = 0; k < sizeof fn1 / sizeof fn1[0]; k++) {
        u32 *res;
        n = N_EDGE + N_RANDOM;
        res = section(&p, &count, tag1[k], n, 1, 1);
        seed = 0x9E3779B9u + k;
        for (i = 0; i < n; i++) {
            u32 x = i < N_EDGE ? edge(i) : operand(&seed);
            res[i] = fn1[k](x);
            if (ip)
                *ip++ = x;
        }
    }

    /* VU0: random lanes; the first cases give each lane an edge. */
    for (k = 0; k < sizeof fnv / sizeof fnv[0]; k++) {
        u32 *res;
        n = N_VEC;
        res = section(&p, &count, tagv[k], n, 4, 16);
        seed = 0x6C8E9CF5u + k;
        for (i = 0; i < n; i++) {
            for (j = 0; j < 4; j++) {
                if (i < N_EDGE) {
                    a.w[j] = edge(i);
                    b.w[j] = edge((i + 7 * j + 1) % N_EDGE);
                } else {
                    a.w[j] = operand(&seed);
                    b.w[j] = (i & 1) ? near(&seed, a.w[j]) : operand(&seed);
                }
                c.w[j] = operand(&seed);
                d.w[j] = operand(&seed);
                r.w[j] = 0;
            }
            fnv[k](&r, &a, &b, &c, &d);
            for (j = 0; j < 4; j++) {
                res[4 * i + j] = r.w[j];
                if (ip) {
                    ip[j] = a.w[j];
                    ip[4 + j] = b.w[j];
                    ip[8 + j] = c.w[j];
                    ip[12 + j] = d.w[j];
                }
            }
            if (ip)
                ip += 16;
        }
    }

    /* VU0's random register R: vrinit from a seed's bits, then 64 steps of
     * vrnext, for several seeds. */
    {
        u32 *res;
        n = 64;
        res = section(&p, &count, TAG('v','r','n','d'), n, 64, 1);
        seed = 0x1234567u;
        for (i = 0; i < n; i++) {
            Vec s;
            for (j = 0; j < 4; j++)
                s.w[j] = next(&seed);
            __asm__ __volatile__("lqc2 $vf1, %0\n\tvrinit $R, $vf1x" : : "m"(s));
            for (j = 0; j < 64; j++) {
                __asm__ __volatile__("vrnext.x $vf2, $R\n\tvnop\n\tsqc2 $vf2, %0" : "=m"(r));
                res[64 * i + j] = r.w[0];
            }
            if (ip)
                *ip++ = s.w[0];
        }
    }

    out[2] = count;
    return (int)(p - out);
}
