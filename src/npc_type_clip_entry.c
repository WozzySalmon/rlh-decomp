/* npc_type_clip_entry 0x130d80: the address of entry `index` of a character
 * type's clip row in `table`, or 0 if the type or the index is missing. The
 * third argument is unused. */
#include "gameplay.h"

NpcClipEntry *npc_type_clip_entry(int type, NpcClipRow *table, int unused, unsigned int index)
{
    for (; table->type != 0; table++) {
        if (table->type != type)
            continue;
        if (index < (unsigned int)table->count)
            return table->entries + index;
        return 0;
    }
    return 0;
}
