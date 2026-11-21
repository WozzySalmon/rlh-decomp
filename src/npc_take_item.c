/* npc_take_item 0x131630: UNCHECKED (match_check.py: NO MATCH, 5 words differ, ours 51 words, original 51;
 * the original stores the zero vector's z and y words before loading x and reloads z after the kind load;
 * ours loads z early into $f1 and stores its zero words late).
 * A character takes an item from a giver (verified: disassembly;
 * roles inferred from the port's note): counts the items it holds (kind 5 or 6, on its Actor.first_child list);
 * with none it holds the giver on joint 11 (npc_hold_item), with one on joint 12, with two or more it does nothing.
 * It then zeroes the giver's velocity and sets the giver's state to 1 if its kind is 5 (the player), to
 * NPC_STATE_IDLE if 6. The header says int, but the original returns nothing meaningful (whatever is in v0), so
 * the C falls off the end. The z word is written through an int view: that stops the compiler folding both of the
 * original's separate float loads into one constant (verified from the instruction diff). This replaced a match
 * that depended on an empty asm, removed under the owner's rule of 2026-11-19.
 */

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
    zero.y = 0.0f;
    *(int *)&zero.z = 0;
    velocity = &giver->velocity;
    velocity->x = zero.x;
    kind = giver->kind;
    velocity->z = zero.z;
    velocity->y = zero.y;
    if (kind == player)
        ACTOR_STATE(giver) = 1;
    else if (kind == KIND_NPC)
        ACTOR_STATE(giver) = NPC_STATE_IDLE;
}
