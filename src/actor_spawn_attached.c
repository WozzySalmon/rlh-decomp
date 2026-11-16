/* actor_spawn_attached 0x1933d8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Makes an actor of kind 0x11 (type 0, data `record`) at the parent's position and orientation (those of its
 * attachment when it has one), attaches it to the parent and returns it (verified). */
#include "actor.h"
#include "actor_kind.h"
#include "actor_create.h"
#include "attach.h"
#include "item.h"

Actor *actor_spawn_attached(Actor *parent, void *record)
{
    RwV3d *pos;
    RwMatrix *matrix;
    Actor *child;

    if (parent->attach)
        pos = actor_target_position(parent->attach);
    else
        pos = &parent->pos;
    if (parent->attach)
        matrix = path_point_position(parent->attach);
    else
        matrix = (RwMatrix *)&parent->right;
    child = actor_create(KIND_LIGHT, 0, pos, matrix, record, 0, 0);
    attach_to_actor(child, parent);
    return child;
}
