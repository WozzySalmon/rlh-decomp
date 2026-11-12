/* npc_clip_interruptible 0x130bc8: 1 unless the character's playing clip
 * is flagged not interruptible in its type's row of npc_clip_table. */
#include "gameplay.h"

int npc_clip_interruptible(Actor *actor)
{
    int type = *(int *)(ACTOR_DATA(actor) + 0xc);   /* character type (inferred) */
    NpcClipRow *row = npc_clip_table;
    int i;

    for (; row->type != 0; row++) {
        if (row->type != type)
            continue;
        for (i = 0; i < row->count; i++) {
            if (row->entries[i].flag && actor->anim->clip == row->entries[i].clip)
                return 0;
        }
        return 1;
    }
    return 1;
}
