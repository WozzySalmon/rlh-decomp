/* inventory_load_item 0x1b4670: byte for byte the original's (match_check.py: MATCH, 2026-11-08). */
/* inventory_load_item 0x1b4670: reads one saved item (its kind and type words), recreates the actor at the player's
 * position and matrix (the attachment's when the player is attached) with the item template of its type, stores it
 * in *slot, and lets its kind's serialise hook read the rest. Returns the bytes read (inferred: function-notes;
 * the calls, offsets and flow verified from the words). */
#include "save.h"
#include "inventory.h"
#include "actor_create.h"
#include "item.h"
#include "attach.h"

int inventory_load_item(Weapon **slot, char *buffer, int mode)
{
    char *start = buffer;
    int words[2];     /* the saved kind and type */
    int kind;
    int type;
    RwV3d *pos;
    RwMatrix *matrix;
    Actor *actor;

    buffer += serialize_u32(&words[0], buffer, mode);
    buffer += serialize_u32(&words[1], buffer, mode);
    kind = words[0];
    type = words[1];
    if (controlled_actor->attach)
        pos = actor_target_position(controlled_actor->attach);
    else
        pos = &controlled_actor->pos;
    if (controlled_actor->attach)
        matrix = path_point_position(controlled_actor->attach);
    else
        matrix = (RwMatrix *)&controlled_actor->right;
    actor = actor_create(kind, type, pos, matrix, item_template_find(words[1]), 0, 0);
    *slot = (Weapon *)actor;
    if (actor->kind_record->serialize)
        buffer += actor->kind_record->serialize(actor, mode, buffer);
    return buffer - start;
}
