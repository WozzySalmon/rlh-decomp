/* emitter_spawn, a closer start than src/ (2026-12-24, built as C++; src/ is 666 words off). Its definition flags are read as
 * bit-fields (their loads then wait for the stores before them), the random numbers and the VU0 values come from inline
 * helpers. Left, about 15 instructions: the step argument's copy comes later in the original, the order of the sphere's
 * second and third coordinate, and the branch before the place's fraction is stored.
 * 175 words off, the same count of instructions. Not replay-checked. */
#define BUILT_AS_CXX
#include "effect.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x410014, float particle_live);
OWN(0x410024, int particle_velocity_swap);

/* An effect instance's flag word as this function reads it: bits of the 8-byte word at +0x68 (verified: ld and a mask). */
typedef struct {
    char unknown_00[0x68];
    int section;
    unsigned int generation : 16;
    unsigned int in_frame : 1;   /* EFFECT_IN_FRAME */
    unsigned int rest : 15;
} __attribute__((aligned(8))) EffectBits;

/* A whole number from 0 up to n - 1. */
static __inline__ int random_below(int n)
{
    particle_random_seed = particle_random_seed * 0x75bcd15 + 0x3ade68b1;
    return n * (particle_random_seed & 0xffff) / 65536;
}

/* A random share in [0, 1) of a, on VU0: its R register holds a value in [1, 2). */
static __inline__ float random_share(float a)
{
    float v[4] __attribute__((aligned(16)));
    volatile float *p = v;

    p[0] = a;
    __asm__ __volatile__(
        "lqc2 $vf1, 0(%0)\n\t"
        "vrnext.x $vf2, R\n\t"
        "vsubw.x $vf2, $vf2, $vf0\n\t"
        "vmulx.x $vf3, $vf1, $vf2\n\t"
        "sqc2 $vf3, 0(%0)"
        : : "r"(p));
    return p[0];
}

/* A random value from a up to b, on VU0. */
static __inline__ float random_between(float a, float b)
{
    float v[4] __attribute__((aligned(16)));
    volatile float *p = v;

    p[0] = b;
    p[1] = a;
    __asm__ __volatile__(
        "lqc2 $vf1, 0(%0)\n\t"
        "vrnext.x $vf2, R\n\t"
        "vsubw.x $vf2, $vf2, $vf0\n\t"
        "vsuby.x $vf1, $vf1, $vf1\n\t"
        "vmulx.x $vf3, $vf1, $vf2\n\t"
        "vaddy.x $vf3, $vf3, $vf1\n\t"
        "sqc2 $vf3, 0(%0)"
        : : "r"(p));
    return p[0];
}

/* A particle definition's flag word, read as single-bit fields (inferred: only then do its loads wait for the stores before them). */
typedef struct {
    char unknown_00[0x54];
    unsigned int unknown_bits : 5;
    unsigned int frame_start : 2;   /* 0x60: 2 starts the flipbook at a random frame */
    unsigned int spin_either : 1;   /* 0x80 */
    unsigned int flip_u : 1;        /* 0x100 */
    unsigned int flip_v : 1;        /* 0x200 */
    unsigned int rest : 22;
} ParticleDefBits;
typedef struct {
    char unknown_00[0xa8];
    unsigned int on_sphere : 1;     /* bit 0: particles start on a sphere rather than in the box */
    unsigned int rest : 31;
} EmitterDefBits;
#define DEF_BITS(p) ((ParticleDefBits *)(p)->def)

/* The sine and cosine of a table angle. */
#define SINE(a) particle_sin_table[(a) & 0x7ff]
#define COSINE(a) particle_sin_table[((a) + 512) & 0x7ff]

static __inline__ void set_vec4(float *v, float x, float y, float z, float w)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

static __inline__ void copy_vec4(float *dst, float *src)
{
    int n = 4;

    while (n--)
        *dst++ = *src++;
}

