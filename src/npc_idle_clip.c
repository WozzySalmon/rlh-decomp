/* npc_idle_clip 0x134108: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: the data
 * block is read by byte offset off actor+0x168 and the three tests are one && chain returning 0x38, else 1; it was a
 * forced match before, with the 'otherwise 1' result pinned to v0).
 * The clip a character idles in: the playing one if it must not be interrupted, else 0x38 when it holds a gun
 * (other than type 0x132) and its arm state is 0, otherwise 1. */
#include "npc.h"
#include "weapon.h"

int npc_idle_clip(Actor *actor)
{
    /* The character's data block read by byte offset: the original builds the block address (actor +0x168) once
     * and loads 0x6c (held_type), 0x74 (weapon) and 0xb4 (arm_state) off it. */
    char *d = ACTOR_DATA(actor);

    if (!npc_clip_interruptible(actor))
        return actor->anim->clip;
    if (actor_is_weapon(*(Actor **)(d + 0x74)) && *(int *)(d + 0x6c) != 0x132 && !*(int *)(d + 0xb4))
        return 0x38;
    return 1;
}
