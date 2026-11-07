/* impact_spark_streak_add 0x1c4a30: starts the next of the 32 spark bursts with one particle at `position` flying at velocity / 30 an update: life seconds x 30 updates (truncated), gravity -g / 900, five colour keys from `colour` (alpha rising or falling over the keys, or the default keys when colour is 0); a streak (mote 0) also gets four trail segments at the start point. */
#include "fx.h"

void *memset(void *dst, int value, unsigned int size);   /* 0x28c468 */

void impact_spark_streak_add(RwV3d *position, RwV3d *velocity, unsigned char *colour, int rising, int mote, float seconds, float gravity)
{
    int burst_index = spark_burst_next;
    int particle_index = spark_particle_next;
    SparkBurst *burst = &spark_bursts[burst_index];
    SparkParticle *particle;
    int life, k;
    float vx, vy, vz;

    memset(burst, 0, sizeof(SparkBurst));
    gravity = -gravity * (1.0f / 30.0f);
    life = (int)(seconds * 30.0f);
    gravity = gravity * (1.0f / 30.0f);
    burst->active = 1;
    burst->life = life;
    burst->gravity = gravity;
    burst->particle = &spark_particles[particle_index];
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
            if (!rising)
                alpha = alpha * (float)(4 - k);
            else
                alpha = alpha * (float)k;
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
    vx = velocity->x * (1.0f / 30.0f);
    vy = velocity->y * (1.0f / 30.0f);
    vz = velocity->z * (1.0f / 30.0f);
    particle = burst->particle;
    particle->velocity.x = vx;
    particle->segments = spark_segments[particle_index];
    particle->velocity.y = vy;
    particle->velocity.z = vz;
    if (!mote) {
        SparkSegment *segment = spark_segments[particle_index];

        for (k = 0; k < 4; k++) {
            segment[k].from = *position;
            segment[k].to = *position;
        }
    }
    burst->particle->position.x = position->x;
    spark_burst_next = (burst_index + 1) % 32;
    burst->particle->position.y = position->y;
    burst->particle->position.z = position->z;
    spark_particle_next = (particle_index + 1) % 256;
}
