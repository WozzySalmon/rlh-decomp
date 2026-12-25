/* weapon_spawn_projectile 0x148558: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame
 * is scoped 16-byte vectors with inline helpers, and three of its words are enumerations, and it is built as C++).
 * Fires one projectile (an ammo actor) from a weapon. The type is the weapon's projectile_type (alt_projectile_type for the
 * alternate fire, mode_flags negative); 0 spawns nothing. Unless `position` is given the shot starts at the muzzle
 * and a line from the holder to just past it is traced: a hit in the way makes the shot detonate at once at the
 * holder's position (the actor is deleted, 0 returned); anything else the trace reports returns 0. The aim matrix
 * comes from `dir` if given, else from the holder's matrix, turned to face `target`'s answer to message 0x7e when it
 * is within ~16 degrees. Type 128 also adds a wave at the muzzle. Several shots at once (burst counter >= 2) scatter
 * the aim by bell-curved angles. The new actor's record is the weapon's numbers (or a copy of `tmpl`), its sound is
 * started, and message 1 is sent to it. */
#define BUILT_AS_CXX
#include "weapon.h"
#include "ammo.h"
#include "attach.h"
#include "player.h"
#include "rand.h"
#include "renderware.h"
#include "bolt.h"
#include "maths.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

/* Three of the words are enumerations (inferred: the original reads and stores them past stores of plain ints, which
 * the compiler does only for another type). */
typedef enum HitKind { HIT_NONE = 0, HIT_LAST = 0x7fffffff } HitKind;
typedef enum ModeFlags { MODE_NONE = 0, MODE_ALT = 0x80000000 } ModeFlags;
typedef enum ActorFlags { FLAG_NONE = 0, FLAG_LAST = 0x80000000 } ActorFlags;

/* The weapon data block at actor +0x168, only the words this function reads. */
typedef struct ShotData {
    int model;                   /* +0x00 as weapon.h's Weapon at this offset (verified: offsets) */
    int section;                 /* +0x04 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_08[0x0c];       /* +0x08 nothing uses it by name; its meaning is open */
    int stack_count;             /* +0x14 as weapon.h's Weapon at this offset (verified: offsets) */
    float pickup_size;           /* +0x18 as weapon.h's Weapon at this offset (verified: offsets) */
    ModeFlags mode_flags;     /* +0x1c */
    unsigned int tint;           /* +0x20 */
    int ammo;                    /* +0x24 as weapon.h's Weapon at this offset (verified: offsets) */
    int cost;                    /* +0x28 as weapon.h's Weapon at this offset (verified: offsets) */
    int damage;                  /* +0x2c */
    HitKind hit_kind;                /* +0x30 */
    float lock_range;            /* +0x34 as weapon.h's Weapon at this offset (verified: offsets) */
    float inner_radius;          /* +0x38 full-damage radius, copied to the record's +0x30 (verified) */
    float falloff;               /* +0x3c damage lost per unit beyond it, truncated into the record's +0x34 (verified) */
    float fire_rate;             /* +0x40 as weapon.h's Weapon at this offset (verified: offsets) */
    int capacity;                /* +0x44 as weapon.h's Weapon at this offset (verified: offsets) */
    int burst_limit;             /* +0x48 */
    float fire_range;            /* +0x4c as weapon.h's Weapon at this offset (verified: offsets) */
    int projectile_type;         /* +0x50 the projectile type handed to ammo_create, 0 none; 0x71 also picks shell
                                  * model 0x77 (verified: weapon_spawn_projectile, weapon_eject_shell) */
    char unknown_54[0x04];       /* +0x54 nothing uses it by name; its meaning is open */
    int alt_cost;                /* +0x58 as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_damage;              /* +0x5c */
    HitKind alt_hit_kind;            /* +0x60 */
    float alt_lock_range;        /* +0x64 as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_inner_radius;      /* +0x68 (verified) */
    float alt_falloff;           /* +0x6c (verified) */
    float alt_fire_rate;         /* +0x70 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_74[0x04];       /* +0x74 nothing uses it by name; its meaning is open */
    int alt_burst_limit;         /* +0x78 */
    float alt_fire_range;        /* +0x7c as weapon.h's Weapon at this offset (verified: offsets) */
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
    int creature_hit_sound;      /* +0xb4 copied to the record's +0xa4, the sound of a hit on a creature (verified) */
    int alt_creature_hit_sound;  /* +0xb8 copied to the record's +0xa8, the alternate shot's (verified) */
    int recharge_rate;           /* +0xbc as weapon.h's Weapon at this offset (verified: offsets) */
    float lock_duration;         /* +0xc0 */
    char unknown_c4[0x04];       /* +0xc4 nothing uses it by name; its meaning is open */
    float wait;                  /* +0xc8 as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_wait;              /* +0xcc as weapon.h's Weapon at this offset (verified: offsets) */
    int counter;                 /* +0xd0 */
    int alt_counter;             /* +0xd4 */
    Actor *effect_actor;         /* +0xd8 as weapon.h's Weapon at this offset (verified: offsets) */
    float effect_timer;          /* +0xdc as weapon.h's Weapon at this offset (verified: offsets) */
    int effect_handle;           /* +0xe0 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_e4[0x04];       /* +0xe4 nothing uses it by name; its meaning is open */
    int beam;                    /* +0xe8 as weapon.h's Weapon at this offset (verified: offsets) */
    int shots_fired;             /* +0xec as weapon.h's Weapon at this offset (verified: offsets) */
    Actor *last_hit;             /* +0xf0 as weapon.h's Weapon at this offset (verified: offsets) */
    float lock_timer;            /* +0xf4 */
} ShotData;

