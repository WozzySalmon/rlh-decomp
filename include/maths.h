/* maths.h: the game's vectors, matrices and lookup tables. */
#ifndef MATHS_H
#define MATHS_H
#include "rlh.h"

/* RenderWare's matrix: four rows of a vector and a word (verified). The
 * game's own matrix code treats it as a 4x4 of floats: matrix_identity
 * writes 1.0 into pos_w (verified). */
typedef struct Vec4f { float v[4]; } Vec4f;   /* four floats as one 16-byte block (a VU0 quad); also the
                                                   view an asm operand takes to tie all four words */

/* A 128-bit integer, Sony's name for it (eetypes.h): the R5900's quadword (lq / sq, lqc2). A local of this
 * type is a scalar that GCC first gives a register and moves to the stack only when its address is taken
 * (ADDRESSOF), so the first CSE pass can't fold a pointer to it into stack offsets, and stores through that
 * pointer stay register-based (inferred, 2026-11-20: npc_distance_at_least matches with a VU0 block of this
 * type filled through a float pointer, where a float[4] block's stores fold onto sp). */
typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct RwMatrix {
    RwV3d right; unsigned int flags;   /* +0x00; flags: RenderWare's */
    RwV3d up; unsigned int pad1;       /* +0x10 */
    RwV3d at; unsigned int pad2;       /* +0x20 */
    RwV3d pos; unsigned int pad3;      /* +0x30 */
} RwMatrix;

/* The same 64 bytes with an alignment of 8, so a copy of the whole matrix is ld/sd pairs, as the original's are
 * (verified). */
typedef struct AlignedMatrix {
    long align8[0];
    RwMatrix matrix;
} AlignedMatrix;

/* Four floats by name: RenderWare's RwV4d. Also a point in a 16-byte slot, w unused. */
typedef struct RwV4d { float x, y, z, w; } RwV4d;

/* A vector in a 16-byte slot, 4-aligned (PaddedVec, below, is the 16-aligned one). */
typedef struct PaddedV3 { RwV3d v; float pad; } PaddedV3;

/* 2048-step tables of a turn, filled at boot by trig_tables_init 0x1b7780
 * (verified: the port's scripts/r5900/README.md). */
extern float sin_table[2048] AT(0x35e740);
extern float cos_table[2048] AT(0x360748);
extern float tan_table[2048] AT(0x362750);
#define TURN_MASK 0x7ff   /* angles are table steps, 2048 to a turn (verified) */

/* Where the matrix_turn_ functions copy their input when it is also the
 * output (verified: matrix_turn_x, matrix_turn_y). */
extern RwMatrix matrix_turn_scratch AT(0x364760);

/* The square root the game takes on VU0 (vsqrt, then Q from vi22), as its
 * vector functions do, rather than the FPU's sqrt.s (verified in
 * vec3_distance 0x1e1f60 and vec3_normalize_unguarded 0x1e1ef8). */
static __inline__ float vu0_sqrt(float x)
{
    float r;
    __asm__ __volatile__(
        "mfc1 $8, %1\n\t"
        "qmtc2 $8, $vf1\n\t"
        "vsqrt Q, $vf1x\n\t"
        "vwaitq\n\t"
        "cfc2 $8, $vi22\n\t"
        "mtc1 $8, %0"
        : "=f"(r) : "f"(x) : "$8");
    return r;
}

/* The distance between the points A and B taken on VU0, written out where the game's code needs it: both points
 * are copied into T, an aligned float[8] that the caller declares among its other locals (A at T[0..2], B at
 * T[4..6], the fourth word of each half not written), through one pointer to T. Then vsub / vmul over xyz, the sum
 * by vaddy.x then vaddz.x, and the root by vsqrt, its bits through v0 into OUT (verified, 2026-11-21:
 * boss_bfg_phase1_attack, boss57_charge and creature_choose_attack match with it, and eight files that matched
 * with an inline helper still match). The asm writes v0 without naming it a clobber, which leaves v0 free for the
 * first pointer as in the original; it is safe only where nothing reads v0 across the asm, which a match proves.
 * VU0_DISTANCE_T8_V0 is the same with v0 named as clobbered, for the callers whose pointer the original keeps
 * elsewhere (verified: creature_target_valid). */
