/* npc_take_item 0x131630: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the zero vector is
 * set and copied to the velocity by inline helpers).
 * A character takes an item from a giver (verified: disassembly; roles inferred from the port's note): counts the
 * items it holds (kind 5 or 6, on its Actor.first_child list); with none it holds the giver on joint 11
 * (npc_hold_item), with one on joint 12, with two or more it does nothing. It then zeroes the giver's velocity and
 * sets the giver's state to 1 if its kind is 5 (the player), to NPC_STATE_IDLE if 6. The header says int, but the
 * original returns nothing meaningful (whatever is in v0), so the C falls off the end. */
#include "npc.h"
#include "actor_kind.h"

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

int npc_take_item(Actor *actor, Actor *giver)
{
    Actor *item;
    int held = 0;
    RwV3d zero;

    for (item = actor->first_child; item; item = item->next_child) {
        if ((unsigned int)(item->kind - KIND_PLAYER) < 2)
            held++;
    }
    if (held == 0)
        npc_hold_item(actor, giver, 11);
    else if (held == 1)
        npc_hold_item(actor, giver, 12);
    else
        return 1;
    set_vec3(&zero, 0.0f, 0.0f, 0.0f);
    copy_vec3(&giver->velocity, &zero);
    if (giver->kind == KIND_PLAYER)
        ACTOR_STATE(giver) = 1;
    else if (giver->kind == KIND_NPC)
        ACTOR_STATE(giver) = NPC_STATE_IDLE;
}
