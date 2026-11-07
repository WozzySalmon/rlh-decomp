/* npc_roll_idle_variant 0x130e20: at an idle loop start, outside cinematic
 * mode and with an interruptible clip, rolls 0 to 100 and above 80 picks
 * an idle variant (stored at +0x1c4) and returns its clip; returns the
 * playing clip when it is not interruptible, else 1. */
#include "gameplay.h"
#include "npc.h"
#include "rand.h"
#include "camera_actor.h"

int npc_roll_idle_variant(Actor *actor)
{
    NpcClipEntry *entry;
    NpcClipEntry **variant = (NpcClipEntry **)((char *)actor + 0x168 + 0x5c);   /* the chosen variant (inferred) */

    if (!npc_clip_interruptible(actor))
        return actor->anim->clip;
    if (cinematic_mode_get())
        return 1;
    if (rand_int_range(0, 100) <= 80)
        return 1;
    __asm__("" : "+r"(variant));   /* keeps the pointer in a saved register across the call, as the original does (its frame size) */
    entry = npc_pick_idle_variant(actor, *(int *)((char *)actor + 0x24), npc_clip_table, actor->anim->group);
    *variant = entry;
    if (!entry)
        return 1;
    return entry->clip;
}
