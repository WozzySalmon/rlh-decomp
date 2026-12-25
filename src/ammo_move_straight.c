/* ammo_move_straight 0x14d068: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is
 * scoped 16-byte vectors with inline helpers, and it is built as C++).
 * Moves a projectile one update along its velocity (steered when flag 0x1000 homes or flag 0x400 follows a target),
 * traces the step, and on a hit either stops on the actor, sticks in the wall or (flag 0x40) bounces off it; a free
 * flight leaves a smoke streak for flag 0x10. Verified from the disassembly; roles inferred. */
#define BUILT_AS_CXX
#include "ammo.h"
#include "attach.h"
#include "gameplay.h"
#include "player.h"
#include "weapon.h"
#include "decal.h"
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
    dst->x = v->x * k;
    dst->y = v->y * k;
    dst->z = v->z * k;
}

void ammo_move_straight(Actor *a)
{
    AmmoRecord *r = &((Ammo *)a)->r;
    PaddedVec vel;
    PaddedVec pos;
    PaddedVec next;
    PaddedVec point;
    PaddedVec normal;
    Actor *hit_actor;
    float flown;
    int hit;

    set_vec3(&vel.v, r->velocity.x, r->velocity.y, r->velocity.z);
    copy_vec3(&pos.v, a->attach ? actor_target_position(a->attach) : &a->pos);
    if (r->flags & 0x1000) {
        ammo_homing_move(&next.v, a);
        copy_vec3(&vel.v, &next.v);
    } else if (AMMO_TARGET(a) && (r->flags & 0x400) && a != (Actor *)guided_projectile) {
        ammo_steer_to_target(&next.v, a);
        copy_vec3(&vel.v, &next.v);
    } else {
        scale_vec3(&vel.v, &vel.v, 1.0f / 30.0f);
    }
    flown = AMMO_DISTANCE_FLOWN(r);
    AMMO_DISTANCE_FLOWN(r) = flown + r->speed * (1.0f / 30.0f);
    add_vec3(&next.v, &pos.v, &vel.v);
    hit_actor = 0;
    hit = weapon_trace(a->owner, &pos.v, &next.v, (int *)&hit_actor, &point.v, &normal.v, 0, 1);
    if (hit > 0) {
        if (hit_actor == 0) {
            if (!(r->flags & 0x100000) && hit != 4) {
                RwRGBA colour_a;
                RwRGBA colour_b;

                colour_a = ammo_colour_impact;
                memset(&colour_b, 0, 4);
                colour_b.alpha = 128;
                if (hit == 3) {
                    colour_b.alpha = 32;
                    colour_b.red = 255;
                    colour_b.green = 255;
                    colour_b.blue = 255;
                }
                decal_add(&point.v, 6, &normal.v, (unsigned char *)&colour_a, 0.1f, (unsigned char *)&colour_b);
            }
            if (!(r->flags & 0x40)) {
                PaddedVec back;

                r->life_frames = 0;
                scale_vec3(&back.v, &vel.v, 0.01f);
                r->velocity.x = normal.v.x;
                r->velocity.y = normal.v.y;
                r->velocity.z = normal.v.z;
                sub_vec3(&point.v, &point.v, &back.v);
                AMMO_TARGET(a) = hit_actor;
            } else {
                PaddedVec old;
                PaddedVec bounce;

                set_vec3(&old.v, r->velocity.x, r->velocity.y, r->velocity.z);
                {
                    PaddedVec n;
                    PaddedVec v;

                    copy_vec3(&n.v, &normal.v);
                    set_vec3(&v.v, r->velocity.x, r->velocity.y, r->velocity.z);
                    vec3_reflect(&bounce.v, &n.v, &v.v);
                }
                r->velocity.x = bounce.v.x;
                r->velocity.y = bounce.v.y;
                r->velocity.z = bounce.v.z;
                {
                    PaddedVec step;

                    scale_vec3(&step.v, &bounce.v, 1.0f / 30.0f);
                    add_vec3(&point.v, &point.v, &step.v);
                }
                AMMO_DISTANCE_FLOWN(r) = r->speed * (1.0f / 30.0f);
                if (r->flags & 0x100) {
                    vec3_normalize_inline(&bounce.v);
                    if (AMMO_TARGET(a)) {
                        PaddedVec aim;
                        PaddedVec dir;

                        actor_send_message(AMMO_TARGET(a), a, MSG_AIM_POINT, (int)&aim, 0);
                        sub_vec3(&dir.v, &aim.v, &pos.v);
                        vec3_normalize_inline(&dir.v);
                        if (dir.v.x * bounce.v.x + dir.v.y * bounce.v.y + dir.v.z * bounce.v.z > 0.866f) {
                            copy_vec3(&bounce.v, &dir.v);
                            {
                                float x = dir.v.x * r->speed;
                                float y = dir.v.y * r->speed;
                                float z = dir.v.z * r->speed;

                                r->velocity.x = x;
                                r->velocity.y = y;
                                r->velocity.z = z;
                            }
                        }
                    }
                    weapon_orient_to_direction(a, &bounce.v);
                }
                {
                    PaddedVec place;

                    copy_vec3(&place.v, a->attach ? actor_target_position(a->attach) : &a->pos);
                    weapon_play_impact(&place.v, r->alt_shot && r->alt_hit_sound ? r->alt_hit_sound : r->hit_sound);
                }
            }
            copy_vec3(&a->pos, &point.v);
            a->flags |= ACTOR_MOVED;
        } else {
            copy_vec3(&a->pos, &point.v);
            a->flags |= ACTOR_MOVED;
            AMMO_TARGET(a) = hit_actor;
            r->life_frames = 0;
        }
    } else {
        copy_vec3(&a->pos, &next.v);
        a->flags |= ACTOR_MOVED;
        if (*(Actor **)&r->light) {
            Actor *child = *(Actor **)&r->light;

            copy_vec3(&child->pos, &next.v);
            child->flags |= ACTOR_MOVED;
        }
        if ((r->flags & 0x10) && (int)AMMO_DISTANCE_FLOWN(r) != (int)flown) {
            PaddedVec ahead;
            RwRGBA colour;

            if (a->attach)
                copy_vec3(&ahead.v, &((RwMatrix *)path_point_position(a->attach))->at);
            else
                copy_vec3(&ahead.v, &a->forward);
            colour.blue = r->tint;
            colour.green = (r->tint & 0xff00) >> 8;
            colour.red = r->tint >> 16;
            colour.alpha = 128;
            shot_smoke_streak(&next.v, &ahead.v, (unsigned char *)&colour, 0.1f, 1.0f, 0.0f, 1.0f, -128.0f, 0.25f, 0, 0.25f);
        }
    }
}
