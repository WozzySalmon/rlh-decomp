/* impact_sparks 0x1c43f0: starts one spark burst of `count` particles (1 to 256) at `position`, as
 * impact_spark_streak_add does for one: life updates, gravity -g / 900, five colour keys (alpha falling) or the
 * defaults; each particle flies at speed / 30 in a random direction, or, when both vectors are given, in a cone of
 * random spread about the reflection of `incoming` in `surface`. Streaks get four trail segments at the start
 * point.
 * Written from the disassembly (match_check.py: 275 words differ, ours 397 words, original 400; most of the 275 are
 * the 3-word shift): the burst counters are this file's own gp-relative globals (OWN), the particle is found afresh
 * from the burst each time (i * 48 + particle, the original's operand order), the reflected vector is normalized
 * in place on VU0 and read back through the same pointer. Open: the position and colour arguments are in s3 / s2
 * where the original has s2 / s3 (impact_spark_streak_add pins the same register); before the VU0 normalize the
 * original stores the vector's x back to itself (48(sp)), which our compiler's post-reload clean-up deletes, so
 * every later loop top is one alignment nop off; the segment loop's counter and i + 1 swap registers. */
#include "rlh.h"
OWN(0x41057c, int spark_burst_next);
OWN(0x410580, int spark_particle_next);
#include "fx.h"
#include "rand.h"
#include "renderware.h"

void impact_sparks(RwV3d *position, int count, float speed, int life, float gravity, unsigned char *colour, RwV3d *incoming, RwV3d *surface, int mote)
{
    RwV3d spread_a;
    RwV3d spread_b;
    RwV3d axis;
    RwV3d tmp;
    RwV3d v;
    RwV3d n;
    SparkBurst *burst;
    int first, seg, have_axis, i, k;

    if (count <= 0)
        count = 1;
    else if (count > 256)
        count = 256;
    first = spark_particle_next + count > 255 ? 0 : spark_particle_next;
    memset(&spark_bursts[spark_burst_next], 0, sizeof(SparkBurst));
    seg = first * 8;
    burst = &spark_bursts[spark_burst_next];
    burst->life_total = life;
    burst->gravity = -gravity * (1.0f / 30.0f) * (1.0f / 30.0f);
    burst->particle = &spark_particles[first];
    burst->active = count;
    burst->life = life;
    burst->mote = mote;
    if (mote && particle_texture) {
        burst->raster = *particle_texture;
        burst->texture = particle_texture;
    }
    {
        RwRGBAReal *c = (RwRGBAReal *)spark_bursts[spark_burst_next].colour;

        if (colour) {
            for (k = 0; k < 5; k++) {
                c[k].red = (float)colour[2];
                c[k].green = (float)colour[1];
                c[k].blue = (float)colour[0];
                c[k].alpha = (float)colour[3] * (float)(4 - k) * 0.25f;
            }
        } else {
            RwRGBAReal *d = (RwRGBAReal *)spark_default_colours;

            for (k = 0; k < 5; k++)
                c[k] = d[k];
        }
    }
    speed = speed * (1.0f / 30.0f);
    have_axis = 0;
    if (surface && incoming) {
        float *p = (float *)&tmp;

        v.x = incoming->x; v.y = incoming->y; v.z = incoming->z;
        n.x = surface->x; n.y = surface->y; n.z = surface->z;
        vec3_reflect(&tmp, &v, &n);
        axis.x = tmp.x; axis.y = tmp.y; axis.z = tmp.z;
        p[0] = axis.x; p[1] = axis.y; p[2] = axis.z;
        __asm__ __volatile__(
            "lqc2 $vf5, 0(%0)\n\t"
            "vmul.xyz $vf4, $vf5, $vf5\n\t"
            "vaddy.x $vf4, $vf4, $vf4\n\t"
            "vaddz.x $vf4, $vf4, $vf4\n\t"
            "vrsqrt Q, $vf0w, $vf4x\n\t"
            "vwaitq\n\t"
            "vmulq.xyz $vf5, $vf5, Q\n\t"
            "vnop\n\t"
            "sqc2 $vf5, 0(%0)\n\t"
            : : "r"(p) : "memory");
        have_axis = 1;
        axis.x = p[0]; axis.y = p[1]; axis.z = p[2];
        impact_spread_vectors(&axis, &spread_a, &spread_b, 90.0f);
    }
    for (i = 0; i < count; i++) {
        SparkSegment *segment = (SparkSegment *)((char *)spark_segments + seg * 36);

        ((SparkParticle *)(i * 48 + (int)(&spark_bursts[spark_burst_next])->particle))->segments = segment;
        if (!have_axis) {
            int a = rand_angle();
            int b = rand_angle();
            SparkParticle *pt;

            pt = (SparkParticle *)(i * 48 + (int)(&spark_bursts[spark_burst_next])->particle);
            pt->velocity.x = speed * cos_table[b & TURN_MASK] * sin_table[a & TURN_MASK];
            pt->velocity.y = speed * sin_table[b & TURN_MASK] * sin_table[a & TURN_MASK];
            pt->velocity.z = speed * cos_table[a & TURN_MASK];
        } else {
            int a = rand_angle();
            float r = rand_float_range(0.0f, 1.0f);
            float scale = rand_float_range(0.5f, 2.0f) * speed;
            SparkParticle *pt;

            pt = (SparkParticle *)(i * 48 + (int)(&spark_bursts[spark_burst_next])->particle);
            pt->velocity.x = (axis.x + (spread_a.x * cos_table[a & TURN_MASK] + spread_b.x * sin_table[a & TURN_MASK]) * r) * scale;
            pt->velocity.y = (axis.y + (spread_a.y * cos_table[a & TURN_MASK] + spread_b.y * sin_table[a & TURN_MASK]) * r) * scale;
            pt->velocity.z = (axis.z + (spread_a.z * cos_table[a & TURN_MASK] + spread_b.z * sin_table[a & TURN_MASK]) * r) * scale;
        }
        if (!mote) {
            for (k = 0; k < 4; k++) {
                tmp.x = position->x; tmp.y = position->y; tmp.z = position->z;
                segment->from = tmp;
                tmp.x = position->x; tmp.y = position->y; tmp.z = position->z;
                segment->to = tmp;
                segment++;
            }
            seg += 8;
        } else {
            seg += 6;
        }
        {
            SparkParticle *pt = (SparkParticle *)(i * 48 + (int)(&spark_bursts[spark_burst_next])->particle);

            pt->position.x = position->x;
            pt->position.y = position->y;
            pt->position.z = position->z;
        }
    }
    spark_burst_next = (spark_burst_next + 1) % 32;
    if (first + count < 256)
        spark_particle_next = first + count;
    else
        spark_particle_next = 0;
}
