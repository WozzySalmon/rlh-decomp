/* armor_charger_init 0x12f9d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets the model from the data block's first word, then scriptent_init_common (verified: tail call), which sets state 1. */
#include "gameplay.h"
#include "scriptent.h"

void armor_charger_init(Actor *actor)
{
    actor_change_model(actor, *(int *)((char *)actor + 0x168));
    scriptent_init_common(actor);
}
