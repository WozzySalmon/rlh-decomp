/* actors_free_all 0x18be30: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Frees every actor in the actor list, last to first, except those flagged persistent (0x8000000) unless the 64-bit
 * word of flags and flags2 also has bit 0 of flags or bit 0x20 of flags2 (mask 0x2000000001) (verified from the
 * disassembly; the port's notes say the same). The count comes from actor_list() (the export's
 * `actor_list` function). */
#include "actor_create.h"
#include "pool.h"
#include "save.h"

OWN(0x410110, char actor_list_pool);   /* save.h names it */

void actors_free_all(void)
{
    int i;
    Actor *actor;

    i = *actor_list();
    while (--i != -1) {
        actor = actor_list_at(&actor_list_pool, i);
        if (!(actor->flags & 0x8000000)) {
            actor_free(actor);
        } else if (*(unsigned long long *)&actor->flags & 0x2000000001ULL) {
            actor_free(actor);
        }
    }
}
