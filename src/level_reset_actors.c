/* level_reset_actors 0x18b0b8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Resets the actor side of a level load (verified from the disassembly; roles inferred): clears the controlled
 * actor, the 600-pointer declaration table (decl_actors), the trigger flags, cinematic mode and the per-kind
 * limits, turns chase stick steering on, and ends with a tail call to persist_reset. */
#include "actor_create.h"
#include "actor_update.h"
#include "camera_actor.h"
#include "script_actions.h"
#include "save.h"
#include "system.h"

void level_reset_actors(void)
{
    controlled_actor = 0;
    memset(decl_actors, 0, 2400);
    trigger_clear_all();
    cinematic_mode_set(0);
    actor_kind_counts_reset();
    actor_set_chase_stick_steering(1);
    persist_reset();
}
