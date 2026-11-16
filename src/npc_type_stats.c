/* npc_type_stats 0x131828: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The stat record of a character type, found in the (type, record) table at 0x2b78b8 (ended by a zero type); the
 * default record if the type is not there. */
#include "npc.h"

char *npc_type_stats(int type)
{
    NpcTypeEntry *entry;

    for (entry = npc_type_table; entry->type != 0; entry++) {
        if (entry->type == type)
            return entry->record;
    }
    return npc_default_type_record;
}
