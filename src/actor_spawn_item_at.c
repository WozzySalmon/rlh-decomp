/* actor_spawn_item_at 0x18bb80: byte for byte the original's (match_check.py: MATCH, 2026-11-12, both choices as
 * conditional expressions, so each else value is the branch's delay slot and the then arm is the call; two
 * separate reads of item->attach keep the reload after the first call).
 * Makes a new actor of the same kind and type at an actor's world position and orientation (through its attachment
 * if it has one), with its data and flags copied. */
#include "actor_create.h"

Actor *actor_spawn_item_at(Actor *item)
{
    RwV3d *pos;
    RwMatrix *matrix;
    Actor *copy;

    pos = item->attach != 0 ? actor_target_position(item->attach) : &item->pos;
    matrix = item->attach != 0 ? path_point_position(item->attach) : (RwMatrix *)&item->right;
    copy = actor_create(item->kind, item->type, pos, matrix, ACTOR_DATA(item), 0, 0);
    copy->flags = item->flags;
    copy->flags2 = item->flags2;
    return copy;
}
