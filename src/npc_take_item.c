/* npc_take_item 0x131630: UNCHECKED (match_check.py: NO MATCH, 21 words differ, ours 50 words, original 51; the
 * original reloads zero.z from the stack for the third velocity copy; ours reuses the register the zero.x load
 * left, which moves the stores around the kind load; 2026-11-20: was a forced match, its empty asm dropped by the
 * owner's rule of 2026-11-19). The forced match's notes: the zero-vector copy keeps the original's shape: three
 * separate float-zero stores to the stack, the x load reused for the y store with zero.z reloaded for the z store
 * (a +m barrier stops the compiler folding them into one), the giver's kind loaded between them, and the kind
 * constant kept in v1.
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
    int player;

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
    velocity = &giver->velocity;
    velocity->x = zero.x;
    velocity->y = zero.y;
    kind = giver->kind;
    velocity->z = zero.z;
    if (kind == player)
        ACTOR_STATE(giver) = 1;
    else if (kind == KIND_NPC)
        ACTOR_STATE(giver) = NPC_STATE_IDLE;
}
