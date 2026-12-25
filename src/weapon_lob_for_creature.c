/* weapon_lob_for_creature 0x14b888: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the model
 * group is an enumeration, so its load waits for nothing the record's ints store, and the throw and the place each
 * have a block of their own).
 * A creature throws a lobbed shot (projectile type 0x7c). Fills an AmmoRecord: the model group of the creature's
 * animation, the type, the three arguments (+0x1c, +0x2c, +0x30, +0x34), the speed = the length of the throw vector,
 * a random spin of 2.5 to 7.5 (+0x7c), flags 0x80081, the life in seconds and in updates, and the velocity: the
 * throw along the ground, 45 degrees up. The actor (kind 19) is made at the creature's attach position (or its own)
 * with the attach matrix (or its own rows) and copies its model scale and pose; `del` deletes the creature
 * afterwards. Returns the new actor (verified from the words; the arguments' roles inferred). */
#include "ammo.h"
#include "actor_kind.h"
#include "attach.h"
#include "actor_create.h"
#include "creature.h"
#include "maths.h"
#include "rand.h"
#include "system.h"

Actor *weapon_lob_for_creature(float life, float f13, float f14, Creature *creature, RwV3d *direction,
                               int a2, int a3, int del)
{
    AmmoRecord record;
    RwV3d a, b, c;    /* nothing uses them: the original's frame has their 48 bytes (what they were is open) */
    AmmoRecord *r = &record;
    RwV3d *place;
    Actor *shot;

    memset(&record, 0, sizeof(record));
    record.type = 124;
    record.model = ((Actor *)creature)->anim->group;
    record.hit_type = 4;
    record.blast_radius = f14;
    record.blast_inner = f13;
    record.damage = a2;
    record.falloff = a3;
    record.range = 0;
    record.speed = vec3_length_inline(direction);
    *(float *)&record.spin = rand_float_range(2.5f, 7.5f);
    *(float *)&record.life_seconds = life;
    record.flags = 0x80081;
    record.life_frames = (int)(life * 30.0f + 0.5f);
    record.trail = -1;

    {
        RwV3d way;
        float across, up;

        /* the throw along the ground, 45 degrees up (table entry 256) */
        way.x = direction->x;
        way.y = 0.0f;
        way.z = direction->z;
        across = cos_table[256] * record.speed;
        up = sin_table[256] * record.speed;
        vec3_normalize_inline(&way);
        record.velocity.x = across * way.x;
        record.velocity.y = up;
        record.velocity.z = across * way.z;
    }
    {
        RwV3d from;
        RwMatrix matrix;

        place = ((Actor *)creature)->attach ? actor_target_position(((Actor *)creature)->attach)
                                            : &((Actor *)creature)->pos;
        from.x = place->x;
        from.y = place->y;
        from.z = place->z;
        matrix_copy(&matrix, ((Actor *)creature)->attach ? path_point_position(((Actor *)creature)->attach)
                                                         : (void *)&((Actor *)creature)->right);
        shot = actor_create(KIND_AMMO, r->type, &from, &matrix, &record, (int)creature, 0);
    }
    shot->model_scale = ((Actor *)creature)->model_scale;
    anim_copy_pose(((Actor *)creature)->anim, shot->anim);
    if (del)
        actor_delete((Actor *)creature);
    return shot;
}
