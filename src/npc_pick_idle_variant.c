/* npc_pick_idle_variant 0x130c60: picks at random one entry of the type's
 * row of `table` that has no flag and whose clip the model group has;
 * returns its address, or 0. */
#include "gameplay.h"
#include "rand.h"

NpcClipEntry *npc_pick_idle_variant(Actor *actor, int type, NpcClipRow *table, int group)
{
    int found[20];
    int n, i;

    for (; table->type != 0; table++) {
        if (table->type != type)
            continue;
        n = 0;
        for (i = table->count - 1; i != -1; i--) {
            if (anim_clip_lookup(table->entries[i].clip, group) && table->entries[i].flag == 0)
                found[n++] = i;
        }
        if (n == 0)
            return 0;
        return table->entries + found[rand_int_range(0, 100) % n];
    }
    return 0;
}
