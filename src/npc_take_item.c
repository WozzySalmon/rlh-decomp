/* npc_take_item 0x131630: UNCHECKED (match_check.py: NO MATCH, 21 words differ, ours 50 words, original 51; the
 * hold calls, the held-item count and the state store match; what differs: the original copies the zero vector to
 * the giver's velocity with the first zero reused for y (one lwc1) and the third reloaded, and loads the giver's
 * kind between the copies, ours reuses one load for all three and loads the kind early)
 * A character takes an item from a giver (verified: disassembly; roles inferred from the port's note):
 * counts the items it holds (kind 5 or 6, on its Actor.first_child list); with none it holds the giver on
 * joint 11 (npc_hold_item), with one on joint 12, with two or more it does nothing. It then zeroes the
 * giver's velocity and sets the giver's state to 1 if its kind is 5 (the player), to NPC_STATE_IDLE if
 * 6. The header says int, but the original returns nothing meaningful (whatever is in v0), so the C falls
 * off the end. */
#include "npc.h"
#include "actor_kind.h"

int npc_take_item(Actor *actor, Actor *giver)
{
    Actor *item;
    int held = 0;
    RwV3d zero;
    RwV3d *velocity;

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
    zero.x = 0.0f;
    zero.z = 0.0f;
    zero.y = 0.0f;
    velocity = (RwV3d *)((char *)giver + 0xf0);
    velocity->x = zero.x;
    velocity->y = zero.y;
    velocity->z = zero.z;
    if (giver->kind == KIND_PLAYER)
        ACTOR_STATE(giver) = 1;
    else if (giver->kind == KIND_NPC)
        ACTOR_STATE(giver) = NPC_STATE_IDLE;
}
