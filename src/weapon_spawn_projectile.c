/* weapon_spawn_projectile 0x148558: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame
 * is scoped 16-byte vectors with inline helpers, and three of its words are enumerations, and it is built as C++).
 * Fires one projectile (an ammo actor) from a weapon. The type is the weapon's shell_kind (shell_kind_alt for the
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
    char unknown_00[0x1c];
    ModeFlags mode_flags;     /* +0x1c */
    unsigned int tint;           /* +0x20 */
    char unknown_24[0x2c - 0x24];
    int damage;                  /* +0x2c */
    HitKind hit_kind;                /* +0x30 */
    char unknown_34[0x38 - 0x34];
    float field_38;              /* +0x38 */
    float field_3c;              /* +0x3c */
    char unknown_40[0x48 - 0x40];
    int burst_limit;             /* +0x48 */
    char unknown_4c[0x50 - 0x4c];
    int shell_kind;              /* +0x50 */
    char unknown_54[0x5c - 0x54];
    int alt_damage;              /* +0x5c */
    HitKind alt_hit_kind;            /* +0x60 */
    char unknown_64[0x68 - 0x64];
    float alt_field_68;          /* +0x68 */
    float alt_field_6c;          /* +0x6c */
    char unknown_70[0x78 - 0x70];
    int alt_burst_limit;         /* +0x78 */
    char unknown_7c[0x80 - 0x7c];
    int alt_shell_kind;          /* +0x80 */
    char unknown_84[0xac - 0x84];
    int hit_sound;               /* +0xac */
    int alt_hit_sound;           /* +0xb0 */
    int field_b4;                /* +0xb4 */
    int field_b8;                /* +0xb8 */
    char unknown_bc[0xc0 - 0xbc];
    float lock_duration;         /* +0xc0 */
    char unknown_c4[0xd0 - 0xc4];
    int counter;                 /* +0xd0 */
    int alt_counter;             /* +0xd4 */
    char unknown_d8[0xf4 - 0xd8];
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
    ModeFlags mode;

    if (alt == 0) {
        burst = 1;
        if (data->burst_limit >= 2)
            burst = data->counter;
        type = data->shell_kind;
    } else {
        burst = 1;
        if (data->alt_burst_limit >= 2)
            burst = data->alt_counter;
        type = data->alt_shell_kind;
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
        PaddedVec gap;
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
    r->sound_loop = actor_play_sound(r->wac, shot, 0, 0.0f, 0.0f, 0);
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
        r->wa4 = tmpl->wa4;
        r->w64 = tmpl->w64;
        r->wa8 = tmpl->wa8;
        r->wa0 = tmpl->wa0;
    } else {
        r->wa4 = data->field_b4;
        r->w64 = data->hit_sound;
        r->wa8 = data->field_b8;
        r->wa0 = data->alt_hit_sound;
        if (alt == 0) {
            r->w98 = 0;
            r->w1c = data->damage;
            r->w34 = (int)data->field_3c;
            r->f30 = data->field_38;
            kind = data->hit_kind;
            if (kind != 0)
                r->w20 = kind;
        } else {
            r->w98 = 1;
            r->w1c = data->alt_damage;
            r->w34 = (int)data->alt_field_6c;
            r->f30 = data->alt_field_68;
            kind = data->alt_hit_kind;
            if (kind != 0)
                r->w20 = kind;
            if (data->mode_flags & 0x2000) {
                r->life_frames = -1;
                r->speed = 8.0f;
                guided_projectile = (int)shot;
            }
        }
    }
    if (r->type == 110) {
        r->f2c = 4.0f;
    } else {
        if (r->w34 != 0)
            r->f2c = r->f30 * 4.0f;
        else
            r->f2c = r->f30;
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
