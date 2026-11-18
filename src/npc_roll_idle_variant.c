/* npc_roll_idle_variant 0x130e20: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the roll is
 * kept as a keep/not flag so the +0x168 base is computed before the test and stays in s1 across the pick call (the
 * original's addiu s1,actor,360 in the bne's delay slot)).
 * At an idle loop start, outside cinematic mode and with an interruptible clip,
 * rolls 0 to 100 and above 80 picks an idle variant (stored at +0x1c4) and returns
 * its clip; returns the playing clip when it is not interruptible, else 1. */
#include "gameplay.h"
#include "npc.h"
#include "rand.h"
#include "camera_actor.h"

int npc_roll_idle_variant(Actor *actor)
{
    int keep;
    char *data;
    NpcClipEntry *entry;

    if (!npc_clip_interruptible(actor))
        return actor->anim->clip;
    if (cinematic_mode_get())
        return 1;
    keep = rand_int_range(0, 100) <= 80;
    data = ACTOR_DATA(actor);
    if (!keep) {
        entry = npc_pick_idle_variant(actor, *(int *)((char *)actor + 0x24), npc_clip_table, actor->anim->group);
        *(NpcClipEntry **)(data + 0x5c) = entry;   /* +0x1c4 the chosen variant (inferred) */
        if (!entry)
            return 1;
        return entry->clip;
    }
    return 1;
}
