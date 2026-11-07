/* actor_spawn_item_at 0x18bb80: makes a new actor of the same kind and type at an actor's world position and orientation (through its attachment if it has one), with its data and flags copied. */
#include "actor_create.h"

Actor *actor_spawn_item_at(Actor *item)
{
    RwV3d *pos = &item->pos;
    RwMatrix *matrix;
    Actor *copy;

    if (item->attach != 0)
        pos = actor_target_position(item->attach);
    if (item->attach != 0)
        matrix = (RwMatrix *)path_point_position(item->attach);
    else
        matrix = (RwMatrix *)&item->right;
    copy = actor_create(item->kind, item->type, pos, matrix, (char *)item + 0x168, 0, 0);
    copy->flags = item->flags;
    copy->flags2 = item->flags2;
    return copy;
}
