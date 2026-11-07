/* creature_jump_land 0x116a10: ends a creature's jump. Puts it at the
 * floor height of its jump record, faces it along its flat forward (the
 * attachment's first row +0x20 when attached) with matrix_from_direction,
 * frees the record, and gives it state 13 and clip 17 if it is alive or
 * the dead state if not; clears flags 0x60000 and 0x80000, root scale 1.0,
 * collision parameter back on, and re-enables gravity when flag 0x10 or
 * flags2 0x10000000 is set (verified; the checks of null creature, model
 * and record return at once). */
#include "creature.h"
#include "script_actions.h"
#include "player.h"
#include "camera_actor.h"
#include "attach.h"

void creature_jump_land(Creature *creature)
{
    Actor *actor = (Actor *)creature;
    JumpRecord *rec;
    RwV3d pos, *p;
    RwV3d dir;
    RwMatrix m;

    if (!creature)
        return;
    if (!actor->anim)
        return;
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pos.x = p->x; pos.y = p->y; pos.z = p->z;
    rec = (JumpRecord *)creature->partner;
    if (!rec)
        return;
    actor->anim->rate = 1.0f;
    actor->flags |= 0x2000000;
    pos.y = rec->floor_y;
    actor->pos.x = pos.x;
    actor->pos.y = rec->floor_y;
    actor->pos.z = pos.z;
    if (actor->attach)
        p = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
    else
        p = &actor->forward;
    dir.x = p->x; dir.y = 0.0f; dir.z = p->z;
    camera_vu0_normalize(&dir);
    matrix_from_direction(&m, &dir);
    actor->right = m.right;
    actor->up = m.up;
    actor->forward = m.at;
    rec->creature = 0;
    if (creature->health > 0) {
        creature->state = 13;
        actor_start_clip(actor, 1, 17);
    } else {
        creature_enter_dead_state(creature);
    }
    actor->flags &= ~0x60000u;
    actor->anim->root_scale = 1.0f;
    body_set_collision_param(actor, 1);
    actor->flags &= ~0x80000u;
    if ((actor->flags & 0x10) || (actor->flags2 & 0x10000000))
        actor_enable_gravity(actor);
}
