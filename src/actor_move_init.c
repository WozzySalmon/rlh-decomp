/* actor_move_init 0x102278: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Init of the actor-move entity: a tail call of scriptent_init_common, which arms it (verified: disassembly). */
#include "scriptent.h"

void actor_move_init(Actor *actor)
{
    scriptent_init_common(actor);
}
