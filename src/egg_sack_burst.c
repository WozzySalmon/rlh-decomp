/* egg_sack_burst 0x12e840: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is
 * scoped 16-byte vectors with inline helpers, its colours and vectors go to explosion_spawn as copies made at the
 * call, and it is built as C++).
 * A landed egg sack bursts. It starts its effect (or an explosion of its radius), stops its sound and plays the
 * burst sound, sets flag 0x80, and sends hit message 10 (burst_damage, type 4) to every actor of filter 0xa7 within
 * its radius that has a clear line (the height clamped into the actor's). The camera shakes by how close it is. If
 * it has a hatchling declaration and fewer than hatch_limit hatchlings exist, it makes up to hatch_count of them in
 * a ring 1.5 round the sack, each only where the player can see it (clear lines), facing the player, told message
 * 0x6d with its spot, destroyed through egg_hatchling_delete. Last it puts the sack back at its start, marks it
 * moved, clears its table slot's dropped word and sets state 1. (verified from the disassembly) */
#define BUILT_AS_CXX
#include "egg.h"
#include "creature.h"
#include "camera.h"
#include "camera_actor.h"
#include "collision.h"
#include "player.h"
#include "maths.h"
#include "sound.h"
#include "system.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

/* The sack's data block at actor +0x168, only the words this function reads. */
typedef struct SackData {
    char unknown_00[0x14];       /* +0x00 words this function does not read (verified: no use found) */
    int burst_effect;            /* +0x14 */
    float burst_radius;          /* +0x18 */
    int burst_damage;            /* +0x1c */
    float scale;                 /* +0x20 (+0x188) EggSack.scale */
    float gravity;               /* +0x24 (+0x18c) EggSack.gravity */
    char unknown_28[0x08];       /* +0x28 not read here */
    int hatch_count;             /* +0x30 */
    int hatch_decl;              /* +0x34 */
    int hatch_limit;             /* +0x38 */
    char unknown_3c[0x44 - 0x3c];   /* +0x3c words this function does not read (verified: no use found) */
    int sound;                   /* +0x44 */
    char unknown_48[0x04];       /* +0x48 not read here */
    float fall_speed;            /* +0x4c (+0x1b4) EggSack.fall_speed */
    RwV3d start;                 /* +0x50 */
} SackData;

/* A hatchling's data block, only the word this function sets. */
typedef struct HatchData {
    int template_model;          /* +0x00 (+0x168) Creature.template_model */
    int section;                 /* +0x04 (+0x16c) Creature.section */
    unsigned int life_flags;     /* +0x08 */
} HatchData;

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

/* The distance between two points, each copied first. */
static __inline__ float point_distance(RwV3d *p, RwV3d *q)
{
    RwV3d a;
    RwV3d b;

    copy_vec3(&a, p);
    copy_vec3(&b, q);
    return vec3_distance_inline(&a, &b);
}

/* Sets bits in the hatchling's flags. Stored as a pointer: the original keeps this store apart from the word stores
 * round it (verified order; a plain word store or a bit field gives another order). */
static __inline__ void hatch_set_flag(Actor *h, unsigned int bits)
{
    HatchData *d = (HatchData *)ACTOR_DATA(h);

    *(void **)&d->life_flags = (void *)(d->life_flags | bits);
}

