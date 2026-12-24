/* ammo_detonate 0x14aa88: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is scoped
 * 16-byte vectors, the point behind the projectile is one inline helper, its colours and vectors go to
 * explosion_spawn as copies made at the call, and it is built as C++).
 * A projectile goes off (verified from the disassembly; roles inferred from the port's notes). With a blast radius
 * (f2c above 0) and no flag 0x200 it sets actor flag 0x80, spawns the explosion (flag 4: style 3 tinted by the
 * doubled colour word; type 124: style 4; else, unless flag 0x8000, style 0) and sends message 10 (hit: a damage and
 * a hit type) to every actor of filter 0xa7 within the radius that has a clear line: full damage within f30, less (d
 * - f30) x w34 beyond it, none past the radius. Otherwise a direct hit on its target (AMMO_TARGET): [w1c, w20 - or 4
 * with flag 0x200], and a second hit [w24, w28] with flag 0x20000000; no target with flag 0x200 runs
 * weapon_detonation_effects. Flag 4 then adds a style 3 explosion 0.1 back along its heading. */
#define BUILT_AS_CXX
#include "ammo.h"
#include "attach.h"
#include "creature.h"
#include "system.h"
#include "collision.h"
#include "maths.h"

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

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
}

/* o = the point k back along the actor's heading from `from`. */
static __inline__ void point_behind(RwV3d *o, RwV3d *from, Actor *a)
{
    RwV3d d;
    RwV3d f;

    if (a->attach)
        copy_vec3(&f, &((RwMatrix *)path_point_position(a->attach))->at);
    else
        copy_vec3(&f, &a->forward);
    scale_vec3(&d, &f, 0.1f);
    sub_vec3(o, from, &d);
}

/* The projectile's tint, and the same doubled (each part up to 255), as the blast's two colours. */
static __inline__ void tint_colours(RwRGBA *a, RwRGBA *b, AmmoRecord *r)
{
    a->blue = r->tint;
    a->green = (r->tint & 0xff00) >> 8;
    a->red = r->tint >> 16;
    a->alpha = 0;
    b->blue = a->blue < 127 ? a->blue << 1 : 255;
    b->green = a->green < 127 ? a->green << 1 : 255;
    b->red = a->red < 127 ? a->red << 1 : 255;
    b->alpha = 128;
}

