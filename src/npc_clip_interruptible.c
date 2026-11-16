/* npc_clip_interruptible 0x130bc8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the type
 * is read inside the loop through a local pointer to the actor's data (d[3]), so GCC hoists the load and keeps the
 * base addiu).
 * 1 unless the character's playing clip
 * is flagged not interruptible in its type's row of npc_clip_table. */
#include "gameplay.h"

int npc_clip_interruptible(Actor *actor)
{
    NpcClipRow *row = npc_clip_table;
    int i;
    int *d = (int *)ACTOR_DATA(actor);

    for (; row->type != 0; row++) {
        if (row->type != d[3])
            continue;
        for (i = 0; i < row->count; i++) {
            if (row->entries[i].flag && actor->anim->clip == row->entries[i].clip)
                return 0;
        }
        return 1;
    }
    return 1;
}
