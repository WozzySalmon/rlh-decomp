/* actor_pool_alloc 0x18af30: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the count is this
 * file's own gp-relative data, and the loop breaks out and re-tests i < count, which gives the original's peeled
 * first slot and pointer walk).
 * The first free slot of the armour pool (a slot is free while its +0x34 is zero), or 0 when all are taken. */
#include "actor_create.h"

OWN(0x41011c, int armor_pool_count);   /* actor_create.h names it */

ActorArmor *actor_pool_alloc(void)
{
    int i;

    for (i = 0; i < armor_pool_count; i++)
        if (armor_pool[i].in_use == 0)
            break;
    if (i < armor_pool_count)
        return &armor_pool[i].armor;
    return 0;
}