void emitter_spawn(EmitterRun *run, float step, EffectInstance *instance)
{
    float mat[4][4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float place[4] __attribute__((aligned(16)));
    EmitterDef *def;
    float curve_t;
    float sample;
    float sample_step;
    float sum;
    float due;
    float each;
    float step_each;
    float curve_step;
    float fraction;
    float age;
    int count;
    int i;

    delta[3] = delta[2] = delta[1] = delta[0] = 0.0f;
    if (run->timer_a <= 0.0f) {
        run->timer_a = 0.0f;
        return;
    }
    def = run->def;
    curve_t = 1.0f - run->timer_a / run->timer_b;
    sample = curve_t;
    sample_step = step * 0.1f / run->timer_b;
    sum = 0.0f;
    for (i = 0; i < 10; i++) {
        sum += curve_range(&def->rate, sample);
        sample += sample_step;
    }
    sum *= 0.1f;
    due = *(float *)&run->zero + step * sum;
    count = (int)due;
    *(float *)&run->zero = due - (float)count;
    __asm__ __volatile__(
        "vmr32.xyzw $vf1, $vf0\n\t"
        "vmr32.xyzw $vf2, $vf1\n\t"
        "vmr32.xyzw $vf3, $vf2\n\t"
        "sqc2 $vf3, 0(%0)\n\t"
        "sqc2 $vf2, 16(%0)\n\t"
        "sqc2 $vf1, 32(%0)\n\t"
        "sqc2 $vf0, 48(%0)"
        : : "r"(mat) : "memory");
    copy_vec4(mat[3], def->offset);
    mat[3][3] = 1.0f;
    each = 1.0f / (float)count;
    if (!((EffectBits *)instance)->in_frame) {
        mat[1][1] = instance->scale;
        mat[2][2] = instance->scale;
        mat[0][0] = instance->scale;
        __asm__ __volatile__(
            "lqc2 $vf1, 0(%1)\n\t"
            "lqc2 $vf2, 16(%1)\n\t"
            "lqc2 $vf3, 32(%1)\n\t"
            "lqc2 $vf4, 48(%1)\n\t"
            "lqc2 $vf5, 0(%0)\n\t"
            "lqc2 $vf6, 16(%0)\n\t"
            "lqc2 $vf7, 32(%0)\n\t"
            "lqc2 $vf8, 48(%0)\n\t"
            "vmulax.xyzw ACC, $vf1, $vf5x\n\t"
            "vmadday.xyzw ACC, $vf2, $vf5y\n\t"
            "vmaddaz.xyzw ACC, $vf3, $vf5z\n\t"
            "vmaddw.xyzw $vf9, $vf4, $vf5w\n\t"
            "vmulax.xyzw ACC, $vf1, $vf6x\n\t"
            "vmadday.xyzw ACC, $vf2, $vf6y\n\t"
            "vmaddaz.xyzw ACC, $vf3, $vf6z\n\t"
            "vmaddw.xyzw $vf10, $vf4, $vf6w\n\t"
            "vmulax.xyzw ACC, $vf1, $vf7x\n\t"
            "vmadday.xyzw ACC, $vf2, $vf7y\n\t"
            "vmaddaz.xyzw ACC, $vf3, $vf7z\n\t"
            "vmaddw.xyzw $vf11, $vf4, $vf7w\n\t"
            "vmulax.xyzw ACC, $vf1, $vf8x\n\t"
            "vmadday.xyzw ACC, $vf2, $vf8y\n\t"
            "vmaddaz.xyzw ACC, $vf3, $vf8z\n\t"
            "vmaddw.xyzw $vf12, $vf4, $vf8w\n\t"
            "sqc2 $vf9, 0(%0)\n\t"
            "sqc2 $vf10, 16(%0)\n\t"
            "sqc2 $vf11, 32(%0)\n\t"
            "sqc2 $vf12, 48(%0)"
            : : "r"(mat), "r"(instance->matrix));
        place[0] = -1.0f;
        __asm__ __volatile__(
            "lqc2 $vf1, 0(%2)\n\t"
            "lqc2 $vf2, 0(%0)\n\t"
            "vmulx.xyzw $vf3, $vf1, $vf2x\n\t"
            "sqc2 $vf3, 0(%1)"
            : : "r"(place), "r"(delta), "r"(&instance->matrix[12]));
        __asm__ __volatile__(
            "lqc2 $vf1, 0(%0)\n\t"
            "lqc2 $vf2, 0(%1)\n\t"
            "vadd.xyzw $vf3, $vf1, $vf2\n\t"
            "sqc2 $vf3, 0(%0)"
            : : "r"(delta), "r"(instance->prev_pos));
    }
    step_each = step * each;
    curve_step = step_each / run->timer_b;
    fraction = 0.0f;
    age = 0.0f;
    while (count) {
        Particle *p = particle_alloc();

        if (!p)
            break;
        p->def = run->particle;
        if (((EmitterDefBits *)def)->on_sphere) {
            float radius;
            int turn;
            int rise;

            if (random_below(2))
                radius = random_share(def->box_min[0]);
            else
                radius = random_between(def->box_min[0], def->box_max[0]);
            turn = random_below(2048);
            rise = random_below(2048);
            place[0] = COSINE(turn) * COSINE(rise) * radius;
            place[1] = COSINE(rise) * SINE(turn) * radius;
            place[2] = SINE(rise) * radius;
            DEBUG_STUB();
            place[3] = 1.0f;
        } else {
            place[0] = random_between(def->box_min[0], def->box_max[0]);
            place[1] = random_between(def->box_min[1], def->box_max[1]);
            place[3] = 1.0f;
            place[2] = random_between(def->box_min[2], def->box_max[2]);
            DEBUG_STUB();
        }
        curve_vector(&def->velocity, curve_t, &p->velocity.x);
        p->velocity.x += random_between(-def->velocity_jitter[0], def->velocity_jitter[0]);
        p->velocity.y += random_between(-def->velocity_jitter[1], def->velocity_jitter[1]);
        p->velocity.z += random_between(-def->velocity_jitter[2], def->velocity_jitter[2]);
        {
            float spread = curve_range(&def->velocity_spread, curve_t);

            if (spread > 0.001f) {
                p->velocity.x += random_between(-spread, spread);
                p->velocity.y += random_between(-spread, spread);
                p->velocity.z += random_between(-spread, spread);
            }
        }
        if (particle_velocity_swap == 1) {
            float z = p->velocity.z;

            p->velocity.z = p->velocity.x;
            p->velocity.x = z;
        } else if (particle_velocity_swap == 2) {
            float z = p->velocity.z;

            p->velocity.z = p->velocity.y;
            p->velocity.y = z;
        } else if (particle_velocity_swap == 3) {
            float y = p->velocity.y;

            p->velocity.y = p->velocity.x;
            p->velocity.x = y;
        }
        place[3] = fraction;
        __asm__ __volatile__(
            "lqc2 $vf4, 0(%0)\n\t"
            "lqc2 $vf5, 16(%0)\n\t"
            "lqc2 $vf6, 32(%0)\n\t"
            "lqc2 $vf7, 48(%0)\n\t"
            "lqc2 $vf8, 0(%1)\n\t"
            "lqc2 $vf9, 0(%2)\n\t"
            "lqc2 $vf10, 0(%3)\n\t"
            "vmulax.xyz ACC, $vf4, $vf8x\n\t"
            "vmadday.xyz ACC, $vf5, $vf8y\n\t"
            "vmaddaz.xyz ACC, $vf6, $vf8z\n\t"
            "vmaddaw.xyz ACC, $vf7, $vf0w\n\t"
            "vmaddw.xyz $vf8, $vf10, $vf8w\n\t"
            "vmulax.xyz ACC, $vf4, $vf9x\n\t"
            "vmadday.xyz ACC, $vf5, $vf9y\n\t"
            "vmaddz.xyz $vf9, $vf6, $vf9z\n\t"
            "sqc2 $vf8, 0(%4)\n\t"
            "sqc2 $vf9, 0(%2)"
            : : "r"(mat), "r"(place), "r"(&p->velocity), "r"(delta), "r"(&p->position));
        p->frames = p->def->frame_sets + random_below(p->def->frame_set_count);
        if (DEF_BITS(p)->frame_start == 2)
            p->frame_offset = random_below(p->frames->count);
        else
            p->frame_offset = 0;
        p->life_total = curve_range(&def->lifetime, curve_t);
        if (p->life_total < 0.001f)
            p->life_total = 0.001f;
        p->life = p->life_total;
        p->base_size = curve_range(&def->start_size, curve_t);
        p->size = curve_scalar(&p->def->size_curve, 0.0f) * p->base_size;
        p->rotation_scale = curve_range(&def->spin, curve_t);
        p->rotation_base = random_between(p->def->angle_min, p->def->angle_max);
        p->next = instance->particles;
        p->prev_link = &instance->particles;
        if (p->next)
            p->next->prev_link = &p->next;
        instance->particles = p;
        if (DEF_BITS(p)->flip_u && random_below(2))
            p->flip_u = 1;
        else
            p->flip_u = 0;
        if (DEF_BITS(p)->flip_v && random_below(2))
            p->flip_v = 1;
        else
            p->flip_v = 0;
        if (DEF_BITS(p)->spin_either && random_below(2)) {
            p->spin_negative = 1;
            p->rotation_scale = -p->rotation_scale;
        } else {
            p->spin_negative = 0;
        }
        particle_step(p, age);
        p->size *= instance->scale;
        fraction += each;
        curve_t += curve_step;
        age += step_each;
        particle_live += 1.0f;
        count--;
    }
    run->timer_a -= step;
    if (run->timer_a < 0.0f)
        run->timer_a = 0.0f;
}