typedef struct { RwMatrix m; } __attribute__((aligned(16))) AlignedMatrix;

/* The actor holding the weapon: the one it is attached to, else its owner. */
static __inline__ Actor *holder_of(Actor *a)
{
    if (a->attach)
        return ((Attach *)a->attach)->parent;
    return a->owner;
}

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

Actor *weapon_spawn_projectile(Weapon *weapon, Actor *target, RwV3d *position, RwV3d *dir, AmmoRecord *tmpl)
{
    ShotData *data = (ShotData *)ACTOR_DATA(&weapon->actor);
    AlignedMatrix aim;
    PaddedVec muzzle;
    AmmoRecord *r;
    Actor *shot;
    int alt = (unsigned int)data->mode_flags >> 31;
    int hit = 0;
    int hit_actor = 0;
    int burst;
    int type;
    HitKind kind;

    if (alt == 0) {
        burst = 1;
        if (data->burst_limit >= 2)
            burst = data->counter;
        type = data->projectile_type;
    } else {
        burst = 1;
        if (data->alt_burst_limit >= 2)
            burst = data->alt_counter;
        type = data->alt_projectile_type;
    }
    if (type == 0)
        return 0;
    if (position) {
        set_vec3(&muzzle.v, position->x, position->y, position->z);
    } else {
        PaddedVec from;
        PaddedVec actor_point;
        PaddedVec point;
        PaddedVec to;
        Actor *owner;
        Actor *shooter;
        int met;

        weapon_muzzle_position(weapon, &muzzle.v);
        owner = holder_of(&weapon->actor);
        shooter = owner ? owner : &weapon->actor;
        copy_vec3(&from.v, owner ? (owner->attach ? actor_target_position(owner->attach) : &owner->pos)
                                 : (weapon->actor.attach ? actor_target_position(weapon->actor.attach) : &weapon->actor.pos));
        from.v.y = muzzle.v.y;
        {
            PaddedVec step;
            PaddedVec d;

            sub_vec3(&d.v, &muzzle.v, &from.v);
            scale_vec3(&step.v, &d.v, 1.1f);
            add_vec3(&to.v, &from.v, &step.v);
        }
        met = weapon_trace(shooter, &from.v, &to.v, &hit_actor, &actor_point.v, &point.v, 0, 0);
        if (met == 1)
            hit = 1;
        else if (met != 0)
            return 0;
    }
    if (dir) {
        matrix_from_direction(&aim.m, dir);
    } else if (target && position == 0) {
        PaddedVec at;
        PaddedVec way;

        actor_send_message(target, &weapon->actor, MSG_AIM_POINT, (int)&at, 0);
        sub_vec3(&way.v, &at.v, &muzzle.v);
        vec3_normalize_inline(&way.v);
        {
            PaddedVec f;

            if (weapon->actor.attach)
                copy_vec3(&f.v, &((RwMatrix *)path_point_position(weapon->actor.attach))->at);
            else
                copy_vec3(&f.v, &weapon->actor.forward);
            if (way.v.x * f.v.x + way.v.y * f.v.y + way.v.z * f.v.z > 0.96f)
                matrix_from_direction(&aim.m, &way.v);
            else
                matrix_copy(&aim, weapon->actor.attach ? path_point_position(weapon->actor.attach) : (RwMatrix *)&weapon->actor.right);
        }
    } else {
        matrix_copy(&aim, weapon->actor.attach ? path_point_position(weapon->actor.attach) : (RwMatrix *)&weapon->actor.right);
    }
    if (type == 128) {
        AlignedMatrix rows;
        RwV3d place;
        AlignedMatrix wave;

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
        wave = aim;
        place = muzzle.v;
        wave.m.pos = place;
        RwMatrixMultiply(&wave.m, &rows.m, &wave.m);
        if (alt == 0)
            wave_add_near(&wave.m);
        else
            wave_add_near_alt(&wave.m);
    }
    if (burst >= 2) {
        float spread = (float)data->counter / 5.0f;
        int pitch = (int)(spread * rand_bell() * 2048.0f / 360.0f);
        int yaw = (int)(spread * rand_bell() * 2048.0f / 360.0f);
        AlignedMatrix turned;

        matrix_turn_y(&turned.m, weapon->actor.attach ? path_point_position(weapon->actor.attach) : (RwMatrix *)&weapon->actor.right, yaw);
        matrix_turn_x(&aim.m, &turned.m, pitch);
    }
    shot = ammo_create(type, &muzzle.v, &aim.m);
    r = &((Ammo *)shot)->r;
    r->sound_loop = actor_play_sound(r->flight_sound, shot, 0, 0.0f, 0.0f, 0);
    if (tmpl) {
        int trail = r->trail;
        PaddedVec f;

        if (shot->attach)
            copy_vec3(&f.v, &((RwMatrix *)path_point_position(shot->attach))->at);
        else
            copy_vec3(&f.v, &shot->forward);
        *r = *tmpl;
        r->trail = trail;
        r->velocity.x = tmpl->speed * f.v.x;
        r->velocity.y = tmpl->speed * f.v.y;
        r->velocity.z = tmpl->speed * f.v.z;
        r->creature_hit_sound = tmpl->creature_hit_sound;
        r->hit_sound = tmpl->hit_sound;
        r->alt_creature_hit_sound = tmpl->alt_creature_hit_sound;
        r->alt_hit_sound = tmpl->alt_hit_sound;
    } else {
        r->creature_hit_sound = data->creature_hit_sound;
        r->hit_sound = data->hit_sound;
        r->alt_creature_hit_sound = data->alt_creature_hit_sound;
        r->alt_hit_sound = data->alt_hit_sound;
        if (alt == 0) {
            r->alt_shot = 0;
            r->damage = data->damage;
            r->falloff = (int)data->falloff;
            r->blast_inner = data->inner_radius;
            kind = data->hit_kind;
            if (kind != 0)
                r->hit_type = kind;
        } else {
            r->alt_shot = 1;
            r->damage = data->alt_damage;
            r->falloff = (int)data->alt_falloff;
            r->blast_inner = data->alt_inner_radius;
            kind = data->alt_hit_kind;
            if (kind != 0)
                r->hit_type = kind;
            if (data->mode_flags & 0x2000) {
                r->life_frames = -1;
                r->speed = 8.0f;
                guided_projectile = (int)shot;
            }
        }
    }
    if (r->type == 110) {
        r->blast_radius = 4.0f;
    } else {
        if (r->falloff != 0)
            r->blast_radius = r->blast_inner * 4.0f;
        else
            r->blast_radius = r->blast_inner;
    }
    if (data->mode_flags & 0x900) {
        r->flags |= 4;
        r->tint = data->tint;
    } else {
        if (r->flags & 0x34)
            r->tint = data->tint;
        else
            r->tint = 0xffffff;
    }
    if (weapon->lock_target && (data->mode_flags & 0x400) && &weapon->actor != (Actor *)guided_projectile) {
        if (data->lock_duration == 0.0f || data->lock_timer == 0.0f)
            AMMO_TARGET(shot) = target;
        else
            AMMO_TARGET(shot) = 0;
    } else {
        AMMO_TARGET(shot) = target;
    }
    actor_send_message(shot, &weapon->actor, MSG_START, 0, 0);
    shot->owner = holder_of(&weapon->actor);
    if (hit) {
        PaddedVec place;

        copy_vec3(&place.v, weapon->actor.attach ? actor_target_position(weapon->actor.attach) : &weapon->actor.pos);
        copy_vec3(&shot->pos, &place.v);
        *(ActorFlags *)&shot->flags = (ActorFlags)(shot->flags | ACTOR_MOVED);
        AMMO_TARGET(shot) = (Actor *)hit_actor;
        ammo_detonate(shot, r);
        actor_delete(shot);
        shot = 0;
    }
    return shot;
}
