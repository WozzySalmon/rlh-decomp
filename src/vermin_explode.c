/* vermin_explode 0x141f08: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its colours and
 * vectors go to explosion_spawn as copies made at the call, its frame is scoped 16-byte vectors, and it is built as
 * C++; the 0x3d blast's second number is 0.333, not a third).
 * A vermin (or a type 0x3d actor) goes off. It spawns an explosion (type 0x3d: a big one of damage 400, near 7,
 * falloff 20, radius 5; otherwise size `scale`, radius 2 x scale, falloff 5, the vermin's bounding radius as the
 * blast's size), sets flag 0x80 and sends hit message 10 (hit type 4) to every actor of filter 3 within the radius
 * that has a clear line (height clamped into the actor's): the full damage within the near distance, less (distance
 * - near) x falloff beyond it, nothing at or under 0. */
#define BUILT_AS_CXX
#include "vermin.h"
#include "creature.h"
#include "collision.h"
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

static __inline__ void set_vec3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* The distance between two points, each copied first. */
static __inline__ float point_distance(RwV3d *p, RwV3d *q)
{
    RwV3d a;
    RwV3d b;

    copy_vec3(&a, p);
    copy_vec3(&b, q);
    return vec3_distance_inline(&a, &b);
}

/* A vector by value: a copy of one. */
static __inline__ PaddedVec vec_of(RwV3d *v)
{
    PaddedVec r;

    copy_vec3(&r.v, v);
    return r;
}

void vermin_explode(float scale, Actor *vermin, int damage)
{
    PaddedVec centre;
    float radius, falloff;
    int strength;

    copy_vec3(&centre.v, vermin->attach ? actor_target_position(vermin->attach) : &vermin->pos);
    strength = damage;
    radius = scale + scale;
    falloff = 5.0f;
    {
        PaddedVec v3, v1, v2;
        RwRGBA colour_a, colour_b;

        if (vermin->type == 0x3d) {
            radius = falloff;
            set_vec3(&v3.v, 0.0f, 0.0f, 0.0f);
            set_vec3(&v1.v, 0.0f, 0.1f, 0.0f);
            set_vec3(&v2.v, 0.0f, 0.5f, 0.0f);
            colour_a = vermin_big_blast_colour_a;
            colour_b = vermin_big_blast_colour_b;
            scale = 7.0f;
            falloff = 20.0f;
            strength = 400;
            {
                PaddedVec pos, a1, a2, a3;

                copy_vec3(&pos.v, vermin->attach ? actor_target_position(vermin->attach) : &vermin->pos);
                copy_vec3(&a1.v, &v1.v);
                copy_vec3(&a2.v, &v2.v);
                copy_vec3(&a3.v, &v3.v);
                {
                    PaddedVec unused;   /* a 16-byte temporary the original frees before the colours' copies (inferred: the slots) */
                }
                explosion_spawn(scale, 0.333f, 1.0f, &pos.v, 0, &a1.v, &a2.v, colour_a, colour_b, &a3.v, 0, 0);
            }
        } else {
            PaddedVec pos;

            set_vec3(&v3.v, 0.0f, 1.0f, 0.0f);
            v1.v.x = 0.0f;
            v1.v.y = 0.33333334f;
            v1.v.z = 0.0f;
            set_vec3(&v2.v, 0.0f, 0.1f, 0.0f);
            colour_a = vermin_blast_colour_a;
            colour_b = vermin_blast_colour_b;
            copy_vec3(&pos.v, vermin->attach ? actor_target_position(vermin->attach) : &vermin->pos);
            pos.v.y -= 0.5f;
            {
                PaddedVec a0, a1, a2, a3, t2, t3;

                copy_vec3(&a0.v, &pos.v);
                copy_vec3(&a1.v, &v1.v);
                copy_vec3(&t2.v, &v2.v);
                a2 = t2;
                copy_vec3(&t3.v, &v3.v);
                a3 = t3;
                explosion_spawn(vermin->bounding_radius, 2.25f, 5.5f, &a0.v, 4, &a1.v, &a2.v, colour_a, colour_b, &a3.v, 0, 0);
            }
        }
    }
    vermin->flags |= 0x80;
    {
        CreatureHit hit;
        ActorQuery query;
        Actor *other;

        hit.type = 4;
        hit.joint = 0;
        actor_query_init_ret(&query, 0, &centre.v, radius, 360.0f);
        actor_query_set_filter(&query, 3);
        actor_query_set_options(&query, 1);
        while ((other = actor_query_iterate(&query)) != 0) {
            PaddedVec at;

            if (other == vermin)
                continue;
            copy_vec3(&at.v, other->attach ? actor_target_position(other->attach) : &other->pos);
            {
                float h = other->height;

                if (at.v.y < centre.v.y) {
                    if (at.v.y + h < centre.v.y)
                        at.v.y += h;
                    else
                        at.v.y = centre.v.y;
                }
            }
            if (collision_line_clear(&at.v, &centre.v)) {
                PaddedVec a, b;
                float d;

                copy_vec3(&a.v, &centre.v);
                copy_vec3(&b.v, &at.v);
                d = vec3_distance_inline(&a.v, &b.v);
                if (d <= scale)
                    hit.damage = strength;
                else
                    hit.damage = (unsigned int)((float)strength - (d - scale) * falloff);
                if (hit.damage > 0)
                    actor_send_message(other, vermin, MSG_HIT, (int)&hit, 0);
            }
        }
    }
}
