/* npc_type_clip_entry 0x130d80: The address of entry `index` of a character type's clip row in `table`, or 0 if the
 * type or the index is missing. The third argument is unused.
 * Written this way to match: the failure test is written before the success return. */
#include "gameplay.h"

NpcClipEntry *npc_type_clip_entry(int type, NpcClipRow *table, int unused, unsigned int index)
{
    for (; table->type != 0; table++) {
        if (table->type != type)
            continue;
        /* the original writes the failure test first, its success arm after
         * it (verified from the disassembly) */
        if (index >= (unsigned int)table->count)
            return 0;
        return table->entries + index;
    }
    return 0;
}
