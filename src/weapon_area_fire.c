/* weapon_area_fire 0x147000: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is
 * scoped 16-byte vectors with inline helpers, and the matrix is set by RenderWare's own do / while macro, and it is
 * built as C++).
 * A shot that hurts everything in front of the weapon (the flamethrower / shotgun-style area attack; `alt` picks the
 * alternate fire's numbers). Actors within range (lock_range) and the cone (fire_range, degrees) with a clear line
 * of sight (no wall, no door / pillar / kind 0x44 actor between) are hurt by message 10 (damage, hit_kind, 0): the
 * full damage out to alt_inner_radius, less (distance - that) x falloff beyond, with the hit sound; water (kind 0x18)
 * gets a ripple instead. Then: hit_kind 10 adds a wave at the muzzle (near or far by range 10); otherwise, when
 * nothing was hit, 10 (20 for the alternate) rays with a bell-shaped spread leave sparks and a decal where they
 * strike the world. Verified from the disassembly; roles inferred. */
#define BUILT_AS_CXX
#include "weapon.h"
#include "actor_kind.h"
#include "attach.h"
#include "bolt.h"
#include "camera_actor.h"
#include "collision.h"
#include "creature.h"
#include "decal.h"
#include "fx.h"
#include "maths.h"
#include "rand.h"
#include "renderware.h"
#include "system.h"
#include "water.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

/* The weapon data block at actor +0x168, only the words this function reads. */
typedef struct AreaData {
    int model;                   /* +0x00 as weapon.h's Weapon at this offset (verified: offsets) */
    int section;                 /* +0x04 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_08[0x0c];       /* +0x08 nothing uses it by name; its meaning is open */
    int stack_count;             /* +0x14 as weapon.h's Weapon at this offset (verified: offsets) */
    float pickup_size;           /* +0x18 as weapon.h's Weapon at this offset (verified: offsets) */
    unsigned int mode_flags;     /* +0x1c */
    unsigned int tint;           /* +0x20 as weapon.h's Weapon at this offset (verified: offsets) */
    int ammo;                    /* +0x24 as weapon.h's Weapon at this offset (verified: offsets) */
    int cost;                    /* +0x28 as weapon.h's Weapon at this offset (verified: offsets) */
    int damage;                  /* +0x2c */
    int hit_kind;                /* +0x30 */
    float lock_range;            /* +0x34 */
    float inner_radius;          /* +0x38 as weapon.h's Weapon at this offset (verified: offsets) */
    float falloff;               /* +0x3c */
    float fire_rate;             /* +0x40 as weapon.h's Weapon at this offset (verified: offsets) */
    int capacity;                /* +0x44 as weapon.h's Weapon at this offset (verified: offsets) */
    int burst_limit;             /* +0x48 as weapon.h's Weapon at this offset (verified: offsets) */
    float fire_range;            /* +0x4c the cone, degrees */
    int projectile_type;         /* +0x50 the projectile type handed to ammo_create, 0 none; 0x71 also picks shell
                                  * model 0x77 (verified: weapon_spawn_projectile, weapon_eject_shell) */
    char unknown_54[0x04];       /* +0x54 nothing uses it by name; its meaning is open */
    int alt_cost;                /* +0x58 as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_damage;              /* +0x5c */
    int alt_hit_kind;            /* +0x60 */
    float alt_lock_range;        /* +0x64 */
    float inner;                 /* +0x68 the alternate's full-damage range, used for both */
    float alt_falloff;           /* +0x6c */
    float alt_fire_rate;         /* +0x70 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_74[0x04];       /* +0x74 nothing uses it by name; its meaning is open */
    int alt_burst_limit;         /* +0x78 as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_fire_range;        /* +0x7c */
    int alt_projectile_type;     /* +0x80 the alternate fire's projectile type handed to ammo_create, 0 none; 0x71 also
                                  * picks shell model 0x77 (verified: weapon_spawn_projectile, weapon_eject_shell) */
    char unknown_84[0x04];       /* +0x84 nothing uses it by name; its meaning is open */
    float knockback;             /* +0x88 as weapon.h's Weapon at this offset (verified: offsets) */
    int max_damage;              /* +0x8c as weapon.h's Weapon at this offset (verified: offsets) */
    int max_capacity;            /* +0x90 as weapon.h's Weapon at this offset (verified: offsets) */
    int max_burst_limit;         /* +0x94 as weapon.h's Weapon at this offset (verified: offsets) */
    int fire_effect;             /* +0x98 as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_fire_effect;         /* +0x9c as weapon.h's Weapon at this offset (verified: offsets) */
    int fire_sound;              /* +0xa0 as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_fire_sound;          /* +0xa4 as weapon.h's Weapon at this offset (verified: offsets) */
    int reload_sound;            /* +0xa8 as weapon.h's Weapon at this offset (verified: offsets) */
    int hit_sound;               /* +0xac */
    int alt_hit_sound;           /* +0xb0 */
    int variant_sound;           /* +0xb4 */
    int alt_variant_sound;       /* +0xb8 */
} AreaData;

