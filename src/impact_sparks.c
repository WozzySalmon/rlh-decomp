/* impact_sparks 0x1c43f0: starts one spark burst of `count` particles (1 to 256) at `position`, as impact_spark_streak_add does for one: life updates, gravity -g / 900, five colour keys (alpha falling) or the defaults; each particle flies at speed / 30 in a random direction, or, when both vectors are given, in a cone of random spread about the reflection of `incoming` in `surface`. Streaks get four trail segments at the start point. */
#include "fx.h"
#include "rand.h"

void *memset(void *dst, int value, unsigned int size);   /* 0x28c468 */

/* the unit vector of *v on VU0 (vrsqrt), as the original does inline (verified) */
static void unit_vector(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));

    t[0] = v->x; t[1] = v->y; t[2] = v->z; t[3] = 0.0f;
    __asm__ __volatile__(
        "lqc2 $vf5, %0\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, %0\n\t"
        : "+m"(t));
    v->x = t[0]; v->y = t[1]; v->z = t[2];
}

void impact_sparks(RwV3d *position, int count, int life, unsigned char *colour, RwV3d *incoming, RwV3d *surface, int mote, float speed, float gravity)
{
    int burst_index, first, seg_units, i, k;
    SparkBurst *burst;
    int have_axis = 0;
    RwV3d axis, spread_a, spread_b;

    if (count <= 0)
        count = 1;
    else if (count > 256)
        count = 256;
    burst_index = spark_burst_next;
    first = spark_particle_next;
    if (first + count > 255)
        first = 0;
    burst = &spark_bursts[burst_index];
    memset(burst, 0, sizeof(SparkBurst));
    seg_units = first * 8;   /* spark_segments offset in 36-byte units (verified) */
    gravity = -gravity * (1.0f / 30.0f);
    gravity = gravity * (1.0f / 30.0f);
    burst->life = life;
    burst->gravity = gravity;
    burst->particle = &spark_particles[first];
    burst->active = count;
    burst->life_total = life;
    burst->mote = mote;
    if (mote && particle_texture) {
        burst->texture = particle_texture;
        burst->raster = *particle_texture;
    }
    if (colour) {
        for (k = 0; k < 5; k++) {
            float alpha = (float)colour[3];

            burst->colour[k][0] = (float)colour[2];
            burst->colour[k][1] = (float)colour[1];
            burst->colour[k][2] = (float)colour[0];
            alpha = alpha * (float)(4 - k);
            burst->colour[k][3] = alpha * 0.25f;
        }
    } else {
        for (k = 0; k < 5; k++) {
            burst->colour[k][0] = spark_default_colours[k][0];
            burst->colour[k][1] = spark_default_colours[k][1];
            burst->colour[k][2] = spark_default_colours[k][2];
            burst->colour[k][3] = spark_default_colours[k][3];
        }
    }
    speed = speed * (1.0f / 30.0f);
    if (surface && incoming) {
        RwV3d reflected, v, n;

        v = *incoming;
        n = *surface;
        vec3_reflect(&reflected, &v, &n);
        unit_vector(&reflected);
        axis = reflected;
        have_axis = 1;
        impact_spread_vectors(&axis, &spread_a, &spread_b, 90.0f);
    }
    for (i = 0; i < count; i++) {
        SparkParticle *particle = burst->particle + i;
        SparkSegment *segment = (SparkSegment *)((char *)spark_segments + seg_units * 36);

        particle->segments = segment;
        if (!have_axis) {
            int a = rand_angle();
            int b = rand_angle();

            particle->velocity.x = speed * cos_table[b & TURN_MASK] * sin_table[a & TURN_MASK];
            particle->velocity.y = speed * sin_table[b & TURN_MASK] * sin_table[a & TURN_MASK];
            particle->velocity.z = speed * cos_table[a & TURN_MASK];
        } else {
            int a = rand_angle();
            float r = rand_float_range(0.0f, 1.0f);
            float scale = rand_float_range(0.5f, 2.0f);
            float s = sin_table[a & TURN_MASK], c = cos_table[a & TURN_MASK];

            scale = scale * speed;
            particle->velocity.x = (axis.x + (spread_a.x * c + spread_b.x * s) * r) * scale;
            particle->velocity.y = (axis.y + (spread_a.y * c + spread_b.y * s) * r) * scale;
            particle->velocity.z = (axis.z + (spread_a.z * c + spread_b.z * s) * r) * scale;
        }
        if (mote) {
            seg_units += 6;   /* (verified: a mote advances 6 units, a streak 8) */
        } else {
            for (k = 0; k < 4; k++) {
                segment[k].from = *position;
                segment[k].to = *position;
            }
            seg_units += 8;
        }
        particle->position.x = position->x;
        particle->position.y = position->y;
        particle->position.z = position->z;
    }
    spark_burst_next = (burst_index + 1) % 32;
    spark_particle_next = first + count < 256 ? first + count : 0;
}
