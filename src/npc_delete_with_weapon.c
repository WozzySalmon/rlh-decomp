/* npc_delete_with_weapon 0x131ae0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Deletes the character's gun-fire actor (npc->weapon) when it has one, then runs npc_delete (verified: disassembly). */
#include "npc.h"

void npc_delete_with_weapon(Actor *actor)
{
    Npc *npc = (Npc *)actor;

    if (npc->weapon)
        actor_delete(npc->weapon);
    npc_delete(actor);
}