typedef struct { RwMatrix m; } __attribute__((aligned(16))) AlignedMatrix;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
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

static __inline__ void neg_vec3(RwV3d *dst, RwV3d *src)
{
    float x = -src->x;
    float y = -src->y;
    float z = -src->z;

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

/* The distance between two points, each copied first. */
static __inline__ float point_distance(RwV3d *p, RwV3d *q)
{
    RwV3d a;
    RwV3d b;

    copy_vec3(&a, p);
    copy_vec3(&b, q);
    return vec3_distance_inline(&a, &b);
}

/* o = the actor's facing x k, worked out in a vector of its own. */
static __inline__ void ahead_by(RwV3d *o, Actor *a, float k)
{
    RwV3d p;
    RwV3d f;

    if (a->attach)
        copy_vec3(&f, &((RwMatrix *)path_point_position(a->attach))->at);
    else
        copy_vec3(&f, &a->forward);
    scale_vec3(&p, &f, k);
    copy_vec3(o, &p);
}

void weapon_area_fire(Weapon *weapon, int alt, Actor *holder)
{
    AreaData *data;
    PaddedVec pos;
    CreatureHit hit;
    PaddedVec fwd;
    PaddedVec end;
    PaddedVec away;
    ActorQuery query;
    Actor *other;
    int damage;
    int hits;
    float range;
    float cone;
    float inner;
    float falloff;

    copy_vec3(&pos.v, weapon->actor.attach ? actor_target_position(weapon->actor.attach) : &weapon->actor.pos);
    data = (AreaData *)ACTOR_DATA(&weapon->actor);
    if (alt)
        hit.type = data->alt_hit_kind;
    else
        hit.type = data->hit_kind;
    hit.joint = 0;
    range = alt ? data->alt_lock_range : data->lock_range;
    cone = alt ? data->alt_fire_range : data->fire_range;
    inner = data->inner;
    damage = alt ? data->alt_damage : data->damage;
    falloff = alt ? data->alt_falloff : data->falloff;
    if (weapon->actor.attach)
        copy_vec3(&fwd.v, &((RwMatrix *)path_point_position(weapon->actor.attach))->at);
    else
        copy_vec3(&fwd.v, &weapon->actor.forward);
    end.v.x = pos.v.x + range * fwd.v.x;
    end.v.y = pos.v.y + range * fwd.v.y;
    end.v.z = pos.v.z + range * fwd.v.z;
    neg_vec3(&away.v, &fwd.v);
    hits = 0;
    actor_query_init_ret(&query, (int)&weapon->actor, &pos.v, range, cone);
    actor_query_set_filter(&query, 0x24);
    actor_query_set_options(&query, 1);
    if (holder)
        actor_query_set_field_44(&query, holder);
    while ((other = actor_query_iterate(&query)) != 0) {
        PaddedVec target;
        PaddedVec point;
        PaddedVec unused;
        Actor *blocker;
        float distance;

        copy_vec3(&target.v, other->attach ? actor_target_position(other->attach) : &other->pos);
        {
            float h = other->height;

            if (target.v.y < pos.v.y) {
                if (target.v.y + h < pos.v.y)
                    target.v.y += h;
                else
                    target.v.y = pos.v.y;
            }
        }
        if (!collision_line_clear(&target.v, &pos.v))
            continue;
        blocker = actor_segment_query(0, weapon->actor.attach ? actor_target_position(weapon->actor.attach) : &weapon->actor.pos,
                                      other->attach ? actor_target_position(other->attach) : &other->pos, &point.v, 56, 1e37f);
        if (blocker && blocker != other
            && (blocker->kind == KIND_DOOR || blocker->kind == KIND_WATER || blocker->kind == KIND_INVISIBLE_DOOR))
            continue;
        distance = point_distance(&pos.v, &target.v);
        if (other->kind == KIND_WATER && water_segment_test(other, &pos.v, &end.v, &point.v)) {
            float strength = 1.0f;

            if (!(distance < inner))
                strength = 1.0f - (distance - inner) / (range - inner);
            water_shot_ripple(other, &point.v, strength * 2.0f);
        } else {
            if (distance <= inner)
                hit.damage = damage;
            else
                hit.damage = (unsigned int)((float)damage - (distance - inner) * falloff);
            if (hit.damage > 0) {
                if (other->class_flags == 4) {
                    int sound;

                    if (alt == 0 || (sound = data->alt_variant_sound) == 0)
                        sound = data->variant_sound;
                    weapon_play_impact_variant(other, sound);
                } else {
                    PaddedVec where;

                    copy_vec3(&where.v, other->attach ? actor_target_position(other->attach) : &other->pos);
                    weapon_play_impact(&where.v, alt && data->alt_hit_sound ? data->alt_hit_sound : data->hit_sound);
                }
                actor_send_message(other, &weapon->actor, MSG_HIT, (int)&hit, 0);
            }
        }
        hits++;
    }
    if (hit.type == 10) {
        AlignedMatrix src;
        PaddedVec muzzle;
        RwV3d place;
        PaddedVec gap;
        AlignedMatrix rows;
        AlignedMatrix wave;

        src = *(AlignedMatrix *)(weapon->actor.attach ? path_point_position(weapon->actor.attach) : (RwMatrix *)&weapon->actor.right);
        weapon_muzzle_position(weapon, &muzzle.v);
        do {   /* RenderWare's set-to-identity, a do / while macro (inferred: the scheduler stops at it) */
            rows.m.right.x = rows.m.up.y = rows.m.at.z = 1.0f;
            rows.m.right.y = rows.m.right.z = rows.m.up.x = 0.0f;
            rows.m.up.z = rows.m.at.x = rows.m.at.y = 0.0f;
            rows.m.pos.x = rows.m.pos.y = rows.m.pos.z = 0.0f;
            rows.m.flags |= 0x20003;
        } while (0);
        rows.m.right = wave_row_right.v;
        rows.m.up = wave_row_up.v;
        rows.m.at = wave_row_at.v;
        wave = src;
        place = muzzle.v;
        wave.m.pos = place;
        RwMatrixMultiply(&wave.m, &rows.m, &wave.m);
        if (range >= 10.0f) {
            if (alt == 0)
                wave_add_far(&wave.m);
            else
                wave_add_far_alt(&wave.m);
        } else {
            if (alt == 0)
                wave_add_near(&wave.m);
            else
                wave_add_near_alt(&wave.m);
        }
    } else if (hits == 0) {
        PaddedVec ray;
        PaddedVec point;
        PaddedVec to;
        PaddedVec normal;

        ahead_by(&ray.v, &weapon->actor, range);
        {
            int n = alt ? 20 : 10;
            int i;
            PaddedVec muzzle;
            float angle = alt ? data->alt_fire_range : data->fire_range;
            float spread = data->lock_range * sin_table[(int)(angle * 0.25f * 2048.0f / 360.0f) & 0x7ff];

            weapon_muzzle_position(weapon, &muzzle.v);
            for (i = 0; i < n; i++) {
                PaddedVec r;
                float fraction;
                int surface;
                int kind;

                add_vec3(&r.v, &muzzle.v, &ray.v);
                copy_vec3(&to.v, &r.v);
                to.v.x += rand_bell() * spread;
                to.v.y += rand_bell() * spread;
                to.v.z += rand_bell() * spread;
                surface = 0;
                {
                    int index = actor_target_index(&weapon->actor);
                    PaddedVec p;
                    PaddedVec q;

                    copy_vec3(&p.v, &muzzle.v);
                    copy_vec3(&q.v, &to.v);
                    kind = collision_trace_ray_surface(&p.v, &q.v, &point.v, &normal.v, &fraction, &surface, 0, index);
                }
                if (kind) {
                    kind = hit_surface_word((int *)surface);
                    if (kind != 3 && kind != 0) {
                        RwRGBA colour;
                        float size;

                        memset(&colour, 0, 4);
                        colour.alpha = 255;
                        if (kind == 2) {
                            colour.alpha = 32;
                            colour.red = 255;
                            colour.green = 255;
                            colour.blue = 255;
                        }
                        impact_sparks(&point.v, 2, 0.5f, 40, 0.9810000658035278f, (unsigned char *)&colour, 0, 0, 1);
                        size = (rand_bell() * 0.5f + 1.0f) * 0.025f;
                        if (kind == 2) {
                            size += size;
                            colour.alpha = 64;
                        }
                        decal_add(&point.v, data->mode_flags & 0x100 ? 6 : 10, &normal.v, (unsigned char *)&colour, size, 0);
                    }
                }
            }
        }
    }
}