#define VU0_DISTANCE_T8_ASM(OUT, PA, PB) \
    __asm__ __volatile__( \
        "lqc2 $vf4, 0(%1)\n\t" \
        "lqc2 $vf5, 0(%2)\n\t" \
        "vsub.xyz $vf5, $vf5, $vf4\n\t" \
        "vmul.xyz $vf4, $vf5, $vf5\n\t" \
        "vaddy.x $vf4, $vf4, $vf4\n\t" \
        "vaddz.x $vf4, $vf4, $vf4\n\t" \
        "vsqrt Q, $vf4x\n\t" \
        "vwaitq\n\t" \
        "cfc2 $2, $vi22\n\t" \
        "mtc1 $2, %0" \
        : "=f"(OUT) : "r"(PA), "r"(PB))
#define VU0_DISTANCE_T8_ASM_V0(OUT, PA, PB) \
    __asm__ __volatile__( \
        "lqc2 $vf4, 0(%1)\n\t" \
        "lqc2 $vf5, 0(%2)\n\t" \
        "vsub.xyz $vf5, $vf5, $vf4\n\t" \
        "vmul.xyz $vf4, $vf5, $vf5\n\t" \
        "vaddy.x $vf4, $vf4, $vf4\n\t" \
        "vaddz.x $vf4, $vf4, $vf4\n\t" \
        "vsqrt Q, $vf4x\n\t" \
        "vwaitq\n\t" \
        "cfc2 $2, $vi22\n\t" \
        "mtc1 $2, %0" \
        : "=f"(OUT) : "r"(PA), "r"(PB) : "$2")
#define VU0_DISTANCE_T8_BODY(OUT, T, A, B, ASM) \
    { \
        float *pa_ = (T); \
        float *pb_ = (T) + 4; \
 \
        pa_[0] = (A).x; pa_[1] = (A).y; pa_[2] = (A).z; \
        pa_[4] = (B).x; pa_[5] = (B).y; pa_[6] = (B).z; \
        ASM(OUT, pa_, pb_); \
    }
#define VU0_DISTANCE_T8(OUT, T, A, B) VU0_DISTANCE_T8_BODY(OUT, T, A, B, VU0_DISTANCE_T8_ASM)
#define VU0_DISTANCE_T8_V0(OUT, T, A, B) VU0_DISTANCE_T8_BODY(OUT, T, A, B, VU0_DISTANCE_T8_ASM_V0)

/* The vector in the 16-byte block at PA made a unit vector in place on VU0 (vmul.xyz, vaddy.x, vaddz.x, vrsqrt
 * against vf0w, vmulq.xyz), written out where the game's code needs it: the caller fills the block through PA, a
 * float pointer to a frame slot, and reads it back through PA. Then the first store goes to the slot's stack offset
 * and the others through PA's register, as the original's do (verified, 2026-11-21: boss_bfg_phase1 and
 * boss58_phase_hide). */
#define VU0_NORMALIZE_AT(PA) \
    __asm__ __volatile__( \
        "lqc2 $vf5, 0(%0)\n\t" \
        "vmul.xyz $vf4, $vf5, $vf5\n\t" \
        "vaddy.x $vf4, $vf4, $vf4\n\t" \
        "vaddz.x $vf4, $vf4, $vf4\n\t" \
        "vrsqrt Q, $vf0w, $vf4x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf5, $vf5, Q\n\t" \
        "vnop\n\t" \
        "sqc2 $vf5, 0(%0)" \
        : : "r"(PA))

/* A vector from three floats in a row, such as a matrix's row (inferred: a helper of the original's, since the words copy
 * it a float at a time and reach x by the target's own offset, y and z through its address). */
static __inline__ void vec3_from_floats(RwV3d *to, float *from)
{
    to->x = from[0];
    to->y = from[1];
    to->z = from[2];
}

/* A vector as the original keeps one on the stack or in an actor: 16 bytes, the last word unused (inferred: the frames'
 * slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

/* The game's small inline vector helpers. There are two of several, since the original has both and they compile
 * differently: one works out all three parts and then stores them, the other (_each) stores each as it goes; `scale' has
 * the factor second, `times' first. */
