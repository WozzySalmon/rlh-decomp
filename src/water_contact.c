/* water_contact 0x1e5f88: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its points are
 * 16-byte vectors in blocks of their own, copied and worked with whole-vector helpers, and the actor's facing is
 * copied in each arm, and it is built as C++).
 * An actor touches the water. Works out how far the actor moved this update (VU0 distance from its previous position
 * to its body position) and, when over 0.01, ripples the grid and plays the contact sound. For a cylinder grid it
 * pushes the actor back out to the cylinder's radius; for a plane it pushes it back to the surface along the bounce
 * direction. Both send message 0x39 (read back a float) and, past a limit, message 10 (a hit) to the actor. */
#define BUILT_AS_CXX
#include "water.h"
#include "actor_kind.h"
#include "collision.h"
#include "maths.h"
#include "player.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

/* Where an actor is: the point it is attached at, else its own position. */
#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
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

static __inline__ void neg_vec3(RwV3d *dst, RwV3d *v)
{
    float x = -v->x;
    float y = -v->y;
    float z = -v->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ float dot_vec3(RwV3d *a, RwV3d *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* Copies the way an actor faces: its attachment's `at` row, else its own. */
static __inline__ void actor_forward(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &path_point_position(a->attach)->at);
    else
        copy_vec3(o, &a->forward);
}

/* A double without its sign, as the game's own helper takes it (0 - x below 0). */
static __inline__ double size_of(double x)
{
    if (x < 0.0)
        x = 0.0 - x;
    return x;
}

/* Ripples the water where the actor stands and plays the contact sound. */
#define SPLASH() \
    { \
        water_add_ripple(grid, &apart.v, moved_by); \
        actor_play_sound(w->contact_sound, water, 0, 0.0f, 0.0f, 0); \
    }

void water_contact(Actor *water, Actor *other)
{
    WaterData *w = WATER_DATA(water);
    PaddedVec apart;             /* the actor from the water, 1 higher */
    PaddedVec now;
    float moved_by;
    int grid;                    /* 1-based */

    if (w->state == 2)
        return;
    if (!w->contact_flag && other->kind == KIND_CREATURE)
        return;
    sub_vec3(&apart.v, POSITION(other), POSITION(water));
    apart.v.y += 1.0f;
    body_offset_position(&now.v, other);
    {
        PaddedVec p;
        PaddedVec q;

        copy_vec3(&p.v, &now.v);
        copy_vec3(&q.v, &other->last_pos);
        moved_by = vec3_distance_inline(&p.v, &q.v);
    }
    grid = w->grid;
    if (w->type == 0x5f) {
        if (moved_by > 0.01)
            SPLASH()
        return;
    }
    int slot = grid - 1;
    if ((water_grids + slot)->shape == 1) {
        PaddedVec back;
        PaddedVec out;
        float offset;
        float radius;
        float distance;

        sub_vec3(&back.v, &other->last_pos, &now.v);
        sub_vec3(&out.v, &now.v, POSITION(water));
        offset = (water_grids + slot)->offset;
        radius = ((Body *)other->body)->radius;
        distance = vu0_sqrt(out.v.x * out.v.x + out.v.z * out.v.z);
        if (moved_by > 0.01)
            SPLASH()
        if (distance > 1e-6 && distance < offset + radius) {
            float scale = (offset + radius) / distance;
            PaddedVec to;
            float speed;

            to.v.x = other->last_pos.x + back.v.x * scale;
            to.v.y = now.v.y;
            to.v.z = other->last_pos.z + back.v.z * scale;
            actor_move_body(other, &other->last_pos);   /* the last position, not `to` (verified) */
            speed = 0.0f;
            actor_send_message(other, water, MSG_MOVE_SPEED, (int)&speed, 0);
            if (speed > 1.5f) {
                int hit[3] __attribute__((aligned(16)));

                hit[0] = 0;
                hit[1] = 5;
                hit[2] = 0x446;
                actor_send_message(other, water, MSG_HIT, (int)hit, 0);
            }
        }
    } else {
        PaddedVec normal;
        PaddedVec way;
        float distance_last;
        float distance_now;
        float reach;

        copy_vec3(&normal.v, &water_grids[grid - 1].normal);
        sub_vec3(&way.v, POSITION(water), &now.v);
        vec3_normalize_inline(&way.v);
        distance_last = water_plane_distance(&other->last_pos, &water_grids[grid - 1].normal, (water_grids + slot)->offset);
        distance_now = water_plane_distance(POSITION(other), &water_grids[grid - 1].normal, (water_grids + slot)->offset);
        reach = body_radius(other);
        if (other->kind == KIND_PLAYER && ((Player *)other)->armed) {
            float partly;
            float ahead;

            if (dot_vec3(&normal.v, &way.v) < 0.0f) {
                PaddedVec turned;

                neg_vec3(&turned.v, &normal.v);
                copy_vec3(&normal.v, &turned.v);
            }
            {
                PaddedVec f1;
                PaddedVec f2;
                PaddedVec f3;

                actor_forward(&f1.v, other);
                partly = f1.v.x * normal.v.x;
                actor_forward(&f2.v, other);
                partly += f2.v.y * normal.v.y;
                actor_forward(&f3.v, other);
                ahead = partly + f3.v.z * normal.v.z;
            }
            if (ahead > 0.0f)
                reach += ahead;
        }
        if (w->type != 0x62) {
            if (moved_by > 0.01) {
                double depth = distance_now;

                if (depth < 0.0)
                    depth = 0.0 - depth;
                if (depth < reach + 0.1f)
                    SPLASH()
            }
        }
        {
            float depth_now = __builtin_fabsf(distance_now);

            if (depth_now < reach && __builtin_fabsf(distance_last - distance_now) > 1e-6) {
                PaddedVec to;
                PaddedVec step;
                PaddedVec bounce;
                float depth_last;
                float part;
                float rest;
                float speed;

                sub_vec3(&step.v, &now.v, &other->last_pos);
                depth_last = __builtin_fabsf(distance_last);
                part = (depth_last - reach) / (depth_last - depth_now);
                {
                    PaddedVec n;
                    PaddedVec v;

                    copy_vec3(&n.v, &water_grids[grid - 1].normal);
                    copy_vec3(&v.v, &step.v);
                    vec3_bounce_off_plane(&bounce.v, &n.v, &v.v, 1.0f);
                }
                rest = 1.0f - part;
                to.v.x = other->last_pos.x + step.v.x * part + bounce.v.x * rest;
                to.v.y = now.v.y;
                to.v.z = other->last_pos.z + step.v.z * part + bounce.v.z * rest;
                actor_move_body(other, &to.v);
                speed = 0.0f;
                actor_send_message(other, water, MSG_MOVE_SPEED, (int)&speed, 0);
                if (w->type != 0x62) {
                    int hit[3] __attribute__((aligned(16)));

                    hit[0] = 0;
                    hit[1] = 5;
                    hit[2] = 0x446;
                    actor_send_message(other, water, MSG_HIT, (int)hit, 0);
                }
            }
        }
    }
}
