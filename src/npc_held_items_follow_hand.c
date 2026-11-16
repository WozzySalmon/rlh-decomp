/* npc_held_items_follow_hand 0x131700: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Each frame, every item (kind 5 or 6) in the character's hand list (Actor.first_child, then next_child) is detached from its
 * parent and placed at the hand (npc_hand_position, hand 0): its position, flag 0x2000000, and its body's position at +0xe0
 * (verified: disassembly; roles inferred from the port's note). */
#include "npc.h"
#include "actor_kind.h"
#include "actor_create.h"

void npc_held_items_follow_hand(Actor *actor)
{
    Actor *item;
    RwV3d pos;
    RwV3d *body;
    RwV3d *at;

    for (item = actor->first_child; item; item = item->next_child) {
        if ((unsigned int)(item->kind - KIND_PLAYER) < 2) {
            actor_detach_from_parent(item);
            npc_hand_position(actor, 0, &pos);
            at = &item->pos;
            at->x = pos.x;
            item->flags |= 0x2000000;
            body = (RwV3d *)((char *)item->body + 224);
            at->y = pos.y;
            at->z = pos.z;
            body->x = pos.x;
            body->y = pos.y;
            body->z = pos.z;
        }
    }
}