static __inline__ void copy_vec3(RwV3d *to, RwV3d *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static __inline__ void set_vec3(RwV3d *o, float x, float y, float z)
{
    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void add_vec3(RwV3d *o, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void sub_vec3(RwV3d *o, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void neg_vec3(RwV3d *o, RwV3d *v)
{
    float x = -v->x;
    float y = -v->y;
    float z = -v->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void scale_vec3(RwV3d *o, RwV3d *v, float s)
{
    float x = v->x * s;
    float y = v->y * s;
    float z = v->z * s;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void times_vec3(RwV3d *o, RwV3d *v, float s)
{
    float x = s * v->x;
    float y = s * v->y;
    float z = s * v->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void add_vec3_each(RwV3d *o, RwV3d *a, RwV3d *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

static __inline__ void sub_vec3_each(RwV3d *o, RwV3d *a, RwV3d *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ void neg_vec3_each(RwV3d *o, RwV3d *v)
{
    o->x = -v->x;
    o->y = -v->y;
    o->z = -v->z;
}

static __inline__ void scale_vec3_each(RwV3d *o, RwV3d *v, float s)
{
    o->x = v->x * s;
    o->y = v->y * s;
    o->z = v->z * s;
}

static __inline__ void times_vec3_each(RwV3d *o, RwV3d *v, float s)
{
    o->x = s * v->x;
    o->y = s * v->y;
    o->z = s * v->z;
}

static __inline__ void inc_vec3(RwV3d *o, RwV3d *v)
{
    o->x += v->x;
    o->y += v->y;
    o->z += v->z;
}

static __inline__ float dot_vec3(RwV3d *a, RwV3d *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* The game's own inline vector helpers on VU0: the vector goes through a 16-byte scratch buffer in the helper, which
 * is VOLATILE. That the original's is (inferred; GPT-6.3 Astra's ruling, 2026-12-26) rests on this: called in place of
 * a hand-placed buffer, they kept the match in 17 of the 18 functions tried (the 18th, creature_target_valid, needs v0
 * named as clobbered too), and swarm_return, swarm_attack, swarm_launch, boss58_fire and creature_fire match for the first time; the same
 * helpers without `volatile` match in none. It shows in the words as a buffer that takes over the stack slot of an
 * earlier inline helper's vector while that vector's own stores, dead by then, are still made. So this `volatile` is
 * what was written, not a steer. Without it every caller of vec3_normalize_inline (42), vec3_length_inline (12) and
 * vec3_distance_inline (25) stops matching, also with a "memory" clobber, a real memory operand or a 128-bit buffer
 * (research/matching/volatile-ruling.md).
 * Their asm names no "memory" clobber (2026-12-23): the volatile buffer makes one unneeded, every file that matched
 * still matches without it, and camera_follow_probe keeps loads across the distance that a clobber would repeat. */
static __inline__ void vec3_normalize_inline(RwV3d *v)
{
    RwV3d buffer __attribute__((aligned(16)));
    volatile float *p = (volatile float *)&buffer;

    p[0] = v->x;
    p[1] = v->y;
    p[2] = v->z;
    VU0_NORMALIZE_AT(p);
    v->x = p[0];
    v->y = p[1];
    v->z = p[2];
}

/* The same with the other registers (vf1, vf2) and all four parts multiplied: bsp_build_from_geometry's (verified: its
 * words). Its buffer is one 16-byte word that the asm says it reads and writes, not volatile: the one caller matches
 * either way, so which the original had is open (found by GPT-6.3 Astra, 2026-12-26). */
static __inline__ void vec3_normalize_xyzw_inline(RwV3d *v)
{
    u_long128 buffer __attribute__((aligned(16)));
    float *p = (float *)&buffer;

    p[0] = v->x;
    p[1] = v->y;
    p[2] = v->z;
    __asm__ __volatile__(
        "lqc2 $vf1, 0(%1)\n\t"
        "vmul.xyzw $vf2, $vf1, $vf1\n\t"
        "vaddy.x $vf2, $vf2, $vf2\n\t"
        "vaddz.x $vf2, $vf2, $vf2\n\t"
        "vrsqrt Q, $vf0w, $vf2x\n\t"
        "vwaitq\n\t"
        "vmulq.xyzw $vf1, $vf1, Q\n\t"
        "sqc2 $vf1, 0(%1)"
        : "+m"(buffer) : "r"(p));
    v->x = p[0];
    v->y = p[1];
    v->z = p[2];
}

static __inline__ float vec3_length_inline(RwV3d *v)
{
    RwV3d buffer __attribute__((aligned(16)));
    volatile float *p = (volatile float *)&buffer;
    float r;

    p[0] = v->x;
    p[1] = v->y;
    p[2] = v->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(p));
    return r;
}

static __inline__ float vec3_distance_inline(RwV3d *a, RwV3d *b)
{
    volatile float buffer[8] __attribute__((aligned(16)));
    float r;

    buffer[0] = a->x;
    buffer[1] = a->y;
    buffer[2] = a->z;
    buffer[4] = b->x;
    buffer[5] = b->y;
    buffer[6] = b->z;
    VU0_DISTANCE_T8_ASM(r, buffer, (buffer + 4));
    return r;
}

/* The distance from a to b taken on VU0, as trigger_test 0x19e2c0 does
 * (verified): both in 16-byte blocks, vsub / vmul over xyz, the sum by
 * vaddy.x then vaddz.x, the root by vsqrt. */
static __inline__ float vu0_distance(RwV3d *a, RwV3d *b)
{
    float va[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    float r;

    va[0] = a->x; va[1] = a->y; va[2] = a->z;
    vb[0] = b->x; vb[1] = b->y; vb[2] = b->z;
    __asm__ __volatile__(
        "lqc2 $vf4, %1\n\t"
        "lqc2 $vf5, %2\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $8, $vi22\n\t"
        "mtc1 $8, %0"
        : "=f"(r) : "m"(*va), "m"(*vb) : "$8");
    return r;
}

/* The length of v taken on VU0 (lqc2, vmul.xyz, vaddy.x, vaddz.x, vsqrt), as creature_clip_travel_length does (verified). */
static __inline__ float vu0_vec3_length(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));
    float r;

    t[0] = v->x; t[1] = v->y; t[2] = v->z; t[3] = 0.0f;
    __asm__ __volatile__(
        "lqc2 $vf5, %1\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $8, $vi22\n\t"
        "mtc1 $8, %0"
        : "=f"(r) : "m"(*t) : "$8");
    return r;
}

float vec3_angle_between(RwV3d *a, RwV3d *b);   /* 0x1b72d8: radians between two unit vectors (acos of the dot; pi below -1, 0 above 1; the port's notes, verified) */
void random_cross_axes(RwV3d *dir, RwV3d *a, RwV3d *b);   /* 0x1de968: two random unit vectors perpendicular to dir and each other */
void vec3_lerp(RwV3d *out, float t, RwV3d *a, RwV3d *b);   /* 0x1b7368: out = a + (b - a) t */
void vec3_normalize_unguarded(RwV3d *v);   /* 0x1e1ef8 */
float vec3_normalize(RwV3d *v);            /* 0x1e1e70: normalizes in place on VU0 and returns the length; a zero vector becomes (0,1,0), length 0 (the port's notes: verified) */
void matrix_identity(RwMatrix *m);   /* 0x1b7888 */
void matrix_rotation_x(RwMatrix *m, int angle);   /* 0x1b88c0: sets m to a rotation about x by angle steps (2048 to a turn); inferred from menu_model_matrix_init */
void matrix_rotation_y(RwMatrix *m, int angle);   /* 0x1b8930: sets m to a rotation about y by angle steps (2048 to a turn), its position row zero (verified: item_draw_viewer negates it and the words write the four rows) */
void matrix_multiply(RwMatrix *out, RwMatrix *a, RwMatrix *b);   /* 0x1b8238 (args verified from npc_hold_item; the product's order open) */
int matrix_look_at(RwMatrix *out, RwV3d *eye, RwV3d *target, RwV3d *up);   /* returns 1 always (verified) */
void vec3_mul_matrix(RwV3d *out, RwMatrix *m, RwV3d *v);               /* 0x1b7458: v rotated by the rows and moved by the position */
void matrix_from_direction(RwMatrix *out, RwV3d *direction);           /* 0x1b7508 */
float plane_distance(RwV3d *normal, RwV3d *point, float offset);   /* 0x1b5bf0: normal . point + offset (verified) */
void vec3_mul_matrix_transposed(RwV3d *v, RwMatrix *m, RwV3d *out);   /* 0x1b78e0: out = (v . row0, v . row1, v . row2) of m, no translation (verified) */
void vec3_components_mul_matrix_transposed(float *x, float *y, float *z, RwMatrix *m);   /* 0x1b7978 */
void matrix_copy(void *to, void *from);                                /* 0x1b79f8 */
void matrix_to_4x4(RwMatrix *m, float *out) AT_FN(0x1cfcf0);   /* a RenderWare matrix as a packed 4x4, last column 0, 0, 0, 1 (no export entry; written in frame_world_position.c) */
void quat_to_matrix(RwMatrix *out, float *quat);                       /* 0x1b7a88 */
void matrix_to_quat(RwMatrix *m, float *quat);                         /* 0x1b7b70 */
void quat_slerp(float *a, float *b, float *out, float t);              /* 0x1b7e10 */
void matrix_from_axes(RwMatrix *out, RwV3d *x_axis, RwV3d *y_axis, RwV3d *z_axis);   /* 0x1b89a0 */
void matrix_turn_x(RwMatrix *out, RwMatrix *in, int angle);            /* 0x1b8a38 */
void matrix_turn_y(RwMatrix *out, RwMatrix *in, int angle);            /* 0x1b8ba0 */
void matrix_translate(RwMatrix *out, RwMatrix *in, float x, float y, float z);   /* 0x1b91a0 */
void vec3_transform_many(RwMatrix *m, float *out, float *in, unsigned int count);   /* 0x1b94e8: vectors 16 bytes apart */
RwV3d *vec3_reflect(RwV3d *out, RwV3d *v, RwV3d *n);                     /* 0x1b96e8 */
/* The next axis of three after i, a table of ints {1, 2, 0} (inferred; read by matrix_to_quat). */
extern int quat_next_axis[3] AT(0x35e730);

int segment_cross_2d(RwV3d *a0, RwV3d *a1, RwV3d *b0, RwV3d *b1, float *out);   /* 0x1b99d0: the crossing's x, y */
RwV3d *vec3_bounce_off_plane(RwV3d *out, RwV3d *normal, RwV3d *v, float k);   /* 0x1b9778 */
float vec3_distance(RwV3d *a, RwV3d *b);   /* 0x1e1f60 */
void vec_rotate_y_table(RwV3d *v, float angle);   /* 0x1e2220: rotates v about y by an angle in radians through the sin/cos tables; y becomes 0 (verified) */
void maths_tables_init(void);   /* 0x1b7860: resets VU0 and VIF0, then builds the tables (inferred) */
void maths_init_nothing(void);  /* 0x1b7880: empty (verified) */
void trig_tables_init(void);    /* 0x1b7780 */
void vu0_vif0_reset_and_load_defaults(void);   /* 0x278bf0 (inferred) */
void matrix_rotate_x(RwMatrix *out, RwMatrix *in, float angle);   /* 0x1b8e70: matrix_turn_x with the angle in radians (verified) */
void matrix_rotate_y(RwMatrix *out, RwMatrix *in, float angle);   /* 0x1b8ff8: matrix_turn_y with the angle in radians (verified) */
void matrix_scale(RwMatrix *out, RwMatrix *in, float factor);     /* 0x1b93c8: the 3x3 part scaled by factor, the rest copied (verified) */

/* The distance between two points, each copied first. */
static __inline__ float point_distance(RwV3d *p, RwV3d *q)
{
    RwV3d a;
    RwV3d b;

    copy_vec3(&a, p);
    copy_vec3(&b, q);
    return vec3_distance_inline(&a, &b);
}

/* o = a x b, in the two forms. */
static __inline__ void cross_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void cross_vec3_each(RwV3d *out, RwV3d *a, RwV3d *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* The length of a vector. */
static __inline__ float length_vec3(RwV3d *v)
{
    return vu0_sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* o = v x k, worked out in a vector of its own. */
static __inline__ void set_scaled(RwV3d *o, RwV3d *v, float k)
{
    RwV3d p;

    times_vec3_each(&p, v, k);
    copy_vec3(o, &p);
}

/* o = v turned by m: x times the right row of m plus y times its up row plus z times its at row. */
static __inline__ void rotate_vec3(RwV3d *o, RwV3d *v, RwMatrix *m)
{
    RwV3d sum2, sum1, a, b, c;

    times_vec3(&a, &m->right, v->x);
    times_vec3(&b, &m->up, v->y);
    add_vec3(&sum1, &a, &b);
    times_vec3(&c, &m->at, v->z);
    add_vec3(&sum2, &sum1, &c);
    copy_vec3(o, &sum2);
}

/* o = v turned by m, plus the position of m. */
static __inline__ void transform_vec3(RwV3d *o, RwV3d *v, RwMatrix *m)
{
    RwV3d sum3, sum2, sum1, a, b, c;

    times_vec3(&a, &m->right, v->x);
    times_vec3(&b, &m->up, v->y);
    add_vec3(&sum1, &a, &b);
    times_vec3(&c, &m->at, v->z);
    add_vec3(&sum2, &sum1, &c);
    add_vec3(&sum3, &sum2, &m->pos);
    copy_vec3(o, &sum3);
}

/* r = the rows of a through b: three turned rows and the moved position row. */
static __inline__ void compose_matrix(RwMatrix *r, RwMatrix *a, RwMatrix *b)
{
    { rotate_vec3(&r->right, &a->right, b); }
    { rotate_vec3(&r->up, &a->up, b); }
    { rotate_vec3(&r->at, &a->at, b); }
    { transform_vec3(&r->pos, &a->pos, b); }
}

typedef struct { float f; } FloatWord; /* a one-member wrapper: cc1 gives no uninitialized warning for it */

/* Makes the vector at v, 16-byte aligned, a unit one in place, on VU0. */
static __inline__ void vu0_normalize_in_place(void *v)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(v) : "memory");
}

/* The length of the vector at v, 16-byte aligned, on VU0. */
static __inline__ float vu0_length_at(RwV3d *v)
{
    float r;
    int t;

    __asm__ __volatile__(
        "lqc2 $vf5, 0(%2)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %1, $vi22\n\t"
        "mtc1 %1, %0"
        : "=f"(r), "=r"(t) : "r"(v) : "memory");
    return r;
}

/* o = 0. */
static __inline__ void zero_vec3(RwV3d *o)
{
    o->x = 0.0f;
    o->y = 0.0f;
    o->z = 0.0f;
}

/* v / k, in place. */
static __inline__ void divide_vec3(RwV3d *v, float k)
{
    v->x = v->x / k;
    v->y = v->y / k;
    v->z = v->z / k;
}

/* Whether the two points are the same. */
static __inline__ int same_vec3(RwV3d *a, RwV3d *b)
{
    return a->x == b->x && a->y == b->y && a->z == b->z;
}

/* a x b, with y as the negated determinant (the order of the original's float operations where this is used). */
static __inline__ void cross_vec3_det(RwV3d *o, RwV3d *a, RwV3d *b)
{
    o->x = a->y * b->z - b->y * a->z;
    o->y = -(a->x * b->z - b->x * a->z);
    o->z = a->x * b->y - b->x * a->y;
}

/* o = p + v x k. */
static __inline__ void point_along(RwV3d *o, RwV3d *p, RwV3d *v, float k)
{
    RwV3d d;

    times_vec3_each(&d, v, k);
    add_vec3_each(o, p, &d);
}

/* o = v x k + p: point_along with the sum the other way round. */
static __inline__ void scale_add(RwV3d *o, RwV3d *v, float k, RwV3d *p)
{
    RwV3d d;

    times_vec3_each(&d, v, k);
    add_vec3_each(o, &d, p);
}

/* o = b - a, through a vector of its own. */
static __inline__ void direction_to(RwV3d *o, RwV3d *a, RwV3d *b)
{
    RwV3d d;

    sub_vec3_each(&d, b, a);
    copy_vec3(o, &d);
}

/* |x| by a test (__builtin_fabsf is abs.s). */
static __inline__ float abs_by_test(float x)
{
    return x >= 0.0f ? x : -x;
}

#endif