void ammo_detonate(Actor *actor, AmmoRecord *r)
{
    PaddedVec pos;
    PaddedVec v3, v1, v2;
    CreatureHit hit;
    CreatureHit second;
    RwRGBA colour_a, colour_b;
    float radius;

    copy_vec3(&pos.v, actor->attach ? actor_target_position(actor->attach) : &actor->pos);
    set_vec3(&v3.v, r->velocity.x, r->velocity.y, r->velocity.z);
    set_vec3(&v1.v, 0.0f, 0.1f, 0.0f);
    set_vec3(&v2.v, 0.0f, 0.5f, 0.0f);
    radius = r->f2c;
    hit.type = r->w20;
    hit.joint = 0;
    if (r->flags & 0x20000000) {
        second.type = r->w28;
        second.damage = r->w24;
    }
    colour_a = ammo_blast_colour_a;
    colour_b = ammo_blast_colour_b;
    if (radius <= 0.0f || (r->flags & 0x200)) {
        /* a direct hit */
        Actor *target = AMMO_TARGET(actor);

        if (target) {
            hit.damage = r->w1c;
            if (r->flags & 0x200)
                hit.type = 4;
            actor_send_message(target, actor, MSG_HIT, (int)&hit, 0);
            if (r->flags & 0x20000000) {
                hit.type = r->w28;
                hit.damage = r->w24;
                actor_send_message(target, actor, MSG_HIT, (int)&hit, 0);
            }
        } else if (r->flags & 0x200) {
            weapon_detonation_effects(actor);
        }
        if (r->flags & 4) {
            PaddedVec p;

            point_behind(&p.v, &pos.v, actor);
            vec3_normalize_inline(&v3.v);
            colour_a.blue = r->tint;
            colour_a.green = (r->tint & 0xff00) >> 8;
            colour_a.red = r->tint >> 16;
            colour_a.alpha = 0;
            colour_b.blue = colour_a.blue < 127 ? colour_a.blue * 2 : 255;
            colour_b.green = colour_a.green < 127 ? colour_a.green * 2 : 255;
            colour_b.red = colour_a.red < 127 ? colour_a.red * 2 : 255;
            colour_b.alpha = 128;
            v1.v.y = 0.0f;
            {
                PaddedVec a0, a1, a2, a3;

                copy_vec3(&a0.v, &p.v);
                copy_vec3(&a1.v, &v1.v);
                copy_vec3(&a2.v, &v2.v);
                copy_vec3(&a3.v, &v3.v);
                explosion_spawn(&a0.v, 3, 0.75f, 0.5f, 0.5f, &a1.v, &a2.v, colour_a, colour_b, &a3.v, 0, 0);
            }
        }
        return;
    }

    /* an area blast */
    actor->flags |= 0x80;
    if (r->flags & 4) {
        PaddedVec p;

        colour_a.blue = r->tint;
        colour_a.green = (r->tint & 0xff00) >> 8;
        colour_a.red = r->tint >> 16;
        colour_a.alpha = 0;
        colour_b.blue = colour_a.blue < 127 ? colour_a.blue * 2 : 255;
        colour_b.green = colour_a.green < 127 ? colour_a.green * 2 : 255;
        colour_b.red = colour_a.red < 127 ? colour_a.red * 2 : 255;
        colour_b.alpha = 128;
        v1.v.y = 0.0f;
        point_behind(&p.v, &pos.v, actor);
        {
            PaddedVec a0, a1, a2, a3;

            copy_vec3(&a0.v, &p.v);
            copy_vec3(&a1.v, &v1.v);
            copy_vec3(&a2.v, &v2.v);
            copy_vec3(&a3.v, &v3.v);
            explosion_spawn(&a0.v, 3, r->f2c, 1.5f, 2.0f, &a1.v, &a2.v, colour_a, colour_b, &a3.v, 0, 0);
        }
    } else if (r->type == 124) {
        PaddedVec place;
        PaddedVec w3, w1, w2;
        RwRGBA small_a, small_b;
        float inner;

        copy_vec3(&place.v, actor->attach ? actor_target_position(actor->attach) : &actor->pos);
        inner = r->f30;
        set_vec3(&w3.v, 0.0f, 1.0f, 0.0f);
        set_vec3(&w1.v, 0.0f, 0.33333334f, 0.0f);
        set_vec3(&w2.v, 0.0f, 0.1f, 0.0f);
        small_a = ammo_blast24_colour_a;
        small_b = ammo_blast24_colour_b;
        {
            PaddedVec p;

            copy_vec3(&p.v, actor->attach ? actor_target_position(actor->attach) : &actor->pos);
            p.v.y -= 0.5f;
            {
                PaddedVec a0, a1, a2, a3;

                copy_vec3(&a0.v, &p.v);
                copy_vec3(&a1.v, &w1.v);
                copy_vec3(&a2.v, &w2.v);
                copy_vec3(&a3.v, &w3.v);
                explosion_spawn(&a0.v, 4, inner, 2.25f, 5.5f, &a1.v, &a2.v, small_a, small_b, &a3.v, 0, 0);
            }
        }
    } else if (!(r->flags & 0x8000)) {
        PaddedVec a0, a1, a2, a3;

        copy_vec3(&a0.v, actor->attach ? actor_target_position(actor->attach) : &actor->pos);
        copy_vec3(&a1.v, &v1.v);
        copy_vec3(&a2.v, &v2.v);
        copy_vec3(&a3.v, &v3.v);
        explosion_spawn(&a0.v, 0, r->f30, 0.333f, 1.0f, &a1.v, &a2.v, colour_a, colour_b, &a3.v, 0, 0);
    }
    {
        ActorQuery query;
        Actor *other;

        actor_query_init_ret(&query, 0, &pos.v, radius, 360.0f);
        actor_query_set_filter(&query, 167);
        actor_query_set_options(&query, 1);
        while ((other = actor_query_iterate(&query)) != 0) {
            PaddedVec at;

            copy_vec3(&at.v, other->attach ? actor_target_position(other->attach) : &other->pos);
            {
                PaddedVec body;

                actor_body_point_at_height(&body.v, other, &pos.v);
                copy_vec3(&at.v, &body.v);
            }
            if (other->model == 641 || collision_line_clear(&at.v, &pos.v)) {
                PaddedVec a, b;
                float d;

                copy_vec3(&a.v, &pos.v);
                copy_vec3(&b.v, &at.v);
                d = vec3_distance_inline(&a.v, &b.v);
                if (d <= r->f30) {
                    hit.damage = r->w1c;
                    if (r->flags & 0x20000000)
                        actor_send_message(other, actor, MSG_HIT, (int)&second, 0);
                } else if (d <= radius) {
                    hit.damage = (unsigned int)((float)r->w1c - (d - r->f30) * (float)r->w34);
                } else {
                    hit.damage = 0;
                }
                if (hit.damage > 0)
                    actor_send_message(other, actor, MSG_HIT, (int)&hit, 0);
            }
        }
    }
}
