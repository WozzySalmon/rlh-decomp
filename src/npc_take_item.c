/* npc_take_item 0x131630: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the zero-vector
 * copy keeps the original's shape: three separate float-zero stores to the stack, the x load reused for the y
 * store with zero.z reloaded for the z store (a +m barrier stops the compiler folding them into one), the giver's
 * kind loaded between them, and the kind constant pinned to v1).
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
    int kind;
    register int player asm("$3");   /* nudge: the original's kind constant lives in v1, which the allocator
                                        gives to velocity unless it is pinned; the pin is set after the calls */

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
    player = KIND_PLAYER;
    zero.x = 0.0f;
    zero.z = 0.0f;
    zero.y = 0.0f;
    velocity = (RwV3d *)((char *)giver + 0xf0);
    velocity->x = zero.x;
    velocity->y = zero.y;
    kind = giver->kind;
    /* nudge: the original reloads zero.z for the third copy instead of reusing the register the first
     * load of zero.x left; the compiler otherwise folds all three into one constant. */
    asm volatile("" : "=m"(zero.z) : "0"(zero.z));
    velocity->z = zero.z;
    if (kind == player)
        ACTOR_STATE(giver) = 1;
    else if (kind == KIND_NPC)
        ACTOR_STATE(giver) = NPC_STATE_IDLE;
}
