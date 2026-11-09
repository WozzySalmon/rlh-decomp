/* sway_remove_alt 0x19f8c8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Like sway_remove (verified: disassembly) but calls the record's second saved hook (+0x24, the actor's previous
 * free hook: inferred from world_add_sway), clears the record with a call (not a tail call) and then clears the
 * file's flag that the sway table has been initialised. */
#include "sway.h"
#include "system.h"
#include "save.h"

OWN(0x410240, int sway_initialised);   /* set by world_add_sway and sway_add_scope when they first call sway_init (verified) */

#define SWAY_PREVIOUS_FREE(s) (*(void (**)(Actor *))((char *)(s) + 0x24))   /* SwayRecord leaves +0x24 unnamed */

void sway_remove_alt(Actor *actor)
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
        if (SWAY_PREVIOUS_FREE(sway))
            SWAY_PREVIOUS_FREE(sway)(actor);
        memset(sway, 0, 52);
        sway_initialised = 0;
    }
}
