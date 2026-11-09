/* npc_take_pending_item 0x1317c0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Holds the item the character was declared with (data +0x28, a declared actor index) on joint 1075 (npc_hold_item); if that
 * item lacks flag 8 the arm state (+0x21c) is cleared; the pending index is then reset to -1 (verified: disassembly). */
#include "npc.h"

void npc_take_pending_item(Actor *actor)
{
    char *d = (char *)actor + 0x168;
    Actor *item = actor_by_decl_index(*(int *)(d + 0x28));

    npc_hold_item(actor, item, 1075);
    if (!(item->flags & 8))
        *(int *)(d + 0xb4) = 0;
    *(int *)(d + 0x28) = -1;
}
