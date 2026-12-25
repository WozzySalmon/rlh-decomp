/* vermin_spawn 0x1435a8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, the group and slot scans
 * are single while loops from 0 (the original's peel comes from GCC's rotation), the record is addressed as
 * vermin_groups[index].<field> with no group pointer, the two random offsets stay in locals, the model scale is an
 * if/else, and the block's model id is read into a local before the flags, which puts the model_swap load before
 * the flag store and the flag store in actor_change_model's delay slot).
 * Makes one more vermin of a creature's swarm. The creature owns one of the four
 * groups (the first free one is taken if it has none); a group holds two vermin and makes a new one at
 * most every 10 s (spawn_time, in seconds from the update counter). The vermin (kind 8, type 0x3b,
 * model 0x7c) starts at a random spot within the creature's bounding radius, owned by the creature,
 * with a random orbit angle, a +-25 step, an orbit speed of the armour record's float +4 times the
 * creature's model scale (1 when that is not above 1e-6), and the orbit / dying / message hooks
 * (verified from the disassembly). */
#include "vermin.h"
#include "actor_kind.h"
#include "actor_create.h"
#include "attach.h"
#include "rand.h"
#include "screen.h"
#include "system.h"

/* the 0x40-byte data block actor_create copies into the new vermin's record (+0x168) */
typedef struct VerminSpawnData {
    int model_swap;              /* +0x00 0x7c */
    int section;                 /* +0x04 the world section, -1 none yet (inferred: data word 1) */
    char unknown_08[0x04];       /* +0x08 data word 2, left 0 (verified: no use found) */
    int type;                    /* +0x0c 0x3b */
    char unknown_10[0x04];       /* +0x10 data word 4, left 0 (verified: no use found) */
    int spawn_health;            /* +0x14 data word 5, the hit points it starts with (inferred: the slot of
                                  * Creature.spawn_health); nothing reads it here */
    unsigned int max_health;     /* +0x18 25 */
    int armour;                  /* +0x1c damage taken off each hit (verified: OrbitData.armour, Vermin.armour) */
    float timer;                 /* +0x20 0 */
    Actor *owner_creature;       /* +0x24 */
    float orbit_angle;           /* +0x28 random 0 to 360 */
    float orbit_step;            /* +0x2c +-25 */
    float speed;                 /* +0x30 */
    float scale;                 /* +0x34 */
    float orbit_radius;          /* +0x38 (+0x1a0) a swarm member's orbit radius round its hive; 0 for a creature's
                                  * vermin (verified: swarm_orbit, swarm_return) */
    int blast_damage;            /* +0x3c a swarm member's blast damage; 0 here */
} VerminSpawnData;

void vermin_spawn(Actor *creature)
{
    int index = vermin_group_find(creature);
    int which;
    int model;                   /* the block's model id, read into a local as the original does */
    Actor **slot;
    float now, last, off_x, off_z;
    RwV3d pos, offset;
    RwV3d *p;
    float scale;
    VerminSpawnData block;
    RwMatrix *matrix;

    if (index == VERMIN_GROUP_COUNT) {
        index = 0;
        while (index < VERMIN_GROUP_COUNT && vermin_groups[index].owner != 0)
            index++;
        if (index == VERMIN_GROUP_COUNT)
            return;
        memset(&vermin_groups[index], 0, sizeof(VerminGroup));
        vermin_groups[index].owner = creature;
    }

    which = 0;
    while (which < 2 && vermin_groups[index].slots[which].actor != 0)
        which++;
    if (which == 2)
        return;

    now = (float)update_counter * 0.033333335f;
    if (now == 0.0f)
        now = 0.033333335f;
    last = vermin_groups[index].spawn_time;
    if (last != 0.0f && now - last < 10.0f)
        return;
    vermin_groups[index].spawn_time = now;

    if (creature->attach)
        p = actor_target_position(creature->attach);
    else
        p = &creature->pos;
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;

    /* the two random offsets stay in locals of their own as well as in offset (the original's shape) */
    off_x = creature->bounding_radius * rand_bell();
    off_z = creature->bounding_radius * rand_bell();
    offset.y = 0.0f;
    offset.x = off_x;
    offset.z = off_z;
    pos.x += off_x;
    pos.y += offset.y;
    pos.z += off_z;

    memset(&block, 0, sizeof(block));
    block.model_swap = 0x7c;
    block.type = 0x3b;
    block.section = -1;
    block.spawn_health = 2;
    block.max_health = 25;
    block.armour = 0;
    block.timer = 0.0f;
    block.owner_creature = creature;
    block.orbit_angle = rand_float_range(0.0f, 360.0f);
    block.orbit_step = rand_bell() > 0.0f ? 25.0f : -25.0f;
    if (dpcmp(fptodp(creature->model_scale), 1e-6) > 0)
        scale = creature->model_scale;
    else
        scale = 1.0f;
    block.scale = scale;
    block.speed = ACTOR_ARMOR(creature)->walk_speed * scale;
    vermin_groups[index].count++;
    block.orbit_radius = 0.0f;
    slot = &vermin_groups[index].slots[which].actor;

    if (creature->attach)
        matrix = path_point_position(creature->attach);
    else
        matrix = (RwMatrix *)&creature->right;
    *slot = actor_create(KIND_VERMIN, 0x3b, &pos, matrix, &block, (int)creature, 0);
    model = block.model_swap;
    (*slot)->flags |= 2;
    actor_change_model(*slot, model);
    (*slot)->update = vermin_state_orbit;
    (*slot)->destroy = vermin_state_dying;
    (*slot)->message = (int (*)(Actor *, Actor *, int, int, void *))vermin_orbit_message;
    (*slot)->free_hook = 0;

    /* the original works the vermin's position into pos again here; nothing reads it, but pos's address
     * escaped to actor_create, so the stores stay in its code and here */
    if ((*slot)->attach)
        p = actor_target_position((*slot)->attach);
    else
        p = &(*slot)->pos;
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
}
