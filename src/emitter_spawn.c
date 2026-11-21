/* emitter_spawn 0x17e4f8: one update of an emitter run. It works out how
 * many particles are due (the rate curve sampled at ten points across the
 * step, each a random value in its range, averaged and scaled by the step,
 * plus the fraction the last update carried), then for each one its place
 * and velocity in the effect's frame, its flipbook, lifetime, size, spin
 * and draw flags, and links it into the instance's particle list; the run's
 * timer counts the step down (verified from the words). */
#include "effect.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x410014, float particle_live);
OWN(0x410024, int particle_velocity_swap);

/* A random share in [0, 1) from VU0's R register, into v[0]: R holds a
 * value in [1, 2) (verified: the port's R5900 interpreter, PCSX2's rule), so
 * the share is R - 1.0, as the original's blocks take it (verified). v is
 * the function's one scratch vector (the original's sp+0x60). */
static __inline__ float vu0_random_unit(float *v)
{
    __asm__ __volatile__(
        "vrnext.x $vf1, R\n\t"
        "vsubw.x $vf1, $vf1, $vf0\n\t"
        "sqc2 $vf1, %0"
        : "=m"(*(Vec4f *)v) : "0"(*(Vec4f *)v));
    return v[0];
}

/* a + (b - a) times that share, the whole sum on VU0 as the original does it
 * (vsuby, vmulx, vaddy: the FPU's adder keeps a guard bit and VU0's does
 * not, so which unit adds is visible in the last bit). One vrnext
 * (verified: the rate samples, every jitter block, the sphere's radius and
 * the base rotation). */
static __inline__ float vu0_between(float a, float b, float *v)
{
    v[0] = b;
    v[1] = a;
    __asm__ __volatile__(
        "lqc2 $vf1, %0\n\t"
        "vrnext.x $vf2, R\n\t"
        "vsubw.x $vf2, $vf2, $vf0\n\t"
        "vsuby.x $vf1, $vf1, $vf1\n\t"
        "vmulx.x $vf3, $vf1, $vf2\n\t"
        "vaddy.x $vf3, $vf3, $vf1\n\t"
        "sqc2 $vf3, %0"
        : "=m"(*(Vec4f *)v) : "0"(*(Vec4f *)v));
    return v[0];
}

/* The effect system's next 16 random bits: the seed word stepped by the
 * original's linear congruential rule, low half (verified: particle_alloc
 * 0x17e0f8 has the same rule). */
static __inline__ int random16(void)
{
    particle_random_seed = particle_random_seed * 0x75bcd15 + 0x3ade68b1;
    return particle_random_seed & 0xffff;
}

