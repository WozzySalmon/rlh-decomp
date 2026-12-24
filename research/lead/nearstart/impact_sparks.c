/* impact_sparks, a closer start than src/ (2026-12-23): 94 words in place, 57 aligned, built as C++; src/ is 275 off.
 * Left: the position is in s3 and the colour in s2 (the original has them the other way), and in the segment loop
 * the first scheduler puts the counter's decrement between the loads, where the original has it last. Not
 * replay-checked. */
#define BUILT_AS_CXX
#include "rlh.h"
OWN(0x41057c, int spark_burst_next);
OWN(0x410580, int spark_particle_next);
#include "fx.h"
#include "bitmap.h"
#include "rand.h"
#include "renderware.h"
#include "maths.h"
#include "system.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void copy_all(RwV3d *dst, RwV3d *src)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ RwV3d vec3_of(RwV3d *v)
{
    RwV3d r;

    copy_vec3(&r, v);
    return r;
}

/* Stores a point through a copy of it, whole. */
static __inline__ void set_point(RwV3d *o, RwV3d *p)
{
    RwV3d r;

    copy_vec3(&r, p);
    *o = r;
}

void impact_sparks(RwV3d *position, int count, int life, unsigned char *colour, RwV3d *incoming, RwV3d *surface, int mote, float speed, float gravity)
{
    PaddedVec spread_a;
    PaddedVec spread_b;
    PaddedVec axis;
    SparkBurst *burst;
    int first, seg, have_axis, i, k, m, n;

    if (count <= 0)
        count = 1;
    else if (count > 256)
        count = 256;
    first = spark_particle_next + count > 255 ? 0 : spark_particle_next;
    memset(&spark_bursts[spark_burst_next], 0, sizeof(SparkBurst));
    seg = first * 8;
    burst = &spark_bursts[spark_burst_next];
    burst->gravity = -gravity * (1.0f / 30.0f) * (1.0f / 30.0f);
    burst->active = count;
    burst->life = life;
    burst->life_total = life;
    burst->particle = &spark_particles[first];
    burst->mote = mote;
    if (mote && bitmap_slots[1]) {
        burst->raster = *(void **)bitmap_slots[1];
        burst->texture = bitmap_slots[1];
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

            for (m = 0; m < 5; m++)
                c[m] = d[m];
        }
    }
    speed = speed * (1.0f / 30.0f);
    have_axis = 0;
    if (surface && incoming) {
        {
            PaddedVec out;
            PaddedVec v;
            PaddedVec n;

            copy_vec3(&v.v, incoming);
            copy_vec3(&n.v, surface);
            vec3_reflect(&out.v, &v.v, &n.v);
            copy_vec3(&axis.v, &out.v);
        }
        vec3_normalize_inline(&axis.v);
        have_axis = 1;
        impact_spread_vectors(&axis.v, &spread_a.v, &spread_b.v, 90.0f);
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
            pt->velocity.x = (axis.v.x + (spread_a.v.x * cos_table[a & TURN_MASK] + spread_b.v.x * sin_table[a & TURN_MASK]) * r) * scale;
            pt->velocity.y = (axis.v.y + (spread_a.v.y * cos_table[a & TURN_MASK] + spread_b.v.y * sin_table[a & TURN_MASK]) * r) * scale;
            pt->velocity.z = (axis.v.z + (spread_a.v.z * cos_table[a & TURN_MASK] + spread_b.v.z * sin_table[a & TURN_MASK]) * r) * scale;
        }
        if (!mote) {
            for (n = 0; n < 4; n++) {
                {
                    RwV3d at;

                    copy_vec3(&at, position);
                    segment->from = at;
                    copy_vec3(&at, position);
                    segment->to = at;
                }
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
