/* persist_clear_slot_flags 0x18aef8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Clears the in-use word of each of the armour pool's used slots (armor_pool_count of them, 0x40 bytes each, the
 * word at +0x34), during a persistence reset (verified from the disassembly; role inferred). */
#include "actor_create.h"

OWN(0x41011c, int armor_pool_count);   /* actor_create.h names it */

void persist_clear_slot_flags(void)
{
    int i;

    for (i = 0; i < armor_pool_count; i++)
        armor_pool[i].in_use = 0;
}
