/* actor_spawn_gib_burst 0x18d850: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame
 * is scoped 16-byte vectors, the joint's place is worked out as in actor_joint_world_position, and actor_spawn_gibs
 * takes its scale fourth, and it is built as C++).
 * A burst of gibs from a destroyed character. Plays the hit sound (0xbb) and picks a colour (for kinds 5, 6 and 7:
 * the hit colour, scaled by the actor's tint unless that is white, or a fixed 0x3f7fff when flags2 has bit 2); then
 * `count` times it takes a random joint of the model (its world position; else the model's hold matrix applied to
 * the joint's local position and the actor's matrix; else the actor's own position raised by half its height) and
 * spawns a big gib (3 x half the body radius) and a small one (half the radius) from it, in opposite random
 * directions with speed scale x (1 + 0.5 x a bell-shaped random). The second argument (a position the callers pass)
 * is not read. Verified from the disassembly; roles inferred. */
#define BUILT_AS_CXX
#include "actor.h"
#include "actor_kind.h"
#include "anim_hierarchy_types.h"
#include "attach.h"
#include "body.h"
#include "joint_pose.h"
#include "gameplay.h"
#include "gib.h"
#include "maths.h"
#include "npc.h"
#include "rand.h"
#include "renderware.h"

typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void v3_copy(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ void v3_scale(RwV3d *o, RwV3d *v, float k)
{
    float x = k * v->x, y = k * v->y, z = k * v->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void v3_add(RwV3d *o, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x, y = a->y + b->y, z = a->z + b->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

/* o = v turned by m: x times the right row of m plus y times its up row plus z times its at row. */
static __inline__ void v3_rotate(RwV3d *o, RwV3d *v, RwMatrix *m)
{
    RwV3d sum2, sum1, a, b, c;

    v3_scale(&a, &m->right, v->x);
    v3_scale(&b, &m->up, v->y);
    v3_add(&sum1, &a, &b);
    v3_scale(&c, &m->at, v->z);
    v3_add(&sum2, &sum1, &c);
    v3_copy(o, &sum2);
}

/* o = v turned by m, plus the position of m. */
static __inline__ void v3_transform(RwV3d *o, RwV3d *v, RwMatrix *m)
{
    RwV3d sum3, sum2, sum1, a, b, c;

    v3_scale(&a, &m->right, v->x);
    v3_scale(&b, &m->up, v->y);
    v3_add(&sum1, &a, &b);
    v3_scale(&c, &m->at, v->z);
    v3_add(&sum2, &sum1, &c);
    v3_add(&sum3, &sum2, &m->pos);
    v3_copy(o, &sum3);
}

static __inline__ void set_vec3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* The world position of a frame of the actor's model: its place in the clump, or its own position through the model
 * record's axis matrix and the actor's matrix. */
static __inline__ PaddedVec joint_place(Actor *actor, void *frame)
{
    PaddedVec r;
    PaddedVec at;

    if ((model_records + actor->model)->root_motion != 0) {
        v3_copy(&at.v, &((RwMatrix *)RwFrameGetLTM(frame))->pos);
        v3_copy(&r.v, &at.v);
    } else {
        {
            PaddedVec local;
            PaddedVec moved;

            v3_copy(&local.v, &FRAME_MATRIX(frame)->pos);
            { v3_transform(&moved.v, &local.v, (RwMatrix *)(model_records + actor->model)->frame); }
            v3_copy(&at.v, &moved.v);
        }
        { v3_transform(&r.v, &at.v, (RwMatrix *)(actor->attach ? path_point_position(actor->attach) : (void *)&actor->right)); }
    }
    return r;
}

/* the position of the actor itself, raised by half its height (verified) */
static __inline__ PaddedVec body_centre(Actor *a)
{
    PaddedVec r;

    v3_copy(&r.v, a->attach ? actor_target_position(a->attach) : &a->pos);
    r.v.y += a->height * 0.5f;
    return r;
}

/* o = base plus `speed` along the direction of the two angles (2048 to the turn). */
static __inline__ void throw_velocity(RwV3d *o, RwV3d *base, float speed, int elevation, int azimuth)
{
    o->x = base->x + speed * sin_table[azimuth & 0x7ff] * sin_table[elevation & 0x7ff];
    o->y = base->y + speed * cos_table[elevation & 0x7ff];
    o->z = base->z + speed * cos_table[azimuth & 0x7ff] * sin_table[elevation & 0x7ff];
}

void actor_spawn_gib_burst(float scale, Actor *a, RwV3d *position, int count)
{
    PaddedVec from;
    unsigned int colour;
    int i;
    float half_radius;

    if (!actor_joint_world_position(a, 0x447, &from.v)) {
        v3_copy(&from.v, a->attach ? actor_target_position(a->attach) : &a->pos);
        from.v.y += a->height * 0.5f;
    }
    actor_play_sound(0xbb, a, 0, 0.0f, 0.0f, 0);
    if (a->kind == KIND_CREATURE || a->kind == KIND_PLAYER || a->kind == KIND_NPC) {
        if (!(a->flags2 & 2)) {
            unsigned int tint = a->tint;

            colour = ((Npc *)a)->hit_colour;
            if ((tint & 0xffffff) < 0xffffff) {
                unsigned int c = colour;
                unsigned int r = (int)((float)((c & 0xff) * (tint & 0xff)) / 255.0f);
                unsigned int g = (int)((float)(((c & 0xff00) >> 8) * ((tint & 0xff00) >> 8)) / 255.0f);
                unsigned int b = (int)((float)(((c & 0xff0000) >> 16) * ((tint & 0xff0000) >> 16)) / 255.0f);

                colour = (r & 0xff) + ((g & 0xff) << 8) + ((b & 0xff) << 16);
            }
        } else {
            colour = 0x3f7fff;
        }
    } else {
        colour = 0;
    }
    half_radius = body_radius(a) * 0.5f;
    for (i = 0; i < count; i++) {
        void *bone = anim_random_bone(a->anim);

        if (!bone) {
            v3_copy(&from.v, a->attach ? actor_target_position(a->attach) : &a->pos);
            from.v.y += a->height * 0.5f;
        } else {
            PaddedVec at;

            if ((model_records + a->model)->root_motion != 0) {
                v3_copy(&at.v, &((RwMatrix *)RwFrameGetLTM(bone))->pos);
                v3_copy(&from.v, &at.v);
            } else {
                {
                    PaddedVec local;
                    PaddedVec moved;

                    v3_copy(&local.v, &FRAME_MATRIX(bone)->pos);
                    { v3_transform(&moved.v, &local.v, (RwMatrix *)(model_records + a->model)->frame); }
                    v3_copy(&at.v, &moved.v);
                }
                { v3_transform(&from.v, &at.v, (RwMatrix *)(a->attach ? path_point_position(a->attach) : (void *)&a->right)); }
            }
        }
        {
            PaddedVec base;
            PaddedVec velocity;
            int elevation;
            int azimuth;
            float speed;

            base.v.x = 0.0f;
            base.v.y = 0.0f;
            base.v.z = 0.0f;
            elevation = (int)(rand_float_range(base.v.x, 45.0f) * 2048.0f / 360.0f);
            azimuth = rand_angle();
            speed = rand_bell() * 0.5f * scale + scale;
            throw_velocity(&velocity.v, &base.v, speed, elevation, azimuth);
            actor_spawn_gibs(a, &from.v, &velocity.v, half_radius * 3.0f, colour);
            azimuth = 0x7ff - azimuth;
            elevation = 0x7ff - elevation;
            throw_velocity(&velocity.v, &base.v, speed, elevation, azimuth);
            actor_spawn_gibs(a, &from.v, &velocity.v, half_radius, colour);
        }
    }
}