void emitter_spawn(EmitterRun *run, float step, EffectInstance *instance)
{
    EmitterDef *def;
    ParticleDef *pdef;
    Particle *p;
    float *m = instance->matrix;
    float mat[4][4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16))) = { 0.0f, 0.0f, 0.0f, 0.0f };
    float dir[4] __attribute__((aligned(16)));
    float tmp[4] __attribute__((aligned(16)));
    float *offset;                 /* the definition's offset, read below */
    float ratio, sample, sample_step, sum, due, spread, radius;
    float each, step_each, curve_step, fraction, curve_t, age;
    float hold;
    int count, i, q1, q2;
    /* run +0x10 holds a float between updates: the share of a particle the
     * last update could not spawn, added to this update's due (verified).
     * The header names that word zero and types it int; see the report. */
    float *carry = (float *)&run->zero;

    if (run->timer_a <= 0.0f) {
        run->timer_a = 0.0f;
        return;
    }
    def = run->def;
    offset = def->offset;

    /* the rate curve at ten points across this update, each a random value in
     * its range, averaged (x0.1) and scaled by the step (verified) */
    ratio = 1.0f - run->timer_a / run->timer_b;
    sample = ratio;
    sample_step = step * 0.1f / run->timer_b;
    sum = 0.0f;
    for (i = 9; i >= 0; i--) {
        sum += curve_range(&def->rate, sample);
        sample += sample_step;
    }
    due = *carry + step * (sum * 0.1f);
    count = (int)due;
    *carry = due - (float)count;

    /* the frame this update's particles start in: the emitter's offset and
     * the instance's scale inside the instance's matrix. A particle that
     * stays in the effect's frame (EFFECT_IN_FRAME) takes only the offset,
     * and no smear (verified: the flag skips both blocks). */
    __asm__ __volatile__(
        "vmr32.xyzw $vf1, $vf0\n\t"
        "vmr32.xyzw $vf2, $vf1\n\t"
        "vmr32.xyzw $vf3, $vf2\n\t"
        "sqc2 $vf3, 0(%0)\n\t"
        "sqc2 $vf2, 16(%0)\n\t"
        "sqc2 $vf1, 32(%0)\n\t"
        "sqc2 $vf0, 48(%0)"
        : : "r"(mat) : "memory");
    /* the original copies four words: the offset and the word after it (the
     * velocity curve's count), whose copy the 1.0 here replaces (verified) */
    for (i = 0; i < 4; i++)
        mat[3][i] = offset[i];
    mat[3][3] = 1.0f;
    if (instance->flags & EFFECT_IN_FRAME) {
        /* the offset alone: the instance's matrix and scale stay out */
    } else {
        mat[0][0] = instance->scale;
        mat[1][1] = instance->scale;
        mat[2][2] = instance->scale;
        /* mat = mat x the instance's matrix: row i is the sum over k of the
         * instance's row k times mat[i][k], in that order (verified: the
         * original's VU0 sequence) */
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
            : : "r"(mat), "r"(m) : "memory");
        /* how far the effect moved since the last update: the smear each
         * particle's place is spread along (verified). The -1.0 share of the
         * row's multiplication sits in the direction vector's first word,
         * which this update's particles overwrite later. */
        dir[0] = -1.0f;
        __asm__ __volatile__(
            "lqc2 $vf1, 48(%1)\n\t"
            "lqc2 $vf2, 0(%2)\n\t"
            "vmulx.xyzw $vf3, $vf1, $vf2x\n\t"
            "sqc2 $vf3, 0(%0)\n\t"
            "lqc2 $vf1, 0(%0)\n\t"
            "lqc2 $vf2, 0(%3)\n\t"
            "vadd.xyzw $vf3, $vf1, $vf2\n\t"
            "sqc2 $vf3, 0(%0)"
            : : "r"(delta), "r"(m), "r"(dir), "r"(instance->prev_pos) : "memory");
    }

    /* one particle per count, each a share of the step further into its
     * life than the one before (verified) */
    each = 1.0f / (float)count;
    step_each = step * each;
    curve_step = step_each / run->timer_b;
    fraction = 0.0f;
    age = 0.0f;
    curve_t = ratio;
    while (count != 0) {
        p = particle_alloc();
        if (p == 0)
            break;
        p->def = run->particle;
        pdef = p->def;
        if (def->flags & 1) {
            /* on a sphere: a radius, a random share of the first corner,
             * then two random angles through the sine table (verified) */
            if ((random16() << 1) / 65536)
                radius = def->box_min[0] * vu0_random_unit(tmp);
            else
                radius = vu0_between(def->box_min[0], def->box_max[0], tmp);
            q1 = (random16() << 11) / 65536;
            q2 = (random16() << 11) / 65536;
            dir[0] = particle_sin_table[(q1 + 512) & 0x7ff] * particle_sin_table[(q2 + 512) & 0x7ff] * radius;
            dir[1] = particle_sin_table[q1] * particle_sin_table[(q2 + 512) & 0x7ff] * radius;
            dir[2] = particle_sin_table[q2] * radius;
        } else {
            /* in the box: a random value between its corners on each axis
             * (verified) */
            dir[0] = vu0_between(def->box_min[0], def->box_max[0], tmp);
            dir[1] = vu0_between(def->box_min[1], def->box_max[1], tmp);
            dir[2] = vu0_between(def->box_min[2], def->box_max[2], tmp);
        }

        /* its velocity: the velocity curve at the run's time, then the per-axis
         * jitter and, past 0.001, the all-round spread (verified) */
        curve_vector(&def->velocity, curve_t, &p->velocity.x);
        p->velocity.x += vu0_between(-def->velocity_jitter[0], def->velocity_jitter[0], tmp);
        p->velocity.y += vu0_between(-def->velocity_jitter[1], def->velocity_jitter[1], tmp);
        p->velocity.z += vu0_between(-def->velocity_jitter[2], def->velocity_jitter[2], tmp);
        spread = curve_range(&def->velocity_spread, curve_t);
        if (spread > 0.001f) {
            p->velocity.x += vu0_between(-spread, spread, tmp);
            p->velocity.y += vu0_between(-spread, spread, tmp);
            p->velocity.z += vu0_between(-spread, spread, tmp);
        }
        /* a test switch that swaps the velocity's axes; role open */
        if (particle_velocity_swap == 1) {
            hold = p->velocity.x;
            p->velocity.x = p->velocity.z;
            p->velocity.z = hold;
        } else if (particle_velocity_swap == 2) {
            hold = p->velocity.y;
            p->velocity.y = p->velocity.z;
            p->velocity.z = hold;
        } else if (particle_velocity_swap == 3) {
            hold = p->velocity.x;
            p->velocity.x = p->velocity.y;
            p->velocity.y = hold;
        }

        /* into the effect's frame: the place by the frame's rows and its
         * translation, the velocity by the rows alone (no translation), and
         * the smear along the fraction (verified) */
        dir[3] = fraction;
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
            : : "r"(mat), "r"(dir), "r"(&p->velocity), "r"(delta), "r"(&p->position) : "memory");

        /* its flipbook, and the frame in it when the definition starts at a
         * random one (verified) */
        i = pdef->frame_set_count * random16() / 65536;
        p->frames = pdef->frame_sets + i;
        if ((pdef->flags & 0x60) == 0x40)
            p->frame_offset = p->frames->count * random16() / 65536;
        else
            p->frame_offset = 0;

        /* its lifetime (0.001 at least), its start size and the size curve at
         * its start, its spin and its base rotation (verified) */
        p->life_total = curve_range(&def->lifetime, curve_t);
        if (p->life_total < 0.001f)
            p->life_total = 0.001f;
        p->life = p->life_total;
        p->base_size = curve_range(&def->start_size, curve_t);
        p->size = curve_scalar(&pdef->size_curve, 0.0f) * p->base_size;
        p->rotation_scale = curve_range(&def->spin, curve_t);
        p->rotation_base = vu0_between(pdef->angle_min, pdef->angle_max, tmp);

        /* first in the instance's particle list (verified) */
        p->prev_link = &instance->particles;
        p->next = instance->particles;
        if (instance->particles != 0)
            instance->particles->prev_link = &p->next;
        instance->particles = p;

        /* the draw flags: bit 0 and bit 1 the random U and V flip, bit 2 the
         * random spin sign (verified) */
        p->flip_u = ((pdef->flags & 0x100) && (random16() << 1) / 65536) ? 1 : 0;
        p->flip_v = ((pdef->flags & 0x200) && (random16() << 1) / 65536) ? 1 : 0;
        p->spin_negative = ((pdef->flags & 0x80) && (random16() << 1) / 65536) ? 1 : 0;
        if ((pdef->flags & 0x80) && p->spin_negative)
            p->rotation_scale = -p->rotation_scale;

        particle_step(p, age);
        fraction += each;
        curve_t += curve_step;
        age += step_each;
        p->size = p->size * instance->scale;
        particle_live = particle_live + 1.0f;
        count--;
    }
    run->timer_a = run->timer_a - step;
    if (run->timer_a < 0.0f)
        run->timer_a = 0.0f;
}