void egg_sack_burst(Actor *actor)
{
    SackData *data = (SackData *)ACTOR_DATA(actor);
    PaddedVec pos;
    float radius;
    int damage;
    int slot;

    copy_vec3(&pos.v, actor->attach ? actor_target_position(actor->attach) : &actor->pos);
    radius = data->burst_radius;
    damage = data->burst_damage;
    pos.v.y += 0.1f;
    if (data->burst_effect) {
        effect_start(actor, data->burst_effect, &pos.v, 0, 0.0f, 0);
    } else {
        PaddedVec v3, v1, v2;
        RwRGBA colour_a, colour_b;

        set_vec3(&v3.v, 0.0f, 0.0f, 0.0f);
        set_vec3(&v1.v, 0.0f, 0.1f, 0.0f);
        set_vec3(&v2.v, 0.0f, 0.5f, 0.0f);
        colour_a = egg_burst_colour_a;
        colour_b = egg_burst_colour_b;
        {
            PaddedVec a0, a1, a2, a3;

            copy_vec3(&a0.v, &pos.v);
            copy_vec3(&a1.v, &v1.v);
            copy_vec3(&a2.v, &v2.v);
            copy_vec3(&a3.v, &v3.v);
            explosion_spawn(&a0.v, 0, radius, 0.333f, 1.0f, &a1.v, &a2.v, colour_a, colour_b, &a3.v, 0, 0);
        }
    }
    actor_sound_stop(data->sound, 0.0f);
    actor_play_sound(288, actor, 0, 0.0f, 0.0f, 0);
    {
        CreatureHit hit;
        ActorQuery query;
        Actor *other;

        hit.type = 4;
        hit.damage = damage;
        hit.joint = 0;
        actor->flags |= 0x80;
        actor_query_init_ret(&query, 0, &pos.v, radius, 360.0f);
        actor_query_set_filter(&query, 167);
        actor_query_set_options(&query, 1);
        while ((other = actor_query_iterate(&query)) != 0) {
            PaddedVec at;

            if (other == actor)
                continue;
            copy_vec3(&at.v, other->attach ? actor_target_position(other->attach) : &other->pos);
            {
                float h = other->height;

                if (at.v.y < pos.v.y) {
                    if (at.v.y + h < pos.v.y)
                        at.v.y += h;
                    else
                        at.v.y = pos.v.y;
                }
            }
            if (collision_line_clear(&at.v, &pos.v) && point_distance(&pos.v, &at.v) <= radius)
                actor_send_message(other, actor, MSG_HIT, (int)&hit, 0);
        }
        {
            PaddedVec d;
            PaddedVec centre;
            RwV3d *place = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            float amp;
            float far;

            camera_eye_position(&centre.v, &game_camera);
            sub_vec3(&d.v, place, &centre.v);
            far = d.v.x * d.v.x + d.v.z * d.v.z;
            if (far < 1.0f)
                far = 1.0f;
            amp = (1.0f - far / 100.0f) * 0.05f;
            if (amp > 0.0f)
                camera_shake(&game_camera, amp, 0.1f, 0.5f, 1.0f);
            if (data->hatch_decl >= 0 && data->hatch_count > 0 && data->hatch_limit > egg_hatchling_count) {
                int n = data->hatch_limit - egg_hatchling_count;
                int angle = 0;
                int step;
                int i;
                Actor *decl;
                PaddedVec player;
                PaddedVec ahead;
                PaddedVec side;

                if (data->hatch_count < n)
                    n = data->hatch_count;
                step = 0x7ff / n;
                decl = actor_by_decl_index(data->hatch_decl);
                copy_vec3(&centre.v, actor->attach ? actor_target_position(actor->attach) : &actor->pos);
                copy_vec3(&player.v, controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos);
                ahead.v.x = player.v.x - centre.v.x;
                ahead.v.y = 0.0f;
                ahead.v.z = player.v.z - centre.v.z;
                vec3_normalize_inline(&ahead.v);
                scale_vec3(&ahead.v, &ahead.v, 1.5f);
                side.v.x = -ahead.v.z;
                side.v.y = 0.0f;
                side.v.z = ahead.v.x;
                for (i = 0; i < n; i++) {
                    float s = sin_table[angle & 0x7ff];
                    float c = cos_table[angle & 0x7ff];
                    PaddedVec off;
                    PaddedVec spot;
                    PaddedVec a;
                    PaddedVec b;
                    PaddedVec e;

                    {
                        float sx = s * side.v.x;
                        float sy = s * side.v.y;
                        float sz = s * side.v.z;
                        float ax = c * ahead.v.x;
                        float ay = c * ahead.v.y;
                        float az = c * ahead.v.z;

                        set_vec3(&off.v, sx + ax, sy + ay, sz + az);
                    }
                    add_vec3(&spot.v, &centre.v, &off.v);
                    copy_vec3(&b.v, &player.v);
                    b.v.y += 0.5f;
                    copy_vec3(&a.v, &spot.v);
                    a.v.y += 0.5f;
                    copy_vec3(&e.v, &centre.v);
                    e.v.y += 0.5f;
                    if (collision_line_clear(&b.v, &a.v) && collision_line_clear(&b.v, &e.v)) {
                        PaddedVec way;
                        Actor *h;

                        sub_vec3(&way.v, &player.v, &spot.v);
                        vec3_normalize_inline(&way.v);
                        {
                            RwMatrix m;

                            matrix_from_direction(&m, &way.v);
                            h = actor_create(decl->kind, 0, &centre.v, &m, ACTOR_DATA(decl), 0, 0);
                        }
                        actor_send_message(h, 0, 0x6d, (int)&spot, 0);
                        if (egg_hatchling_callback == 0)
                            egg_hatchling_callback = h->destroy;
                        hatch_set_flag(h, 0x10000000);
                        h->destroy = egg_hatchling_delete;
                        egg_last_hatchling = h;
                        egg_hatchling_count++;
                        egg_drop_timer = 60.0f;
                        angle += step;
                    }
                }
            }
            slot = egg_sack_slot(actor);
            if (slot < 32) {
                set_vec3(&centre.v, data->start.x, data->start.y, data->start.z);
                actor_set_body_position(actor, &centre.v);
                actor->flags2 |= 0x40000;
                egg_sack_table[slot].dropped = 0;
                ((EggSack *)actor)->state = 1;
            }
        }
    }
}
