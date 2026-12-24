/* explosion_update 0x1d5f90: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is
 * scoped 16-byte vectors, the curve position is one variable for both sets of curves, and the constants of the fire
 * loop are variables set before it, and it is built as C++).
 * One update of an explosion actor. It first follows its source (the actor or joint it was made on): the particle
 * burst and the actor move by how far the source moved. Then by type: 0 fades the flash actor out over `lead`
 * seconds and, when the ramp ends, stops the puffs growing; 2 to 4 stop the puffs growing and fade them out when the
 * ramp ends; 5 adds four fire particles each update from curves of time. At the end it deletes the actor once its
 * life has passed and adds 1/30 to its time. Written from the disassembly; roles inferred. */
#define BUILT_AS_CXX
#include "explosion.h"
#include "burst.h"
#include "rand.h"
#include "creature.h"
#include "actor.h"
#include "maths.h"


#define DT 0.033333335f      /* 0x3d088889: one update (1/30 s) */

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void set_vec3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
}

/* The colour change per second that takes the explosion's final alpha to 0 in `left` seconds; red, green and blue stay. */
static __inline__ Vec4f fade_rates(ExplosionData *e, float left)
{
    Vec4f r = {{0.0f, 0.0f, 0.0f, 0.0f}};

    r.v[3] = -(float)((*(unsigned int *)e->colour_b & 0xff000000) >> 24) / left;
    return r;
}

void explosion_update(Actor *actor)
{
    ExplosionData *e = EXPLOSION(actor);

    if (e->source) {
        PaddedVec now;
        PaddedVec from;
        PaddedVec moved;

        set_vec3(&from.v, e->follow_pos.x, e->follow_pos.y, e->follow_pos.z);
        if (e->joint)
            actor_joint_world_position(e->source, e->joint, &now.v);   /* the result is not tested (verified) */
        else
            copy_vec3(&now.v, e->source->attach ? actor_target_position(e->source->attach) : &e->source->pos);
        sub_vec3(&moved.v, &now.v, &from.v);
        {
            PaddedVec step;

            copy_vec3(&step.v, &moved.v);
            particle_burst_move(e->burst, &step.v);
        }
        e->follow_pos.x = now.v.x;
        e->follow_pos.y = now.v.y;
        e->follow_pos.z = now.v.z;
        copy_vec3(&from.v, actor->attach ? actor_target_position(actor->attach) : &actor->pos);
        add_vec3(&from.v, &from.v, &moved.v);
        copy_vec3(&actor->pos, &from.v);
        actor->flags |= 0x2000000;
    }
    switch (e->kind) {
    case 0:
        if (e->time < e->lead) {
            if (e->time < e->ramp) {
                if (e->ramp <= e->time + DT) {
                    float size = 0.0f;
                    PaddedVec velocity;

                    set_vec3(&velocity.v, e->drift2.x, e->drift2.y, e->drift2.z);
                    particle_burst_set(e->burst, 0, &size, 0, &velocity.v, 0);
                }
            } else if (e->lead <= e->time + DT) {
                float left = e->life - e->lead;
                Vec4f rates = fade_rates(e, left);

                particle_burst_set(e->burst, 0, 0, &rates, 0, &left);
                if (e->flash)
                    actor_delete(e->flash);
            } else {
                ACTOR_FIELD(e->flash, float, 400) = (1.0f - e->time / e->lead) * 2.5f;
            }
        }
        break;
    case 2:
    case 3:
    case 4:
        if (e->time < e->ramp) {
            if (e->ramp <= e->time + DT) {
                float size;
                float left;
                PaddedVec velocity;

                size = 0.0f;
                set_vec3(&velocity.v, e->drift2.x, e->drift2.y, e->drift2.z);
                left = e->life - e->ramp;
                {
                    Vec4f rates = fade_rates(e, left);

                    particle_burst_set(e->burst, 0, &size, &rates, &velocity.v, &left);
                }
            }
        }
        break;
    case 5: {
        /* fire: colour and particle curves of time / ramp (the constants are the original's rodata, verified) */
        float red_values[3] = {255.0f, 255.0f, 255.0f};
        float green_values[3] = {255.0f, 246.0f, 123.0f};
        float blue_values[3] = {255.0f, 118.0f, 0.0f};
        float colour_keys[3] = {0.0f, 0.776f, 1.0f};
        float window = 0.15f;
        float t = e->time / window;
        float half = 0.5f;
        float red = explosion_curve_value(t, 2, colour_keys, red_values);
        float step = 0.008333334f;
        float green = explosion_curve_value(t, 2, colour_keys, green_values);
        float blue = explosion_curve_value(t, 2, colour_keys, blue_values);
        float alpha_values[3] = {255.0f, 255.0f, 0.0f};
        float alpha_keys[3] = {0.0f, 0.618f, 1.0f};
        float alpha = explosion_curve_value(t, 2, alpha_keys, alpha_values);
        Vec4f colour;

        colour.v[0] = red;
        colour.v[1] = green;
        colour.v[2] = blue;
        colour.v[3] = alpha;
        if (e->time < e->ramp) {
            int i;
            int count = 4;

            for (i = 0; i < 4; i++) {
                float offset = (float)i * step;

                t = (e->time + offset) / e->ramp;
                {
                    float size_values[4] = {1.68f, 1.65f, 0.963f, 0.173f};
                    float size_keys[4] = {0.0f, 0.239f, 0.381f, 1.0f};
                    float strength = explosion_curve_value(t, 3, size_keys, size_values);
                    float speed_values[4] = {5.07f, 5.59f, 11.8f, 19.6f};
                    float speed_keys[4] = {0.0f, 0.264f, 0.45f, 1.0f};
                    float speed = explosion_curve_value(t, 3, speed_keys, speed_values) / (float)count;
                    PaddedVec velocity;
                    PaddedVec position;
                    float scale;

                    set_vec3(&velocity.v, speed * e->drift.x, speed * e->drift.y, speed * e->drift.z);
                    {
                        RwV3d *base = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                        PaddedVec step;

                        scale_vec3(&step.v, &velocity.v, e->time + offset);
                        add_vec3(&position.v, base, &step.v);
                    }
                    position.v.x += rand_bell() * 0.01f;
                    position.v.y += rand_bell() * 0.01f;
                    position.v.z += rand_bell() * 0.01f;
                    scale = 0.5f / window;
                    scale = scale * strength;
                    scale = scale * half;
                    particle_burst_add(e->burst, &position.v, &velocity.v, (DT - offset) * scale, &colour, scale, -(window - offset), 0.0f, 0.0f, 0);
                }
            }
        }
        particle_burst_set_colour(e->burst, &colour);
        break;
    }
    }
    if (e->life < e->time)
        actor_delete(actor);
    e->time += DT;
}
