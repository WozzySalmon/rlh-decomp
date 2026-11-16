/* attach_pool_alloc 0x18af98: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the search is
 * a for loop that breaks on the free slot, with the found check after it, and attach_pool_count is this file's own
 * gp-relative data, so it is OWN here).
 * The first free slot of the attachment pool (free while Attach.in_use is zero), or 0 when all are taken. */
#include "actor_create.h"

OWN(0x410120, int attach_pool_count);   /* actor_create.h names it; the original reaches it gp-relative, so it is this file's own */

Attach *attach_pool_alloc(void)
{
    int i;

    for (i = 0; i < attach_pool_count; i++) {
        if (attach_pool[i].attach.in_use == 0)
            break;
    }
    if (i < attach_pool_count)
        return &attach_pool[i].attach;
    return 0;
}
