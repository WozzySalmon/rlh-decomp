/* sway_remove 0x19f828: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * The removal hook of a swaying actor (verified: disassembly): frees the record's two arrays, puts the saved update
 * hook back in the actor, calls the record's first saved hook (+0x20, the actor's previous destroy hook: inferred
 * from world_add_sway) if any, and clears the record.
 * The actor's update slot is written through a cast: with the struct member the compiler moves the later load of
 * the hook above the store, the original does not. */
#include "sway.h"
#include "system.h"
#include "save.h"

#define SWAY_PREVIOUS_DESTROY(s) (*(void (**)(Actor *))((char *)(s) + 0x20))   /* SwayRecord leaves +0x20 unnamed */

void sway_remove(Actor *actor)
{
    SwayRecord *sway = sway_find(actor);

    if (sway) {
        if (sway->weld) {
            mem_free_tracked(sway->weld);
            sway->weld = 0;
        }
        if (sway->last) {
            mem_free_tracked(sway->last);
            sway->last = 0;
        }
        *(void (**)(Actor *))((char *)actor + 0xbc) = sway->hook;   /* Actor.update */
        if (SWAY_PREVIOUS_DESTROY(sway))
            SWAY_PREVIOUS_DESTROY(sway)(actor);
        memset(sway, 0, 52);
    }
}
